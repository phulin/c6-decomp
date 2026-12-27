#pragma once
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IBeliefInterface.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/ICombatResultsInterface.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IGovernorInterface.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/IPlotYieldsInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/ITeamInterface.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "Types/guid_t.hpp"
namespace GameEffects {
inline ModifierObjectInterfaceTypeId IPlayerInterface::GetInterfaceTypeId() {
    static const ::Types::guid_t id = {0x3bca4c49, 0xf422, 0x44ae, {0x8a, 0x10, 0x85, 0x7b, 0x3e, 0xce, 0xfd, 0x3a}};
    return id;
}
}
