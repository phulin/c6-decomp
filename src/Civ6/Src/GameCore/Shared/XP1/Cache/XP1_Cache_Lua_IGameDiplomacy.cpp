#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IGameDiplomacy.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280e840
void IGameDiplomacy::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IGameDiplomacy::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetAllianceBenefitsString, 0, "lGetAllianceBenefitsString", 0);
    lua_setfield(L, t, "GetAllianceBenefitsString");
}

} // namespace GameCore::Cache::Lua::XP1

#ifdef _MSC_VER

namespace GameCore::Cache::Lua::XP1 {

int32 IGameDiplomacy::lGetAllianceBenefitsString(lua_State* L) {
    auto* relations = GetInstance(L, 1, true);
    const auto type = static_cast<AllianceTypes>(lua_tointeger(L, 2));
    const int level = lua_tointeger(L, 3);
    const bool show = lua_toboolean(L, 4) != 0;
    if (static_cast<int>(type) == -1 || level <= 0) lua_pushstring(L, "");
    else lua_pushstring(L, relations->GetAllianceBenefitsString(type, level, show).c_str());
    return 1;
}

} // namespace GameCore::Cache::Lua::XP1
#endif

namespace GameCore::Cache::Lua::XP1 {

void IGameDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IGameDiplomacy.cpp",
            19, 51, 0) IGameDiplomacy());
    }
}

} // namespace GameCore::Cache::Lua::XP1
