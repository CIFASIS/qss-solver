#include <cassert>
#include <sstream>

#include "retqss_qss_solver_interface.hh"
#include "retqss_exceptions.hh"
#include "retqss_model_api.h"


retQSS::QSSSolverInterface *retQSS::QSSSolverInterface::active = nullptr;

retQSS::QSSSolverInterface::QSSSolverInterface(size_t num_particles) :
	retQSS::SimulatorInterface(num_particles),
	pre_event_x0(6 * num_particles, 0),
	pre_event_saved(6 * num_particles, 0)
{
	// Release retQSS resources (which reference the simulator state) when the
	// simulation finishes, before QSS Solver frees its data structures.
	QSS_CMD_onFinish(retQSS_clear);

	active = this;
	QSS_CMD_onEventHandler(
		retQSS::QSSSolverInterface::before_event_handler,
		retQSS::QSSSolverInterface::after_event_handler);
}

retQSS::QSSSolverInterface::~QSSSolverInterface()
{
	if(active == this)
	{
		active = nullptr;
		QSS_CMD_onEventHandler(nullptr, nullptr);
	}
}

void retQSS::QSSSolverInterface::before_event_handler(int event)
{
	QSSSolverInterface *self = active;
	QSS_simulator sim = QSS_CMD_root();
	if(self == nullptr || sim == nullptr || sim->data == nullptr)
		return;

	SD_eventData ev = &sim->data->event[event];
	self->save_pre_event_states(ev->RHSSt, ev->nRHSSt);
	self->save_pre_event_states(ev->LHSSt, ev->nLHSSt);
}

void retQSS::QSSSolverInterface::after_event_handler(int)
{
	QSSSolverInterface *self = active;
	if(self == nullptr)
		return;

	for(int idx : self->pre_event_states)
		self->pre_event_saved[idx] = 0;
	self->pre_event_states.clear();
}

void retQSS::QSSSolverInterface::save_pre_event_states(
		const int *states,
		int n_states)
{
	QSS_simulator sim = QSS_CMD_root();
	const double *x = sim->data->x;
	const int x_order1 = sim->data->order + 1;
	const int n_saved = (int)this->pre_event_x0.size();

	for(int i = 0; i < n_states; i++)
	{
		int idx = states[i];
		if(idx >= n_saved || this->pre_event_saved[idx])
			continue;
		this->pre_event_x0[idx] = x[idx * x_order1];
		this->pre_event_saved[idx] = 1;
		this->pre_event_states.push_back(idx);
	}
}

QSS_simulator retQSS::QSSSolverInterface::get_root_simulator()
{
	QSS_simulator sim = QSS_CMD_root();
	if(sim == nullptr || sim->data == nullptr)
		throw retQSS::Exception(
			"retQSS can only be used within a running QSS simulation");
	return sim;
}

void retQSS::QSSSolverInterface::particle_set_up(const std::string &model_name)
{
	QSS_simulator sim = this->get_root_simulator();
	QSS_data data = sim->data;

	if(data->params->lps > 0)
		throw retQSS::Exception(
			"retQSS does not support parallel simulations yet");

	if(data->order != 2 && data->order != 3)
		throw retQSS::UnsupportedMethodException(data->order);

	if(data->nBDF > 0)
		throw retQSS::Exception(
			"retQSS does not support the hybrid BDF integration method");

	if(data->states < 6 * (int)this->num_particles())
	{
		std::stringstream ss;
		ss << "Model " << model_name << " declares " << data->states
		   << " state variables but " << this->num_particles()
		   << " particles require at least " << 6 * this->num_particles()
		   << " (x, y, z, vx, vy, vz per particle)";
		throw retQSS::Exception(ss.str());
	}
}

int retQSS::QSSSolverInterface::get_method_order()
{
	QSS_simulator sim = this->get_root_simulator();
	return sim->data->order;
}

double retQSS::QSSSolverInterface::crossing_tolerance(Internal_ParticleID p)
{
	QSS_simulator sim = this->get_root_simulator();
	size_t n = this->num_particles();

	return sim->data->dQMin[RETQSS_X_IDX_N(p,n)];
}

double retQSS::QSSSolverInterface::get_simulator_time(Internal_ParticleID p)
{
	QSS_simulator sim = this->get_particle_simulator(p);
	// The simulator time structure is allocated after the model initial
	// algorithm runs: fall back to the initial time there.
	return sim->time ? sim->time->time : sim->data->it;
}

double retQSS::QSSSolverInterface::get_initial_time()
{
	QSS_simulator sim = this->get_root_simulator();
	return sim->data->it;
}

