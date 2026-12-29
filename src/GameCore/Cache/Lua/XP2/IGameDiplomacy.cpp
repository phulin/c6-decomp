#include "GameCore/Cache/Game/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Game/DiplomaticRelations.hpp"
#include "GameCore/Cache/Lua/XP2/IGameDiplomacy.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/XP2/IGameDiplomacy.cpp.h"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x28129b0
void IGameDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_XP2_CACHE("XP2_Cache_Lua_IGameDiplomacy.cpp"),
            18, 51, 0) IGameDiplomacy());
    }
}

// Linux XP2 RVA 0x2812a20
void IGameDiplomacy::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::XP1::IGameDiplomacy::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetGrievanceLogEntries, 0, "lGetGrievanceLogEntries", 0);
    lua_setfield(L, t, "GetGrievanceLogEntries");
    hks_pushnamedcclosure(L, lGetGrievanceChangePerTurn, 0, "lGetGrievanceChangePerTurn", 0);
    lua_setfield(L, t, "GetGrievanceChangePerTurn");
    hks_pushnamedcclosure(L, lGetGrievanceChangeTooltip, 0, "lGetGrievanceChangeTooltip", 0);
    lua_setfield(L, t, "GetGrievanceChangeTooltip");
}

} // namespace GameCore::Cache::Lua::XP2

namespace GameCore::Cache::Lua::XP2 {

} // namespace GameCore::Cache::Lua::XP2

namespace GameCore::Cache::Lua::XP2 {

} // namespace GameCore::Cache::Lua::XP2

namespace GameCore::Cache::Lua::XP2 {

} // namespace GameCore::Cache::Lua::XP2

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2812e30
int32 IGameDiplomacy::lGetGrievanceChangePerTurn(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
#ifdef _MSC_VER
    const auto player = static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2));
    lua_pushinteger(L, instance->GetGrievanceChangePerTurn(player, static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 3))));
#else
    lua_pushinteger(L, instance->GetGrievanceChangePerTurn(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2)), static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 3))));
#endif
    return 1;
}

} // namespace GameCore::Cache::Lua::XP2

#ifdef _MSC_VER
#include "Host/Windows/Grievances.inl"
namespace GameCore::Cache::Lua::XP2 {

int32 IGameDiplomacy::lGetGrievanceLogEntries(lua_State* L) {
    return GameCore::Lua::PushGrievanceLog(L, GetInstance(L, 1, true));
}

int32 IGameDiplomacy::lGetGrievanceChangeTooltip(lua_State* L) {
    auto* relations = GetInstance(L, 1, true);
    const auto target = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    const auto initiator = static_cast<PlayerTypes>(lua_tointeger(L, 3));
    lua_pushstring(L, relations->GetGrievanceChangeTooltip(target, initiator).c_str());
    return 1;
}

} // namespace GameCore::Cache::Lua::XP2
#endif
