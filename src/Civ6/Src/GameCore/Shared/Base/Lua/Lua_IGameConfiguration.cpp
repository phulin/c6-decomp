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
#include "au/GameCore/Lua/IGameConfiguration.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb7540
void IGameConfiguration::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetValue, "GetValue");
    RegisterMethod(L, lGetStartTurn, "GetStartTurn");
    RegisterMethod(L, lGetStartYear, "GetStartYear");
    RegisterMethod(L, lGetMaxTurns, "GetMaxTurns");
    RegisterMethod(L, lGetTurnTimerType, "GetTurnTimerType");
    RegisterMethod(L, lGetGameSpeedType, "GetGameSpeedType");
    RegisterMethod(L, lGetStartEra, "GetStartEra");
    RegisterMethod(L, lIsAnyMultiplayer, "IsAnyMultiplayer");
    RegisterMethod(L, lIsNetworkMultiplayer, "IsNetworkMultiplayer");
}

// Linux XP2 RVA 0x2cb7610
int32 IGameConfiguration::lGetValue(lua_State* L) {
    const Configuration::Game::Instance& kConfig =
        Context::Globals::GetContext()->GetConfiguration();
    Data::VariantKey hKey;
    if (lua_isnumber(L, 1)) {
        hKey = lua_tointeger(L, 1);
    } else {
        hKey = 0;
        if (!lua_isstring(L, 1)) {
            return hKey;
        }
        const char* pszString = lua_tostring(L, 1);
        if (!*pszString) {
            return hKey;
        }
        hKey = Utilities::MakeHash(pszString);
    }
    const Data::TypedVariant* pkVariant = kConfig.GetGameValues().FindVariant(hKey);
    if (pkVariant) {
        Context::Globals::GetScriptSystem()->PushDataVariantValue(L, *pkVariant);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb7740
int32 IGameConfiguration::lGetTurnTimerType(lua_State* L) {
    lua_pushinteger(L, static_cast<int>(Context::Globals::GetContext()->GetConfiguration().GetTurnTimerType()));
    return 1;
}

// Linux XP2 RVA 0x2cb77d0
int32 IGameConfiguration::lIsAnyMultiplayer(lua_State* L) {
    lua_pushboolean(L, Context::Globals::GetContext()->GetConfiguration().IsAnyMultiplayer());
    return 1;
}

// Linux XP2 RVA 0x2cb7800
int32 IGameConfiguration::lIsNetworkMultiplayer(lua_State* L) {
    lua_pushboolean(L, Context::Globals::GetContext()->GetConfiguration().IsNetworkMultiplayer());
    return 1;
}

// Linux XP2 RVA 0x2cb76b0
int32 IGameConfiguration::lGetStartTurn(lua_State* L) {
    lua_pushinteger(L, Context::Globals::GetContext()->GetConfiguration().GetStartTurn());
    return 1;
}

// Linux XP2 RVA 0x2cb76e0
int32 IGameConfiguration::lGetStartYear(lua_State* L) {
    lua_pushinteger(L, Context::Globals::GetContext()->GetConfiguration().GetStartYear());
    return 1;
}

// Linux XP2 RVA 0x2cb7710
int32 IGameConfiguration::lGetMaxTurns(lua_State* L) {
    lua_pushinteger(L, Context::Globals::GetContext()->GetConfiguration().GetMaxTurns());
    return 1;
}

// Linux XP2 RVA 0x2cb7770
int32 IGameConfiguration::lGetGameSpeedType(lua_State* L) {
    lua_pushinteger(L, int(Context::Globals::GetContext()->GetConfiguration().GetGameSpeedType()));
    return 1;
}

// Linux XP2 RVA 0x2cb77a0
int32 IGameConfiguration::lGetStartEra(lua_State* L) {
    lua_pushinteger(L, int(Context::Globals::GetContext()->GetConfiguration().GetStartEra()));
    return 1;
}

} // namespace GameCore::Lua
