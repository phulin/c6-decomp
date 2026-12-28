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

// Linux XP2 RVA 0x2807fe0
int RockBand::GetRockBandLevel() const {
    return m_Variants.m_iRockBandLevel;
}

// Linux XP2 RVA 0x2807ff0
int RockBand::GetAlbumSales() const {
    return m_Variants.m_iAlbumSales;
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
