#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Unit_PlotList.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Reconstruction/inc/GameCore/Unit/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_RockBand_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include <cstring>

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x2807f10
RockBand::RockBand(GameCore::Cache::Unit::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x2807fc0
void RockBand::Update(const GameCore::Cache::UnitRockBand::EventStream::Entry & kEntry, bool) {
    std::memcpy(&m_Variants, &kEntry.m_kVariants, 10);
}

// Linux XP2 RVA 0x2808000
bool RockBand::IsMaxLevel() const {
    return m_Variants.m_bMaxLevel;
}

// Linux XP2 RVA 0x2808010
bool RockBand::IsMaxPromotions() const {
    return m_Variants.m_bMaxPromotions;
}

// Linux XP2 RVA 0x2808070
GameCore::Cache::Unit::Instance * RockBand::GetUnit() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x2808020
void RockBand::GetActivationPlots(GameCore::Cache::Unit::PlotList & kPlots, int range) const {
    auto* unit = GameCore::Unit::CManager::GetUnit(GetUnit()->GetComponentID());
    if (unit) {
        unit->GetRockBand().GetActivationPlots(kPlots, range);
        return;
    }
}

} // namespace GameCore::Cache::Unit

#ifdef _MSC_VER
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
namespace GameCore::Cache::Unit {

void RockBand::GetAreaHighlightPlots(PlotList& plots) const {
    if (!GetUnit()) return;
    plots.clear();
    const auto& map = Context::GetMap();
    const int radius = GetUnit()->GetMaxMoves();
    for (int dx = -radius; dx <= radius; ++dx) {
        for (int dy = -radius; dy <= radius; ++dy) {
            if (const auto* plot = map.GetPlotFromDeltaWithRangeCheck(GetUnit()->GetLocation(), dx, dy, radius))
                plots.push_back(GameCore::Unit::Movement::PlotEntry(plot->GetIndex()));
        }
    }
}

} // namespace GameCore::Cache::Unit
#endif

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x2807f20
void RockBand::Initialize(const GameCore::Unit::RockBand* pkSource, bool) { Update(pkSource, false, false); }

// Linux XP2 RVA 0x2807f30
void RockBand::Update(const GameCore::Unit::RockBand* pkSource, bool, bool bSyncCheck) {
    if (bSyncCheck) {
        GameCore::UnitRockBand::Reflection::Variants1 kVariants;
        Fill(pkSource, &kVariants);
    }
    Fill(pkSource, &m_Variants);
}

// Linux XP2 RVA 0x2807f80
void RockBand::Fill(const GameCore::Unit::RockBand* pkSource, GameCore::UnitRockBand::Reflection::Variants1* pkBuffer) {
    pkBuffer->m_iRockBandLevel = pkSource->GetLevel();
    pkBuffer->m_iAlbumSales = pkSource->GetAlbumSales();
    pkBuffer->m_bMaxLevel = pkSource->IsMaxLevel();
    pkBuffer->m_bMaxPromotions = pkSource->IsMaxPromotions();
}

} // namespace GameCore::Cache::Unit

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.h"

#ifndef _MSC_VER
namespace GameCore::Cache::Unit {

int RockBand::GetRockBandLevel() const {
    return m_Variants.m_iRockBandLevel;
}

int RockBand::GetAlbumSales() const {
    return m_Variants.m_iAlbumSales;
}

} // namespace GameCore::Cache::Unit
#endif

#ifdef _MSC_VER
namespace GameCore::Cache::Unit {

int RockBand::GetRockBandLevel() const {
    return m_Variants.m_iRockBandLevel;
}

int RockBand::GetAlbumSales() const {
    return m_Variants.m_iAlbumSales;
}

} // namespace GameCore::Cache::Unit
#endif
