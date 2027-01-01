#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_IGovernor.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDefinitions.h"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_ICityCulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Governors.h"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_ICity.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.h"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280d870
void ICity::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::ICity::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetCulturalIdentity, 0, "lGetCulturalIdentity", 0);
    lua_setfield(L, t, "GetCulturalIdentity");
    hks_pushnamedcclosure(L, lGetLoyaltyAdvice, 0, "lGetLoyaltyAdvice", 0);
    lua_setfield(L, t, "GetLoyaltyAdvice");
    hks_pushnamedcclosure(L, lGetAssignedGovernor, 0, "lGetAssignedGovernor", 0);
    lua_setfield(L, t, "GetAssignedGovernor");
    hks_pushnamedcclosure(L, lGetAllAssignedGovernors, 0, "lGetAllAssignedGovernors", 0);
    lua_setfield(L, t, "GetAllAssignedGovernors");
}

// Linux XP2 RVA 0x280d940
int32 ICity::lGetCulturalIdentity(lua_State * L) {
    GameCore::Cache::Lua::ICityCulturalIdentity::Push(L, &GetInstance(L, 1, true)->EditCulturalIdentity());
    return 1;
}

// Linux XP2 RVA 0x280d9e0
int32 ICity::lGetAssignedGovernor(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    if (instance) {
        auto& instance2 = GameCore::Cache::Player::Manager::GetInstance();
        auto& governors = instance2.GetPlayer(instance->GetOwner()).GetGovernors();
        GameCore::Cache::Lua::IGovernor::Push(L, const_cast<GameCore::Cache::Governor::Instance *>(governors.GetAssignedGovernor(instance)));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x280da60
int32 ICity::lGetAllAssignedGovernors(lua_State * L) {
    auto* pkInstance = GetInstance(L, 1, true);
    if (pkInstance) {
        int i = 1;
        lua_createtable(L, 0, 0);
        for (const auto& kPlayer : GameCore::Cache::Player::Manager::GetInstance().GetAliveMajors()) {
            const auto& kPlayerGovernors = kPlayer->GetGovernors();
            const auto* pkGovernor = kPlayerGovernors.GetAssignedGovernor(pkInstance);
            if (pkGovernor) {
                GameCore::Cache::Lua::IGovernor::Push(L, const_cast<GameCore::Cache::Governor::Instance*>(pkGovernor));
                lua_rawseti(L, -2, i++);
            }
        }
        return 1;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua::XP1

#ifdef _MSC_VER

namespace GameCore::Cache::Lua::XP1 {

int32 ICity::lGetLoyaltyAdvice(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushstring(L, instance->GetLoyaltyAdvice().c_str());
    return 1;
}

} // namespace GameCore::Cache::Lua::XP1
#endif

namespace GameCore::Cache::Lua::XP1 {

void ICity::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_ICity.cpp",
            38, 51, 0) ICity());
    }
}

} // namespace GameCore::Cache::Lua::XP1
