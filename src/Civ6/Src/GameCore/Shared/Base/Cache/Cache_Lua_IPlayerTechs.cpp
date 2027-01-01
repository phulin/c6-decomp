#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

#include <EASTL/vector.h>

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Techs.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerTechs.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerTechs_Reflection.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_DynamicPropertiesHelpers.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Technology.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a8730
int32 IPlayerTechs::lGetResearchPath(lua_State* L) {
    auto* pkInstance = GetInstance(L, 1, true);
    if (lua_gettop(L) >= 2) {
        TechTypes eTech = static_cast<TechTypes>(GameCore::Lua::Utility::GetNumberOrHash(L, 2));
        eastl::vector<TechTypes, eastl::allocator> kPath;
        GameCore::Context::Globals::GetGame()->GetAnalysisManager().GetTechnology().FindFullResearchPath(eTech, kPath);

        for (auto itr = kPath.begin(); itr != kPath.end();) {
            if (pkInstance->HasTech(*itr)) {
                kPath.erase(itr);
            } else {
                ++itr;
            }
        }

        if (kPath.size() > 0) {
            lua_createtable(L, kPath.size(), 0);
            int i = 1;
            for (TechTypes eEntry : kPath) {
                lua_pushinteger(L, static_cast<int>(eEntry));
                lua_rawseti(L, -2, i++);
            }
            return 1;
        }
    }

    return 0;
}

// Linux XP2 RVA 0x27a81e0
void IPlayerTechs::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Cache\Cache_Lua_IPlayerTechs.cpp)", "Shared/Base/Cache/Cache_Lua_IPlayerTechs.cpp"),
            31, 51, 0) IPlayerTechs());
    }
}

// Linux XP2 RVA 0x27a8250
void IPlayerTechs::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27a8260
void IPlayerTechs::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lResearchQueue, 0, "lResearchQueue", 0);
    lua_setfield(L, t, "ResearchQueue");
    hks_pushnamedcclosure(L, lResearchQueueAux, 0, "lResearchQueueAux", 0);
    lua_setfield(L, t, "ResearchQueueAux");
    hks_pushnamedcclosure(L, lGetScienceYield, 0, "lGetScienceYield", 0);
    lua_setfield(L, t, "GetScienceYield");
    hks_pushnamedcclosure(L, lGetScienceYieldToolTip, 0, "lGetScienceYieldToolTip", 0);
    lua_setfield(L, t, "GetScienceYieldToolTip");
    hks_pushnamedcclosure(L, lIsResearchingTech, 0, "lIsResearchingTech", 0);
    lua_setfield(L, t, "IsResearchingTech");
    hks_pushnamedcclosure(L, lGetResearchingTech, 0, "lGetResearchingTech", 0);
    lua_setfield(L, t, "GetResearchingTech");
    hks_pushnamedcclosure(L, lGetResearchCost, 0, "lGetResearchCost", 0);
    lua_setfield(L, t, "GetResearchCost");
    hks_pushnamedcclosure(L, lGetResearchProgress, 0, "lGetResearchProgress", 0);
    lua_setfield(L, t, "GetResearchProgress");
    hks_pushnamedcclosure(L, lGetTurnsLeft, 0, "lGetTurnsLeft", 0);
    lua_setfield(L, t, "GetTurnsLeft");
    hks_pushnamedcclosure(L, lGetTurnsToResearch, 0, "lGetTurnsToResearch", 0);
    lua_setfield(L, t, "GetTurnsToResearch");
    hks_pushnamedcclosure(L, lGetResearchPath, 0, "lGetResearchPath", 0);
    lua_setfield(L, t, "GetResearchPath");
    hks_pushnamedcclosure(L, lGetResearchQueue, 0, "lGetResearchQueue", 0);
    lua_setfield(L, t, "GetResearchQueue");
    hks_pushnamedcclosure(L, lCanResearch, 0, "lCanResearch", 0);
    lua_setfield(L, t, "CanResearch");
    hks_pushnamedcclosure(L, lHasTech, 0, "lHasTech", 0);
    lua_setfield(L, t, "HasTech");
    hks_pushnamedcclosure(L, lHasBoostBeenTriggered, 0, "lHasBoostBeenTriggered", 0);
    lua_setfield(L, t, "HasBoostBeenTriggered");
    hks_pushnamedcclosure(L, lCanTriggerBoost, 0, "lCanTriggerBoost", 0);
    lua_setfield(L, t, "CanTriggerBoost");
    hks_pushnamedcclosure(L, lIsTechRevealed, 0, "lIsTechRevealed", 0);
    lua_setfield(L, t, "IsTechRevealed");
}

// Linux XP2 RVA 0x27a8560
int32 IPlayerTechs::lResearchQueue(lua_State * L) {
    lua_createtable(L, 1, 0);
    hks_pushnamedcclosure(L, GameCore::Cache::Lua::IPlayerTechs::lResearchQueueAux, 1, "IPlayerTechs::lResearchQueueAux", 0);
    lua_pushvalue(L, 1);
    return 2;
}

// Linux XP2 RVA 0x27a85b0
int32 IPlayerTechs::lResearchQueueAux(lua_State * L) {
    auto* pkInstance = GetInstance(L, 1, true);

    uint it = 0;
    auto eType = static_cast<GameCore::TechTypes>(-1);

    bool bFound = false;
    const auto& kQueue = pkInstance->GetResearchQueue();

    lua_pushvalue(L, LUA_GLOBALSINDEX - 1);
    const int t = lua_gettop(L);

    lua_rawgeti(L, t, 1);

    if (lua_type(L, -1) <= LUA_TNIL) {
        it = 0;
        if (kQueue.size() > 0) {
            eType = kQueue.front();
            bFound = true;
        }
    } else {
        it = lua_tointeger(L, -1);
        ++it;
        if (it < kQueue.size()) {
            eType = kQueue.at(it);
            bFound = true;
        }
    }
    lua_pop(L, 1);

    lua_pushinteger(L, it);
    lua_rawseti(L, t, 1);

    if (bFound) {
        lua_pushinteger(L, static_cast<int>(eType));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x27a86b0
int32 IPlayerTechs::lGetTurnsLeft(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetTurnsLeft());
    return 1;
}

// Linux XP2 RVA 0x27a86e0
int32 IPlayerTechs::lGetTurnsToResearch(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetTurnsLeft(static_cast<GameCore::TechTypes>(lua_tointeger(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x27a88b0
int32 IPlayerTechs::lGetResearchQueue(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    auto& researchQueue = instance->GetResearchQueue();
    const auto queueSize = researchQueue.size();
    lua_createtable(L, queueSize, 0);
    auto* begin2 = researchQueue.begin();
    auto* end2 = researchQueue.end();
    int i2 = 1;
    GameCore::TechTypes * it2 = const_cast<GameCore::TechTypes *>(begin2);
    while (it2 != end2) {
        lua_pushinteger(L, static_cast<int>(*it2));
        lua_rawseti(L, -2, i2);
        ++i2;
        ++it2;
    }
    return 1;
}

} // namespace GameCore::Cache::Lua
