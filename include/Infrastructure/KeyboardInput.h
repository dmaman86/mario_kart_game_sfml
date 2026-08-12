#pragma once
#include "Controls.h"

// Polls the real keyboard and translates it into the domain-facing Controls
// struct. The only place in the input path that touches sf::Keyboard.
Controls pollKeyboardControls();
