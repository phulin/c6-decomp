#include "String/BasicT.hpp"
#include "String/Functions.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "Platform/Functions.hpp"
#include "String/Encoding.hpp"
#include "GameCore/Lua/IUnitExperience.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Lua/IUnitExperience.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce4280
void IUnitExperience::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ce4290
int32 IUnitExperience::lGetExperiencePoints(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Experience::GetExperiencePoints);
}

// Linux XP2 RVA 0x2ce42a0
int32 IUnitExperience::lGetExperienceForNextLevel(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Experience::GetExperienceForNextLevel);
}

// Linux XP2 RVA 0x2ce42b0
int32 IUnitExperience::lChangeExperience(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Experience::ChangeExperience);
}

// Linux XP2 RVA 0x2ce42c0
int32 IUnitExperience::lSetExperienceLocked(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Experience::SetExperienceLocked);
}

// Linux XP2 RVA 0x2ce42d0
int32 IUnitExperience::lHasPromotion(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Experience::HasPromotion);
}

// Linux XP2 RVA 0x2ce42e0
int32 IUnitExperience::lSetPromotion(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Experience::SetPromotion);
}

// Linux XP2 RVA 0x2ce3fc0
void IUnitExperience::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetExperiencePoints, 0, "lGetExperiencePoints", 0);
    lua_setfield(L, t, "GetExperiencePoints");
    hks_pushnamedcclosure(L, lGetExperienceForNextLevel, 0, "lGetExperienceForNextLevel", 0);
    lua_setfield(L, t, "GetExperienceForNextLevel");
    hks_pushnamedcclosure(L, lChangeExperience, 0, "lChangeExperience", 0);
    lua_setfield(L, t, "ChangeExperience");
    hks_pushnamedcclosure(L, lSetExperienceLocked, 0, "lSetExperienceLocked", 0);
    lua_setfield(L, t, "SetExperienceLocked");
    hks_pushnamedcclosure(L, lHasPromotion, 0, "lHasPromotion", 0);
    lua_setfield(L, t, "HasPromotion");
    hks_pushnamedcclosure(L, lSetPromotion, 0, "lSetPromotion", 0);
    lua_setfield(L, t, "SetPromotion");
    hks_pushnamedcclosure(L, lChangeStoredPromotions, 0, "lChangeStoredPromotions", 0);
    lua_setfield(L, t, "ChangeStoredPromotions");
    hks_pushnamedcclosure(L, lCanPromote, 0, "lCanPromote", 0);
    lua_setfield(L, t, "CanPromote");
    hks_pushnamedcclosure(L, lGetVeteranName, 0, "lGetVeteranName", 0);
    lua_setfield(L, t, "GetVeteranName");
    hks_pushnamedcclosure(L, lSetVeteranName, 0, "lSetVeteranName", 0);
    lua_setfield(L, t, "SetVeteranName");
}

// Linux XP2 RVA 0x2ce4300
int32 IUnitExperience::lCanPromote(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Unit::Experience::CanPromote);
}

// Linux XP2 RVA 0x2ce42f0
int32 IUnitExperience::lChangeStoredPromotions(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Experience::ChangeStoredPromotions);
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce4190
int32 IUnitExperience::lGetVeteranName(lua_State * L) {
    lua_pushstring(L, GetInstance(L, 1, true)->GetVeteranName().c_str());
    return 1;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce41d0
int32 IUnitExperience::lSetVeteranName(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1> basicT(lua_tostring(L, 2));
    if (!basicT.IsEmpty()) {
        instance->SetVeteranName(basicT);
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua
