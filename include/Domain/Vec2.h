#pragma once

// Plain 2D vector for domain math. Deliberately not sf::Vector2f: this type
// must not pull SFML (or any other adapter dependency) into the Domain layer.
struct Vec2 {
	float x = 0.f;
	float y = 0.f;
};

float length(const Vec2& a, const Vec2& b);
