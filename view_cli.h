#ifndef VIEW_CLI_H
#define VIEW_CLI_H

#include "model.h"
#include "robot.h"

void view_cli_print(const Map *m, const Robot *r);
void view_cli_print_summary(const Map *m, const Robot *r);

#endif