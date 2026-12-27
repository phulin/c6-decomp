#pragma once
#include "GameEffects/ITeamInterface.hpp"
#include "GameEffects/IBeliefInterface.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/ICombatResultsInterface.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IGovernorInterface.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/IPlotYieldsInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "Types/guid_t.hpp"
namespace GameEffects {
inline ModifierObjectInterfaceTypeId ITeamInterface::GetInterfaceTypeId() {
    static const ::Types::guid_t id = {0x211ebd46, 0x7dba, 0x4f44, {0x83, 0xd8, 0x2c, 0xe4, 0xc7, 0x00, 0xd5, 0x69}};
    return id;
}
}
