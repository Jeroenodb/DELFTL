#pragma once
// Include before any geometry header, to get PT = G = ll instead of double.
// GeoBoilerplate.h has hardcoded typedefs ("Change if needed!") and only uses
// the word double in those two, so this is equal to editing them by hand.
#define double long long
#include "../../content/geometry/GeoBoilerplate.h"
#undef double
