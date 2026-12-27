#pragma once
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/IBeliefInterface.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/ICombatResultsInterface.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IGovernorInterface.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IPlotYieldsInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/ITeamInterface.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "Types/guid_t.hpp"
namespace GameEffects {
inline ModifierObjectInterfaceTypeId IPlotInterface::GetInterfaceTypeId() {
    static const ::Types::guid_t id = {0xb653a88b, 0x121d, 0x43af, {0x89, 0x17, 0x2e, 0xad, 0xa2, 0xd3, 0x9f, 0x84}};
    return id;
}
}
