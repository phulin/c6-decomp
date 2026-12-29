#pragma once
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "CivTech/Libs/Platform/Windows/Platform_Math.parts/Math.inl"
#include "Reconstruction/src/ASL/StdLib/Lower_bound.inl"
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
    if (m_IncludeSteps && value.Value() != FixedPointT<8>{0})
        AddStep(std::move(value), id, priority, Localization::Lookup(key));
    else
        m_Value += value.Value();
}
inline void TrackedValue::AddStep(const char* key) {
    AddStep(0, 0, key);
}
inline void TrackedValue::AddStep(TrackedValueId id, TrackedValuePriority priority, const char* key) {
    if (m_IncludeSteps) AddStep(id, priority, Localization::Lookup(key));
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
            Localization::String savedString(std::get<1>(rStep));
            saveTo << savedString;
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
