#pragma once
#include "GameAttribute.hpp"
#include "FixedPointT.inl"
#include "Serialization/OStream.hpp"
#include "GameAttributeModifier.inl"
#include "GameCore/Optional.inl"
#include "Localization/String.hpp"
#include "Serialization/FieldStreams.inl"
#include "Serialization/IStream.hpp"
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
#include "Localization/Functions.hpp"
#include "TrackedValue.hpp"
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
