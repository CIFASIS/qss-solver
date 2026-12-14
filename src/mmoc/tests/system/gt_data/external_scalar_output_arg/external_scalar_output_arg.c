#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

#include "external_scalar_output_arg.h"
#include "external_scalar_output_arg_functions.h"
#include <common/utils.h>
#include <common/model.h>
#include <common/commands.h>
#include <qss/qss_model.h>
#include <classic/classic_model.h>

void MOD_settings(SD_simulationSettings settings)
{
	settings->debug = 0;
	settings->parallel = FALSE;
	settings->hybrid = FALSE;
	settings->method = 3;
}

void MOD_definition(int idx, double *x, double *d, double *a, double t, double *dx)
{
	switch(idx) {
		case _eval_x(0): {
			_der_x(0) = -_p*_x(0);
			_der_x(1) = (0)/2;
	
			return;
		}
	}
}

void MOD_zeroCrossing(int idx, double *x, double *d, double *a, double t, double *zc)
{
}

void MOD_handlerPos(int idx, double *x, double* q, double *d, double *a, double t)
{
}

void MOD_handlerNeg(int idx, double *x, double* q, double *d, double *a, double t)
{
}

void MOD_output(int idx, double *x, double *d, double *a, double t, double *out)
{
	switch(idx) {
		case _eval_out_exp_1: {
			_out = _x(0);
			return;
		}
	}
}

void MOD_jacobian(double *x, double *d, double *a, double t, SD_jacMatrices dvdx, double *jac)
{
}

void MOD_dependencies(int idx, double *x, double *d, double *a, double t, double *dx, int *map)
{
	switch(idx) {
		case _eval_x(0): {
			_eval_dep_x(1) = -_p*_x(0);
			_eval_dep_x(2) = (0)/2;
			break;
		}
	}
}

void MOD_BDF_definition(double *x, double *d, double *a, double t, double *dx, int *BDFMap, int nBDF)
{
	int idx;
	int __bdf_it;
	for(__bdf_it = 0; __bdf_it < nBDF; __bdf_it++) {
	idx = BDFMap[__bdf_it];
	switch(idx) {
		case _eval_x(0): {
			_eval_dep_x(1) = -_p*_x(0);
	
	
			continue;
		}
	}
	}
}

void QSS_initializeDataStructs(QSS_simulator simulator)
{
	simulator->data = QSS_Data(1,0,0,0,0,1,0,"external_scalar_output_arg");
	QSS_data modelData = simulator->data;
	MODEL_DATA_ACCESS(modelData)
	int* states = (int*) malloc(1*sizeof(int));
	int* outputs = (int*) malloc(1*sizeof(int));
	simulator->time = QSS_Time(1,0,0,0,ST_Binary, NULL);
	_p = __getValue(2);
	_init_x(0) = _p;
	modelData->nSD[_idx_x(0)]++;
	modelData->nDS[_idx_x(0)]++;
	QSS_allocDataMatrix(modelData);
	cleanVector(states, 0, 1);
	modelData->SD[_idx_x(0)][states[_idx_x(0)]++] = _idx_x(0);
	cleanVector(states, 0, 1);
	modelData->DS[_idx_x(0)][states[_idx_x(0)]++] = _idx_x(0);
	simulator->output = SD_Output("external_scalar_output_arg",1,0,1,NULL,0,0,CI_Step,SD_Memory,MOD_output);
	SD_output modelOutput = simulator->output;
	modelOutput->nOS[_idx_out_exp_1]++;
	modelOutput->nSO[_idx_x(0)]++;
	SD_allocOutputMatrix(modelOutput, 1, 0);
	sprintf(modelOutput->variable[_idx_out_exp_1].name, "x");
	cleanVector(outputs, 0, 1);
	modelOutput->OS[_idx_out_exp_1][outputs[_idx_out_exp_1]++] = _idx_x(0);
	cleanVector(states, 0, 1);
	modelOutput->SO[_idx_x(0)][states[_idx_x(0)]++] = _idx_out_exp_1;
	simulator->model = QSS_Model(MOD_definition, MOD_dependencies, MOD_zeroCrossing, MOD_handlerPos, MOD_handlerNeg, MOD_jacobian, MOD_BDF_definition);
	free(states);
	free(outputs);
}

void CLC_initializeDataStructs(CLC_simulator simulator)
{
}

