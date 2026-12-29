#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICityReligion.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
namespace GameCore::Lua {
inline void ICityReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 ICityReligion::lGetMajorityReligion(lua_State* L) {
    return BasicLuaMethod(L, &City::Religion::GetMajorityReligion);
}
}
namespace GameCore::Lua {
inline int32 ICityReligion::lGetActivePantheon(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Religion::GetActivePantheon);
}
}
