#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IPlayerReligion : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion> {
public:
    // Linux XP2 RVA 0x2cd6280
    static const char* GetTypeName() { return "PlayerReligion"; }
    // XP2 declaration 0x2cdbca0
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cdbe90
    static int32_t lSetHolyCity(lua_State * L);
    // XP2 declaration 0x2cdbed0
    static int32_t lChangeNumBeliefsEarned(lua_State * L);
public:
    // Linux XP2 RVA 0x2cdbf10
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    // XP2 declaration 0x2cdbf20
    static int32_t lGetFaithYield(lua_State * L);
    // XP2 declaration 0x2cdbf30
    static int32_t lGetFaithBalance(lua_State * L);
    // XP2 declaration 0x2cdbf40
    static int32_t lSetFaithBalance(lua_State * L);
    // XP2 declaration 0x2cdbf50
    static int32_t lChangeFaithBalance(lua_State * L);
    // XP2 declaration 0x2cdbf60
    static int32_t lHasLaunchedInquisition(lua_State * L);
    // XP2 declaration 0x2cdbf70
    static int32_t lGetPantheon(lua_State * L);
    // XP2 declaration 0x2cdbf80
    static int32_t lCanCreatePantheon(lua_State * L);
    // XP2 declaration 0x2cdbf90
    static int32_t lGetReligionInMajorityOfCities(lua_State * L);
    // XP2 declaration 0x2cdbfa0
    static int32_t lGetReligionTypeCreated(lua_State * L);
};

} // namespace GameCore::Lua
