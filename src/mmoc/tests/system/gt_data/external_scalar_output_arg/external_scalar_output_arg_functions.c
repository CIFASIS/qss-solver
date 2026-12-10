#include <math.h>
#include <stdlib.h>
#include "../../system/test_data/external_scalar_output_arg_functions.h"
#include "get_value.c"
double __getValue(double a)
{
double y;

get_value(a,&y);
return y;
}

