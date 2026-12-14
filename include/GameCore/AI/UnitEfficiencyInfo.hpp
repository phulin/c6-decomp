#pragma once

#include "xp2/types.hpp"
#include "c6/fixed_point.hpp"
#include <vector>

namespace GameCore::AI {

class UnitEfficiencyInfo {
public:
    ~UnitEfficiencyInfo();
    UnitEfficiencyInfo(GameCore::AI::UnitEfficiencyInfo &&);
    UnitEfficiencyInfo();
    UnitEfficiencyInfo(const GameCore::AI::UnitEfficiencyInfo &);
    GameCore::AI::UnitEfficiencyInfo & operator=(GameCore::AI::UnitEfficiencyInfo &&);
    GameCore::AI::UnitEfficiencyInfo & operator=(const GameCore::AI::UnitEfficiencyInfo &);
    GameCore::UnitTypes UnitType;  // 0x0
    int MaxDamage;  // 0x4
    bool IsObsolete;  // 0x8
    bool IsRanged;  // 0x9
    bool IsNaval;  // 0xa
    bool HasZoneOfControl;  // 0xb
    bool CivUnique;  // 0xc
    bool ExcludeFromEfficiencyCalculation;  // 0xd
    bool CanBuild;  // 0xe
    int Speed;  // 0x10
    int Range;  // 0x14
    int MainCombatStrength;  // 0x18
    int Defense;  // 0x1c
    int NumInUse;  // 0x20
    GameCore::ResourceTypes MaintenainceResource;  // 0x24
    int NumResourceNeeded;  // 0x28
    c6::FixedPointT<8> EfficiencyAgainstAllEnemies;  // 0x2c
    c6::FixedPointT<8> EfficiencyAgainstEveryone;  // 0x30
    std::vector<c6::FixedPointT<8>> EfficiencyAgainstPlayer;  // 0x38
    c6::FixedPointT<8> RawEfficiency;  // 0x160
};

} // namespace GameCore::AI
