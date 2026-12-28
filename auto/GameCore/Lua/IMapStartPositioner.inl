#pragma once
#include "GameCore/Lua/IMapStartPositioner.hpp"
#include "GameCore/Map/StartPositioner.hpp"
#include "lua_State.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Landmass/Instance.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticInstance.inl"
#include "GameCore/Map/Instance.hpp"
#include "Functions.hpp"
namespace GameCore::Lua {
inline const char * IMapStartPositioner::GetInstanceName() { return "StartPositioner"; }
}
namespace GameCore::Lua {
inline Map::StartPositioner* IMapStartPositioner::GetInstance(lua_State*, int) {
    return &Context::Globals::EditMap()->GetStartPositioner();
}
}
