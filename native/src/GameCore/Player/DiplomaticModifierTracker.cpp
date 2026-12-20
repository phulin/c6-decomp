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
