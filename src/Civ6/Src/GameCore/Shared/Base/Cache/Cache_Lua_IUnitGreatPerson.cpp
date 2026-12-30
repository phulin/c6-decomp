#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnitGreatPerson.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_GreatPerson.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27b0a40
void IUnitGreatPerson::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Cache\Cache_Lua_IUnitGreatPerson.cpp)", "Shared/Base/Cache/Cache_Lua_IUnitGreatPerson.cpp"),
            27, 51, 0) IUnitGreatPerson());
    }
}

// Linux XP2 RVA 0x27b0ac0
void IUnitGreatPerson::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lIsGreatPerson, 0, "lIsGreatPerson", 0);
    lua_setfield(L, t, "IsGreatPerson");
    hks_pushnamedcclosure(L, lGetIndividual, 0, "lGetIndividual", 0);
    lua_setfield(L, t, "GetIndividual");
    hks_pushnamedcclosure(L, lGetClass, 0, "lGetClass", 0);
    lua_setfield(L, t, "GetClass");
    hks_pushnamedcclosure(L, lGetActionCharges, 0, "lGetActionCharges", 0);
    lua_setfield(L, t, "GetActionCharges");
    hks_pushnamedcclosure(L, lHasPassiveEffect, 0, "lHasPassiveEffect", 0);
    lua_setfield(L, t, "HasPassiveEffect");
    hks_pushnamedcclosure(L, lGetPassiveNameText, 0, "lGetPassiveNameText", 0);
    lua_setfield(L, t, "GetPassiveNameText");
    hks_pushnamedcclosure(L, lGetPassiveEffectText, 0, "lGetPassiveEffectText", 0);
    lua_setfield(L, t, "GetPassiveEffectText");
    hks_pushnamedcclosure(L, lGetActivationHighlightPlots, 0, "lGetActivationHighlightPlots", 0);
    lua_setfield(L, t, "GetActivationHighlightPlots");
    hks_pushnamedcclosure(L, lGetAreaHighlightPlots, 0, "lGetAreaHighlightPlots", 0);
    lua_setfield(L, t, "GetAreaHighlightPlots");
    hks_pushnamedcclosure(L, lGetUnit, 0, "lGetUnit", 0);
    lua_setfield(L, t, "GetUnit");
}

// Linux XP2 RVA 0x27b0c90
int32 IUnitGreatPerson::lGetPassiveNameText(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushstring(L, instance->GetPassiveNameText().c_str());
    return 1;
}

// Linux XP2 RVA 0x27b0cf0
int32 IUnitGreatPerson::lGetPassiveEffectText(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushstring(L, instance->GetPassiveEffectText().c_str());
    return 1;
}

// Linux XP2 RVA 0x27b0d50
int32 IUnitGreatPerson::lGetActivationHighlightPlots(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    const int range = luaL_optinteger(L, 2, -1);
    Unit::PlotList plots;
    unit->GetActivationPlots(plots, range);
    if (plots.size() != 0) {
        lua_createtable(L, plots.size(), 0);
        for (int i = 0; i < static_cast<int>(plots.size()); ++i) {
            lua_pushinteger(L, plots[i].plotIndex);
            lua_rawseti(L, -2, i + 1);
        }
    }
    return 1;
}

// Linux XP2 RVA 0x27b0e40
int32 IUnitGreatPerson::lGetAreaHighlightPlots(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    Unit::PlotList plots;
    unit->GetAreaHighlightPlots(plots);
    if (plots.size() != 0) {
        lua_createtable(L, plots.size(), 0);
        for (int i = 0; i < static_cast<int>(plots.size()); ++i) {
            lua_pushinteger(L, plots[i].plotIndex);
            lua_rawseti(L, -2, i + 1);
        }
    }
    return 1;
}

// Linux XP2 RVA 0x27b0f30
int32 IUnitGreatPerson::lGetUnit(lua_State* L) {
    IUnit::Push(L, GetInstance(L, 1, true)->GetUnit());
    return 1;
}

// Linux XP2 RVA 0x27b0ab0
void IUnitGreatPerson::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
