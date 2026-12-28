#pragma once
#include "GameCore/Lua/IGameEffects.hpp"
namespace GameCore::Lua {
inline const char * IGameEffects::GetInstanceName() { return "GameEffects"; }
}
#include "GameEffects/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
namespace GameCore::Lua {
inline GameEffects::Instance* IGameEffects::GetInstance(lua_State* L, int) {
    return Context::Globals::GetGame()->GetGameEffects();
}
}
