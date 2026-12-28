#pragma once
#include "GameCore/Lua/IAiDiplomacy.hpp"
#include "lua_State.hpp"
#include "GameCore/AI/Diplomatic.hpp"
namespace GameCore::Lua {
inline void IAiDiplomacy::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline const char * IAiDiplomacy::GetTypeName() { return "AiDiplomacy"; }
}
namespace GameCore::Lua {
inline int32 IAiDiplomacy::lGetTradeWithHuman(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Diplomatic::GetTradeWithHuman);
}
}
namespace GameCore::Lua {
inline int32 IAiDiplomacy::lSetTradeWithHuman(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Diplomatic::SetTradeWithHuman);
}
}
