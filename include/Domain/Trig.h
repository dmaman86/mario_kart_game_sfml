#pragma once

// Degree-based trig helpers for the Domain layer. Duplicated (not reused)
// from Utilities.h/calcSinDegree/calcCosDegree on purpose: that header pulls
// in <SFML/Graphics.hpp> for an unrelated function (calcLength), and Domain
// code must not depend on it.
namespace domain {

float sinDegrees(float angle);
float cosDegrees(float angle);

} // namespace domain
