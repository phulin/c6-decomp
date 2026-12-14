#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class UnitEfficiencyInfo {
public:
    // XP2 declaration 0x1ff8680
    ~UnitEfficiencyInfo();
    // XP2 declaration 0x1ffb0c0
    UnitEfficiencyInfo(GameCore::AI::UnitEfficiencyInfo &&);
    // XP2 declaration 0x1ffb550
    UnitEfficiencyInfo();
    // XP2 declaration 0x2134660
    UnitEfficiencyInfo(const GameCore::AI::UnitEfficiencyInfo &);
    // XP2 declaration 0x21c2090
    GameCore::AI::UnitEfficiencyInfo & operator=(GameCore::AI::UnitEfficiencyInfo &&);
    // XP2 declaration 0x21c2b10
    GameCore::AI::UnitEfficiencyInfo & operator=(const GameCore::AI::UnitEfficiencyInfo &);
private:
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
    GameCore::FixedPoint EfficiencyAgainstAllEnemies;  // 0x2c
    GameCore::FixedPoint EfficiencyAgainstEveryone;  // 0x30
    xp2::Type<"Types::InlineVector<GameCore::FixedPoint, MAX_PLAYERS>"> EfficiencyAgainstPlayer;  // 0x38
    GameCore::FixedPoint RawEfficiency;  // 0x160
};

} // namespace xp2::GameCore::AI
