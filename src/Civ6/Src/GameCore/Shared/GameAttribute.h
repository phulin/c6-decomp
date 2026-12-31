#pragma once

#include <tuple>

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

class AutoVariableString;
namespace Localization { class String; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

#include "CivTech/Libs/Localization/include/Localization.h"

#include <utility>

// Linux XP2 RVA 0x289c080
// Linux XP2 RVA 0x289c100
// Linux XP2 RVA 0x289c180
// Linux XP2 RVA 0x2b9c8d0
// Linux XP2 RVA 0x2b9cc00
// Linux XP2 RVA 0x2b9cc90
// Linux XP2 RVA 0x2b9cd20
template<class... Args>
void TrackedValue::AddStep(GameCore::FixedPoint fp, const char* key, Args&&... args) {
    AddStep(TrackedValue(false, fp), DefaultTrackedValueId, DefaultTrackedValuePriority,
            key, std::forward<Args>(args)...);
}

// Linux XP2 RVA 0x24247a0
// Linux XP2 RVA 0x2b854a0
template<class... Args>
void TrackedValue::AddStep(GameCore::FixedPoint fp, TrackedValueId id,
                           TrackedValuePriority priority, const char* key, Args&&... args) {
    AddStep(TrackedValue(false, fp), id, priority, key, std::forward<Args>(args)...);
}

// Linux XP2 RVA 0x24fa750
// Linux XP2 RVA 0x28b8090
// Linux XP2 RVA 0x28b8190
// Linux XP2 RVA 0x28b8280
// Linux XP2 RVA 0x2b89d90
// Linux XP2 RVA 0x2ba02e0
// Linux XP2 RVA 0x2ba0550
// Linux XP2 RVA 0x2ba06c0
// Linux XP2 RVA 0x2ba0800
template<class... Args>
void TrackedValue::AddStep(TrackedValue&& value, TrackedValueId id,
                           TrackedValuePriority priority, const char* key, Args&&... args) {
    if (m_IncludeSteps && value.Value() != GameCore::FixedPoint(0)) {
        auto description = Localization::Lookup(key);
        PushArguments(description, std::forward<Args>(args)...);
        AddStep(std::move(value), id, priority, std::move(description));
    } else {
        m_Value += value.Value();
    }
}

// Linux XP2 RVA 0x24fa840
// Linux XP2 RVA 0x28b8180
// Linux XP2 RVA 0x28b8370
template<class T>
void TrackedValue::PushArguments(Localization::String& text, T value) {
    text << value;
}

// Linux XP2 RVA 0x2ba03d0
// Linux XP2 RVA 0x2ba0650
// Linux XP2 RVA 0x2ba0690
// Linux XP2 RVA 0x2ba07c0
// Linux XP2 RVA 0x2ba0910
// Linux XP2 RVA 0x2ba0950
template<class T, class... Args>
void TrackedValue::PushArguments(Localization::String& text, T first, Args&&... args) {
    PushArguments(text, first);
    PushArguments(text, std::forward<Args>(args)...);
}

#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
namespace Serialization {
OStream& operator<<(OStream&, const GameCore::FixedPoint&);
IStream& operator>>(IStream&, GameCore::FixedPoint&);
OStream& operator<<(OStream&, const Localization::String&);
IStream& operator>>(IStream&, Localization::String&);
}
#include "CivTech/Libs/Platform/Windows/Platform_Math.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/algorithm"
inline FixedPointT<8> TrackedValue::Value() const {
    auto result = m_Value;
    if (m_MaximumValue.IsValid()) result = Platform::Min(result, m_MaximumValue.Get());
    if (m_MinimumValue.IsValid()) result = Platform::Max(result, m_MinimumValue.Get());
    return result;
}
inline void TrackedValue::SetMinValue(const FixedPointT<8>& value) { m_MinimumValue = value; }
inline void TrackedValue::SetMaxValue(const FixedPointT<8>& value) { m_MaximumValue = value; }
inline const TrackedValue::TrackedSteps& TrackedValue::Steps() const { return m_Steps; }
inline void TrackedValue::ReserveSteps(unsigned int count) {
    if (IncludeSteps()) m_Steps.reserve(count);
}
inline FixedPointT<8> TrackedValue::DeleteSteps(TrackedValueId id, bool recursive) {
    FixedPointT<8> removed(0);
    auto dest = m_Steps.begin();
    for (auto it = m_Steps.begin(); it != m_Steps.end(); ++it) {
        if (std::get<2>(*it) == id) {
            removed += std::get<0>(*it).Value();
        } else {
            std::get<0>(*dest) = std::move(std::get<0>(*it));
            std::get<1>(*dest).operator=(std::get<1>(*it));
            std::get<2>(*dest) = std::get<2>(*it);
            std::get<3>(*dest) = std::get<3>(*it);
            ++dest;
        }
    }
    m_Steps.erase(dest, m_Steps.end());
    if (recursive)
        for (auto& step : m_Steps) removed += std::get<0>(step).DeleteSteps(id, recursive);
    m_Value -= removed;
    return removed;
}
inline void TrackedValue::AddStep(FixedPointT<8> value, const char* key) {
    AddStep(TrackedValue(false, value), 0, 0, key);
}
inline void TrackedValue::AddStep(TrackedValue&& value, const char* key) {
    AddStep(std::move(value), 0, 0, key);
}
inline void TrackedValue::AddStep(TrackedValue&& value, TrackedValueId id, TrackedValuePriority priority, const char* key) {
    if (m_IncludeSteps && value.Value() != FixedPointT<8>{0}) {
        Localization::String description = Localization::Lookup(key);
        AddStep(std::move(value), id, priority, std::move(description));
    } else
        m_Value += value.Value();
}
inline void TrackedValue::AddStep(const char* key) {
    AddStep(0, 0, key);
}
inline void TrackedValue::AddStep(TrackedValueId id, TrackedValuePriority priority, const char* key) {
    if (m_IncludeSteps) {
        Localization::String description = Localization::Lookup(key);
        AddStep(id, priority, std::move(description));
    }
}
inline void TrackedValue::AddStep(TrackedValue&& value, unsigned int id, int priority, Localization::String&& label) {
    m_Value += value.Value();
    if (m_IncludeSteps && value.Value() != FixedPointT<8>(0)) {
        const auto pos = ASL::StdLib::Lower_bound::lower_bound(
            m_Steps.begin(), m_Steps.end(), priority, TrackedStepComparer{});
        m_Steps.emplace(pos, value, label, id, priority);
    }
}
inline void TrackedValue::AddStep(unsigned int id, int priority, Localization::String&& label) {
    if (!m_IncludeSteps) return;
    const auto pos = ASL::StdLib::Lower_bound::lower_bound(
        m_Steps.begin(), m_Steps.end(), priority, TrackedStepComparer{});
    m_Steps.emplace(pos, TrackedValue(false, FixedPointT<8>(0)), label, id, priority);
}
inline TrackedValue::TrackedValue(bool includeSteps, FixedPointT<8> value)
    : m_Value(value), m_IncludeSteps(includeSteps) {}
inline bool TrackedValue::IncludeSteps() const { return m_IncludeSteps; }
inline void TrackedValue::save(Serialization::OStream& saveTo) const {
    saveTo << TrackedValueSerializationVersion;
    saveTo << m_Value;
    saveTo << m_IncludeSteps;

    {
        bool isValid = m_MinimumValue.IsValid();
        saveTo << isValid;
    }
    if (m_MinimumValue.IsValid()) saveTo << m_MinimumValue.Get();

    {
        bool isValid = m_MaximumValue.IsValid();
        saveTo << isValid;
    }
    if (m_MaximumValue.IsValid()) saveTo << m_MaximumValue.Get();

    saveTo << static_cast<int>(m_Steps.size());
    for (const TrackedStep& rStep : m_Steps) {
        {
            saveTo << std::get<3>(rStep);
        }
        {
            saveTo << std::get<2>(rStep);
        }
        {
            saveTo << Localization::String(std::get<1>(rStep));
        }
        {
            TrackedValue savedValue(std::get<0>(rStep));
            saveTo << savedValue;
        }
    }
}
inline AutoVariableString TrackedValue::toString() const {
    std::string tip;
    GenerateToolTip(0, tip);
    return AutoVariableString(tip.c_str());
}
inline void TrackedValue::GenerateToolTip(uint32_t depth, std::string & tooltip) const {
    Do_GenerateToolTip(*this, depth, tooltip);
}
inline void TrackedValue::Do_GenerateToolTip(const TrackedValue & value, uint32_t depth, std::string & tooltip) const {
    for (const auto & step : value.Steps()) {
        Localization::String text(std::get<1>(step));
        text << std::get<0>(step).Value().AsFloat();
        text.NameArgument(text.GetArgumentCount(), "Value");
        if (text.toUTF8()) {
            if (tooltip.size() > 0) tooltip.append("[NEWLINE]");
            for (uint32_t i = 0; i < depth; ++i) tooltip.append(" ");
            if (depth > 0) tooltip.append("[ICON_Bullet]");
            const char* pszText = text.toUTF8();
            tooltip.append(pszText);
        }
        Do_GenerateToolTip(std::get<0>(step), depth + 1, tooltip);
    }
}

// Linux XP2 RVA 0x289c250
inline void TrackedValue::ShrinkToFit() { m_Steps.shrink_to_fit(); }

// Linux XP2 RVA 0x2d50c00
inline void TrackedValue::load(Serialization::IStream& loadFrom) {
    int iVersion;
    loadFrom >> iVersion;
    Serialization::ReadVersioned(loadFrom, m_Value, iVersion, 1, 0);
    Serialization::ReadVersioned(loadFrom, m_IncludeSteps, iVersion, 1, true);

    bool bValid;
    Serialization::ReadVersioned(loadFrom, bValid, iVersion, 1, false);
    if (bValid) {
        FixedPointT<8> fValue;
        Serialization::ReadVersioned(loadFrom, fValue, iVersion, 1, FixedPointT<8>(0.0f));
        m_MinimumValue.Assign(fValue);
    }

    Serialization::ReadVersioned(loadFrom, bValid, iVersion, 1, false);
    if (bValid) {
        FixedPointT<8> fValue;
        Serialization::ReadVersioned(loadFrom, fValue, iVersion, 1, FixedPointT<8>(0.0f));
        m_MaximumValue.Assign(fValue);
    }

    int iSteps;
    Serialization::ReadVersioned(loadFrom, iSteps, iVersion, 1, 0);
    m_Steps.reserve(iSteps);
    for (int i = 0; i < iSteps; ++i) {
        TrackedValuePriority savedPriority;
        TrackedValueId savedID;
        Localization::String savedString;
        TrackedValue savedValue;
        Serialization::ReadVersioned(loadFrom, savedPriority, iVersion, 1, 0);
        Serialization::ReadVersioned(loadFrom, savedID, iVersion, 1, 0);
        Serialization::ReadVersioned(loadFrom, savedString, iVersion, 1, Localization::String());
        Serialization::ReadVersioned(loadFrom, savedValue, iVersion, 1, TrackedValue());
        m_Steps.push_back(std::make_tuple(savedValue, savedString, savedID, savedPriority));
    }
}

// Linux XP2 RVA 0x1fe5460
inline TrackedValue& GameAttribute::Modifier() { return m_Modifier; }

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
inline GameAttribute::GameAttribute(bool includeSteps, FixedPointT<8> base, FixedPointT<8> modifier)
    : m_Base(includeSteps, base), m_Modifier(includeSteps, modifier) {}
inline const TrackedValue& GameAttribute::Base() const { return m_Base; }
inline const TrackedValue& GameAttribute::Modifier() const { return m_Modifier; }
inline void GameAttribute::save(::Serialization::OStream& saveTo) const {
    saveTo << GameAttributeSerializationVersion;
    saveTo << m_Base;
    saveTo << m_Modifier;
}
inline void GameAttribute::load(::Serialization::IStream& loadFrom) {
    int iVersion;
    loadFrom >> iVersion;
    ::Serialization::ReadVersioned(loadFrom, m_Base, iVersion, 1, m_Base);
    ::Serialization::ReadVersioned(loadFrom, m_Modifier, iVersion, 1, m_Modifier);
}
inline GameCore::FixedPoint GameAttribute::Value() const {
    return m_Base.Value() + m_Base.Value().ScaleByPercentage(m_Modifier.Value(), nullptr);
}
inline std::string GameAttribute::GenerateToolTip() const {
    std::string sToolTip;
    GenerateBaseToolTip(Base(), 0, sToolTip);
    GenerateModifierToolTip(Modifier(), 0, sToolTip, Base().Value());
    return sToolTip;
}
inline void GameAttribute::GenerateBaseToolTip(const TrackedValue& value, uint32_t depth, std::string& tooltip) const {
    for (const auto& step : value.Steps()) {
        Localization::String text(std::get<1>(step));
        text << std::get<0>(step).Value().AsFloat();
        text.NameArgument(text.GetArgumentCount(), "Value");
        if (text.toUTF8()) {
            if (tooltip.size() > 0) tooltip.append("[NEWLINE]");
            for (uint32_t i = 0; i < depth; ++i) tooltip.append(" ");
            if (depth == true) tooltip.append("[ICON_Bullet]");
            const char* pszText = text.toUTF8();
            tooltip.append(pszText);
        }
        GenerateBaseToolTip(std::get<0>(step), depth + 1, tooltip);
    }
}
inline void GameAttribute::GenerateModifierToolTip(const TrackedValue& value, uint32_t depth, std::string& tooltip,
                                            GameCore::FixedPoint total_value) const {
    for (const auto& step : value.Steps()) {
        Localization::String text(std::get<1>(step));
        text << std::get<0>(step).Value().AsFloat();
        text.NameArgument(text.GetArgumentCount(), "Value");
        const auto actual = total_value * std::get<0>(step).Value() / FixedPointT<8>(100);
        text << actual.AsFloat();
        text.NameArgument(text.GetArgumentCount(), "ActualValue");
        const char* pszText = text.toUTF8();
        if (pszText) {
            if (tooltip.size() > 0) tooltip.append("[NEWLINE]");
            for (uint32_t i = 0; i < depth; ++i) tooltip.append(" ");
            if (depth > 0) tooltip.append("[ICON_Bullet]");
            tooltip.append(text.toUTF8());
        }
        GenerateModifierToolTip(std::get<0>(step), depth + 1, tooltip, total_value);
    }
}

// Linux XP2 RVA 0x2126a70
inline TrackedValue& GameAttribute::Base() { return m_Base; }

// Linux XP2 RVA 0x2128eb0
inline bool TrackedValue::TrackedStepComparer::operator()(const TrackedStep& step, const int& priority) const {
    return std::get<3>(step) < priority;
}
