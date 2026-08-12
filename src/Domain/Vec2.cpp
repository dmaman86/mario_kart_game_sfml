#include "Vec2.h"
#include <cmath>

float length(const Vec2& a, const Vec2& b)
{
	return std::sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}
