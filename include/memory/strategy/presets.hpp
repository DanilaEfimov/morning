// presets.hpp
// Here are defined preset memory updating strategies.

#pragma once

#include "strategy.hpp"

#include <string_view>

namespace morning::vibe {

struct MemoryStrategyPreset {
    std::string_view name;
    std::string_view desc;
    MemoryStrategy strategy;
};

inline constexpr MemoryStrategyPreset lazy = {
    .name = "lazy",
    .desc = "Minimal memory updates with no removal of existing themes.",
    .strategy = {
        .growFactor = 0.20,
        .remove = FixedRemoval{0},
        .create = 5,
        .load = 4,
    }
};

inline constexpr MemoryStrategyPreset balanced = {
    .name = "balanced",
    .desc = "Balanced memory growth and gradual removal of outdated themes.",
    .strategy = {
        .growFactor = 0.50,
        .remove = FactorRemoval{0.20},
        .create = 10,
        .load = 10,
    }
};

inline constexpr MemoryStrategyPreset aggressive = {
    .name = "aggressive",
    .desc = "Rapid memory growth and intensive rotation of existing themes.",
    .strategy = {
        .growFactor = 0.80,
        .remove = FactorRemoval{0.30},
        .create = 10,
        .load = 20,
    }
};

inline constexpr MemoryStrategyPreset curator = {
    .name = "curator",
    .desc = "Prioritize memory quality by removing outdated themes while limiting growth.",
    .strategy = {
        .growFactor = 0.10,
        .remove = FactorRemoval{0.25},
        .create = 10,
        .load = 20,
    }
};

inline constexpr MemoryStrategyPreset exploratory = {
    .name = "exploratory",
    .desc = "Discover new topics and expand memory while preserving existing themes.",
    .strategy = {
        .growFactor = 0.75,
        .remove = FixedRemoval{0},
        .create = 12,
        .load = 5,
    }
};

}   // namespace morning::vibe
