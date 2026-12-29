#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { class Religion; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IGameReligion : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion> {
public:
    // XP2 declaration 0x2cbec80
    static void Register(lua_State * L);
    // XP2 declaration 0x2cbed00
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cbecf0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cb55f0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cbef50
    static int32 lGetReligions(lua_State * L);
    // XP2 declaration 0x2cbf1e0
    static int32 lHasBeenFounded(lua_State * L);
    // XP2 declaration 0x2cbf1f0
    static int32 lHasBeliefEachType(lua_State * L);
    // XP2 declaration 0x2cbf200
    static int32 lIsInSomePantheon(lua_State * L);
    // XP2 declaration 0x2cbf210
    static int32 lIsInSomeReligion(lua_State * L);
    // XP2 declaration 0x2cbf220
    static int32 lIsNewTypeForReligion(lua_State * L);
    // XP2 declaration 0x2cbf230
    static int32 lIsTooManyForReligion(lua_State * L);
    // XP2 declaration 0x2cbf240
    static int32 lFoundPantheon(lua_State * L);
    // XP2 declaration 0x2cbf250
    static int32 lFoundReligion(lua_State * L);
    // XP2 declaration 0x2cbf260
    static int32 lAddBelief(lua_State * L);
    // XP2 declaration 0x2cbf270
    static int32 lAddBuilding(lua_State * L);
    // XP2 declaration 0x2cbf0e0
    static int32 lFoundPantheonHash(lua_State * L);
    // XP2 declaration 0x2cbf150
    static int32 lAddBeliefHash(lua_State * L);
};

} // namespace GameCore::Lua

namespace GameCore::Lua {
inline const char * IGameReligion::GetTypeName() { return "GameReligion"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundReligion.h"
namespace GameCore::Lua {
inline void IGameReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IGameReligion::lHasBeenFounded(lua_State * L) {
    return BasicLuaMethod(L, &Game::Religion::HasBeenFounded);
}
}
namespace GameCore::Lua {
inline int32 IGameReligion::lIsTooManyForReligion(lua_State * L) {
    return BasicLuaMethod(L, &Game::Religion::IsTooManyForReligion);
}
}
namespace GameCore::Lua {
inline int32 IGameReligion::lFoundPantheon(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Game::Religion::FoundPantheon);
}
}
namespace GameCore::Lua {
inline int32 IGameReligion::lHasBeliefEachType(lua_State* L) {
    return BasicLuaMethod(L, &Game::Religion::HasBeliefEachType);
}
}
namespace GameCore::Lua {
inline int32 IGameReligion::lIsInSomePantheon(lua_State* L) {
    return BasicLuaMethod(L, &Game::Religion::IsInSomePantheon);
}
}
namespace GameCore::Lua {
inline int32 IGameReligion::lIsInSomeReligion(lua_State* L) {
    return BasicLuaMethod(L, &Game::Religion::IsInSomeReligion);
}
}
namespace GameCore::Lua {
inline int32 IGameReligion::lIsNewTypeForReligion(lua_State* L) {
    return BasicLuaMethod(L, &Game::Religion::IsNewTypeForReligion);
}
}
namespace GameCore::Lua {
inline int32 IGameReligion::lFoundReligion(lua_State* L) {
    return BasicLuaMethod(L, &Game::Religion::FoundReligion);
}
}
namespace GameCore::Lua {
inline int32 IGameReligion::lAddBelief(lua_State* L) {
    return BasicLuaMethod(L, &Game::Religion::AddBelief);
}
}
namespace GameCore::Lua {
inline int32 IGameReligion::lAddBuilding(lua_State* L) {
    return BasicLuaMethod(L, &Game::Religion::AddBuilding);
}
}
