#include "Trig.h"
#include <cmath>

namespace {
	const float PIE = 3.141592f;
	const float DEG_180 = 180.f;
}

namespace domain {

float sinDegrees(float angle) { return std::sin(angle * PIE / DEG_180); }
float cosDegrees(float angle) { return std::cos(angle * PIE / DEG_180); }

} // namespace domain
