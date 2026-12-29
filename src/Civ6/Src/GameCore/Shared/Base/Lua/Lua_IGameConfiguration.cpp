#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameConfiguration.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantKey.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Palette.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_List.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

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

// Linux XP2 RVA 0x2cb7530
Configuration::Game::Instance* IGameConfiguration::GetInstance(lua_State*, int) {
    return const_cast<Configuration::Game::Instance*>(&Context::Globals::GetContext()->GetConfiguration());
}

// Linux XP2 RVA 0x2cb7830
int32 IGameConfiguration::lIsHotseat(lua_State* L) {
    lua_pushboolean(L, Context::Globals::GetContext()->GetConfiguration().IsHotseat());
    return 1;
}

// Linux XP2 RVA 0x2cb7860
int32 IGameConfiguration::lIsLAN(lua_State* L) {
    lua_pushboolean(L, Context::Globals::GetContext()->GetConfiguration().IsLAN());
    return 1;
}

} // namespace GameCore::Lua
