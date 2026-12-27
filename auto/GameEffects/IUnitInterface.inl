#pragma once
#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/IBeliefInterface.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/ICombatResultsInterface.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IGovernorInterface.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/IPlotYieldsInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/ITeamInterface.hpp"
#include "Types/guid_t.hpp"
namespace GameEffects {
inline ModifierObjectInterfaceTypeId IUnitInterface::GetInterfaceTypeId() {
    static const ::Types::guid_t id = {0xb3df7354, 0x0054, 0x4fa5, {0x94, 0x23, 0x32, 0x4c, 0x77, 0x04, 0xda, 0x9f}};
    return id;
}
}
