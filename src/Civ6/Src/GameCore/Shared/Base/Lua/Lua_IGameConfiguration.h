#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Configuration::Game { class Instance; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IGameConfiguration : public GameCore::Lua::StaticInstance<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance> {
public:
    // XP2 declaration 0x2ce96e0
    static const char * GetInstanceName();
    // XP2 declaration 0x2cb7530
    static GameCore::Configuration::Game::Instance * GetInstance(lua_State *, int);
    // XP2 declaration 0x2cb7540
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cb7610
    static int32 lGetValue(lua_State * L);
    // XP2 declaration 0x2cb76b0
    static int32 lGetStartTurn(lua_State * L);
    // XP2 declaration 0x2cb76e0
    static int32 lGetStartYear(lua_State * L);
    // XP2 declaration 0x2cb7710
    static int32 lGetMaxTurns(lua_State * L);
    // XP2 declaration 0x2cb7740
    static int32 lGetTurnTimerType(lua_State * L);
    // XP2 declaration 0x2cb7770
    static int32 lGetGameSpeedType(lua_State * L);
    // XP2 declaration 0x2cb77a0
    static int32 lGetStartEra(lua_State * L);
    // XP2 declaration 0x2cb77d0
    static int32 lIsAnyMultiplayer(lua_State * L);
    // XP2 declaration 0x2cb7800
    static int32 lIsNetworkMultiplayer(lua_State * L);
    // XP2 declaration 0x2cb7830
    static int32 lIsHotseat(lua_State * L);
    // XP2 declaration 0x2cb7860
    static int32 lIsLAN(lua_State * L);
};

} // namespace GameCore::Lua

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantKey.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.inl"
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
