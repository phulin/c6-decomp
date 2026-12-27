#pragma once
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/IBeliefInterface.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/ICombatResultsInterface.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IGovernorInterface.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/IPlotYieldsInterface.hpp"
#include "GameEffects/ITeamInterface.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "Types/guid_t.hpp"
namespace GameEffects {
inline ModifierObjectInterfaceTypeId IProposedCombatInterface::GetInterfaceTypeId() {
    static const ::Types::guid_t id = {0x270e5f73, 0xe94b, 0x4a0e, {0xba, 0x2e, 0x9c, 0x97, 0x52, 0x36, 0x8f, 0xb9}};
    return id;
}
}
