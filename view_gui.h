#ifndef VIEW_GUI_H
#define VIEW_GUI_H

#include "model.h"
#include "robot.h"
#include "policy.h"

#ifdef WITH_GUI

int view_gui_run(Map *m, Robot *r, const Policy *p,
                 int max_steps, int delay_ms);

#endif

#endif
