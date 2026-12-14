#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Barbarian {

class Instance {
public:
    class ClanPlayerStats;
    // XP2 declaration 0x2825470
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    // XP2 declaration 0x2827590
    void AdjustForceNeeded(unsigned int & numMelee, unsigned int & numRanged, unsigned int & numSiege, unsigned int & numSupport, GameCore::HandicapTypes handicap, bool raidingForce) const;
    // XP2 declaration 0x28276a0
    const GameCore::Definition::BarbarianAttackForce * GetAttackForceForTribe(GameCore::HandicapTypes targetHandicap, bool raidingForce) const;
public:
    // XP2 declaration 0x2827970
    const GameCore::City::Instance * GetNearestPlayerCity(int iMaxDistance, GameCore::PlayerTypes eOwner) const;
    // XP2 declaration 0x2838390
    ~Instance();
private:
    GameCore::Player::Instance * m_player;  // 0x0
    GameCore::BarbarianNameTypes m_tribeName;  // 0x8
    int m_tribeIndex;  // 0xc
    GameCore::PlotCoord m_campLocation;  // 0x10
    bool m_living;  // 0x18
    GameCore::PlayerTypes m_rampageTarget;  // 0x1c
    int m_boldness;  // 0x20
    int m_maxNumScouts;  // 0x24
    int m_curNumScouts;  // 0x28
    int m_turnsSinceScoutDeath;  // 0x2c
    int m_maxStandardMilitaryUnits;  // 0x30
    int m_numStandardMilitaryUnits;  // 0x34
    GameCore::IDType m_scoutingBehaviorTree;  // 0x38
    GameCore::IDType m_raidingBehaviorTree;  // 0x3c
    GameCore::IDType m_cityAttackBehaviorTree;  // 0x40
    xp2::Type<"Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1, 0> >"> m_scoutedCities;  // 0x48
    xp2::Type<"Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1, 0> >"> m_raidedCities;  // 0x60
    int m_raidingScore;  // 0x78
    int m_turnsInEnemyTerritory;  // 0x7c
    int m_turnsSinceLastWarriorSpawn;  // 0x80
    int m_percentRangedUnits;  // 0x84
    int m_turnsBetweenWarriorSpawn;  // 0x88
    xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> m_neededUnitTags;  // 0x90
    int m_requiredMeleeSpawn;  // 0xa8
    int m_requiredRangedSpawn;  // 0xac
    int m_requiredSiegeSpawn;  // 0xb0
    int m_requiredSupportSpawn;  // 0xb4
    xp2::Type<"Data::TypedVariantMap"> m_kProperties;  // 0xb8
    xp2::Type<"eastl::vector<GameCore::TechTypes, eastl::allocator>"> m_clanTechs;  // 0x110
    int m_iTechStealTurnsCooldown;  // 0x130
    int m_iConversionPoints;  // 0x134
    xp2::Type<"eastl::vector<int, eastl::allocator>"> m_aPlayerBribeTurnsRemaining;  // 0x138
    xp2::Type<"GameCore::Barbarian::Instance::ClanPlayerStatArray"> m_aClanPlayerStats;  // 0x158
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>"> m_aInciteTargets;  // 0x178
    int m_iLocalFoodYield;  // 0x1a8
};

class Instance::ClanPlayerStats {
public:
    // XP2 declaration 0x2829cf0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x282a970
    ~ClanPlayerStats();
    // XP2 declaration 0x282a9f0
    Instance::ClanPlayerStats & operator=(const Instance::ClanPlayerStats &);
    // XP2 declaration 0x282ad90
    ClanPlayerStats(const Instance::ClanPlayerStats &);
    // XP2 declaration 0x282b140
    ClanPlayerStats(Instance::ClanPlayerStats &&);
    // XP2 declaration 0x282b510
    Instance::ClanPlayerStats & operator=(Instance::ClanPlayerStats &&);
private:
    int m_iRaidCount;  // 0x0
    int m_iHireCount;  // 0x4
    int m_iBribeCount;  // 0x8
    int m_iInciteCount;  // 0xc
    int m_iRansomCount;  // 0x10
    int m_iLastTurnRaided;  // 0x14
    int m_iLastTurnHired;  // 0x18
    int m_iLastTurnBribed;  // 0x1c
    int m_iLastTurnIncited;  // 0x20
    int m_iLastTurnRansomed;  // 0x24
    xp2::Type<"eastl::vector<GameCore::UnitTypes, eastl::allocator>"> m_aUnitTypesHired;  // 0x28
};

} // namespace xp2::GameCore::Barbarian
