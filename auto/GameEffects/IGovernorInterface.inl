#pragma once
#include "GameEffects/IGovernorInterface.hpp"
#include "GameEffects/IBeliefInterface.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/ICombatResultsInterface.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/IPlotYieldsInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/ITeamInterface.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "Types/guid_t.hpp"
namespace GameEffects {
inline ModifierObjectInterfaceTypeId IGovernorInterface::GetInterfaceTypeId() {
    static const ::Types::guid_t id = {0xc58ed836, 0x370a, 0x4e08, {0x8a, 0x5b, 0x03, 0x23, 0xb6, 0x31, 0xb4, 0xb6}};
    return id;
}
}
