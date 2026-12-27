#pragma once
#include "TrackedValue.hpp"
#include "String/BasicT.inl"
#include "AutoVariableString.hpp"
#include "GameAttribute.hpp"
#include "FixedPointT.inl"
#include "GameCore/Optional.inl"
#include "Localization/Functions.hpp"
#include "Serialization/FieldStreams.inl"
#include "TrackedValue.inl"
#include "Platform/Math.inl"
#include "ASL/StdLib/Lower_bound.inl"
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
