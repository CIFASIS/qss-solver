/*****************************************************************************

 This file is part of QSS Solver.

 QSS Solver is free software: you can redistribute it and/or modify
 it under the terms of the GNU General Public License as published by
 the Free Software Foundation, either version 3 of the License, or
 (at your option) any later version.

 QSS Solver is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 GNU General Public License for more details.

 You should have received a copy of the GNU General Public License
 along with QSS Solver.  If not, see <http://www.gnu.org/licenses/>.

 ******************************************************************************/

#ifndef QSS_COMMANDS_H_
#define QSS_COMMANDS_H_

#include "qss_simulator.h"

/**
 *
 */
void QSS_CMD_terminate();

/**
 *
 * @param simulator
 */
void QSS_CMD_init(QSS_simulator simulator);

void QSS_CMD_free();

/**
 *
 */
void QSS_CMD_alloc(QSS_simulator simulator);

/*
 * Simulator registry used by external libraries (e.g. retQSS) that need to
 * query the solver state from model code (initial algorithm, events, etc.).
 */

/**
 * Register the root simulator. Must be called before the model data
 * structures are initialized, so that it is reachable from the initial
 * algorithm.
 */
void QSS_CMD_setRoot(QSS_simulator simulator);

/**
 * @return The root simulator of the current simulation, or NULL if none.
 */
QSS_simulator QSS_CMD_root(void);

/**
 * Register a callback that is invoked once when the simulation finishes,
 * before the simulator data structures are released.
 */
void QSS_CMD_onFinish(void (*callback)(void));

/**
 * Run (and clear) the registered finish callbacks and unregister the root
 * simulator.
 */
void QSS_CMD_finish(void);

/**
 * Callback invoked by the integrator around the processing of an event
 * handler. It receives the index of the event.
 */
typedef void (*QSS_CMD_eventHandlerCallback)(int event);

/**
 * Register the callbacks invoked right before the integrator starts
 * processing an event handler (the state values are still the pre-event
 * ones) and right after it finishes updating the states the handler
 * reinitialized. Either can be NULL. A new registration replaces the
 * previous one, and they are unregistered when the simulation finishes.
 */
void QSS_CMD_onEventHandler(QSS_CMD_eventHandlerCallback before, QSS_CMD_eventHandlerCallback after);

/**
 * Invoke the registered before (after) event handler callback, if any.
 */
void QSS_CMD_beforeEventHandler(int event);

void QSS_CMD_afterEventHandler(int event);

#endif /* QSS_COMMANDS_H_ */
