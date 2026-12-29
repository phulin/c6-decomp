#include "Reconstruction/inc/GameCore/Cache/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Techs.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerTechs.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Techs.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttributeModifier.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerTechs_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerTechs.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a81e0
void IPlayerTechs::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IPlayerTechs.cpp"),
            31, 51, 0) IPlayerTechs());
    }
}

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

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a86b0
int32 IPlayerTechs::lGetTurnsLeft(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetTurnsLeft());
    return 1;
}

// Linux XP2 RVA 0x27a8560
int32 IPlayerTechs::lResearchQueue(lua_State * L) {
    lua_createtable(L, 1, 0);
    hks_pushnamedcclosure(L, GameCore::Cache::Lua::IPlayerTechs::lResearchQueueAux, 1, "IPlayerTechs::lResearchQueueAux", 0);
    lua_pushvalue(L, 1);
    return 2;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a86e0
int32 IPlayerTechs::lGetTurnsToResearch(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetTurnsLeft(static_cast<GameCore::TechTypes>(lua_tointeger(L, 2))));
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a88b0
int32 IPlayerTechs::lGetResearchQueue(lua_State * L) {
    auto& researchQueue = GetInstance(L, 1, true)->GetResearchQueue();
    lua_createtable(L, researchQueue.size(), 0);
    auto* begin2 = researchQueue.begin();
    auto* end2 = researchQueue.end();
    int i2 = 1;
    GameCore::TechTypes * it2 = const_cast<GameCore::TechTypes *>(begin2);
    while (end2 != it2) {
        lua_pushinteger(L, static_cast<int>(*it2));
        lua_rawseti(L, -2, i2);
        ++i2;
        ++it2;
    }
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a8a10
int32 IPlayerTechs::lIsTechRevealed(lua_State * L) {
    return BasicLuaMethod<bool, GameCore::TechTypes>(L, &GameCore::Cache::Player::Techs::IsTechRevealed);
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a85b0
int32 IPlayerTechs::lResearchQueueAux(lua_State * L) {
    auto& queue = GetInstance(L, 1, true)->GetResearchQueue();
    lua_pushvalue(L, LUA_GLOBALSINDEX - 1);
    const int state = lua_gettop(L);
    lua_rawgeti(L, state, 1);
    int index = 0;
    if (lua_type(L, -1) > LUA_TNIL) index = lua_tointeger(L, -1) + 1;
    const bool valid = index < queue.size();
    const GameCore::TechTypes tech = valid ? queue.at(index) : static_cast<GameCore::TechTypes>(-1);
    lua_pop(L, 1);
    lua_pushinteger(L, index);
    lua_rawseti(L, state, 1);
    if (valid) {
        lua_pushinteger(L, static_cast<int>(tech));
        return 1;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua

#ifdef _MSC_VER
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Technology.h"
namespace GameCore::Cache::Lua {

int32 IPlayerTechs::lGetResearchPath(lua_State* L) {
    auto* player = GetInstance(L, 1, true);
    if (lua_gettop(L) < 2) return 0;
    const auto target = static_cast<TechTypes>(GameCore::Lua::Utility::GetNumberOrHash(L, 2));
    eastl::vector<TechTypes, eastl::allocator> path;
    GameCore::Context::Globals::GetGame()->GetAnalysisManager().GetTechnology().FindFullResearchPath(target, path);
    for (auto it = path.begin(); it != path.end();) {
        if (player->HasTech(*it)) it = path.erase(it);
        else ++it;
    }
    if (path.empty()) return 0;
    lua_createtable(L, path.size(), 0);
    int next = 1;
    for (auto entry : path) {
        lua_pushinteger(L, static_cast<int>(entry));
        lua_rawseti(L, -2, next++);
    }
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif
