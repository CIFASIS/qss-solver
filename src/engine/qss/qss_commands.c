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

#include "qss/qss_commands.h"

#include <stdio.h>
#include <stdlib.h>

#include <common/data.h>
#include <common/utils.h>
#include <qss/qss_data.h>
#include <qss/qss_scheduler.h>
#include "qss_simulator.h"

static QSS_simulator *_simulator = NULL;

void QSS_terminate(SC_scheduler scheduler, QSS_data simData, QSS_time simTime)
{
  simData->ft = simTime->time;
  simTime->time = INF;
}

void QSS_CMD_alloc(QSS_simulator simulator)
{
  int lps = simulator->data->params->lps;
  if (lps == 0) {
    lps = 1;
  }
  _simulator = checkedMalloc(lps * sizeof(QSS_simulator *));
}

void QSS_CMD_terminate()
{
  int i, lps = _simulator[0]->data->params->lps;
  if (lps == 0) {
    lps = 1;
  }
  for (i = 0; i < lps; i++) {
    SC_setUpdate(_simulator[i]->scheduler, QSS_terminate);
  }
}

void QSS_CMD_init(QSS_simulator simulator) { _simulator[simulator->id] = simulator; }

void QSS_CMD_free()
{
  if (_simulator != NULL) {
    free(_simulator);
    _simulator = NULL;
  }
}

#define QSS_CMD_MAX_FINISH_CALLBACKS 16

static QSS_simulator _root_simulator = NULL;
static void (*_finish_callbacks[QSS_CMD_MAX_FINISH_CALLBACKS])(void);
static int _finish_callbacks_nbr = 0;
static QSS_CMD_eventHandlerCallback _before_event_handler = NULL;
static QSS_CMD_eventHandlerCallback _after_event_handler = NULL;

void QSS_CMD_setRoot(QSS_simulator simulator) { _root_simulator = simulator; }

QSS_simulator QSS_CMD_root(void) { return _root_simulator; }

void QSS_CMD_onFinish(void (*callback)(void))
{
  int i;
  for (i = 0; i < _finish_callbacks_nbr; i++) {
    if (_finish_callbacks[i] == callback) {
      return;
    }
  }
  if (_finish_callbacks_nbr == QSS_CMD_MAX_FINISH_CALLBACKS) {
    fprintf(stderr, "QSS_CMD_onFinish: too many finish callbacks registered.\n");
    abort();
  }
  _finish_callbacks[_finish_callbacks_nbr++] = callback;
}

void QSS_CMD_finish(void)
{
  int i;
  for (i = _finish_callbacks_nbr - 1; i >= 0; i--) {
    _finish_callbacks[i]();
  }
  _finish_callbacks_nbr = 0;
  _before_event_handler = NULL;
  _after_event_handler = NULL;
  _root_simulator = NULL;
}

void QSS_CMD_onEventHandler(QSS_CMD_eventHandlerCallback before, QSS_CMD_eventHandlerCallback after)
{
  _before_event_handler = before;
  _after_event_handler = after;
}

void QSS_CMD_beforeEventHandler(int event)
{
  if (_before_event_handler != NULL) {
    _before_event_handler(event);
  }
}

void QSS_CMD_afterEventHandler(int event)
{
  if (_after_event_handler != NULL) {
    _after_event_handler(event);
  }
}
