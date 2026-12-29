#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameEffects.h"
namespace GameCore::Lua {
inline const char * IGameEffects::GetInstanceName() { return "GameEffects"; }
}
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
namespace GameCore::Lua {
inline GameEffects::Instance* IGameEffects::GetInstance(lua_State* L, int) {
    return Context::Globals::GetGame()->GetGameEffects();
}
}
