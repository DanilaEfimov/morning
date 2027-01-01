#pragma once

#include <cstddef>
#include <variant>

namespace morning::vibe {

struct FixedRemoval {
    std::size_t value;
};

struct FactorRemoval {
    double value;
};

using RemoveAspect = std::variant<FixedRemoval, FactorRemoval>;

struct MemoryStrategy {
    double growFactor;      // positive number in (0,1)
    RemoveAspect remove;    // positive integer/float number
    std::size_t create;     // positive integer or 0
    std::size_t load;       // positive integer
};

}   // namespace morning::vibe
