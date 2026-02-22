#pragma once

#include <cmath>
#include <vector>
#include <algorithm>
#include <iostream>
#include <sstream>
#include <iomanip>
#include "pros/llemu.hpp"
#include "pros/misc.hpp"

namespace astralib {
void screen_print(std::string text, int line = 0);

namespace util {
    const bool SD_CARD_ACTIVE = pros::usd::is_installed();

    int sgn(double input);
    std::string to_string_with_precision(double input, int n);
} // namespace util
} // namespace lemlib