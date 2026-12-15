#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IPlayerTechs : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs> {
public:
    static const char* GetTypeName();
    static void PushMethods(lua_State * L, int t);
protected:
    static int32_t lResearchQueue(lua_State * L);
    static int32_t lResearchQueueAux(lua_State * L);
    static int32_t lGetTurnsLeft(lua_State * L);
    static int32_t lGetTurnsToResearch(lua_State * L);
    static int32_t lSetResearchingTech(lua_State * L);
public:
    static void HandleMissingInstance(lua_State* L);
protected:
    static int32_t lGetScienceYield(lua_State * L);
    static int32_t lIsResearchingTech(lua_State * L);
    static int32_t lGetResearchingTech(lua_State * L);
    static int32_t lGetResearchCost(lua_State * L);
    static int32_t lGetResearchProgress(lua_State * L);
    static int32_t lCanResearch(lua_State * L);
    static int32_t lHasTech(lua_State * L);
    static int32_t lSetTech(lua_State * L);
    static int32_t lHasBoostBeenTriggered(lua_State * L);
    static int32_t lTriggerBoost(lua_State * L);
    static int32_t lReverseBoost(lua_State * L);
    static int32_t lSetResearchProgress(lua_State * L);
    static int32_t lChangeCurrentResearchProgress(lua_State * L);
};

} // namespace GameCore::Lua
