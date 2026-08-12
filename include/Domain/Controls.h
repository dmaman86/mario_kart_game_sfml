#pragma once

// Plain per-frame input state. Domain code reacts to this, never to a
// keyboard/device directly - that translation happens in Infrastructure.
struct Controls {
	bool up = false;
	bool down = false;
	bool left = false;
	bool right = false;
};
