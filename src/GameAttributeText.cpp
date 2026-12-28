#include <string>

#include "FixedPointT.inl"
#include "GameAttribute.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "TrackedValue.hpp"
#include "au/GameAttributeText.cpp.h"

// Linux XP2 RVA 0x271b370
std::string GameAttribute::GenerateToolTip() const {
    std::string sToolTip;
    GenerateBaseToolTip(Base(), 0, sToolTip);
    GenerateModifierToolTip(Modifier(), 0, sToolTip, Base().Value());
    return sToolTip;
}

// Linux XP2 RVA 0x271bd10
void GameAttribute::GenerateBaseToolTip(const TrackedValue& value, uint32_t depth, std::string& tooltip) const {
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

// Linux XP2 RVA 0x271bea0
void GameAttribute::GenerateModifierToolTip(const TrackedValue& value, uint32_t depth, std::string& tooltip,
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
