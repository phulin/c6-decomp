#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameCore/UnitTypes.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI {

struct UnitEfficiencyInfo {
    GameCore::UnitTypes UnitType;
    int MaxDamage;
    bool IsObsolete;
    bool IsRanged;
    bool IsNaval;
    bool HasZoneOfControl;
    bool CivUnique;
    bool ExcludeFromEfficiencyCalculation;
    bool CanBuild;
    int Speed;
    int Range;
    int MainCombatStrength;
    int Defense;
    int NumInUse;
    GameCore::ResourceTypes MaintenainceResource;
    int NumResourceNeeded;
    GameCore::FixedPoint EfficiencyAgainstAllEnemies;
    GameCore::FixedPoint EfficiencyAgainstEveryone;
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::DefaultInline<FixedPointT<8>, 64, 1, 0> > EfficiencyAgainstPlayer;
    GameCore::FixedPoint RawEfficiency;
    // XP2 declaration 0x1ffb550
    UnitEfficiencyInfo();
};

} // namespace GameCore::AI
