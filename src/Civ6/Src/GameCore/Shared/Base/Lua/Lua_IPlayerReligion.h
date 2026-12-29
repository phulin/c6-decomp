#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Religion; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IPlayerReligion : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion> {
public:
    // XP2 declaration 0x2cdbca0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cdbf10
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cd6280
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cdbf20
    static int32 lGetFaithYield(lua_State * L);
    // XP2 declaration 0x2cdbf30
    static int32 lGetFaithBalance(lua_State * L);
    // XP2 declaration 0x2cdbf40
    static int32 lSetFaithBalance(lua_State * L);
    // XP2 declaration 0x2cdbf50
    static int32 lChangeFaithBalance(lua_State * L);
    // XP2 declaration 0x2cdbf60
    static int32 lHasLaunchedInquisition(lua_State * L);
    // XP2 declaration 0x2cdbf70
    static int32 lGetPantheon(lua_State * L);
    // XP2 declaration 0x2cdbf80
    static int32 lCanCreatePantheon(lua_State * L);
    // XP2 declaration 0x2cdbf90
    static int32 lGetReligionInMajorityOfCities(lua_State * L);
    // XP2 declaration 0x2cdbfa0
    static int32 lGetReligionTypeCreated(lua_State * L);
    // XP2 declaration 0x2cdbe90
    static int32 lSetHolyCity(lua_State * L);
    // XP2 declaration 0x2cdbed0
    static int32 lChangeNumBeliefsEarned(lua_State * L);
};

} // namespace GameCore::Lua

namespace GameCore::Lua {
inline const char * IPlayerReligion::GetTypeName() { return "PlayerReligion"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
namespace GameCore::Lua {
inline void IPlayerReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IPlayerReligion::lHasLaunchedInquisition(lua_State * L) {
    return BasicLuaMethod(L, &Player::Religion::HasLaunchedInquisition);
}
}
namespace GameCore::Lua {
inline int32 IPlayerReligion::lGetFaithYield(lua_State* L) {
    return BasicLuaMethod(L, &Player::Religion::GetFaithYield);
}
}
namespace GameCore::Lua {
inline int32 IPlayerReligion::lGetFaithBalance(lua_State* L) {
    return BasicLuaMethod(L, &Player::Religion::GetFaithBalance);
}
}
namespace GameCore::Lua {
inline int32 IPlayerReligion::lSetFaithBalance(lua_State* L) {
    return BasicLuaMethod(L, &Player::Religion::SetFaithBalance);
}
}
namespace GameCore::Lua {
inline int32 IPlayerReligion::lChangeFaithBalance(lua_State* L) {
    return BasicLuaMethod(L, &Player::Religion::ChangeFaithBalance);
}
}
namespace GameCore::Lua {
inline int32 IPlayerReligion::lGetPantheon(lua_State* L) {
    return BasicLuaMethod(L, &Player::Religion::GetPantheon);
}
}
namespace GameCore::Lua {
inline int32 IPlayerReligion::lCanCreatePantheon(lua_State* L) {
    return BasicLuaMethod(L, &Player::Religion::CanCreatePantheon);
}
}
namespace GameCore::Lua {
inline int32 IPlayerReligion::lGetReligionInMajorityOfCities(lua_State* L) {
    return BasicLuaMethod(L, &Player::Religion::GetReligionInMajorityOfCities);
}
}
namespace GameCore::Lua {
inline int32 IPlayerReligion::lGetReligionTypeCreated(lua_State* L) {
    return BasicLuaMethod(L, &Player::Religion::GetReligionTypeCreated);
}
}
