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
#include "GameEffects/IUnitInterface.hpp"
#include "Types/guid_t.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x24d1530
ModifierObjectInterfaceTypeId IBeliefInterface::GetInterfaceTypeId() {
    return {0xdc58ee60, 0x2b48, 0x447d, {0xb9, 0xdf, 0xe6, 0x23, 0xa6, 0x7c, 0xa1, 0x69}};
}

// Linux XP2 RVA 0x24569c0
ModifierObjectInterfaceTypeId ICityInterface::GetInterfaceTypeId() {
    return {0xde7bb784, 0x1e7f, 0x4245, {0x95, 0xd5, 0x51, 0x72, 0x02, 0xf0, 0xcb, 0x64}};
}

// Linux XP2 RVA 0x245cd80
ModifierObjectInterfaceTypeId ICombatResultsInterface::GetInterfaceTypeId() {
    return {0x6258686f, 0x6965, 0x486d, {0x86, 0x55, 0xb2, 0x9c, 0xb7, 0x90, 0x63, 0x26}};
}

// Linux XP2 RVA 0x2459c00
ModifierObjectInterfaceTypeId IGameInterface::GetInterfaceTypeId() {
    return {0x8c5f89f4, 0x5cf8, 0x4ded, {0xa5, 0xc4, 0xdc, 0xbc, 0x1c, 0x2f, 0x51, 0x4b}};
}

// Linux XP2 RVA 0x2583550
ModifierObjectInterfaceTypeId IGovernorInterface::GetInterfaceTypeId() {
    return {0xc58ed836, 0x370a, 0x4e08, {0x8a, 0x5b, 0x03, 0x23, 0xb6, 0x31, 0xb4, 0xb6}};
}

// Linux XP2 RVA 0x2456a00
ModifierObjectInterfaceTypeId IPlayerInterface::GetInterfaceTypeId() {
    return {0x3bca4c49, 0xf422, 0x44ae, {0x8a, 0x10, 0x85, 0x7b, 0x3e, 0xce, 0xfd, 0x3a}};
}

// Linux XP2 RVA 0x24652c0
ModifierObjectInterfaceTypeId IPlotInterface::GetInterfaceTypeId() {
    return {0xb653a88b, 0x121d, 0x43af, {0x89, 0x17, 0x2e, 0xad, 0xa2, 0xd3, 0x9f, 0x84}};
}

// Linux XP2 RVA 0x2459c20
ModifierObjectInterfaceTypeId IPlotYieldsInterface::GetInterfaceTypeId() {
    return {0x0f636a11, 0xf075, 0x48f6, {0x8b, 0x64, 0x54, 0xce, 0x81, 0x10, 0x91, 0x9c}};
}

// Linux XP2 RVA 0x2462910
ModifierObjectInterfaceTypeId IProposedCombatInterface::GetInterfaceTypeId() {
    return {0x270e5f73, 0xe94b, 0x4a0e, {0xba, 0x2e, 0x9c, 0x97, 0x52, 0x36, 0x8f, 0xb9}};
}

// Linux XP2 RVA 0x245d690
ModifierObjectInterfaceTypeId ITeamInterface::GetInterfaceTypeId() {
    return {0x211ebd46, 0x7dba, 0x4f44, {0x83, 0xd8, 0x2c, 0xe4, 0xc7, 0x00, 0xd5, 0x69}};
}

// Linux XP2 RVA 0x2456a20
ModifierObjectInterfaceTypeId IUnitInterface::GetInterfaceTypeId() {
    return {0xb3df7354, 0x0054, 0x4fa5, {0x94, 0x23, 0x32, 0x4c, 0x77, 0x04, 0xda, 0x9f}};
}

} // namespace GameEffects
