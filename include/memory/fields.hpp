// fields.hpp
// Defines the required fields of vibe.ini.
// These fields are used by the memory agent when creating or updating the
// configuration file.

#pragma once

#include "config.hpp"

#include <array>

namespace morning::vibe {

struct RequiredFields {
  // [general]
  static constexpr ConfigKey themes =
      ConfigKey{.name = "general.themes", .type = ConfigKeyType::Required};
  static constexpr ConfigKey style =
      ConfigKey{.name = "general.style", .type = ConfigKeyType::Required};
  static constexpr ConfigKey comment =
      ConfigKey{.name = "general.comment", .type = ConfigKeyType::Required};

  // [ai]
  static constexpr ConfigKey provider =
      ConfigKey{.name = "ai.provider", .type = ConfigKeyType::Required};

  static constexpr ConfigKey api_key =
      ConfigKey{.name = "ai.api_key", .type = ConfigKeyType::Required};

  static constexpr ConfigKey model =
      ConfigKey{.name = "ai.model", .type = ConfigKeyType::Required};

  static constexpr std::array<ConfigKey, 6> all = {
      // general
      RequiredFields::themes,  // list of values: "pony, anime, yury" e.g.
      RequiredFields::style,   // list of values: "colorful, bright" e.g.
      RequiredFields::comment, // list of values: "dark vibes, fantasy, romantic
                               // and so on" e.g.

      // ai
      RequiredFields::provider, // OpenRouter e.g.
      RequiredFields::api_key,  // ...
      RequiredFields::model,    // openrouter/auto e.g.
  };
};

} // namespace morning::vibe
