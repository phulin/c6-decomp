#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Instance; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IUnit : public GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance> {
public:
    // XP2 declaration 0x2ce1050
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2ce2ee0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cb5600
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2ce1c70
    static int32 lGetID(lua_State * L);
    // XP2 declaration 0x2ce1ca0
    static int32 lGetX(lua_State * L);
    // XP2 declaration 0x2ce1cd0
    static int32 lGetY(lua_State * L);
    // XP2 declaration 0x2ce1d90
    static int32 lGetLocation(lua_State * L);
    // XP2 declaration 0x2ce1d00
    static int32 lGetType(lua_State * L);
    // XP2 declaration 0x2ce1d30
    static int32 lGetTypeHash(lua_State * L);
    // XP2 declaration 0x2ce1dc0
    static int32 lGetOwner(lua_State * L);
    // XP2 declaration 0x2ce1df0
    static int32 lGetOriginalOwner(lua_State * L);
    // XP2 declaration 0x2ce1e20
    static int32 lGetDamage(lua_State * L);
    // XP2 declaration 0x2ce1e50
    static int32 lChangeDamage(lua_State * L);
    // XP2 declaration 0x2ce1e90
    static int32 lSetDamage(lua_State * L);
    // XP2 declaration 0x2ce1ed0
    static int32 lGetMaxDamage(lua_State * L);
    // XP2 declaration 0x2ce1f00
    static int32 lGetMaxMoves(lua_State * L);
    // XP2 declaration 0x2ce1f30
    static int32 lGetComponentID(lua_State * L);
    // XP2 declaration 0x2ce1f70
    static int32 lGetExtraMoves(lua_State * L);
    // XP2 declaration 0x2ce1fb0
    static int32 lChangeExtraMoves(lua_State * L);
    // XP2 declaration 0x2ce2000
    static int32 lGetMovesRemaining(lua_State * L);
    // XP2 declaration 0x2ce2ef0
    static int32 lChangeMovesRemaining(lua_State * L);
    // XP2 declaration 0x2ce20b0
    static int32 lGetExperience(lua_State * L);
    // XP2 declaration 0x2ce2a70
    static int32 lGetGreatPerson(lua_State * L);
    // XP2 declaration 0x2ce2050
    static int32 lGetName(lua_State * L);
    // XP2 declaration 0x2ce2080
    static int32 lGetDomain(lua_State * L);
    // XP2 declaration 0x2ce20e0
    static int32 lSetFortifyTurns(lua_State * L);
    // XP2 declaration 0x2ce2120
    static int32 lGetFortifyTurns(lua_State * L);
    // XP2 declaration 0x2ce2150
    static int32 lGetUpgradeCost(lua_State * L);
    // XP2 declaration 0x2ce2190
    static int32 lIsGreatPerson(lua_State * L);
    // XP2 declaration 0x2ce21c0
    static int32 lIsDelayedDeath(lua_State * L);
    // XP2 declaration 0x2ce21f0
    static int32 lIsDead(lua_State * L);
    // XP2 declaration 0x2ce2220
    static int32 lIsReadyToAutomate(lua_State * L);
    // XP2 declaration 0x2ce2250
    static int32 lIsReadyToSelect(lua_State * L);
    // XP2 declaration 0x2ce2280
    static int32 lIsReadyToMove(lua_State * L);
    // XP2 declaration 0x2ce22b0
    static int32 lIsEmbarked(lua_State * L);
    // XP2 declaration 0x2ce22e0
    static int32 lIsHuman(lua_State * L);
    // XP2 declaration 0x2ce2310
    static int32 lHasPendingOperations(lua_State * L);
    // XP2 declaration 0x2ce2340
    static int32 lHasMovedIntoZOC(lua_State * L);
    // XP2 declaration 0x2ce2370
    static int32 lHasHiddenVisibility(lua_State * L);
    // XP2 declaration 0x2ce23a0
    static int32 lIgnoresZOC(lua_State * L);
    // XP2 declaration 0x2ce23d0
    static int32 lGetCombat(lua_State * L);
    // XP2 declaration 0x2ce2430
    static int32 lGetRangedCombat(lua_State * L);
    // XP2 declaration 0x2ce2460
    static int32 lGetBombardCombat(lua_State * L);
    // XP2 declaration 0x2ce2490
    static int32 lGetAntiAirCombat(lua_State * L);
    // XP2 declaration 0x2ce24c0
    static int32 lGetRange(lua_State * L);
    // XP2 declaration 0x2ce24f0
    static int32 lGetMovementMovesRemaining(lua_State * L);
    // XP2 declaration 0x2ce2540
    static int32 lGetFormationMovesRemaining(lua_State * L);
    // XP2 declaration 0x2ce2590
    static int32 lGetAttacksRemaining(lua_State * L);
    // XP2 declaration 0x2ce25c0
    static int32 lGetFormationMaxMoves(lua_State * L);
    // XP2 declaration 0x2ce25f0
    static int32 lGetBuildCharges(lua_State * L);
    // XP2 declaration 0x2ce2620
    static int32 lGetDisasterCharges(lua_State * L);
    // XP2 declaration 0x2ce2650
    static int32 lGetParkCharges(lua_State * L);
    // XP2 declaration 0x2ce2680
    static int32 lGetActionCharges(lua_State * L);
    // XP2 declaration 0x2ce2f00
    static int32 lSetActionCharges(lua_State * L);
    // XP2 declaration 0x2ce2f10
    static int32 lChangeActionCharges(lua_State * L);
    // XP2 declaration 0x2ce2f20
    static int32 lIsHero(lua_State * L);
    // XP2 declaration 0x2ce26b0
    static int32 lGetHeroClassType(lua_State * L);
    // XP2 declaration 0x2ce26f0
    static int32 lGetMilitaryFormation(lua_State * L);
    // XP2 declaration 0x2ce2720
    static int32 lSetMilitaryFormation(lua_State * L);
    // XP2 declaration 0x2ce2760
    static int32 lGetFormationClass(lua_State * L);
    // XP2 declaration 0x2ce2790
    static int32 lGetFormationUnitCount(lua_State * L);
    // XP2 declaration 0x2ce27c0
    static int32 lGetFormationID(lua_State * L);
    // XP2 declaration 0x2ce27f0
    static int32 lGetFormationUnits(lua_State * L);
    // XP2 declaration 0x2ce2910
    static int32 lGetFormationUnitIDs(lua_State * L);
    // XP2 declaration 0x2ce2a10
    static int32 lGetReligion(lua_State * L);
    // XP2 declaration 0x2ce2a40
    static int32 lGetAbility(lua_State * L);
    // XP2 declaration 0x2ce2aa0
    static int32 lGetProperty(lua_State * L);
    // XP2 declaration 0x2ce2ad0
    static int32 lGetProperties(lua_State * L);
    // XP2 declaration 0x2ce2b20
    static int32 lSetProperty(lua_State * L);
    // XP2 declaration 0x2ce2ba0
    static int32 lGetOperationType(lua_State * L);
    // XP2 declaration 0x2ce2c00
    static int32 lGetOperationParameter(lua_State * L);
    // XP2 declaration 0x2ce2d70
    static int32 lGetParentID(lua_State * L);
    // XP2 declaration 0x2ce2e00
    static int32 lGetChildIDs(lua_State * L);
};

} // namespace GameCore::Lua

#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
namespace GameCore::Lua {
inline int32 IUnit::lChangeActionCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::ChangeActionCharges);
}
}
namespace GameCore::Lua {
inline const char * IUnit::GetTypeName() { return "Unit"; }
}
namespace GameCore::Lua {
inline int32 IUnit::lChangeMovesRemaining(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::ChangeMovesRemaining);
}
}

namespace GameCore::Lua {

inline int32 IUnit::lIsHero(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Instance::IsHero);
}

inline int32 IUnit::lSetActionCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::SetActionCharges);
}

} // namespace GameCore::Lua
