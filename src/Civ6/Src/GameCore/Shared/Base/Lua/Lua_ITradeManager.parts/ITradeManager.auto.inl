#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ITradeManager.h"
namespace GameCore::Lua {
inline const char * ITradeManager::GetTypeName() { return "TradeManager"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline void ITradeManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
