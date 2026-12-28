#pragma once
#include "GameCore/Lua/ITradeManager.hpp"
namespace GameCore::Lua {
inline const char * ITradeManager::GetTypeName() { return "TradeManager"; }
}
#include "lua_State.hpp"
namespace GameCore::Lua {
inline void ITradeManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
