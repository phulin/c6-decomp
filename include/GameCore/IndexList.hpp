#pragma once

#include <cstdint>
#include <deque>
#include <type_traits>
#include <vector>

namespace GameCore {
// vector<bool> has proxy references. XP2 returns true references even for a bool list.
template<class T, class Catalog>
struct IndexListStorage {
    using type = std::conditional_t<std::is_same_v<T, bool>, std::deque<T>, std::vector<T>>;
};

template<class T, class Catalog = void, auto GetCatalog = nullptr, class = void>
// Linux XP2 template IndexList.operator=
// Linux XP2 template IndexList.~IndexList
struct IndexList {
    using Storage = typename IndexListStorage<T, Catalog>::type;
    Storage values;
    T fallback{};

    // Linux XP2 template IndexList.IndexList
    IndexList() = default;
    explicit IndexList(const T& value) { Initialize(value); }
    // Linux XP2 template IndexList.Initialize
    void Initialize(const T& value) { Reset(value); }
    // Linux XP2 template IndexList.ResetValue
    void Reset(const T& value) {
        fallback = value;
        const Catalog& catalog = GetCatalog();
        values.assign(catalog.GetCount(), value);
    }
    // Linux XP2 template IndexList.Reset
    void Reset() {
        // The improvement enum reuses the previous fallback (0x2b43da0).
        if constexpr (std::is_enum_v<T>) Reset(fallback);
        else DoReset();
    }
    // Linux XP2 template IndexList.DoReset
    void DoReset() {
        fallback = T{};
        const Catalog& catalog = GetCatalog();
        if constexpr (std::is_copy_assignable_v<T> && std::is_copy_constructible_v<T>)
            values.assign(catalog.GetCount(), T{});
        else {
            const auto count = catalog.GetCount();
            values.clear();
            values.resize(count);
        }
    }
    // Linux XP2 template IndexList.get
    const Storage& get() const { return values; }
    // Linux XP2 template IndexList.edit
    Storage& edit() { return values; }
    // Linux XP2 template IndexList.begin
    auto begin() { return values.begin(); }
    // Linux XP2 template IndexList.end
    auto end() { return values.end(); }
    auto begin() const { return values.begin(); }
    auto end() const { return values.end(); }
    // Linux XP2 template IndexList.IsValidIndex
    bool IsValidIndex(std::uint32_t i) const { return IsValidIndex(values, i); }
    // Linux XP2 template IndexList.operator[]
    T& operator[](int i) { return At(values, i, fallback); }
    const T& operator[](int i) const { return IsValidIndex(i) ? values[i] : fallback; }

    static bool IsValidIndex(const auto& values, std::uint32_t i) { return i < values.size(); }
    static T& At(auto& values, std::uint32_t i, T& fallback) {
        return IsValidIndex(values, i) ? values[i] : fallback;
    }
    static const T& At(const auto& values, std::uint32_t i, const T& fallback) {
        return IsValidIndex(values, i) ? values[i] : fallback;
    }
    static void Reset(auto& values, T& fallback, auto count) {
        fallback.reset();
        const auto size = count();
        values.clear();
        values.resize(size);
    }
};
} // namespace GameCore
