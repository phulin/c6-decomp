#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "CivTech/Libs/Lua/Lua_Types.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Reconstruction/inc/GameCore/City/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/GreatPersonIndividualReference.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.parts/Build.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.parts/StaticVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/XP1/IMap.cpp.h"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280e9e0
void IMap::RegisterMembers(lua_State * L) {
    GameCore::Cache::Lua::IMap::RegisterMembers(L);
    RegisterMethod(L, lGetContinentPlotsLoyalty, "GetContinentPlotsLoyalty");
}

// Linux XP2 RVA 0x280e970
void IMap::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_XP1_CACHE("XP1_Cache_Lua_IMap.cpp"),
            24, 51, 0) IMap());
    }
    RegisterMethods(L);
}

} // namespace GameCore::Cache::Lua::XP1

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280ea00
int32 IMap::lGetContinentPlotsLoyalty(lua_State * L) {
    auto create = ::Lua::Table::Create(L, 0, 0);
    const auto localPlayer = GameCore::Cache::Context::GetLocalPlayer();
    if (static_cast<int>(localPlayer) >= 0) {
        auto& map = GameCore::Cache::Context::GetMap();
        auto& playerVisibility = map.GetPlayerVisibility(localPlayer);
        const auto plotCount = GameCore::Cache::Context::GetMap().GetPlotCount();
        for (int i2 = 0; i2 < plotCount; ++i2) {
            auto& map2 = GameCore::Cache::Context::GetMap();
            auto* plotByIndex = map2.GetPlotByIndex(i2);
            const auto x = plotByIndex->GetX();
            const auto y = plotByIndex->GetY();
            if (plotByIndex->IsValidFoundLocation()) {
                if (!playerVisibility.IsVisible(x, y)) {
                    if (playerVisibility.IsRevealed(x, y)) {
                        const auto asInt = GameCore::City::CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(localPlayer, plotByIndex->GetLocation(), false).AsInt();
                        if (asInt < 0) create[i2] = asInt;
                    }
                } else {
                    const auto asInt2 = GameCore::City::CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(localPlayer, plotByIndex->GetLocation(), false).AsInt();
                    if (asInt2 < 0) create[i2] = asInt2;
                }
            } else {
                if (plotByIndex->GetOwner() == localPlayer && GameCore::City::Placement::IsValidFoundLocation(localPlayer, x, y) == static_cast<GameCore::City::Placement::PLACEMENT_RESULT>(1)) {
                    if (!playerVisibility.IsVisible(x, y)) {
                        if (playerVisibility.IsRevealed(x, y)) {
                            const auto asInt3 = GameCore::City::CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(localPlayer, plotByIndex->GetLocation(), false).AsInt();
                            if (asInt3 < 0) create[i2] = asInt3;
                        }
                    } else {
                        const auto asInt4 = GameCore::City::CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(localPlayer, plotByIndex->GetLocation(), false).AsInt();
                        if (asInt4 < 0) create[i2] = asInt4;
                    }
                }
            }
        }
    }
    create.Push();
    return 1;
}

} // namespace GameCore::Cache::Lua::XP1
