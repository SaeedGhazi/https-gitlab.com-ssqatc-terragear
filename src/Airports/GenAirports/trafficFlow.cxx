// SPDX-License-Identifier: GPL-2.0-or-later

#include <string>

#include "trafficFlow.hxx"


TrafficFlow::TrafficFlow(char* def)
{
    description = std::string{def};
}
