#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICityCitizens.h"
namespace GameCore::Lua {
inline const char * ICityCitizens::GetTypeName() { return "CityCitizens"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
namespace GameCore::Lua {
inline void ICityCitizens::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 ICityCitizens::lIsYieldFavored(lua_State* L) {
    return BasicLuaMethod(L, &City::Citizens::IsYieldFavored);
}
}
namespace GameCore::Lua {
inline int32 ICityCitizens::lIsYieldDisfavored(lua_State* L) {
    return BasicLuaMethod(L, &City::Citizens::IsYieldDisfavored);
}
}
namespace GameCore::Lua {
inline int32 ICityCitizens::lSetFavoredYield(lua_State* L) {
    return BasicLuaMethod(L, &City::Citizens::SetFavoredYield);
}
}
namespace GameCore::Lua {
inline int32 ICityCitizens::lSetDisfavoredYield(lua_State* L) {
    return BasicLuaMethod(L, &City::Citizens::SetDisfavoredYield);
}
}
