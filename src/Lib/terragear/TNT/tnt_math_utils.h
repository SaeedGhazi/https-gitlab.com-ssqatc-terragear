// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

/* needed for abs(), sqrt() below */
#include <cmath>


namespace TNT {

/**
	@returns hypotenuse of real (non-complex) scalars a and b by 
	avoiding underflow/overflow
	using (a * sqrt( 1 + (b/a) * (b/a))), rather than
	sqrt(a*a + b*b).
*/
template <class Real>
Real hypot(const Real& a, const Real& b)
{
    if (a == 0)
        return fabs(b);
    else {
        Real c = b / a;
        return fabs(a) * sqrt(1 + c * c);
    }
}
} // namespace TNT
