#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Shared/XP1/Lua/Lua_IGameEras.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cbd080
void IGameEras::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\XP1\Lua\Lua_IGameEras.cpp)", "Shared/XP1/Lua/Lua_IGameEras.cpp"),
            21, 51, 0) IGameEras());
    }
}

// Linux XP2 RVA 0x2cbd100
void IGameEras::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetCurrentEra, 0, "lGetCurrentEra", 0);
    lua_setfield(L, t, "GetCurrentEra");
    hks_pushnamedcclosure(L, lChangePlayerEraScore, 0, "lChangePlayerEraScore", 0);
    lua_setfield(L, t, "ChangePlayerEraScore");
}

// Linux XP2 RVA 0x2cbd170
int32 IGameEras::lChangePlayerEraScore(lua_State * L) {
    const auto value = luaL_checkinteger(L, 2);
    const auto value2 = luaL_checkinteger(L, 3);
    if (GameCore::Game::IsInstanced()) {
        GameCore::Game::Eras::Edit().ChangeEraScore(static_cast<GameCore::PlayerTypes>(value), value2, static_cast<GameCore::Game::Eras::EraScoreTypes>(0));
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2cbd0f0
void IGameEras::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
