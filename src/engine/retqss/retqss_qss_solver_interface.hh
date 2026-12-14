/**
 * \file retqss_qss_solver_interface.hh
 */

#ifndef _RETQSS_QSS_SOLVER_INTERFACE_H_
#define _RETQSS_QSS_SOLVER_INTERFACE_H_

#include <vector>

#include "retqss_simulator_interface.hh"

extern "C"
{
#include "qss/qss_simulator.h"
#include "qss/qss_commands.h"
}

#define RETQSS_X 0 //<! Index of x state variable in \f$\uMod\f$ models.
#define RETQSS_Y 1 //<! Index of y state variable in \f$\uMod\f$ models.
#define RETQSS_Z 2 //<! Index of z state variable in \f$\uMod\f$ models.
#define RETQSS_VX 3 //<! Index of vx state variable in \f$\uMod\f$ models.
#define RETQSS_VY 4 //<! Index of vy state variable in \f$\uMod\f$ models.
#define RETQSS_VZ 5 //<! Index of vz state variable in \f$\uMod\f$ models.

/**
 * Index into the x state variable of particle \f$p\f$.
 */
#define RETQSS_X_IDX_N(p_idx, n)	(RETQSS_X*n + p_idx)
#define RETQSS_Y_IDX_N(p_idx, n)	(RETQSS_Y*n + p_idx)
#define RETQSS_Z_IDX_N(p_idx, n)	(RETQSS_Z*n + p_idx)
#define RETQSS_VX_IDX_N(p_idx, n)	(RETQSS_VX*n + p_idx)
#define RETQSS_VY_IDX_N(p_idx, n)	(RETQSS_VY*n + p_idx)
#define RETQSS_VZ_IDX_N(p_idx, n)	(RETQSS_VZ*n + p_idx)


namespace retQSS
{

/**
 * \brief Interface to QSS Solver
 *
 * This class implements the simulator interface API to access QSS Solver
 * primitives and data structures from retQSS. \f$\uMod\f$ models in QSS Solver
 * are expected to comply with the following requirements in order to use
 * retQSS:
 *  - Particle state variables for position and velocity should be declared
 *  first, starting with position in the \f$x\f$, \f$y\f$ and \f$z\f$ axes,
 *  and following with velocity in the same order.
 *  - A second or third order QSS method (QSS2/3, LIQSS2/3, CQSS2/3, ...)
 *  must be used, and particle state variables must not be integrated with
 *  the hybrid BDF method.
 *  - Only sequential simulations are currently supported.
 */
class QSSSolverInterface : public retQSS::SimulatorInterface
{
private:
	/**
	 * \brief Simulator holding the particle state variables
	 *
	 * Retrieved from the QSS Solver simulator registry (QSS_CMD_root()).
	 * Only sequential simulations are currently supported, so every particle
	 * is mapped to the root simulator.
	 */
	inline QSS_simulator get_particle_simulator(Internal_ParticleID p)
	{
		return this->get_root_simulator();
	}

	/**
	 * \brief Root simulator, validated
	 *
	 * Throws if retQSS is used outside a running QSS simulation.
	 */
	QSS_simulator get_root_simulator();

	void get_simulator_values(
			QSS_simulator,
			double,
			int, int, int,
			double*, double*, double*);

	/*
	 * Pre-event copy of the particle states. The integrator runs the event
	 * handlers on the state values in place: it evaluates the states the
	 * handler reads at the event time and the handler writes its reinit
	 * assignments, without changing the time of last change of those states.
	 * Right before the handler runs, the first coefficient of every particle
	 * state the event uses or reinitializes is saved here, and the trajectories
	 * and values retQSS reads during the handler use it instead of the one in
	 * the simulator, so they see the pre-event values.
	 */
	std::vector<double> pre_event_x0; //!< Saved first coefficient, per state.
	std::vector<char> pre_event_saved; //!< Whether pre_event_x0 is in use.
	std::vector<int> pre_event_states; //!< States with a saved coefficient.

