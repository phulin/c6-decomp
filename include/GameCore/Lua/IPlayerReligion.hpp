#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IPlayerReligion : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion> {
public:
    // Linux XP2 RVA 0x2cd6280
    static const char* GetTypeName() { return "PlayerReligion"; }
    static void PushMethods(lua_State * L, int t);
protected:
    static int32_t lSetHolyCity(lua_State * L);
    static int32_t lChangeNumBeliefsEarned(lua_State * L);
public:
    // Linux XP2 RVA 0x2cdbf10
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    static int32_t lGetFaithYield(lua_State * L);
    static int32_t lGetFaithBalance(lua_State * L);
    static int32_t lSetFaithBalance(lua_State * L);
    static int32_t lChangeFaithBalance(lua_State * L);
    static int32_t lHasLaunchedInquisition(lua_State * L);
    static int32_t lGetPantheon(lua_State * L);
    static int32_t lCanCreatePantheon(lua_State * L);
    static int32_t lGetReligionInMajorityOfCities(lua_State * L);
    static int32_t lGetReligionTypeCreated(lua_State * L);
};

} // namespace GameCore::Lua
