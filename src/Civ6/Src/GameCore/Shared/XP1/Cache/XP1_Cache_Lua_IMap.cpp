#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.h"

#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"

#include "CivTech/Libs/Lua/Lua_Types.h"

#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IMap.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IMap.h"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280e970
void IMap::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\XP1\Cache\XP1_Cache_Lua_IMap.cpp)", "Shared/XP1/Cache/XP1_Cache_Lua_IMap.cpp"),
            24, 51, 0) IMap());
    }
    RegisterMethods(L);
}

// Linux XP2 RVA 0x280e9e0
void IMap::RegisterMembers(lua_State * L) {
    GameCore::Cache::Lua::IMap::RegisterMembers(L);
    RegisterMethod(L, lGetContinentPlotsLoyalty, "GetContinentPlotsLoyalty");
}

// Linux XP2 RVA 0x280ea00
int32 IMap::lGetContinentPlotsLoyalty(lua_State * L) {
    ::Lua::Table tPlotsTable = ::Lua::Table::Create(L, 0, 0);
    const GameCore::PlayerTypes localPlayer = GameCore::Cache::Context::GetLocalPlayer();
    if (localPlayer > GameCore::PlayerTypes::NO_PLAYER) {
        const auto& playerVis = GameCore::Cache::Context::GetMap().GetPlayerVisibility(localPlayer);
        const int iTotalPlots = GameCore::Cache::Context::GetMap().GetPlotCount();
        for (int iPlotIndex = 0; iPlotIndex < iTotalPlots; ++iPlotIndex) {
            const auto* pkPlot = GameCore::Cache::Context::GetMap().GetPlotByIndex(iPlotIndex);
            const int x = pkPlot->GetX();
            const int y = pkPlot->GetY();
            if (pkPlot->IsValidFoundLocation() ||
                (pkPlot->GetOwner() == localPlayer &&
                 GameCore::City::Placement::IsValidFoundLocation(localPlayer, x, y) ==
                     GameCore::City::Placement::PLACEMENT_RESULT(1))) {
                if (playerVis.IsVisible(x, y) || playerVis.IsRevealed(x, y)) {
                    const GameCore::FixedPoint xLoyaltyRate =
                        GameCore::City::CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(
                            localPlayer, pkPlot->GetLocation(), false);
                    const int loyalty = xLoyaltyRate.AsInt();
                    if (loyalty < 0) {
                        tPlotsTable[iPlotIndex] = loyalty;
                    }
                }
            }
        }
    }
    tPlotsTable.Push();
    return 1;
}

} // namespace GameCore::Cache::Lua::XP1
