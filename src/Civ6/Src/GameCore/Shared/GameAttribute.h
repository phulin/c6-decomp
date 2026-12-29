#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace Localization { class String; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

class TrackedValue {
    friend ::Serialization::OStream & operator<<(::Serialization::OStream &, const TrackedValue &);
    friend ::Serialization::IStream & operator>>(::Serialization::IStream &, TrackedValue &);
    class TrackedStepComparer;
public:
    using TrackedValueId = uint;
    using TrackedValuePriority = int;
private:
    using TrackedStep = std::tuple<TrackedValue, Localization::String, unsigned int, int>;
    using TrackedSteps = std::vector<std::tuple<TrackedValue, Localization::String, unsigned int, int>, std::allocator<std::tuple<TrackedValue, Localization::String, unsigned int, int> > >;
public:
    static const TrackedValue::TrackedValueId DefaultTrackedValueId = 0;
    static const TrackedValue::TrackedValuePriority DefaultTrackedValuePriority = 0;
    static const uint TrackedValueSerializationVersion = 1;
private:
    class TrackedStepComparer {
    public:
        bool operator()(const TrackedValue::TrackedStep &, const TrackedValue::TrackedStep &) const;
        // XP2 declaration 0x2128eb0
        bool operator()(const TrackedValue::TrackedStep & a, const TrackedValue::TrackedValuePriority & b) const;
        bool operator()(const TrackedValue::TrackedValuePriority &, const TrackedValue::TrackedStep &) const;
    };
    GameCore::Optional<FixedPointT<8> > m_MinimumValue;
    GameCore::Optional<FixedPointT<8> > m_MaximumValue;
    GameCore::FixedPoint m_Value;
    bool m_IncludeSteps;
    TrackedValue::TrackedSteps m_Steps;
public:
    // XP2 declaration 0x2128a20
    TrackedValue(bool includeSteps = true, GameCore::FixedPoint base = 0);
    // XP2 declaration 0x1fe7290
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x289cfe0
    bool IncludeSteps() const;
    // XP2 declaration 0x271c0f0
    const TrackedValue::TrackedSteps & Steps() const;
    void ClearMinValue();
    // XP2 declaration 0x1fe5470
    void SetMinValue(const GameCore::FixedPoint & value);
    const GameCore::Optional<FixedPointT<8> > & GetMinValue() const;
    void ClearMaxValue();
    // XP2 declaration 0x1fe5480
    void SetMaxValue(const GameCore::FixedPoint & value);
    const GameCore::Optional<FixedPointT<8> > & GetMaxValue() const;
    // XP2 declaration 0x289c040
    void ReserveSteps(uint32_t numSteps);
    // XP2 declaration 0x289c250
    void ShrinkToFit();
    // XP2 declaration 0x2126b20
    void AddStep(GameCore::FixedPoint fp, const char * szDescription);
    void AddStep(GameCore::FixedPoint, TrackedValue::TrackedValueId, TrackedValue::TrackedValuePriority, const char *);
    // XP2 declaration 0x289c070
    void AddStep(TrackedValue && value, const char * szDescription);
    // XP2 declaration 0x2128a70
    void AddStep(TrackedValue && value, TrackedValue::TrackedValueId id, TrackedValue::TrackedValuePriority priority, const char * szDescription);
    // XP2 declaration 0x2a804d0
    void AddStep(const char * szDescription);
    // XP2 declaration 0x2a81dc0
    void AddStep(TrackedValue::TrackedValueId id, TrackedValue::TrackedValuePriority priority, const char * szDescription);
    // XP2 declaration 0x2a81e30
    void AddStep(TrackedValue::TrackedValueId id, TrackedValue::TrackedValuePriority priority, Localization::String && description);
    // XP2 declaration 0x2128b40
    void AddStep(TrackedValue && value, TrackedValue::TrackedValueId id, TrackedValue::TrackedValuePriority priority, Localization::String && description);
    // XP2 declaration 0x2424640
    GameCore::FixedPoint DeleteSteps(TrackedValue::TrackedValueId id, bool recursive);
    // XP2 declaration 0x28142a0
    void GenerateToolTip(uint32_t depth, std::string & tooltip) const;
    // XP2 declaration 0x2d56320
    AutoVariableString toString() const;
protected:
    // XP2 declaration 0x2814330
    void Do_GenerateToolTip(const TrackedValue & tv, uint32_t depth, std::string & tooltip) const;
    // XP2 declaration 0x2d50a60
    void save(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2d50c00
    void load(::Serialization::IStream & loadFrom);
public:
    // XP2 declaration 0x289c080
    // XP2 declaration 0x289c100
    // XP2 declaration 0x289c180
    // XP2 declaration 0x2b9c8d0
    // XP2 declaration 0x2b9cc00
    // XP2 declaration 0x2b9cc90
    // XP2 declaration 0x2b9cd20
    template<class... MethodArgs>
    void AddStep(GameCore::FixedPoint fp, const char * szDescription, MethodArgs &&... args);
    // XP2 declaration 0x24247a0
    // XP2 declaration 0x2b854a0
    template<class... MethodArgs>
    void AddStep(GameCore::FixedPoint fp, TrackedValue::TrackedValueId id, TrackedValue::TrackedValuePriority priority, const char * szDescription, MethodArgs &&... args);
    // XP2 declaration 0x24fa750
    // XP2 declaration 0x28b8090
    // XP2 declaration 0x28b8190
    // XP2 declaration 0x28b8280
    // XP2 declaration 0x2b89d90
    // XP2 declaration 0x2ba02e0
    // XP2 declaration 0x2ba0550
    // XP2 declaration 0x2ba06c0
    // XP2 declaration 0x2ba0800
    template<class... MethodArgs>
    void AddStep(TrackedValue && value, TrackedValue::TrackedValueId id, TrackedValue::TrackedValuePriority priority, const char * szDescription, MethodArgs &&... args);
protected:
    // XP2 declaration 0x24fa840
    // XP2 declaration 0x28b8180
    // XP2 declaration 0x28b8370
    template<class MethodT0>
    void PushArguments(Localization::String & s, MethodT0 arg1);
    // XP2 declaration 0x2ba03d0
    // XP2 declaration 0x2ba0650
    // XP2 declaration 0x2ba0690
    // XP2 declaration 0x2ba07c0
    // XP2 declaration 0x2ba0910
    // XP2 declaration 0x2ba0950
    template<class MethodT0, class... MethodArgs>
    void PushArguments(Localization::String & s, MethodT0 arg1, MethodArgs &&... args);
};

class AutoVariableString;
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

class GameAttribute {
    friend ::Serialization::OStream & operator<<(::Serialization::OStream &, const GameAttribute &);
    friend ::Serialization::IStream & operator>>(::Serialization::IStream &, GameAttribute &);
    TrackedValue m_Base;
    TrackedValue m_Modifier;
public:
    static const uint GameAttributeSerializationVersion = 1;
    // XP2 declaration 0x2126a00
    GameAttribute(bool includeSteps = true, GameCore::FixedPoint baseValue = 0, GameCore::FixedPoint modifier = 0);
    operator GameCore::FixedPoint();
    // XP2 declaration 0x1fe53a0
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x2126a70
    TrackedValue & Base();
    // XP2 declaration 0x271be90
    const TrackedValue & Base() const;
    // XP2 declaration 0x1fe5460
    TrackedValue & Modifier();
    // XP2 declaration 0x271c0e0
    const TrackedValue & Modifier() const;
    // XP2 declaration 0x271b370
    std::string GenerateToolTip() const;
    // XP2 declaration 0x2d562c0
    AutoVariableString toString() const;
protected:
    // XP2 declaration 0x271bd10
    void GenerateBaseToolTip(const TrackedValue & tv, uint32_t depth, std::string & tooltip) const;
    // XP2 declaration 0x271bea0
    void GenerateModifierToolTip(const TrackedValue & tv, uint32_t depth, std::string & tooltip, GameCore::FixedPoint total_value) const;
    // XP2 declaration 0x2d509b0
    void save(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2d509f0
    void load(::Serialization::IStream & loadFrom);
};
