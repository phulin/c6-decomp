#pragma once
#include "GameCore/Lua/IPlayerCulture.hpp"
#include "lua_State.hpp"
#include "GameCore/Player/Culture.hpp"
namespace GameCore::Lua {
inline void IPlayerCulture::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lIsDominantOver(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Culture::IsDominantOver);
}
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lGetNumPolicySlots(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::GetNumPolicySlots);
}
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lReset(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::Reset);
}
}
namespace GameCore::Lua {
inline const char * IPlayerCulture::GetTypeName() { return "PlayerCulture"; }
}
