#pragma once
#include "GameCore/Lua/ICityCitizens.hpp"
namespace GameCore::Lua {
inline const char * ICityCitizens::GetTypeName() { return "CityCitizens"; }
}
#include "lua_State.hpp"
#include "GameCore/City/Citizens.hpp"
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
