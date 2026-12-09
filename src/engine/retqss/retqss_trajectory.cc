#include "retqss_trajectory.hh"
#include "retqss_exceptions.hh"


retQSS::Trajectory *retQSS::Trajectory::for_order(
		int order,
		double *x, double *y, double *z,
		double *tx, double *ty, double *tz,
		double *t0)
{
	if(order == 2)
		return new retQSS::Order2Trajectory(x,y,z,tx,ty,tz,t0);
	else if(order == 3)
		return new retQSS::Order3Trajectory(x,y,z,tx,ty,tz,t0);
	else
	{
		std::stringstream ss;
		ss << "Order not supported: " << order;
		throw retQSS::Exception(ss.str());
	}
}

retQSS::Trajectory::Trajectory(
		double *x, double *y, double *z,
		double *tx, double *ty, double *tz,
		double *t0) :
		x(x), y(y), z(z),
		t0(t0), tx(tx), ty(ty), tz(tz),
		last_tx(-1), last_ty(-1), last_tz(-1),
		was_updated(false),
		x0_pre(nullptr), y0_pre(nullptr), z0_pre(nullptr),
		x0_saved(nullptr), y0_saved(nullptr), z0_saved(nullptr),
		last_x{0, 0, 0, 0}, last_y{0, 0, 0, 0}, last_z{0, 0, 0, 0}
{
}

void retQSS::Trajectory::set_pre_event_values(
		const double *x0, const char *x0_saved,
		const double *y0, const char *y0_saved,
		const double *z0, const char *z0_saved)
{
	this->x0_pre = x0;
	this->x0_saved = x0_saved;
	this->y0_pre = y0;
	this->y0_saved = y0_saved;
	this->z0_pre = z0;
	this->z0_saved = z0_saved;
}

retQSS::Order2Trajectory::Order2Trajectory(
		double *px, double *py, double *pz,
		double *tx, double *ty, double *tz,
		double *t0) :
		retQSS::Trajectory(px,py,pz,tx,ty,tz,t0)
{
	this->_x3_coeff = 0;
	this->_y3_coeff = 0;
	this->_z3_coeff = 0;
}

retQSS::Order3Trajectory::Order3Trajectory(
		double *px, double *py, double *pz,
		double *tx, double *ty, double *tz,
		double *t0) :
		retQSS::Trajectory(px,py,pz,tx,ty,tz,t0)
{
}

retQSS::Trajectory::~Trajectory()
{
}

Point_3 retQSS::Trajectory::operator()(double t) const
{
	double xt, yt, zt;

	this->at(t, &xt, &yt, &zt);

	return Point_3(xt, yt, zt);
}

int retQSS::Order2Trajectory::order() const
{
	return 2;
}

void retQSS::Order2Trajectory::at(
		double time,
		double *x,
		double *y,
		double *z) const
{
	*x = this->evaluate_poly(
			time - this->last_tx,
			first_coeff(this->x, this->x0_pre, this->x0_saved),
			this->x);
	*y = this->evaluate_poly(
			time - this->last_ty,
			first_coeff(this->y, this->y0_pre, this->y0_saved),
			this->y);
	*z = this->evaluate_poly(
			time - this->last_tz,
			first_coeff(this->z, this->z0_pre, this->z0_saved),
			this->z);
}

