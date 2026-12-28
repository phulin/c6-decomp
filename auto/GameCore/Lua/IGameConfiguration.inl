#pragma once
#include "GameCore/Lua/IGameConfiguration.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Data/VariantKey.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "lua_State.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Context/ScriptSystem.inl"
#include "GameCore/Interfaces/IScriptSystem1.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticInstance.inl"
#include "GameCore/Utilities/Functions.hpp"
namespace GameCore::Lua {
inline const char * IGameConfiguration::GetInstanceName() { return "GameConfiguration"; }
}
namespace GameCore::Lua {
inline int32 IGameConfiguration::lIsHotseat(lua_State* L) {
    lua_pushboolean(L, Context::Globals::GetContext()->GetConfiguration().IsHotseat());
    return 1;
}
}
namespace GameCore::Lua {
inline int32 IGameConfiguration::lIsLAN(lua_State* L) {
    lua_pushboolean(L, Context::Globals::GetContext()->GetConfiguration().IsLAN());
    return 1;
}
}
namespace GameCore::Lua {
inline Configuration::Game::Instance* IGameConfiguration::GetInstance(lua_State*, int) {
    return const_cast<Configuration::Game::Instance*>(&Context::Globals::GetContext()->GetConfiguration());
}
}
