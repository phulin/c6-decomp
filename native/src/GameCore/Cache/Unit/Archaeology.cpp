#include "GameCore/Cache/Unit/Archaeology.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/Cache/UnitArchaeology/EventStream/Entry.hpp"
#include "GameCore/Player/Operations/Manager.hpp"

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
    *pkBuffer = {pkUnitArchaeology->GetHomeCityID(), pkUnitArchaeology->GetHomeBuilding(),
                 pkUnitArchaeology->GetArtifactIndex(), pkUnitArchaeology->GetGreatWorkIndex(),
                 pkUnitArchaeology->IsCanExtractSeaArtifacts(), pkUnitArchaeology->IsChoosingArtifact()};
}

// Linux XP2 RVA 0x27fcce0
void Archaeology::Update(const GameCore::Cache::UnitArchaeology::EventStream::Entry & kEntry, bool) {
    m_Variants = kEntry.m_kVariants;
}

// Linux XP2 RVA 0x27fcd40
GameCore::Cache::Unit::Instance * Archaeology::GetUnit() const {
    return m_pkParent;
}

} // namespace GameCore::Cache::Unit
