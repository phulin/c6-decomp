#pragma once

#include "GameCore/Optional.hpp"
#include "Localization/String.hpp"
#include "FixedPointT.hpp"

#include <iosfwd>
#include <tuple>
#include <utility>
#include <vector>

// XP2 player statistics and cache values retain recursive detail records.
class TrackedValue {
public:
    using TrackedValueId = unsigned int;
    using TrackedValuePriority = int;
    using TrackedStep = std::tuple<TrackedValue, Localization::String, TrackedValueId, TrackedValuePriority>;
    using TrackedSteps = std::vector<TrackedStep>;

    TrackedValue(bool includeSteps, FixedPointT<8> value);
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

    [[nodiscard]] FixedPointT<8> Value() const;
    void SetMinValue(const FixedPointT<8>& value);
    void SetMaxValue(const FixedPointT<8>& value);
    bool IncludeSteps() const;
    const TrackedSteps& Steps() const;
    void ReserveSteps(unsigned int count);
    void ShrinkToFit();
    void AddStep(TrackedValue&&, TrackedValueId, TrackedValuePriority, Localization::String&&);
    void AddStep(TrackedValueId, TrackedValuePriority, Localization::String&&);

    FixedPointT<8> DeleteSteps(TrackedValueId, bool recursive);

    // Linux XP2 RVA 0x24247a0 0x2b854a0
    template<class T>
    void AddStep(FixedPointT<8> value, TrackedValueId id, TrackedValuePriority priority,
                 const char* key, T&& argument) {
        AddStep(TrackedValue(false, value), id, priority, key, std::forward<T>(argument));
    }

    // Linux XP2 RVA 0x24fa750 0x2b89d90
    template<class T>
    void AddStep(TrackedValue&& value, TrackedValueId id, TrackedValuePriority priority,
                 const char* key, T&& argument) {
        if (!m_IncludeSteps || !value.Value().raw) {
            m_Value += value.Value();
            return;
        }
        auto label = Localization::Lookup(key);
        PushArguments(label, argument);
        AddStep(std::move(value), id, priority, std::move(label));
    }

    friend std::ostream& operator<<(std::ostream&, const TrackedValue&);
    friend std::istream& operator>>(std::istream&, TrackedValue&);

protected:
    void save(std::ostream&) const;
    void load(std::istream&);

private:
    // Linux XP2 RVA 0x24fa840 0x28b8370
    template<class T>
    void PushArguments(Localization::String& label, T value) {
        label << value;
    }

    class TrackedStepComparer {
    public:
        bool operator()(const TrackedStep& step, const int& priority) const;
    };

    GameCore::Optional<FixedPointT<8>> m_MinimumValue;
    GameCore::Optional<FixedPointT<8>> m_MaximumValue;
    FixedPointT<8> m_Value;
    bool m_IncludeSteps;
    TrackedSteps m_Steps;
};

class GameAttribute {
public:
    GameAttribute(bool includeSteps, FixedPointT<8> base, FixedPointT<8> modifier);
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

    [[nodiscard]] FixedPointT<8> Value() const;
    TrackedValue& Base();
    const TrackedValue& Base() const;
    TrackedValue& Modifier();
    const TrackedValue& Modifier() const;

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
