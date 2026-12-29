#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.parts/UnitPathCacheData.hpp"
inline GameCore::PlayerTypes GameCore::Formation::UnitPathCacheData::GetOwner() const { return m_ePlayerID; }
inline bool GameCore::Formation::UnitPathCacheData::IncludesNavalUnit() const { return m_bIncludesNavalUnit; }
inline bool GameCore::Formation::UnitPathCacheData::IncludesLandUnit() const { return m_bIncludesLandUnit; }
inline bool GameCore::Formation::UnitPathCacheData::IncludesAirUnit() const { return m_bIncludesAirUnit; }
inline bool GameCore::Formation::UnitPathCacheData::IncludesHoverUnit() const { return m_bIncludesHoverUnit; }
inline int GameCore::Formation::UnitPathCacheData::GetMaxMoves() const { return m_iMaxMoves; }
inline bool GameCore::Formation::UnitPathCacheData::IsEmbarked() const { return m_bIsEmbarked; }
inline bool GameCore::Formation::UnitPathCacheData::IsHuman() const { return m_bIsHuman; }
inline bool GameCore::Formation::UnitPathCacheData::IsAutomated() const { return m_bIsAutomated; }
inline bool GameCore::Formation::UnitPathCacheData::CanAttack() const { return m_bCanAttack; }
inline bool GameCore::Formation::UnitPathCacheData::IgnoresZOC() const { return m_bIgnoresZOC; }
inline GameCore::ReligionTypes GameCore::Formation::UnitPathCacheData::GetReligion() const { return m_eReligion; }
inline int GameCore::Formation::UnitPathCacheData::GetBarbarianTribeIndex() const { return m_iBarbarianTribeIndex; }
inline GameCore::DomainTypes GameCore::Formation::UnitPathCacheData::GetDomainType() const { return m_eDomainType; }
inline int GameCore::Formation::UnitPathCacheData::GetLastMovementTurns() const { return m_iLastMovementTurns; }
inline const GameCore::Map::Plot::Instance * GameCore::Formation::UnitPathCacheData::GetFinalDestination() { return m_pkFinalDestination; }
inline GameCore::FixedPoint GameCore::Formation::UnitPathCacheData::GetLastMovementRemaining() const {
    return m_xLastMovementRemaining;
}
inline GameCore::FixedPoint GameCore::Formation::UnitPathCacheData::GetLastMovementExitCost() const {
    return m_xLastMovementExitCost;
}
inline const GameCore::Map::Player::Visibility::Instance &
GameCore::Formation::UnitPathCacheData::GetPlayerVisibility() const {
    return *m_pkPlayerVisibility;
}
inline GameCore::FixedPoint GameCore::Formation::UnitPathCacheData::GetStartingMovementRemaining() const {
    return m_xStartingMovementRemaining;
}
inline int GameCore::Formation::UnitPathCacheData::GetBaseMoves(GameCore::DomainTypes eDomain) const {
    return m_aBaseMoves[static_cast<int>(eDomain)];
}
inline GameCore::FixedPoint GameCore::Formation::UnitPathCacheData::GetLastMovementCost() const {
    return m_xLastMovementCost;
}
