#include "GameCore/Cache/Lua/IUnitExperience.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Unit/Experience.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27af6a0
const char * IUnitExperience::GetTypeName() { return "CacheUnitExperience"; }

// Linux XP2 RVA 0x27b0560
void IUnitExperience::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27b04f0
void IUnitExperience::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnitExperience.cpp",
            26, 51, 0) IUnitExperience());
    }
}

// Linux XP2 RVA 0x27b0570
void IUnitExperience::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetUnit, 0, "lGetUnit", 0);
    lua_setfield(L, t, "GetUnit");
    hks_pushnamedcclosure(L, lGetExperiencePoints, 0, "lGetExperiencePoints", 0);
    lua_setfield(L, t, "GetExperiencePoints");
    hks_pushnamedcclosure(L, lGetExperienceForNextLevel, 0, "lGetExperienceForNextLevel", 0);
    lua_setfield(L, t, "GetExperienceForNextLevel");
    hks_pushnamedcclosure(L, lGetLevel, 0, "lGetLevel", 0);
    lua_setfield(L, t, "GetLevel");
    hks_pushnamedcclosure(L, lHasPromotion, 0, "lHasPromotion", 0);
    lua_setfield(L, t, "HasPromotion");
    hks_pushnamedcclosure(L, lGetPromotions, 0, "lGetPromotions", 0);
    lua_setfield(L, t, "GetPromotions");
    hks_pushnamedcclosure(L, lGetVeteranName, 0, "lGetVeteranName", 0);
    lua_setfield(L, t, "GetVeteranName");
}

} // namespace GameCore::Cache::Lua
