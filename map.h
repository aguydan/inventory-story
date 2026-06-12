#pragma once
#include "helpers.h"
#include <optional>
#include <string_view>
#include <utility>

namespace tory
{
  inline constexpr auto MAP_CAPACITY {100};

  template <typename K, typename V> class Map
  {
  private:
  public:
    std::array<std::pair<K, V>, MAP_CAPACITY> buckets_ {};
    // needs perfect forwarding
    template <typename... T>
    constexpr Map(T... items) noexcept : buckets_ {std::move(items)...}
    {}

    constexpr auto insert(const K &key, const V &value)
    {
      auto idx = fnv1a(key.data()) % MAP_CAPACITY;

      while (buckets_[idx].first == key) {
        idx = (idx + 1) % MAP_CAPACITY;
      }

      buckets_[idx].first = key;
      buckets_[idx].second = value;
    }

    constexpr std::optional<V> get(const K &key) const noexcept
    {
      auto idx = fnv1a(key.data()) % MAP_CAPACITY;
      auto start = idx;

      while (buckets_[idx].first != key) {
        idx = (idx + 1) % MAP_CAPACITY;

        if (idx == start) return std::nullopt;
      }

      return std::move(buckets_[idx].second);
    }
  };
} // namespace tory
