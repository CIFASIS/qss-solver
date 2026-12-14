#include <math.h>
#include <stdlib.h>
#include "../../system/test_data/external_string_arg_functions.h"
#include "read_value.c"
double __readValue(const char *fileName)
{
double y;

y = read_value(fileName);
return y;
}

