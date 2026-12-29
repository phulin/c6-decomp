#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerTrade.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline void IPlayerTrade::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline const char * IPlayerTrade::GetTypeName() { return "PlayerTrade"; }
}
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
namespace GameCore::Lua {
inline int32 IPlayerTrade::lGetOutgoingRouteCapacity(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Trade::GetOutgoingRouteCapacity);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTrade::lCountOutgoingRoutes(lua_State* L) {
    return BasicLuaMethod(L, &Player::Trade::CountOutgoingRoutes);
}
}
