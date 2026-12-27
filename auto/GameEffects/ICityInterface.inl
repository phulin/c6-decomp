#pragma once
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IBeliefInterface.hpp"
#include "GameEffects/ICombatResultsInterface.hpp"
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
inline ModifierObjectInterfaceTypeId ICityInterface::GetInterfaceTypeId() {
    static const ::Types::guid_t id = {0xde7bb784, 0x1e7f, 0x4245, {0x95, 0xd5, 0x51, 0x72, 0x02, 0xf0, 0xcb, 0x64}};
    return id;
}
}
