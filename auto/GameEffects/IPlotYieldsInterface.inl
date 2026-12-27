#pragma once
#include "GameEffects/IPlotYieldsInterface.hpp"
#include "GameEffects/IBeliefInterface.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/ICombatResultsInterface.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IGovernorInterface.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/ITeamInterface.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "Types/guid_t.hpp"
namespace GameEffects {
inline ModifierObjectInterfaceTypeId IPlotYieldsInterface::GetInterfaceTypeId() {
    static const ::Types::guid_t id = {0x0f636a11, 0xf075, 0x48f6, {0x8b, 0x64, 0x54, 0xce, 0x81, 0x10, 0x91, 0x9c}};
    return id;
}
}
