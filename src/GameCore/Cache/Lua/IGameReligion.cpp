#include "GameCore/ReligionTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/GameReligion/Reflection/ReligionEntry1.hpp"
#include "Localization/String.hpp"
#include "GameCore/Cache/Lua/IGameReligion.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Game/Religion.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IGameReligion.cpp.h"

namespace GameCore::Cache::Lua {





// Linux XP2 RVA 0x27960e0
void IGameReligion::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameReligion.cpp",
            30, 51, 0) IGameReligion());
    }
}

// Linux XP2 RVA 0x2796160
void IGameReligion::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetReligions, 0, "lGetReligions", 0);
    lua_setfield(L, t, "GetReligions");
    hks_pushnamedcclosure(L, lHasBeenFounded, 0, "lHasBeenFounded", 0);
    lua_setfield(L, t, "HasBeenFounded");
    hks_pushnamedcclosure(L, lHasBeliefEachType, 0, "lHasBeliefEachType", 0);
    lua_setfield(L, t, "HasBeliefEachType");
    hks_pushnamedcclosure(L, lIsInSomePantheon, 0, "lIsInSomePantheon", 0);
    lua_setfield(L, t, "IsInSomePantheon");
    hks_pushnamedcclosure(L, lIsInSomeReligion, 0, "lIsInSomeReligion", 0);
    lua_setfield(L, t, "IsInSomeReligion");
    hks_pushnamedcclosure(L, lIsNewTypeForReligion, 0, "lIsNewTypeForReligion", 0);
    lua_setfield(L, t, "IsNewTypeForReligion");
    hks_pushnamedcclosure(L, lIsTooManyForReligion, 0, "lIsTooManyForReligion", 0);
    lua_setfield(L, t, "IsTooManyForReligion");
    hks_pushnamedcclosure(L, lGetMinimumFaithNextPantheon, 0, "lGetMinimumFaithNextPantheon", 0);
    lua_setfield(L, t, "GetMinimumFaithNextPantheon");
    hks_pushnamedcclosure(L, lGetName, 0, "lGetName", 0);
    lua_setfield(L, t, "GetName");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {















} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27964d0
int32 IGameReligion::lGetName(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = lua_tointeger(L, 2);
    if (value != -1) {
        lua_pushstring(L, instance->GetName(static_cast<GameCore::ReligionTypes>(value)).toUTF8());
        return 1;
    }
    lua_pushstring(L, "");
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2796300
int32 IGameReligion::lGetReligions(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator> vector;
    instance->GetReligions(vector);
    lua_createtable(L, vector.size(), 0);
    auto* begin2 = vector.begin();
    auto* end2 = vector.end();
    GameCore::GameReligion::Reflection::ReligionEntry1 * it2 = begin2;
    int i2 = 1;
    while (it2 != end2) {
        lua_createtable(L, 0, 4);
        lua_pushinteger(L, static_cast<int>(it2->m_eReligion));
        lua_setfield(L, -2, "Religion");
        lua_pushinteger(L, static_cast<int>(it2->m_eFounder));
        lua_setfield(L, -2, "Founder");
        lua_pushstring(L, it2->m_szCustomName.c_str());
        lua_setfield(L, -2, "CustomName");
        const auto size2 = it2->m_Beliefs.size();
        lua_createtable(L, size2, 0);
        for (int i3 = 0; i3 < size2; ++i3) {
            lua_pushinteger(L, static_cast<int>(it2->m_Beliefs[i3]));
            lua_rawseti(L, -2, i3 + 1);
        }
        lua_setfield(L, -2, "Beliefs");
        lua_rawseti(L, -2, i2);
        ++it2;
        ++i2;
    }
    return 1;
}

} // namespace GameCore::Cache::Lua
