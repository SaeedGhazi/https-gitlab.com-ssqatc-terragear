// SPDX-License-Identifier: GPL-2.0-or-later

#include "terra.h"

int main(int argc, char** argv)
{
    Terra::process_cmdline(argc, argv);

    Terra::greedy_insertion();

    Terra::generate_output();
}
