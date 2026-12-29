#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IAiDiplomacy.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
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
