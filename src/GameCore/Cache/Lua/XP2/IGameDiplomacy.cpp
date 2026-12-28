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
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IGameDiplomacy.cpp",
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
    lua_pushinteger(L, instance->GetGrievanceChangePerTurn(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2)), static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 3))));
    return 1;
}

} // namespace GameCore::Cache::Lua::XP2
