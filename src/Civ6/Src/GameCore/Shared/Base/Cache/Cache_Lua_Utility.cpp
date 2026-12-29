#include "Reconstruction/inc/GameCore/Cache/Lua/Utility/Functions.hpp"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlot.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/Lua/Lua_Types.parts/Table.inl"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "CivTech/Libs/Lua/Lua_Types.parts/Table.auto.inl"

namespace GameCore::Cache::Lua::Utility {

// Linux XP2 RVA 0x27bada0
uint GetTypeHash(lua_State* L, int iStackPosition) {
    if (lua_isnumber(L, iStackPosition)) return lua_tointeger(L, iStackPosition);
    if (lua_isstring(L, iStackPosition)) {
        if (const char* type = lua_tostring(L, iStackPosition)) return GameCore::Utilities::MakeHash(type);
    }
    return 0;
}

// Linux XP2 RVA 0x27bae00
bool GetPlotIndex(lua_State* L, int* piPlotIndex, int iParamIndex, int iExtraParameters, int* piNextParamIndex) {
    const int count = lua_gettop(L) + (1 - iParamIndex - iExtraParameters);
    if (count == 2) {
        const int x = lua_tointeger(L, iParamIndex);
        const int y = lua_tointeger(L, iParamIndex + 1);
        if (x != -9999 && y != -9999) *piPlotIndex = Context::GetMap().GetPlotIndex(x, y);
        else *piPlotIndex = -1;
        if (piNextParamIndex) *piNextParamIndex = iParamIndex + 2;
        return true;
    }
    if (count == 1) {
        if (GameCore::Lua::CheckScopedInstanceType(L, iParamIndex, GameCore::Lua::IMapPlot::GetTypeName())) {
            const auto* plot = GameCore::Lua::IMapPlot::GetInstance(L, iParamIndex, true);
            *piPlotIndex = plot ? plot->GetIndex() : -1;
        } else if (lua_istable(L, iParamIndex)) {
            ::Lua::Table table(L, iParamIndex);
            if (table.Valid()) {
                const auto x = table["x"];
                const auto y = table["y"];
                if (x.Exists() && y.Exists())
                    *piPlotIndex = Context::GetMap().GetPlotIndex(static_cast<int>(x), static_cast<int>(y));
            } else {
                *piPlotIndex = -1;
            }
        } else {
            *piPlotIndex = lua_tointeger(L, iParamIndex);
        }
        if (piNextParamIndex) *piNextParamIndex = iParamIndex + 1;
        return true;
    }
    if (piNextParamIndex) *piNextParamIndex = iParamIndex;
    return false;
}

// Linux XP2 RVA 0x27bb010
bool GetPlotLocation(lua_State* L, GameCore::PlotCoord* pPlotLocation, int iParamIndex, int iExtraParameters,
                     int* piNextParamIndex) {
    const int count = lua_gettop(L) + (1 - iParamIndex - iExtraParameters);
    if (count == 2) {
        pPlotLocation->x = lua_tointeger(L, iParamIndex);
        pPlotLocation->y = lua_tointeger(L, iParamIndex + 1);
        if (piNextParamIndex) *piNextParamIndex = iParamIndex + 2;
        return true;
    }
    if (count == 1) {
        if (GameCore::Lua::CheckScopedInstanceType(L, iParamIndex, GameCore::Lua::IMapPlot::GetTypeName())) {
            if (const auto* plot = GameCore::Lua::IMapPlot::GetInstance(L, iParamIndex, true)) {
                *pPlotLocation = plot->GetLocation();
            } else {
                pPlotLocation->x = -1;
                pPlotLocation->y = -1;
            }
        } else {
            const int index = lua_tointeger(L, iParamIndex);
            *pPlotLocation = Context::GetMap().GetPlotXY(index);
        }
        if (piNextParamIndex) *piNextParamIndex = iParamIndex + 1;
        return true;
    }
    if (piNextParamIndex) *piNextParamIndex = iParamIndex;
    return false;
}

} // namespace GameCore::Cache::Lua::Utility

namespace GameCore::Cache::Lua::Utility {

// Linux XP2 RVA 0x27bb110
bool GetPlotInstance(lua_State * L, const GameCore::Cache::Map::Plot::Instance ** ppkPlot, int iParamIndex, int iExtraParameters, int * piNextParamIndex) {
    switch (lua_gettop(L) - iParamIndex - iExtraParameters + 1) {
    case 1:
        if (GameCore::Lua::CheckScopedInstanceType(L, iParamIndex, GameCore::Lua::IMapPlot::GetTypeName()))
            *ppkPlot = reinterpret_cast<const GameCore::Cache::Map::Plot::Instance*>(GameCore::Lua::IMapPlot::GetInstance(L, iParamIndex, true));
        else
            *ppkPlot = GameCore::Cache::Context::GetMap().GetPlotByIndex(lua_tointeger(L, iParamIndex));
        if (piNextParamIndex) *piNextParamIndex = iParamIndex + 1;
        return true;
    case 2: {
        const int x = lua_tointeger(L, iParamIndex);
        const int y = lua_tointeger(L, iParamIndex + 1);
        *ppkPlot = GameCore::Cache::Context::GetMap().GetPlot(x, y);
        if (piNextParamIndex) *piNextParamIndex = iParamIndex + 2;
        return true;
    }
    }
    if (piNextParamIndex) *piNextParamIndex = iParamIndex;
    return false;
}

} // namespace GameCore::Cache::Lua::Utility
