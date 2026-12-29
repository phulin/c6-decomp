#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapImprovementBuilder.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc6a10
void IMapImprovementBuilder::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lSetImprovementType, "SetImprovementType");
    RegisterMethod(L, lSetImprovementPillaged, "SetImprovementPillaged");
    RegisterMethod(L, lCanHaveImprovement, "CanHaveImprovement");
}

// Linux XP2 RVA 0x2cc6a60
int32 IMapImprovementBuilder::lSetImprovementType(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1, true);
    const auto type = ImprovementTypes(luaL_checkinteger(L, 2));
    const auto player = int(type) == -1 ? PlayerTypes(-1) : PlayerTypes(luaL_checkinteger(L, 3));
    Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementType(
        plot, type, player, DirectionTypes(-1), false);
    return 0;
}

// Linux XP2 RVA 0x2cc6b30
int32 IMapImprovementBuilder::lCanHaveImprovement(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1, true);
    const auto type = ImprovementTypes(luaL_checkinteger(L, 2));
    const auto player = PlayerTypes(luaL_checkinteger(L, 3));
    lua_pushboolean(L, Context::Globals::GetMap()->GetImprovementBuilder().CanHaveImprovement(
        plot, type, player, false));
    return 1;
}

// Linux XP2 RVA 0x2cc6ad0
int32 IMapImprovementBuilder::lSetImprovementPillaged(lua_State * L) {
    auto* instance = GameCore::Lua::IMapPlot::GetInstance(L, 1, true);
    const auto value = lua_toboolean(L, 2);
    GameCore::Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementPillaged(instance, value, static_cast<GameCore::PlayerTypes>(-1));
    return 0;
}

} // namespace GameCore::Lua
