#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Reconstruction/inc/GameCore/Cache/Player/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_IGovernor.h"
#include "Reconstruction/inc/GameCore/Cache/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_ICityCulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Governors.h"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_ICity.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_ICityCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_ICity.inl"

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

} // namespace GameCore::Cache::Lua::XP1

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280d940
int32 ICity::lGetCulturalIdentity(lua_State * L) {
    GameCore::Cache::Lua::ICityCulturalIdentity::Push(L, &GetInstance(L, 1, true)->EditCulturalIdentity());
    return 1;
}

} // namespace GameCore::Cache::Lua::XP1

namespace GameCore::Cache::Lua::XP1 {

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

} // namespace GameCore::Cache::Lua::XP1

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280da60
int32 ICity::lGetAllAssignedGovernors(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    if (instance) {
        lua_createtable(L, 0, 0);
        auto& aliveMajors = GameCore::Cache::Player::Manager::GetInstance().GetAliveMajors();
        auto* begin2 = aliveMajors.begin();
        auto* end2 = aliveMajors.end();
        int i2 = 1;
        GameCore::Cache::Player::Instance* * it2 = const_cast<GameCore::Cache::Player::Instance **>(begin2);
        while (end2 != it2) {
            auto& governors = (*it2)->GetGovernors();
            auto* assignedGovernor = governors.GetAssignedGovernor(instance);
            if (assignedGovernor) {
                GameCore::Cache::Lua::IGovernor::Push(L, const_cast<GameCore::Cache::Governor::Instance *>(assignedGovernor));
                lua_rawseti(L, -2, i2);
            }
            i2 = (assignedGovernor ? i2 + 1 : i2);
            ++it2;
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