	static QSSSolverInterface *active; //!< Interface receiving engine events.

	static void before_event_handler(int event);

	static void after_event_handler(int event);

	void save_pre_event_states(const int *states, int n_states);

	double state_value(QSS_simulator sim, int idx, double time);

public:
	/**
	 * \brief Interface constructor
	 *
	 * After calling the base class constructor, a finish callback is
	 * registered in QSS Solver so that retQSS releases its resources before
	 * the simulator data structures are freed, and event handler callbacks
	 * are registered to keep the pre-event particle states.
	 */
	QSSSolverInterface(size_t num_particles);

	/**
	 * \brief Interface destructor
	 *
	 * Unregisters the event handler callbacks.
	 */
	virtual ~QSSSolverInterface();

	/**
	 * \brief Custom actions to perform while initializing particles
	 *
	 * Verifies that the simulation set up is supported by retQSS
	 * (sequential simulation, QSS method of order 2 or 3, no BDF hybrid
	 * integration of particle state variables).
	 */
	virtual void particle_set_up(const std::string &model_name);

	/**
	 * \brief Retrieve order of numerical method
	 */
	virtual int get_method_order();

	/**
	 * \brief Boundary crossing tolerance
	 *
	 * Backward query to QSS Solver to retrieve the desired tolerance for
	 * boundary crossings of particle \f$p\f$. It is set to the \f$\dQMin\f$
	 * value chosen for the \f$\uMod\f$ model.
	 */
	virtual double crossing_tolerance(Internal_ParticleID p);

	/**
	 * \brief Retrieve current simulator time
	 *
	 * Backward query to QSS Solver to retrieve the current time of the
	 * simulator assigned to particle \f$p\f$.
	 */
	virtual double get_simulator_time(Internal_ParticleID p);

	/**
	 * \brief Retrieve initial simulation time
	 *
	 * Backward query to QSS Solver to retrieve the initial simulation time.
	 */
	virtual double get_initial_time();

	/**
	 * \brief Assemble particle trajectory
	 *
	 * Assemble particle \f$p\f$ trajectory by using the approximation
	 * polynomials provided by QSS Solver.
	 */
	virtual retQSS::Trajectory *get_particle_trajectory(
			Internal_ParticleID p);

	/**
	 * \brief Retrieve particle position at time
	 *
	 * Backward query to QSS Solver to retrieve particle \f$p\f$ position
	 * at time \f$t\f$.
	 */
	virtual void get_position_at(
			Internal_ParticleID p,
			double t,
			double *x, double *y, double *z);

	/**
	 * \brief Retrieve particle velocity at time
	 *
	 * Backward query to QSS Solver to retrieve particle \f$p\f$ velocity
	 * at time \f$t\f$.
	 */
	virtual void get_velocity_at(
			Internal_ParticleID p,
			double t,
			double *vx, double *vy, double *vz);

	/**
	 * \brief Set particle position
	 *
	 * Backward query to QSS Solver to set particle \f$p\f$ position.
	 *
	 * \note Should not be used for safety purposes (in fact, it is only called
	 * during particle initialization in case the initial conditions are read
	 * from a file).
	 */
	virtual void set_position(
			Internal_ParticleID p,
			const Point_3 &position);

	/**
	 * \brief Set particle velocity
	 *
	 * Backward query to QSS Solver to set particle \f$p\f$ velocity.
	 *
	 * \note Should not be used for safety purposes (in fact, it is only called
	 * during particle initialization in case the initial conditions are read
	 * from a file).
	 */
	virtual void set_velocity(
			Internal_ParticleID p,
			const Vector_3 &velocity);

	/**
	 * \brief Retrieve infinity value used by the simulation engine
	 *
	 * Backward query to QSS Solver to retrieve the infinity value used by the
	 * simulation engine.
	 */
	virtual double infinity();
};

}

#endif
