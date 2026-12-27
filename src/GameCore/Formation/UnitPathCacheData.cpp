#include "FixedPointT.inl"
#include "GameCore/Formation/UnitPathCacheData.hpp"

// Linux XP2 RVA 0x294acf0
GameCore::PlayerTypes GameCore::Formation::UnitPathCacheData::GetOwner() const { return m_ePlayerID; }

// Linux XP2 RVA 0x294ade0
bool GameCore::Formation::UnitPathCacheData::IncludesNavalUnit() const { return m_bIncludesNavalUnit; }

// Linux XP2 RVA 0x294ad00
bool GameCore::Formation::UnitPathCacheData::IncludesLandUnit() const { return m_bIncludesLandUnit; }

// Linux XP2 RVA 0x294af10
bool GameCore::Formation::UnitPathCacheData::IncludesAirUnit() const { return m_bIncludesAirUnit; }

// Linux XP2 RVA 0x294af20
bool GameCore::Formation::UnitPathCacheData::IncludesHoverUnit() const { return m_bIncludesHoverUnit; }

// Linux XP2 RVA 0x294acc0
int GameCore::Formation::UnitPathCacheData::GetMaxMoves() const { return m_iMaxMoves; }

// Linux XP2 RVA 0x294af00
bool GameCore::Formation::UnitPathCacheData::IsEmbarked() const { return m_bIsEmbarked; }

// Linux XP2 RVA 0x294ad10
bool GameCore::Formation::UnitPathCacheData::IsHuman() const { return m_bIsHuman; }

// Linux XP2 RVA 0x294ad20
bool GameCore::Formation::UnitPathCacheData::IsAutomated() const { return m_bIsAutomated; }

// Linux XP2 RVA 0x294adc0
bool GameCore::Formation::UnitPathCacheData::CanAttack() const { return m_bCanAttack; }

// Linux XP2 RVA 0x294af50
bool GameCore::Formation::UnitPathCacheData::IgnoresZOC() const { return m_bIgnoresZOC; }

// Linux XP2 RVA 0x294af60
GameCore::ReligionTypes GameCore::Formation::UnitPathCacheData::GetReligion() const { return m_eReligion; }

// Linux XP2 RVA 0x294adf0
int GameCore::Formation::UnitPathCacheData::GetBarbarianTribeIndex() const { return m_iBarbarianTribeIndex; }

// Linux XP2 RVA 0x294adb0
GameCore::DomainTypes GameCore::Formation::UnitPathCacheData::GetDomainType() const { return m_eDomainType; }

// Linux XP2 RVA 0x294a980
int GameCore::Formation::UnitPathCacheData::GetLastMovementTurns() const { return m_iLastMovementTurns; }

// Linux XP2 RVA 0x294aca0
const GameCore::Map::Plot::Instance * GameCore::Formation::UnitPathCacheData::GetFinalDestination() { return m_pkFinalDestination; }

// Linux XP2 RVA 0x294a990
GameCore::FixedPoint GameCore::Formation::UnitPathCacheData::GetLastMovementRemaining() const {
    return m_xLastMovementRemaining;
}

// Linux XP2 RVA 0x294a9b0
GameCore::FixedPoint GameCore::Formation::UnitPathCacheData::GetLastMovementExitCost() const {
    return m_xLastMovementExitCost;
}

// Linux XP2 RVA 0x294ac40
const GameCore::Map::Player::Visibility::Instance &
GameCore::Formation::UnitPathCacheData::GetPlayerVisibility() const {
    return *m_pkPlayerVisibility;
}

// Linux XP2 RVA 0x294ac80
GameCore::FixedPoint GameCore::Formation::UnitPathCacheData::GetStartingMovementRemaining() const {
    return m_xStartingMovementRemaining;
}

// Linux XP2 RVA 0x294acb0
int GameCore::Formation::UnitPathCacheData::GetBaseMoves(GameCore::DomainTypes eDomain) const {
    return m_aBaseMoves[static_cast<int>(eDomain)];
}

// Linux XP2 RVA 0x294acd0
GameCore::FixedPoint GameCore::Formation::UnitPathCacheData::GetLastMovementCost() const {
    return m_xLastMovementCost;
}
