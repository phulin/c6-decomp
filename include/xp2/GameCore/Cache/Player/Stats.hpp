#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Player {

class Stats {
public:
    // XP2 declaration 0x27ea470
    Stats(GameCore::Cache::Player::Instance * pkPlayer);
    // XP2 declaration 0x27ea480
    ~Stats();
    // XP2 declaration 0x27ea490
    void Initialize(const GameCore::Player::Stats * pkStats, bool bInitializeChildObjects);
    // XP2 declaration 0x27ea4a0
    void Update(const GameCore::Player::Stats * pkStats, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27ea510
    void Uninitialize();
    // XP2 declaration 0x27ea520
    static void Fill(const GameCore::Player::Stats * pkStats, GameCore::PlayerStats::Reflection::Variants1 * pkBuffer);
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
    // DWARF: std::__1::string GetTourismToolTip() const;
    xp2::Type<"std::__1::string"> GetTourismToolTip() const;
    // XP2 declaration 0x27ea720
    int GetNumBuildingsOfType(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x27ea750
    // DWARF: const TrackedValue & GetDiplomaticVictoryPoints() const;
    const xp2::Type<"TrackedValue"> & GetDiplomaticVictoryPoints() const;
    // XP2 declaration 0x27ea780
    GameCore::FixedPoint GetScienceVictoryPoints() const;
    // XP2 declaration 0x27ea7b0
    GameCore::FixedPoint GetScienceVictoryPointsPerTurn() const;
    // XP2 declaration 0x27ea7e0
    GameCore::FixedPoint GetScienceVictoryPointsTotalNeeded() const;
private:
    GameCore::Cache::Player::Instance * m_pkPlayer;  // 0x0
    xp2::Type<"GameCore::PlayerStats::Reflection::Variants1"> m_Variants;  // 0x8
};

} // namespace xp2::GameCore::Cache::Player
