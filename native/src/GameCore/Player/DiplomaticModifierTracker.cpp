#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/DiplomacyBlackboard.hpp"
#include "GameCore/Random.hpp"
#include "GameCore/Player/DiplomaticModifierTracker.hpp"
#include "AutoVariableString.hpp"

// Linux XP2 RVA 0x2adccc0
bool GameCore::Player::DiplomaticModifierTracker::IsActive() const {
    return m_isActive;
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2adaef0
DiplomaticModifierTracker::DiplomaticModifierTracker() = default;

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x20a0960
GameCore::FixedPoint DiplomaticModifierTracker::Value() const {
    return m_currentValue;
}

// Linux XP2 RVA 0x2adcce0
const ::String::Basic & DiplomaticModifierTracker::GetName() const {
    return m_modifierName;
}

// Linux XP2 RVA 0x2adcd70
GameCore::DiplomaticVisibilityTypes DiplomaticModifierTracker::Visibility() const {
    return m_visibility;
}

} // namespace GameCore::Player
