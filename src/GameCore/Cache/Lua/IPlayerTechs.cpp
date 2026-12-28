#include "GameCore/TechTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Lua/IPlayerTechs.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Player/Techs.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IPlayerTechs.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e910
const char * IPlayerTechs::GetTypeName() { return "CachePlayerTechs"; }

// Linux XP2 RVA 0x27a8250
void IPlayerTechs::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27a81e0
void IPlayerTechs::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerTechs.cpp",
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

// Linux XP2 RVA 0x27a89d0
int32 IPlayerTechs::lCanResearch(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Techs::CanResearch);
}

// Linux XP2 RVA 0x27a8a00
int32 IPlayerTechs::lCanTriggerBoost(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Techs::CanTriggerBoost);
}

// Linux XP2 RVA 0x27a89b0
int32 IPlayerTechs::lGetResearchCost(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Techs::GetResearchCost);
}

// Linux XP2 RVA 0x27a89c0
int32 IPlayerTechs::lGetResearchProgress(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Techs::GetResearchProgress);
}

// Linux XP2 RVA 0x27a89a0
int32 IPlayerTechs::lGetResearchingTech(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Techs::GetResearchingTech);
}

// Linux XP2 RVA 0x27a8970
int32 IPlayerTechs::lGetScienceYield(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Techs::GetScienceYield);
}

// Linux XP2 RVA 0x27a8980
int32 IPlayerTechs::lGetScienceYieldToolTip(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Techs::GetScienceYieldToolTip);
}

// Linux XP2 RVA 0x27a89f0
int32 IPlayerTechs::lHasBoostBeenTriggered(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Techs::HasBoostBeenTriggered);
}

// Linux XP2 RVA 0x27a89e0
int32 IPlayerTechs::lHasTech(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Techs::HasTech);
}

// Linux XP2 RVA 0x27a8990
int32 IPlayerTechs::lIsResearchingTech(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Techs::IsResearchingTech);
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
