#include "auto/GameCore/Cache/Unit/Instance.inl"
#include "auto/GameCore/Unit/Instance.inl"
#include "GameCore/Cache/Unit/PlotList.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Functions.hpp"
#include "GameCore/Cache/Unit/RockBand.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/Cache/UnitRockBand/EventStream/Entry.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "au/GameCore/Cache/Unit/RockBand.cpp.h"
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

} // namespace GameCore::Cache::Unit

namespace GameCore::Cache::Unit {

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
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Movement/PlotEntry.inl"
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
