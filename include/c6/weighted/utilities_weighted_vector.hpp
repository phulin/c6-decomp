#pragma once

#include <cstdint>
#include <span>
#include <functional>
#include <string>
#include <vector>

namespace c6::weighted {
using Roll = std::function<std::uint16_t(std::uint16_t, const char*)>;

enum class Civic : std::int32_t {};
enum class Direction : std::int32_t {};
enum class Discussion : std::int32_t {};
enum class District : std::int32_t {};
enum class GreatPersonClass : std::int32_t {};
enum class NamedDesert : std::int32_t {};
enum class NamedLake : std::int32_t {};
enum class NamedMountain : std::int32_t {};
enum class NamedOcean : std::int32_t {};
enum class NamedSea : std::int32_t {};
enum class NamedVolcano : std::int32_t {};
enum class Tech : std::int32_t {};
enum class Unit : std::int32_t {};

template<class T, unsigned InlineCount>
struct WeightedVector {
    using Value = T;
    struct Element {
        T value{};
        std::int32_t weight = 0;
    };
    std::vector<Element> items;

    // Some managers keep the native weight and value in their own row types.
    static std::int32_t Total(const auto& rows) {
        std::uint32_t sum = 0;
        for (const auto& item : rows) sum += item.weight;
        return static_cast<std::int32_t>(sum);
    }

    // XP2 truncates the roll bound to 16 bits but subtracts full-width weights.
    static T Select(const auto& rows, std::uint32_t remaining, auto project) {
        T value{};
        for (const auto& item : rows) {
            value = std::invoke(project, item);
            remaining -= item.weight;
            if (static_cast<std::int32_t>(remaining) < 0) break;
        }
        return value;
    }
    static T ChooseAtRandom(std::span<const T> rows, auto& gameplay) {
        return rows[gameplay.Get(static_cast<std::uint16_t>(rows.size()))];
    }
    static T RemoveAtRandom(std::vector<T>& rows, auto& gameplay) {
        const auto index = gameplay.Get(static_cast<std::uint16_t>(rows.size()));
        const auto result = rows.at(index);
        rows.erase(rows.begin() + index);
        return result;
    }
    [[nodiscard]] std::int32_t GetTotalWeight() const { return Total(items); }
    [[nodiscard]] T ChooseByWeight(const Roll& roll, const char* label) const {
        return Select(items, roll(static_cast<std::uint16_t>(GetTotalWeight()), label), &Element::value);
    }
    [[nodiscard]] T ChooseAtRandom(const Roll& roll, const char* label) const {
        return items.at(roll(static_cast<std::uint16_t>(items.size()), label)).value;
    }
    T RemoveAtRandom(const Roll& roll, const char* label) {
        const auto index = roll(static_cast<std::uint16_t>(items.size()), label);
        T value = items.at(index).value;
        items.erase(items.begin() + index);
        return value;
    }
};

} // namespace c6::weighted
