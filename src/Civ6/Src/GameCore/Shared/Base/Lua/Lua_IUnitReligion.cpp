#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnitReligion.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnitReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce5a70
void IUnitReligion::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetReligiousStrength, 0, "lGetReligiousStrength", 0);
    lua_setfield(L, t, "GetReligiousStrength");
    hks_pushnamedcclosure(L, lChangeReligiousStrength, 0, "lChangeReligiousStrength", 0);
    lua_setfield(L, t, "ChangeReligiousStrength");
    hks_pushnamedcclosure(L, lGetReligionType, 0, "lGetReligionType", 0);
    lua_setfield(L, t, "GetReligionType");
    hks_pushnamedcclosure(L, lSetReligionType, 0, "lSetReligionType", 0);
    lua_setfield(L, t, "SetReligionType");
    hks_pushnamedcclosure(L, lGetSpreadCharges, 0, "lGetSpreadCharges", 0);
    lua_setfield(L, t, "GetSpreadCharges");
    hks_pushnamedcclosure(L, lChangeSpreadCharges, 0, "lChangeSpreadCharges", 0);
    lua_setfield(L, t, "ChangeSpreadCharges");
    hks_pushnamedcclosure(L, lGetReligiousHealCharges, 0, "lGetReligiousHealCharges", 0);
    lua_setfield(L, t, "GetReligiousHealCharges");
    hks_pushnamedcclosure(L, lChangeReligiousHealCharges, 0, "lChangeReligiousHealCharges", 0);
    lua_setfield(L, t, "ChangeReligiousHealCharges");
    hks_pushnamedcclosure(L, lGetNWDeferredCharges, 0, "lGetNWDeferredCharges", 0);
    lua_setfield(L, t, "GetNWDeferredCharges");
    hks_pushnamedcclosure(L, lChangeNWDeferredCharges, 0, "lChangeNWDeferredCharges", 0);
    lua_setfield(L, t, "ChangeNWDeferredCharges");
    hks_pushnamedcclosure(L, lGetInitiationYield, 0, "lGetInitiationYield", 0);
    lua_setfield(L, t, "GetInitiationYield");
    hks_pushnamedcclosure(L, lSetInitiationYield, 0, "lSetInitiationYield", 0);
    lua_setfield(L, t, "SetInitiationYield");
    hks_pushnamedcclosure(L, lGetInitiationAmount, 0, "lGetInitiationAmount", 0);
    lua_setfield(L, t, "GetInitiationAmount");
    hks_pushnamedcclosure(L, lSetInitiationAmount, 0, "lSetInitiationAmount", 0);
    lua_setfield(L, t, "SetInitiationAmount");
    hks_pushnamedcclosure(L, lGetEvictPercent, 0, "lGetEvictPercent", 0);
    lua_setfield(L, t, "GetEvictPercent");
    hks_pushnamedcclosure(L, lSetEvictPercent, 0, "lSetEvictPercent", 0);
    lua_setfield(L, t, "SetEvictPercent");
    hks_pushnamedcclosure(L, lChangeEvictPercent, 0, "lChangeEvictPercent", 0);
    lua_setfield(L, t, "ChangeEvictPercent");
    hks_pushnamedcclosure(L, lGetForeignSpreadModifier, 0, "lGetForeignSpreadModifier", 0);
    lua_setfield(L, t, "GetForeignSpreadModifier");
    hks_pushnamedcclosure(L, lSetForeignSpreadModifier, 0, "lSetForeignSpreadModifier", 0);
    lua_setfield(L, t, "SetForeignSpreadModifier");
    hks_pushnamedcclosure(L, lChangeForeignSpreadModifier, 0, "lChangeForeignSpreadModifier", 0);
    lua_setfield(L, t, "ChangeForeignSpreadModifier");
    hks_pushnamedcclosure(L, lIsConvertsBarbarians, 0, "lIsConvertsBarbarians", 0);
    lua_setfield(L, t, "IsConvertsBarbarians");
    hks_pushnamedcclosure(L, lSetConvertsBarbarians, 0, "lSetConvertsBarbarians", 0);
    lua_setfield(L, t, "SetConvertsBarbarians");
    hks_pushnamedcclosure(L, lIsNoForeignSpread, 0, "lIsNoForeignSpread", 0);
    lua_setfield(L, t, "IsNoForeignSpread");
    hks_pushnamedcclosure(L, lSetNoForeignSpread, 0, "lSetNoForeignSpread", 0);
    lua_setfield(L, t, "SetNoForeignSpread");
    hks_pushnamedcclosure(L, lIsRelicUponDeath, 0, "lIsRelicUponDeath", 0);
    lua_setfield(L, t, "IsRelicUponDeath");
    hks_pushnamedcclosure(L, lSetRelicUponDeath, 0, "lSetRelicUponDeath", 0);
    lua_setfield(L, t, "SetRelicUponDeath");
}

// Linux XP2 RVA 0x2ce5f00
int32 IUnitReligion::lSetReligionType(lua_State* L) {
    auto* religion = GetInstance(L, 1, true);
    if (religion && lua_gettop(L) >= 2)
        religion->SetReligionType(ReligionTypes(Utility::GetNumberOrHash(L, 2)));
    return 0;
}

// Linux XP2 RVA 0x2ce5f50
void IUnitReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
