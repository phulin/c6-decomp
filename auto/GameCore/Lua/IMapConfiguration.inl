#pragma once
#include "GameCore/Lua/IMapConfiguration.hpp"
#include "GameCore/Configuration/Map/Instance.hpp"
#include "lua_State.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
namespace GameCore::Lua {
inline const Configuration::Map::Instance* IMapConfiguration::GetInstance(lua_State*, int) {
    return &Context::Globals::GetContext()->GetConfiguration().GetMapConfiguration();
}
}
