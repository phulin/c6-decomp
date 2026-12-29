#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameReligion_Reflection.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameReligion.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Religion.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameReligion.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27960e0
void IGameReligion::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IGameReligion.cpp"),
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
    int i2 = 1;
    for (auto& value : vector) {
        lua_createtable(L, 0, 4);
        lua_pushinteger(L, static_cast<int>(value.m_eReligion));
        lua_setfield(L, -2, "Religion");
        lua_pushinteger(L, static_cast<int>(value.m_eFounder));
        lua_setfield(L, -2, "Founder");
        lua_pushstring(L, value.m_szCustomName.c_str());
        lua_setfield(L, -2, "CustomName");
        const auto size2 = value.m_Beliefs.size();
        lua_createtable(L, size2, 0);
        for (int i3 = 0; i3 < size2; ++i3) {
            lua_pushinteger(L, static_cast<int>(value.m_Beliefs[i3]));
            lua_rawseti(L, -2, i3 + 1);
        }
        lua_setfield(L, -2, "Beliefs");
        lua_rawseti(L, -2, i2);
        ++i2;
    }
    return 1;
}

} // namespace GameCore::Cache::Lua
