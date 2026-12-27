#pragma once
#include "GameEffects/ICombatResultsInterface.hpp"
#include "GameEffects/IBeliefInterface.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IGovernorInterface.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/IPlotYieldsInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/ITeamInterface.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "Types/guid_t.hpp"
namespace GameEffects {
inline ModifierObjectInterfaceTypeId ICombatResultsInterface::GetInterfaceTypeId() {
    static const ::Types::guid_t id = {0x6258686f, 0x6965, 0x486d, {0x86, 0x55, 0xb2, 0x9c, 0xb7, 0x90, 0x63, 0x26}};
    return id;
}
}