bool retQSS::Order2Trajectory::update()
{
	double new_tx = *this->tx;
	double new_ty = *this->ty;
	double new_tz = *this->tz;
	this->was_updated = false;

	double x0 = first_coeff(x, this->x0_pre, this->x0_saved);
	bool x_changed = poly_changed(x, x0, this->last_x, 3);
	if(this->last_tx != new_tx || x_changed)
	{
		double x2_tx = x[2]*new_tx;
		this->_x0_coeff = x0 - x[1]*new_tx + x2_tx*new_tx;
		this->_x1_coeff = x[1] - 2*x2_tx;
		this->_x2_coeff = x[2];
		this->last_tx = new_tx;
		this->was_updated = true;
	}

	double y0 = first_coeff(y, this->y0_pre, this->y0_saved);
	bool y_changed = poly_changed(y, y0, this->last_y, 3);
	if(this->last_ty != new_ty || y_changed)
	{
		double y2_ty = y[2]*new_ty;
		this->_y0_coeff = y0 - y[1]*new_ty + y2_ty*new_ty;
		this->_y1_coeff = y[1] - 2*y2_ty;
		this->_y2_coeff = y[2];
		this->last_ty = new_ty;
		this->was_updated = true;
	}

	double z0 = first_coeff(z, this->z0_pre, this->z0_saved);
	bool z_changed = poly_changed(z, z0, this->last_z, 3);
	if(this->last_tz != new_tz || z_changed)
	{
		double z2_tz = z[2]*new_tz;
		this->_z0_coeff = z0 - z[1]*new_tz + z2_tz*new_tz;
		this->_z1_coeff = z[1] - 2*z2_tz;
		this->_z2_coeff = z[2];
		this->last_tz = new_tz;
		this->was_updated = true;
	}

	this->current_t0 = *this->t0;

	return this->was_updated;
}

int retQSS::Order3Trajectory::order() const
{
	return 3;
}

void retQSS::Order3Trajectory::at(
		double time,
		double *x,
		double *y,
		double *z) const
{
	*x = this->evaluate_poly(
			time - this->last_tx,
			first_coeff(this->x, this->x0_pre, this->x0_saved),
			this->x);
	*y = this->evaluate_poly(
			time - this->last_ty,
			first_coeff(this->y, this->y0_pre, this->y0_saved),
			this->y);
	*z = this->evaluate_poly(
			time - this->last_tz,
			first_coeff(this->z, this->z0_pre, this->z0_saved),
			this->z);
}

bool retQSS::Order3Trajectory::update()
{
	double new_tx = *this->tx;
	double new_ty = *this->ty;
	double new_tz = *this->tz;
	this->was_updated = false;

	double x0 = first_coeff(x, this->x0_pre, this->x0_saved);
	bool x_changed = poly_changed(x, x0, this->last_x, 4);
	if(this->last_tx != new_tx || x_changed)
	{
		double x2_tx = x[2]*new_tx;
		double x3_tx_tx = x[3]*new_tx*new_tx;
		this->_x0_coeff = x0 - x[1]*new_tx + x2_tx*new_tx - x3_tx_tx*new_tx;
		this->_x1_coeff = x[1] - 2*x2_tx + 3*x3_tx_tx;
		this->_x2_coeff = x[2] - 3*x[3]*new_tx;
		this->_x3_coeff = x[3];
		this->last_tx = new_tx;
		this->was_updated = true;
	}

	double y0 = first_coeff(y, this->y0_pre, this->y0_saved);
	bool y_changed = poly_changed(y, y0, this->last_y, 4);
	if(this->last_ty != new_ty || y_changed)
	{
		double y2_ty = y[2]*new_ty;
		double y3_ty_ty = y[3]*new_ty*new_ty;
		this->_y0_coeff = y0 - y[1]*new_ty + y2_ty*new_ty - y3_ty_ty*new_ty;
		this->_y1_coeff = y[1] - 2*y2_ty + 3*y3_ty_ty;
		this->_y2_coeff = y[2] - 3*y[3]*new_ty;
		this->_y3_coeff = y[3];
		this->last_ty = new_ty;
		this->was_updated = true;
	}

	double z0 = first_coeff(z, this->z0_pre, this->z0_saved);
	bool z_changed = poly_changed(z, z0, this->last_z, 4);
	if(this->last_tz != new_tz || z_changed)
	{
		double z2_tz = z[2]*new_tz;
		double z3_tz_tz = z[3]*new_tz*new_tz;
		this->_z0_coeff = z0 - z[1]*new_tz + z2_tz*new_tz - z3_tz_tz*new_tz;
		this->_z1_coeff = z[1] - 2*z2_tz + 3*z3_tz_tz;
		this->_z2_coeff = z[2] - 3*z[3]*new_tz;
		this->_z3_coeff = z[3];
		this->last_tz = new_tz;
		this->was_updated = true;
	}

	this->current_t0 = *this->t0;

	return this->was_updated;
}
