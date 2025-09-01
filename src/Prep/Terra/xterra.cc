// SPDX-License-Identifier: GPL-2.0-or-later

#include <GL/glut.h>

#include "gui.h"
#include "terra.h"


int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    Terra::process_cmdline(argc, argv);

    Terra::gui_init();

    Terra::gui_interact();

    return 0;
}
