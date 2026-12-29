#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapResourceBuilder.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlot.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccabc0
void IMapResourceBuilder::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lSetResourceType, "SetResourceType");
    RegisterMethod(L, lSetResourceCount, "SetResourceCount");
    RegisterMethod(L, lGetAdjacentResourceCount, "GetAdjacentResourceCount");
    RegisterMethod(L, lChangeResourceCount, "ChangeResourceCount");
    RegisterMethod(L, lCanHaveResource, "CanHaveResource");
}

// Linux XP2 RVA 0x2ccac30
int32_t IMapResourceBuilder::lSetResourceType(lua_State * L) {
    auto * plot = IMapPlot::GetInstance(L, 1, true);
    const auto resource = GameCore::Types::GetIndex(
        static_cast<GameCore::ResourceTypes>(luaL_checkinteger(L, 2)));
    int count = 0;
    if (resource != static_cast<GameCore::ResourceTypes>(-1)) count = static_cast<int>(luaL_checkinteger(L, 3))
       ;
    GameCore::Context::Globals::EditMap()->GetResourceBuilder().SetResourceType(
        plot, resource, count);
    return 0;
}

// Linux XP2 RVA 0x2ccaca0
int32_t IMapResourceBuilder::lSetResourceCount(lua_State * L) {
    auto * plot = IMapPlot::GetInstance(L, 1, true);
    const int count = luaL_checkinteger(L, 2) > 0
        ? static_cast<int>(luaL_checkinteger(L, 2))
        : 0;
    GameCore::Context::Globals::EditMap()->GetResourceBuilder().SetResourceCount(
        plot, count);
    return 0;
}

// Linux XP2 RVA 0x2ccad10
int32_t IMapResourceBuilder::lGetAdjacentResourceCount(lua_State * L) {
    GameCore::PlotCoord location;
    int count = 0;
    if (IMapPlot::GetPlotLocation(L, &location, 1, 0, nullptr)) {
        const auto * map = GameCore::Context::Globals::GetMap();
        for (int direction = 0; direction < 6; ++direction) {
            const auto * plot = map->GetAdjacentPlot(
                location, static_cast<GameCore::DirectionTypes>(direction));
            if (plot) count += plot->GetResourceCount();
        }
    }
    lua_pushinteger(L, count);
    return 1;
}

// Linux XP2 RVA 0x2ccada0
int32_t IMapResourceBuilder::lChangeResourceCount(lua_State * L) {
    auto * plot = IMapPlot::GetInstance(L, 1, true);
    const int count = static_cast<int>(luaL_checkinteger(L, 2));
    GameCore::Context::Globals::EditMap()->GetResourceBuilder().ChangeResourceCount(
        plot, count);
    return 0;
}

// Linux XP2 RVA 0x2ccadf0
int32_t IMapResourceBuilder::lCanHaveResource(lua_State * L) {
    auto * plot = IMapPlot::GetInstance(L, 1, true);
    const auto * resource = GameCore::Definitions::GetResourceDefinitions().Find(static_cast<unsigned>(luaL_checkinteger(L, 2)));
    if (resource) {
        const auto index = static_cast<GameCore::ResourceTypes>(resource->GetCollectionIndex());
        const auto * map = GameCore::Context::Globals::GetMap();
        lua_pushboolean(L, map->GetResourceBuilder().CanHaveResource(plot, index, false));
    }
    return 1;
}

} // namespace GameCore::Lua
