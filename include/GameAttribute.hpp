#pragma once

#include "GameCore/Optional.hpp"
#include "Localization/String.hpp"
#include "c6/fixed_point.hpp"

#include <iosfwd>
#include <tuple>
#include <vector>

// XP2 cache values retain the recursive detail records. The simulation's
// arithmetic-only c6::GameAttribute does not own this history.
class TrackedValue {
public:
    using TrackedValueId = unsigned int;
    using TrackedValuePriority = int;
    using TrackedStep = std::tuple<TrackedValue, Localization::String, TrackedValueId, TrackedValuePriority>;
    using TrackedSteps = std::vector<TrackedStep>;

    // Linux XP2 RVA 0x2128a20
    TrackedValue(bool includeSteps, c6::FixedPointT<8> value)
        : m_Value(value), m_IncludeSteps(includeSteps) {}
    // Linux XP2 RVA 0x1fe7400
    ~TrackedValue() = default;
    // Linux XP2 RVA 0x2129420
    TrackedValue(const TrackedValue&) = default;
    // Linux XP2 RVA 0x2129740
    TrackedValue(TrackedValue&&) = default;
    // Linux XP2 RVA 0x271b740
    TrackedValue& operator=(const TrackedValue&) = default;
    // Linux XP2 RVA 0x2129820
    TrackedValue& operator=(TrackedValue&&) = default;

    [[nodiscard]] c6::FixedPointT<8> Value() const;
    // Linux XP2 RVA 0x1fe5470
    void SetMinValue(const c6::FixedPointT<8>& value) { m_MinimumValue = value; }
    // Linux XP2 RVA 0x1fe5480
    void SetMaxValue(const c6::FixedPointT<8>& value) { m_MaximumValue = value; }
    // Linux XP2 RVA 0x289cfe0
    bool IncludeSteps() const { return m_IncludeSteps; }
    // Linux XP2 RVA 0x271c0f0
    const TrackedSteps& Steps() const { return m_Steps; }
    // Linux XP2 RVA 0x289c040
    void ReserveSteps(unsigned int count) {
        if (IncludeSteps()) m_Steps.reserve(count);
    }
    // Linux XP2 RVA 0x289c250
    void ShrinkToFit() { m_Steps.shrink_to_fit(); }
    void AddStep(TrackedValue&&, TrackedValueId, TrackedValuePriority, Localization::String&&);
    void AddStep(TrackedValueId, TrackedValuePriority, Localization::String&&);

    friend std::ostream& operator<<(std::ostream&, const TrackedValue&);
    friend std::istream& operator>>(std::istream&, TrackedValue&);

protected:
    void save(std::ostream&) const;
    void load(std::istream&);

private:
    class TrackedStepComparer {
    public:
        // Linux XP2 RVA 0x2128eb0
        bool operator()(const TrackedStep& step, const int& priority) const {
            return std::get<3>(step) < priority;
        }
    };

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
    // Linux XP2 RVA 0x271b970
    GameAttribute(const GameAttribute&) = default;
    // Linux XP2 RVA 0x27eb4a0
    GameAttribute(GameAttribute&&) = default;
    // Linux XP2 RVA 0x271b710
    GameAttribute& operator=(const GameAttribute&) = default;
    // Linux XP2 RVA 0x27cb4a0
    GameAttribute& operator=(GameAttribute&&) = default;

    [[nodiscard]] c6::FixedPointT<8> Value() const;
    // Linux XP2 RVA 0x2126a70
    TrackedValue& Base() { return m_Base; }
    // Linux XP2 RVA 0x271be90
    const TrackedValue& Base() const { return m_Base; }
    // Linux XP2 RVA 0x1fe5460
    TrackedValue& Modifier() { return m_Modifier; }
    // Linux XP2 RVA 0x271c0e0
    const TrackedValue& Modifier() const { return m_Modifier; }

    friend std::ostream& operator<<(std::ostream&, const GameAttribute&);
    friend std::istream& operator>>(std::istream&, GameAttribute&);

protected:
    void save(std::ostream&) const;
    void load(std::istream&);

private:
    TrackedValue m_Base;
    TrackedValue m_Modifier;
};

static_assert(sizeof(TrackedValue) == 0x30 && sizeof(GameAttribute) == 0x60);
