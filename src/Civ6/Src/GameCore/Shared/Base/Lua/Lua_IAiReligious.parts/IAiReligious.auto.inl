#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IAiReligious.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
namespace GameCore::Lua {
inline void IAiReligious::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline const char * IAiReligious::GetTypeName() { return "AiReligious"; }
}
namespace GameCore::Lua {
inline int32 IAiReligious::lSetFavoredReligion(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Religious::SetFavoredReligion);
}
}
