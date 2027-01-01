#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/Platform/Common/Platform_Assert.h"

#include "CivTech/Libs/Platform/Common/Platform_dprintf.h"

#include "CivTech/Libs/String/Common/String_Encoding.h"

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnitExperience.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Lua {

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

// Linux XP2 RVA 0x2ce4280
void IUnitExperience::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ce4190
int32 IUnitExperience::lGetVeteranName(lua_State * L) {
    lua_pushstring(L, GetInstance(L, 1, true)->GetVeteranName().c_str());
    return 1;
}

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
