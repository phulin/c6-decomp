#include "GameCore/City/Combat.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.hpp"

// Linux XP2 RVA 0x2872100
int GameCore::City::Combat::GetHitPointsModifier() const {
    return m_iHitPointsModifier;
}

// Linux XP2 RVA 0x2921ab0
int GameCore::City::Combat::GetRangedStrikeStrengthModifier() const {
    return m_iRangedStrikeStrengthModifier;
}

// Linux XP2 RVA 0x2921ac0
bool GameCore::City::Combat::HasSiegeProtection() const {
    return m_bSiegeProtection;
}
