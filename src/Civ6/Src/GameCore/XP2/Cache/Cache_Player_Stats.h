#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Instance; }
namespace GameCore::Cache::PlayerStats::EventStream { class Entry; }
namespace GameCore::Player { class Stats; }
class TrackedValue;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerStats_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::Player {

class Stats {
    GameCore::Cache::Player::Instance * m_pkPlayer;
    GameCore::PlayerStats::Reflection::Variants1 m_Variants;
public:
    // XP2 declaration 0x27ea470
    Stats(GameCore::Cache::Player::Instance * pkPlayer);
    // XP2 declaration 0x27ea480
    ~Stats();
    // XP2 declaration 0x27ea490
    void Initialize(const GameCore::Player::Stats * pkStats, bool bInitializeChildObjects);
    // XP2 declaration 0x27ea510
    void Uninitialize();
    // XP2 declaration 0x27ea4a0
    void Update(const GameCore::Player::Stats * pkStats, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27ea620
    void Update(const GameCore::Cache::PlayerStats::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27ea630
    int GetNumTechsResearched() const;
    // XP2 declaration 0x27ea640
    int GetNumCivicsCompleted() const;
    // XP2 declaration 0x27ea650
    int GetMilitaryStrength() const;
    // XP2 declaration 0x27ea660
    int GetMilitaryStrengthWithoutTreasury() const;
    // XP2 declaration 0x27ea670
    bool GetHasRevivedPlayer(GameCore::PlayerTypes otherPlayer) const;
    // XP2 declaration 0x27ea6a0
    int GetNumProjectsAdvanced(GameCore::ProjectTypes eProject) const;
    // XP2 declaration 0x27ea6d0
    int GetNumCitiesFollowingReligion() const;
    // XP2 declaration 0x27ea6e0
    GameCore::FixedPoint GetTourism() const;
    // XP2 declaration 0x27ea700
    std::string GetTourismToolTip() const;
    // XP2 declaration 0x27ea720
    int GetNumBuildingsOfType(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x27ea750
    const TrackedValue & GetDiplomaticVictoryPoints() const;
    // XP2 declaration 0x27ea780
    GameCore::FixedPoint GetScienceVictoryPoints() const;
    // XP2 declaration 0x27ea7b0
    GameCore::FixedPoint GetScienceVictoryPointsPerTurn() const;
    // XP2 declaration 0x27ea7e0
    GameCore::FixedPoint GetScienceVictoryPointsTotalNeeded() const;
    // XP2 declaration 0x27ea520
    static void Fill(const GameCore::Player::Stats * pkStats, GameCore::PlayerStats::Reflection::Variants1 * pkBuffer);
};

} // namespace GameCore::Cache::Player
