#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
namespace GameCore::AI {
inline UnitProduction::const_iterator UnitProduction::begin() const {
    return m_offenseUnits.begin();
}
}
namespace GameCore::AI {
inline UnitProduction::const_iterator UnitProduction::end() const {
    return m_offenseUnits.end();
}
}
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
inline void GameCore::AI::UnitProduction::Init(int numFlavors) {
}
namespace GameCore::AI {
inline bool UnitProduction::OffenseSortAgainst(const GameCore::AI::UnitEfficiencyInfo& a,
                                         const GameCore::AI::UnitEfficiencyInfo& b,
                                         GameCore::PlayerTypes enemy) {
    if (a.CanBuild != b.CanBuild) return a.CanBuild;
    if (int(enemy) != -1 &&
        a.EfficiencyAgainstPlayer[std::size_t(int(enemy))] !=
            b.EfficiencyAgainstPlayer[std::size_t(int(enemy))])
        return a.EfficiencyAgainstPlayer[std::size_t(int(enemy))] >
            b.EfficiencyAgainstPlayer[std::size_t(int(enemy))];
    if (a.EfficiencyAgainstAllEnemies != b.EfficiencyAgainstAllEnemies)
        return a.EfficiencyAgainstAllEnemies > b.EfficiencyAgainstAllEnemies;
    if (a.EfficiencyAgainstEveryone != b.EfficiencyAgainstEveryone)
        return a.EfficiencyAgainstEveryone > b.EfficiencyAgainstEveryone;
    return a.MainCombatStrength > b.MainCombatStrength;
}
}
