// Model data access macro.

#define MODEL_DATA_ACCESS(m) \
  double* x = m->x; 

// Coeff multipliers definition.

#define COEFF_MULTIPLIER(c) COEFF_MULTIPLIER_##c
#define COEFF_MULTIPLIER_0 1
#define COEFF_MULTIPLIER_1 1
#define COEFF_MULTIPLIER_2 2

// Model Variables Macros

// Macros definition for variable: _out_exp_1
#define _idx_out_exp_1 0
#define _eval_out_exp_1 0

// Macros definition for variable: a
#define _a __PAR__a

// Macros definition for variable: b
#define _b __PAR__b

// Macros definition for variable: x
#define _idx_x(coeff) 0
#define _state_idx_x(coeff) 0*3 + coeff
#define _x(coeff) x[_state_idx_x(coeff)] * COEFF_MULTIPLIER(coeff)
#define _init_x(coeff) x[_state_idx_x(coeff)]
#define _q_x(coeff) q[_state_idx_x(coeff)] * COEFF_MULTIPLIER(coeff)
#define _eval_x(coeff) 0
#define _eval_dep_x(coeff) dx[_state_idx_x(coeff)]


// Model Parameters Declaration

// Macro for parameter: a
double __PAR__a;
// Macro for parameter: b
double __PAR__b;

// Derivative Equations Macros

// Macros for equation: 1


// Output Equations Macros

// Macros for output equation: 1

#define _out out[0]

// Jacobian Macros definition. 
#define _assign_jac(r, val) \
    col_t = dvdx->df_dx_t->size[r] + dvdx->df_dx_t->index[r][0]; \
    dvdx->df_dx_t->index[r][0]++; \
    jac[col_t] = val;
#define _c_index(i) (i-1)

#define _time t

// Derivative Macros definition. 
// Derivative definition for variable: x
#define _der_x(coeff) dx[coeff+1]
