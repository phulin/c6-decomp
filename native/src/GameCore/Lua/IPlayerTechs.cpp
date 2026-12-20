#include "GameCore/Lua/IPlayerTechs.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Techs.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd6220
const char * IPlayerTechs::GetTypeName() { return "PlayerTechs"; }

// Linux XP2 RVA 0x2cdd240
void IPlayerTechs::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cdcc30
void IPlayerTechs::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lResearchQueue, 0, "lResearchQueue", 0);
    lua_setfield(L, t, "ResearchQueue");
    hks_pushnamedcclosure(L, lResearchQueueAux, 0, "lResearchQueueAux", 0);
    lua_setfield(L, t, "ResearchQueueAux");
    hks_pushnamedcclosure(L, lGetScienceYield, 0, "lGetScienceYield", 0);
    lua_setfield(L, t, "GetScienceYield");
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
    hks_pushnamedcclosure(L, lCanResearch, 0, "lCanResearch", 0);
    lua_setfield(L, t, "CanResearch");
    hks_pushnamedcclosure(L, lHasTech, 0, "lHasTech", 0);
    lua_setfield(L, t, "HasTech");
    hks_pushnamedcclosure(L, lSetTech, 0, "lSetTech", 0);
    lua_setfield(L, t, "SetTech");
    hks_pushnamedcclosure(L, lHasBoostBeenTriggered, 0, "lHasBoostBeenTriggered", 0);
    lua_setfield(L, t, "HasBoostBeenTriggered");
    hks_pushnamedcclosure(L, lTriggerBoost, 0, "lTriggerBoost", 0);
    lua_setfield(L, t, "TriggerBoost");
    hks_pushnamedcclosure(L, lReverseBoost, 0, "lReverseBoost", 0);
    lua_setfield(L, t, "ReverseBoost");
    hks_pushnamedcclosure(L, lSetResearchProgress, 0, "lSetResearchProgress", 0);
    lua_setfield(L, t, "SetResearchProgress");
    hks_pushnamedcclosure(L, lSetResearchingTech, 0, "lSetResearchingTech", 0);
    lua_setfield(L, t, "SetResearchingTech");
    hks_pushnamedcclosure(L, lChangeCurrentResearchProgress, 0, "lChangeCurrentResearchProgress", 0);
    lua_setfield(L, t, "ChangeCurrentResearchProgress");
}

// Linux XP2 RVA 0x2cdcf60
int32 IPlayerTechs::lResearchQueue(lua_State* L) {
    lua_createtable(L, 1, 0);
    hks_pushnamedcclosure(L, lResearchQueueAux, 1, "IPlayerTechs::lResearchQueueAux", 0);
    lua_pushvalue(L, 1);
    return 2;
}

// Linux XP2 RVA 0x2cdd280
int32 IPlayerTechs::lGetResearchCost(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Techs::GetResearchCost);
}

// Linux XP2 RVA 0x2cdd290
int32 IPlayerTechs::lGetResearchProgress(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Techs::GetResearchProgress);
}

// Linux XP2 RVA 0x2cdd2a0
int32 IPlayerTechs::lCanResearch(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Techs::CanResearch);
}

// Linux XP2 RVA 0x2cdd2b0
int32 IPlayerTechs::lHasTech(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Techs::HasTech);
}

// Linux XP2 RVA 0x2cdd2d0
int32 IPlayerTechs::lHasBoostBeenTriggered(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Techs::HasBoostBeenTriggered);
}

// Linux XP2 RVA 0x2cdd2f0
int32 IPlayerTechs::lReverseBoost(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Techs::ReverseBoost);
}

} // namespace GameCore::Lua