retQSS::Trajectory*
retQSS::QSSSolverInterface::get_particle_trajectory(Internal_ParticleID p)
{
	QSS_simulator sim = this->get_particle_simulator(p);

	QSS_data data = sim->data;
	QSS_time time = sim->time;

	if(time == nullptr)
		throw retQSS::Exception(
			"Particle trajectories are not available during model initialization");

	int order = data->order, order1 = order + 1;
	size_t n = this->num_particles();
	double *x = data->x;

	int x_idx = RETQSS_X_IDX_N(p,n);
	int y_idx = RETQSS_Y_IDX_N(p,n);
	int z_idx = RETQSS_Z_IDX_N(p,n);

	double *px = x + x_idx*order1;
	double *py = x + y_idx*order1;
	double *pz = x + z_idx*order1;

	double *t0 = &time->time;
	double *tx = &time->tx[x_idx];
	double *ty = &time->tx[y_idx];
	double *tz = &time->tx[z_idx];

	retQSS::Trajectory *trajectory = retQSS::Trajectory::for_order(
			order,
			px, py, pz,
			tx, ty, tz,
			t0);

	trajectory->set_pre_event_values(
			&this->pre_event_x0[x_idx], &this->pre_event_saved[x_idx],
			&this->pre_event_x0[y_idx], &this->pre_event_saved[y_idx],
			&this->pre_event_x0[z_idx], &this->pre_event_saved[z_idx]);

	return trajectory;
}

void retQSS::QSSSolverInterface::get_position_at(
		Internal_ParticleID p,
		double time,
		double *x, double *y, double *z)
{
	QSS_simulator sim = this->get_particle_simulator(p);
	size_t n = this->num_particles();

	this->get_simulator_values(
		sim,
		time,
		RETQSS_X_IDX_N(p,n),
		RETQSS_Y_IDX_N(p,n),
		RETQSS_Z_IDX_N(p,n),
		x, y, z);
}

void retQSS::QSSSolverInterface::get_velocity_at(
		Internal_ParticleID p,
		double time,
		double *vx, double *vy, double *vz)
{
	QSS_simulator sim = this->get_particle_simulator(p);
	size_t n = this->num_particles();

	this->get_simulator_values(
		sim,
		time,
		RETQSS_VX_IDX_N(p,n),
		RETQSS_VY_IDX_N(p,n),
		RETQSS_VZ_IDX_N(p,n),
		vx, vy, vz);
}

void retQSS::QSSSolverInterface::set_position(
		Internal_ParticleID p,
		const Point_3 &position)
{
	QSS_simulator sim = this->get_root_simulator();
	double *x_poly = sim->data->x;
	const int x_order = sim->data->order, x_order1 = x_order + 1;
	size_t n = this->num_particles();

	x_poly[RETQSS_X_IDX_N(p,n)*x_order1]  = position.x();
	x_poly[RETQSS_Y_IDX_N(p,n)*x_order1]  = position.y();
	x_poly[RETQSS_Z_IDX_N(p,n)*x_order1]  = position.z();
}

void retQSS::QSSSolverInterface::set_velocity(
		Internal_ParticleID p,
		const Vector_3 &velocity)
{
	QSS_simulator sim = this->get_root_simulator();
	double *x_poly = sim->data->x;
	const int x_order = sim->data->order, x_order1 = x_order + 1;
	size_t n = this->num_particles();

	x_poly[RETQSS_VX_IDX_N(p,n)*x_order1]  = velocity.x();
	x_poly[RETQSS_VY_IDX_N(p,n)*x_order1]  = velocity.y();
	x_poly[RETQSS_VZ_IDX_N(p,n)*x_order1]  = velocity.z();
}

void retQSS::QSSSolverInterface::get_simulator_values(
		QSS_simulator sim,
		double time,
		int v1_idx, int v2_idx, int v3_idx,
		double *v1, double *v2, double *v3)
{
	const int x_order = sim->data->order, x_order1 = x_order + 1;
	double *x_poly = sim->data->x;

	if(sim->time == nullptr)
	{
		// Model initialization: polynomials are not built yet, only the
		// initial values are available.
		*v1 = x_poly[v1_idx * x_order1];
		*v2 = x_poly[v2_idx * x_order1];
		*v3 = x_poly[v3_idx * x_order1];
		return;
	}

	*v1 = this->state_value(sim, v1_idx, time);
	*v2 = this->state_value(sim, v2_idx, time);
	*v3 = this->state_value(sim, v3_idx, time);
}

double retQSS::QSSSolverInterface::state_value(
		QSS_simulator sim,
		int idx,
		double time)
{
	const int x_order = sim->data->order, x_order1 = x_order + 1;
	double *x_poly = sim->data->x;
	double *tx = sim->time->tx;

	assert(tx[idx] <= time);
	if(idx < (int)this->pre_event_saved.size() && this->pre_event_saved[idx])
	{
		// Inside an event handler: use the pre-event first coefficient.
		double poly[4];
		for(int k = 0; k < x_order1; k++)
			poly[k] = x_poly[idx * x_order1 + k];
		poly[0] = this->pre_event_x0[idx];
		return evaluatePoly(0, time - tx[idx], poly, x_order);
	}
	return evaluatePoly(idx * x_order1, time - tx[idx], x_poly, x_order);
}

double retQSS::QSSSolverInterface::infinity()
{
	return INF;
}
