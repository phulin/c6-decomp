#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameConfiguration.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantKey.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.parts/StaticInstance.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
