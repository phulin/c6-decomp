#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Map/IInstance.inl"
#include "auto/GameCore/Cache/Map/Instance.inl"
#include "auto/GameCore/Map/Plot/Instance.inl"
#include "auto/GameCore/Cache/Map/Player/Visibility/Instance.inl"
#include "auto/GameCore/Cache/Map/Plot/Instance.inl"
#include "auto/GameCore/City/Placement.inl"
#include "Lua/Table.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Functions.hpp"
#include "GameCore/City/Placement.hpp"
#include "auto/GameEffects/GreatPersonIndividualReference.inl"
#include "auto/GameCore/City/Districts.inl"
#include "auto/GameCore/City/Operations/Build.inl"
#include "GameCore/Cache/Lua/XP1/IMap.hpp"
#include "Platform/Memory.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"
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
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IMap.cpp",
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
