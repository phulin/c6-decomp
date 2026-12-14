#pragma once

#include "GameCore/Optional.hpp"
#include "Localization/String.hpp"
#include "c6/fixed_point.hpp"

#include <tuple>
#include <vector>

// XP2 cache values retain the recursive detail records. The simulation's
// arithmetic-only c6::GameAttribute does not own this history.
class TrackedValue {
public:
    using TrackedSteps = std::vector<std::tuple<TrackedValue, Localization::String, unsigned int, int>>;

    // Linux XP2 RVA 0x2128a20
    TrackedValue(bool includeSteps, c6::FixedPointT<8> value)
        : m_Value(value), m_IncludeSteps(includeSteps) {}
    // Linux XP2 RVA 0x1fe7400
    ~TrackedValue() = default;

private:
    GameCore::Optional<c6::FixedPointT<8>> m_MinimumValue;
    GameCore::Optional<c6::FixedPointT<8>> m_MaximumValue;
    c6::FixedPointT<8> m_Value;
    bool m_IncludeSteps;
    TrackedSteps m_Steps;
};

class GameAttribute {
public:
    // Linux XP2 RVA 0x2126a00
    GameAttribute(bool includeSteps, c6::FixedPointT<8> base, c6::FixedPointT<8> modifier)
        : m_Base(includeSteps, base), m_Modifier(includeSteps, modifier) {}
    // Linux XP2 RVA 0x1fe5490
    ~GameAttribute() = default;

private:
    TrackedValue m_Base;
    TrackedValue m_Modifier;
};

static_assert(sizeof(TrackedValue) == 0x30 && sizeof(GameAttribute) == 0x60);
