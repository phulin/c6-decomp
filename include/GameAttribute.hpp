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

    void AddStep(FixedPointT<8> value, const char* key);
    void AddStep(TrackedValue&& value, const char* key);
    void AddStep(TrackedValue&& value, TrackedValueId id, TrackedValuePriority priority, const char* key);
    void AddStep(const char* key);
    void AddStep(TrackedValueId id, TrackedValuePriority priority, const char* key);

    // Linux XP2 RVA 0x289c080 0x289c100 0x289c180 0x2b9c8d0 0x2b9cc00 0x2b9cc90 0x2b9cd20
    template<class... Args>
    void AddStep(FixedPointT<8> value, const char* key, Args&&... args) {
        AddStep(TrackedValue(false, value), 0, 0, key, std::forward<Args>(args)...);
    }

    // Linux XP2 RVA 0x24247a0 0x2b854a0
    template<class... Args>
    void AddStep(FixedPointT<8> value, TrackedValueId id, TrackedValuePriority priority,
                 const char* key, Args&&... args) {
        AddStep(TrackedValue(false, value), id, priority, key, std::forward<Args>(args)...);
    }

    // Linux XP2 RVA 0x24fa750 0x28b8090 0x28b8190 0x28b8280 0x2b89d90 0x2ba02e0 0x2ba0550 0x2ba06c0 0x2ba0800
    template<class... Args>
    void AddStep(TrackedValue&& value, TrackedValueId id, TrackedValuePriority priority,
                 const char* key, Args&&... args) {
        if (!m_IncludeSteps || value.Value() == FixedPointT<8>{0}) {
            m_Value += value.Value();
            return;
        }
        auto label = Localization::Lookup(key);
        PushArguments(label, std::forward<Args>(args)...);
        AddStep(std::move(value), id, priority, std::move(label));
    }

    friend std::ostream& operator<<(std::ostream&, const TrackedValue&);
    friend std::istream& operator>>(std::istream&, TrackedValue&);

protected:
    void save(std::ostream&) const;
    void load(std::istream&);

    // Linux XP2 RVA 0x24fa840 0x28b8180 0x28b8370
    template<class T>
    void PushArguments(Localization::String& label, T value) {
        label << value;
    }

    // Linux XP2 RVA 0x2ba03d0 0x2ba0650 0x2ba0690 0x2ba07c0 0x2ba0910 0x2ba0950
    template<class Arg1, class... Args>
    void PushArguments(Localization::String& label, Arg1 first, Args&&... args) {
        PushArguments(label, first);
        PushArguments(label, std::forward<Args>(args)...);
    }

private:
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
