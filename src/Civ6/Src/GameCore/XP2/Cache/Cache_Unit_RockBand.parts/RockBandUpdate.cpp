#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "au/GameCore/Cache/Unit/RockBandUpdate.cpp.h"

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
