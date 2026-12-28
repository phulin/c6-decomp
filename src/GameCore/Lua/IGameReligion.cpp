#include "GameCore/Lua/IGameReligion.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Lua/IGameReligion.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cbecf0
void IGameReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cbf1e0
int32 IGameReligion::lHasBeenFounded(lua_State * L) {
    return BasicLuaMethod(L, &Game::Religion::HasBeenFounded);
}

// Linux XP2 RVA 0x2cbf230
int32 IGameReligion::lIsTooManyForReligion(lua_State * L) {
    return BasicLuaMethod(L, &Game::Religion::IsTooManyForReligion);
}

// Linux XP2 RVA 0x2cbec80
void IGameReligion::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameReligion.cpp",
            30, 51, 0) IGameReligion());
    }
}

// Linux XP2 RVA 0x2cbed00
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
    hks_pushnamedcclosure(L, lFoundPantheon, 0, "lFoundPantheon", 0);
    lua_setfield(L, t, "FoundPantheon");
    hks_pushnamedcclosure(L, lFoundReligion, 0, "lFoundReligion", 0);
    lua_setfield(L, t, "FoundReligion");
    hks_pushnamedcclosure(L, lAddBelief, 0, "lAddBelief", 0);
    lua_setfield(L, t, "AddBelief");
    hks_pushnamedcclosure(L, lAddBuilding, 0, "lAddBuilding", 0);
    lua_setfield(L, t, "AddBuilding");
    hks_pushnamedcclosure(L, lFoundPantheonHash, 0, "lFoundPantheonHash", 0);
    lua_setfield(L, t, "FoundPantheonHash");
    hks_pushnamedcclosure(L, lAddBeliefHash, 0, "lAddBeliefHash", 0);
    lua_setfield(L, t, "AddBeliefHash");
}

// Linux XP2 RVA 0x2cbf240
int32 IGameReligion::lFoundPantheon(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Game::Religion::FoundPantheon);
}

// Linux XP2 RVA 0x2cbf1f0
int32 IGameReligion::lHasBeliefEachType(lua_State* L) {
    return BasicLuaMethod(L, &Game::Religion::HasBeliefEachType);
}

// Linux XP2 RVA 0x2cbf200
int32 IGameReligion::lIsInSomePantheon(lua_State* L) {
    return BasicLuaMethod(L, &Game::Religion::IsInSomePantheon);
}

// Linux XP2 RVA 0x2cbf210
int32 IGameReligion::lIsInSomeReligion(lua_State* L) {
    return BasicLuaMethod(L, &Game::Religion::IsInSomeReligion);
}

// Linux XP2 RVA 0x2cbf220
int32 IGameReligion::lIsNewTypeForReligion(lua_State* L) {
    return BasicLuaMethod(L, &Game::Religion::IsNewTypeForReligion);
}

// Linux XP2 RVA 0x2cbf250
int32 IGameReligion::lFoundReligion(lua_State* L) {
    return BasicLuaMethod(L, &Game::Religion::FoundReligion);
}

// Linux XP2 RVA 0x2cbf260
int32 IGameReligion::lAddBelief(lua_State* L) {
    return BasicLuaMethod(L, &Game::Religion::AddBelief);
}

// Linux XP2 RVA 0x2cbf270
int32 IGameReligion::lAddBuilding(lua_State* L) {
    return BasicLuaMethod(L, &Game::Religion::AddBuilding);
}

// Linux XP2 RVA 0x2cbef50
int32 IGameReligion::lGetReligions(lua_State* L) {
    const auto& rows = GetInstance(L, 1, true)->GetReligions();
    lua_createtable(L, int(rows.size()), 0);
    int index = 1;
    for (const auto& row : rows) {
        lua_createtable(L, 0, 4);
        lua_pushinteger(L, int(row.m_eReligion));
        lua_setfield(L, -2, "Religion");
        lua_pushinteger(L, int(row.m_eFounder));
        lua_setfield(L, -2, "Founder");
        lua_pushstring(L, row.m_szCustomName.c_str());
        lua_setfield(L, -2, "CustomName");
        const int beliefCount = int(row.m_Beliefs.size());
        lua_createtable(L, beliefCount, 0);
        for (uint slot = 0; slot < beliefCount;) {
            lua_pushinteger(L, int(row.m_Beliefs[slot]));
            lua_rawseti(L, -2, ++slot);
        }
        lua_setfield(L, -2, "Beliefs");
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2cbf150
int32 IGameReligion::lAddBeliefHash(lua_State* L) {
    auto* game = GetInstance(L, 1, true);
    const auto player = PlayerTypes(lua_tointeger(L, 2));
    const auto key = unsigned(lua_tointeger(L, 3));
    const auto belief = Definitions::GetBeliefDefinitions().Find(key)->GetCollectionIndex();
    if (belief != UINT32_MAX) game->AddBelief(player, BeliefTypes(belief));
    return 0;
}

// Linux XP2 RVA 0x2cbf0e0
int32 IGameReligion::lFoundPantheonHash(lua_State* L) {
    auto* game = GetInstance(L, 1, true);
    const auto player = PlayerTypes(lua_tointeger(L, 2));
    const auto key = unsigned(lua_tointeger(L, 3));
    const auto belief = Definitions::GetBeliefDefinitions().Find(key)->GetCollectionIndex();
    if (belief != UINT32_MAX) game->FoundPantheon(player, BeliefTypes(belief));
    return 0;
}

} // namespace GameCore::Lua
