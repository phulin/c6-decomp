#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameHeroesManager.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

__declspec(noinline) lua_Integer hksi_lua_tointeger(lua_State*, int);

namespace GameCore::Cache::Lua {

// These three methods read the stack slot directly in the Windows build.
static int ReadHeroArgument(lua_State* L) {
    HksObject* object;
    if (!LookUp(L, 2, object)) return 0;
    return static_cast<int>(hks_obj_tonumber(L, object));
}

int32 IGameHeroesManager::lGetHeroOriginCityID(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto heroclass = static_cast<HeroClassTypes>(ReadHeroArgument(L));
    GameCore::Player::CityID result;
    if (manager && heroclass != HeroClassTypes::NO_HERO_CLASS)
        result = manager->GetHeroOriginCityID(heroclass);
    ::Lua::Details::Push(L, result);
    return 1;
}

int32 IGameHeroesManager::lGetPlayerHeroOriginBuildingType(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto player = static_cast<PlayerTypes>(ReadHeroArgument(L));
    const auto result = manager->GetPlayerHeroOriginBuildingType(player);
    lua_pushinteger(L, static_cast<int>(result));
    return 1;
}

int32 IGameHeroesManager::lGetHeroClassBaseCharges(lua_State* L) {
    GetInstance(L, 1, true);
    const auto heroclass = static_cast<HeroClassTypes>(ReadHeroArgument(L));
    const auto result = GameCore::Game::HeroesManager::GetHeroClassBaseCharges(heroclass);
    lua_pushinteger(L, static_cast<int>(result));
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278fb50
void IGameHeroesManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x278fb60
void IGameHeroesManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetUnitHeroClass, 0, "lGetUnitHeroClass", 0);
    lua_setfield(L, t, "GetUnitHeroClass");
    hks_pushnamedcclosure(L, lIsHeroDiscovered, 0, "lIsHeroDiscovered", 0);
    lua_setfield(L, t, "IsHeroDiscovered");
    hks_pushnamedcclosure(L, lGetHeroClaimPlayer, 0, "lGetHeroClaimPlayer", 0);
    lua_setfield(L, t, "GetHeroClaimPlayer");
    hks_pushnamedcclosure(L, lGetHeroOriginCityID, 0, "lGetHeroOriginCityID", 0);
    lua_setfield(L, t, "GetHeroOriginCityID");
    hks_pushnamedcclosure(L, lGetPlayerHeroOriginBuildingType, 0, "lGetPlayerHeroOriginBuildingType", 0);
    lua_setfield(L, t, "GetPlayerHeroOriginBuildingType");
    hks_pushnamedcclosure(L, lGetHeroClassBaseCharges, 0, "lGetHeroClassBaseCharges", 0);
    lua_setfield(L, t, "GetHeroClassBaseCharges");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

void IGameHeroesManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Cache\Cache_Lua_IGameHeroesManager.cpp)", "Shared/Base/Cache/Cache_Lua_IGameHeroesManager.cpp"),
            25, 51, 0) IGameHeroesManager());
    }
}

} // namespace GameCore::Cache::Lua
