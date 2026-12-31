#pragma once

#include <boost/algorithm/string.hpp>
#include <boost/property_tree/ini_parser.hpp>
#include <boost/property_tree/ptree.hpp>

#include <concepts>
#include <filesystem>
#include <format>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

namespace pt = boost::property_tree;
namespace fs = std::filesystem;

namespace morning::vibe {

enum class ConfigKeyType {
  Required,
  Optional,
};

struct ConfigKey {
  std::string name;
  ConfigKeyType type;
};

enum class KeyPolicy {
  All,            // expects required, grab all
  RequiredOnly,   // expects required, grab required only
  SkipValidation, // doesn't expect required, grab any
};

using keymap_t = std::map<std::string, ConfigKeyType>;

class KeyFilter {
  static void check_required(const keymap_t &keymap, const pt::ptree &config) {
    for (const auto &[key, type] : keymap) {
      if (type == ConfigKeyType::Required && !config.get_child_optional(key))
        throw std::runtime_error(std::format(
            "KeyFilter::check_required: missed required key '{}'", key));
    }
  }

  static void all_policy(const keymap_t &keymap, pt::ptree &config) {
    KeyFilter::check_required(keymap, config);
  };

  static void required_only_policy(const keymap_t &keymap, pt::ptree &config) {
    for (auto it = config.begin(); it != config.end();) {
      auto key = keymap.find(it->first);

      if (key == keymap.end() || key->second != ConfigKeyType::Required) {
        it = config.erase(it);
      } else {
        ++it;
      }
    }
    KeyFilter::check_required(keymap, config);
  };

  static void skip_validation_policy(const keymap_t &, pt::ptree &) {
    // nothing to do
    return;
  };

public:
  static void apply_policy(const keymap_t &keymap, pt::ptree &config,
                           KeyPolicy policy) {
    switch (policy) {
    case KeyPolicy::All:
      KeyFilter::all_policy(keymap, config);
      break;
    case KeyPolicy::SkipValidation:
      KeyFilter::skip_validation_policy(keymap, config);
      break;
    case KeyPolicy::RequiredOnly:
      KeyFilter::required_only_policy(keymap, config);
      break;
    default:
#ifdef DEBUG
      std::cout << std::format("KeyFilter::apply_policy: '{}' policy was given",
                               static_cast<int(policy)>)
                << '\n';
#endif
      throw std::invalid_argument("undefined key policy");
    }
  };
};

class ConfigReader {
  keymap_t keymap;
  KeyPolicy policy;
  pt::ptree config;

public:
  ConfigReader(const std::set<ConfigKey> &keys,
               KeyPolicy policy = KeyPolicy::All)
      : keymap(), policy(policy) {
    for (const auto &key : keys) {
      this->keymap[key.name] = key.type;
    }
  }

  void read(const fs::path &filename) {
    this->config.clear();

    pt::ini_parser::read_ini(filename, this->config);
    KeyFilter::apply_policy(this->keymap, this->config, this->policy);

#ifdef DEBUG
    std::cout << std::format("vibe config from the file '{}'", filename)
              << '\n';
    for (const auto &field : this->config) {
      std::cout << std::format("key: {}; value: {}", field.first,
                               field.second.data())
                << '\n';
    }
#endif
  }

  const auto &get_config() const { return this->config; }
};

using words_t = std::vector<std::string>;

template <typename T>
concept configField = std::is_same_v<T, bool> || std::is_same_v<T, int> ||
                      std::is_same_v<T, double> || std::is_same_v<T, words_t>;

template <configField T>
inline T resolve_field_value(const pt::ptree &config, const std::string &name) {
  if (!config.get_child_optional(name))
    throw std::invalid_argument(std::format("no such field '{}'", name));
  if constexpr (std::is_same_v<T, words_t>) {
    words_t parts;
    boost::algorithm::split(parts, config.get<std::string>(name),
                            boost::is_any_of(","));
    return parts;
  } else {
    return config.get<T>(name);
  }
}

} // namespace morning::vibe
