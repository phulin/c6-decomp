#include "GameCore/Cache/Unit/Archaeology.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/Cache/UnitArchaeology/EventStream/Entry.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Movement/PlotEntry.inl"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/Vector.inl"
#include "GameCore/Unit/Archaeology.hpp"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x27b03a0
int Archaeology::GetArtifactIndex() const {
    return m_Variants.m_iArtifactIndex;
}

// Linux XP2 RVA 0x27b0400
GameCore::GreatWorkListIndex Archaeology::GetGreatWorkIndex() const {
    return m_Variants.m_iGreatWorkIndex;
}

// Linux XP2 RVA 0x27b0460
GameCore::IDType Archaeology::GetHomeCityID() const {
    return m_Variants.m_kHomeCityID;
}

// Linux XP2 RVA 0x27b04c0
GameCore::BuildingTypes Archaeology::GetHomeBuilding() const {
    return m_Variants.m_eHomeBuilding;
}

// Linux XP2 RVA 0x27fcc60
Archaeology::Archaeology(GameCore::Cache::Unit::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27fcc70
void Archaeology::Initialize(const GameCore::Unit::Archaeology * pkUnitArchaeology, bool) {
    Update(pkUnitArchaeology, false, false);
}

// Linux XP2 RVA 0x27fcc80
void Archaeology::Update(const GameCore::Unit::Archaeology * pkUnitArchaeology, bool, bool bSyncCheck) {
    if (bSyncCheck) {
        decltype(m_Variants) check;
        Fill(pkUnitArchaeology, &check);
    }
    Fill(pkUnitArchaeology, &m_Variants);
}

// Linux XP2 RVA 0x27fccc0
void Archaeology::Fill(const GameCore::Unit::Archaeology * pkUnitArchaeology, Archaeology::Variants * pkBuffer) {
    if (!pkBuffer) return;
    *pkBuffer = pkUnitArchaeology->m_kVariants;
}

// Linux XP2 RVA 0x27fcce0
void Archaeology::Update(const GameCore::Cache::UnitArchaeology::EventStream::Entry & kEntry, bool) {
    m_Variants = kEntry.m_kVariants;
}

// Linux XP2 RVA 0x27fcd40
GameCore::Cache::Unit::Instance * Archaeology::GetUnit() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x27fccf0
void Archaeology::GetActivationPlots(PlotList& kPlots, int range) const {
    if (const auto* unit = GameCore::Unit::CManager::GetUnit(GetUnit()->GetComponentID())) unit->GetArchaeology().GetActivationPlots(kPlots, range);
}

// Linux XP2 RVA 0x27fcd50
void Archaeology::GetAreaHighlightPlots(PlotList& kPlots) const {
    if (GetUnit()) {
        kPlots.clear();
        const auto& map = Context::GetMap();
        const int radius = GetUnit()->GetMaxMoves();
        for (int dx = -radius; dx <= radius; ++dx) {
            for (int dy = -radius; dy <= radius; ++dy) {
                if (const auto* plot = map.GetPlotFromDeltaWithRangeCheck(GetUnit()->GetLocation(), dx, dy, radius))
                    kPlots.push_back(GameCore::Unit::Movement::PlotEntry(plot->GetIndex()));
            }
        }
    }
}

} // namespace GameCore::Cache::Unit
