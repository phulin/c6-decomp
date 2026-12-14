#pragma once

#include "XP2/Types.hpp"

#include <algorithm>
#include <cstdint>
#include <span>
#include <functional>
#include <string>
#include <vector>

namespace Simulation::Weighted {
using Roll = std::function<std::uint16_t(std::uint16_t, const char*)>;

using Civic = GameCore::CivicTypes;
using Direction = GameCore::DirectionTypes;
using Discussion = GameCore::DiscussionTypes;
using District = GameCore::DistrictTypes;
using GreatPersonClass = GameCore::GreatPersonClassTypes;
using NamedDesert = GameCore::NamedDesertTypes;
using NamedLake = GameCore::NamedLakeTypes;
using NamedMountain = GameCore::NamedMountainTypes;
using NamedOcean = GameCore::NamedOceanTypes;
using NamedSea = GameCore::NamedSeaTypes;
using NamedVolcano = GameCore::NamedVolcanoTypes;
using Tech = GameCore::TechTypes;
using Unit = GameCore::UnitTypes;

} // namespace Simulation::Weighted

namespace GameCore::Utilities {
template<class T, unsigned InlineCount>
// Linux XP2 template WeightedVector.WeightedVector
// Linux XP2 template WeightedVector.operator=
// Linux XP2 template WeightedVector.~WeightedVector
struct WeightedVector {
    using Value = T;
    // Linux XP2 template WeightedVector.WeightedElement.WeightedElement
    // Linux XP2 template WeightedVector.WeightedElement.operator=
    // Linux XP2 template WeightedVector.WeightedElement.~WeightedElement
    struct WeightedElement {
        T value{};
        std::int32_t weight = 0;
        // Linux XP2 template WeightedVector.WeightedElement.operator<
        bool operator<(const WeightedElement& other) const { return weight > other.weight; }
        // Linux XP2 template WeightedVector.WeightedElement.Read
        void Read(auto& stream) { stream >> value >> weight; }
        // Linux XP2 template WeightedVector.WeightedElement.Write
        void Write(auto& stream) const { stream << value << weight; }
    };
    using Element = WeightedElement;
    std::vector<Element> items;

    // Linux XP2 template WeightedVector.reserve
    void reserve(unsigned count) { items.reserve(count); }
    // Linux XP2 template WeightedVector.clear
    void clear() { items.clear(); }
    // Linux XP2 template WeightedVector.size
    int size() const { return static_cast<int>(items.size()); }
    // Linux XP2 template WeightedVector.begin
    auto begin() { return items.begin(); }
    // Linux XP2 template WeightedVector.end
    auto end() { return items.end(); }
    auto begin() const { return items.begin(); }
    auto end() const { return items.end(); }
    // Linux XP2 template WeightedVector.GetElement
    const T& GetElement(unsigned i) const { return items[i].value; }
    // Linux XP2 template WeightedVector.SetWeight
    void SetWeight(unsigned i, int weight) { items[i].weight = weight; }
    // Linux XP2 template WeightedVector.push_back
    unsigned push_back(const T& value, int weight) {
        Element row;
        row.value = value;
        row.weight = weight;
        const auto index = static_cast<unsigned>(items.size());
        items.push_back(row);
        return index;
    }
    // Linux XP2 template WeightedVector.StableSortItems
    void StableSortItems() { std::stable_sort(items.begin(), items.end()); }
    // Linux XP2 template WeightedVector.Read
    void Read(auto& stream) { stream >> items; }
    // Linux XP2 template WeightedVector.Write
    void Write(auto& stream) const { stream << items; }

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
    // Linux XP2 template WeightedVector.GetTotalWeight
    [[nodiscard]] std::int32_t GetTotalWeight() const { return Total(items); }
    // Linux XP2 template WeightedVector.ChooseByWeight
    [[nodiscard]] T ChooseByWeight(const Simulation::Weighted::Roll& roll, const char* label) const {
        return Select(items, roll(static_cast<std::uint16_t>(GetTotalWeight()), label), &Element::value);
    }
    // Linux XP2 template WeightedVector.ChooseAtRandom
    [[nodiscard]] T ChooseAtRandom(const Simulation::Weighted::Roll& roll, const char* label) const {
        return items.at(roll(static_cast<std::uint16_t>(items.size()), label)).value;
    }
    // Linux XP2 template WeightedVector.RemoveAtRandom
    T RemoveAtRandom(const Simulation::Weighted::Roll& roll, const char* label) {
        const auto index = roll(static_cast<std::uint16_t>(items.size()), label);
        T value = items.at(index).value;
        items.erase(items.begin() + index);
        return value;
    }
};

} // namespace GameCore::Utilities
