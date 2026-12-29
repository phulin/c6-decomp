#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Player::Visibility { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Pathfinder { class WorkingNode; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Formation {

struct UnitPathCacheData {
    int m_aBaseMoves[5];
    int m_iMaxMoves;
    GameCore::PlayerTypes m_ePlayerID;
    uint m_uiModifiers;
    GameCore::DomainTypes m_eDomainType;
    uint m_uiLayerID;
    const GameCore::Map::Player::Visibility::Instance * m_pkPlayerVisibility;
    uint m_uiUnitPlotLimit;
    GameCore::PlotCoord m_kStartLocation;
    GameCore::FixedPoint m_xStartingMovementRemaining;
    GameCore::Pathfinder::WorkingNode * m_pkLastCostSource;
    GameCore::Pathfinder::WorkingNode * m_pkLastCostDest;
    GameCore::FixedPoint m_xLastMovementCost;
    GameCore::FixedPoint m_xLastMovementRemaining;
    GameCore::FixedPoint m_xLastMovementExitCost;
    int m_iLastMovementTurns;
    const GameCore::Map::Plot::Instance * m_pkFinalDestination;
    GameCore::ReligionTypes m_eReligion;
    int m_iBarbarianTribeIndex;
    bool m_bIgnoresZOC;
    bool m_bIncludesNavalUnit;
    bool m_bIncludesLandUnit;
    bool m_bIncludesAirUnit;
    bool m_bIncludesHoverUnit;
    bool m_bIsEmbarked;
    bool m_bIsHuman;
    bool m_bIsAutomated;
    bool m_bCanAttack;
    // XP2 declaration 0x294acf0
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x294ade0
    bool IncludesNavalUnit() const;
    // XP2 declaration 0x294ad00
    bool IncludesLandUnit() const;
    // XP2 declaration 0x294af10
    bool IncludesAirUnit() const;
    // XP2 declaration 0x294af20
    bool IncludesHoverUnit() const;
    // XP2 declaration 0x294acb0
    int GetBaseMoves(GameCore::DomainTypes eDomain) const;
    // XP2 declaration 0x294acc0
    int GetMaxMoves() const;
    // XP2 declaration 0x294af00
    bool IsEmbarked() const;
    // XP2 declaration 0x294ad10
    bool IsHuman() const;
    // XP2 declaration 0x294ad20
    bool IsAutomated() const;
    // XP2 declaration 0x294adc0
    bool CanAttack() const;
    uint GetUnitPlotLimit() const;
    // XP2 declaration 0x294af50
    bool IgnoresZOC() const;
    // XP2 declaration 0x294af60
    GameCore::ReligionTypes GetReligion() const;
    const GameCore::PlotCoord & GetStartLocation() const;
    // XP2 declaration 0x294adf0
    int GetBarbarianTribeIndex() const;
    // XP2 declaration 0x294adb0
    GameCore::DomainTypes GetDomainType() const;
    // XP2 declaration 0x294ac40
    const GameCore::Map::Player::Visibility::Instance & GetPlayerVisibility() const;
    // XP2 declaration 0x294ac80
    GameCore::FixedPoint GetStartingMovementRemaining() const;
    // XP2 declaration 0x294acd0
    GameCore::FixedPoint GetLastMovementCost() const;
    // XP2 declaration 0x294a990
    GameCore::FixedPoint GetLastMovementRemaining() const;
    // XP2 declaration 0x294a9b0
    GameCore::FixedPoint GetLastMovementExitCost() const;
    // XP2 declaration 0x294a980
    int GetLastMovementTurns() const;
    // XP2 declaration 0x294aca0
    const GameCore::Map::Plot::Instance * GetFinalDestination();
};

} // namespace GameCore::Formation
