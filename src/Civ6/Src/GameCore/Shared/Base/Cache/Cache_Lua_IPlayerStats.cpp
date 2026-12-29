#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerStats.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Stats.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttributeModifier.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerStats.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a7c00
void IPlayerStats::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IPlayerStats.cpp"),
            27, 51, 0) IPlayerStats());
    }
}

// Linux XP2 RVA 0x27a7c80
void IPlayerStats::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetNumTechsResearched, 0, "lGetNumTechsResearched", 0);
    lua_setfield(L, t, "GetNumTechsResearched");
    hks_pushnamedcclosure(L, lGetNumCivicsCompleted, 0, "lGetNumCivicsCompleted", 0);
    lua_setfield(L, t, "GetNumCivicsCompleted");
    hks_pushnamedcclosure(L, lGetMilitaryStrength, 0, "lGetMilitaryStrength", 0);
    lua_setfield(L, t, "GetMilitaryStrength");
    hks_pushnamedcclosure(L, lGetMilitaryStrengthWithoutTreasury, 0, "lGetMilitaryStrengthWithoutTreasury", 0);
    lua_setfield(L, t, "GetMilitaryStrengthWithoutTreasury");
    hks_pushnamedcclosure(L, lGetNumProjectsAdvanced, 0, "lGetNumProjectsAdvanced", 0);
    lua_setfield(L, t, "GetNumProjectsAdvanced");
    hks_pushnamedcclosure(L, lGetNumCitiesFollowingReligion, 0, "lGetNumCitiesFollowingReligion", 0);
    lua_setfield(L, t, "GetNumCitiesFollowingReligion");
    hks_pushnamedcclosure(L, lGetTourism, 0, "lGetTourism", 0);
    lua_setfield(L, t, "GetTourism");
    hks_pushnamedcclosure(L, lGetTourismToolTip, 0, "lGetTourismToolTip", 0);
    lua_setfield(L, t, "GetTourismToolTip");
    hks_pushnamedcclosure(L, lGetNumBuildingsOfType, 0, "lGetNumBuildingsOfType", 0);
    lua_setfield(L, t, "GetNumBuildingsOfType");
}

// Linux XP2 RVA 0x27a7c70
void IPlayerStats::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
