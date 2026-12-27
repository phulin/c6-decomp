#include "FixedPointT.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Player/DiplomaticModifierTracker.hpp"
#include "au/GameCore/Player/DiplomaticModifierTrackerText.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2adae60
AutoVariableString DiplomaticModifierTracker::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("%s %s active, %3.2f current",
        m_modifierName.c_str(), (m_isActive ? "is" : "not"), m_currentValue.AsFloat());
    return text;
}

} // namespace GameCore::Player
