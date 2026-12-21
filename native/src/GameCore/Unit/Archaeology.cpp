#include "GameCore/Unit/Archaeology.hpp"
#include "GameCore/ParentPtr.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x203b770
IDType Archaeology::GetHomeCityID() const {
    return m_kVariants.m_kHomeCityID;
}

// Linux XP2 RVA 0x203b7a0
bool Archaeology::IsCanExtractSeaArtifacts() const {
    return m_kVariants.m_bCanExtractSeaArtifacts;
}

// Linux XP2 RVA 0x24228c0
void Archaeology::SetCanExtractSeaArtifacts(bool bNewValue) {
    m_kVariants.m_bCanExtractSeaArtifacts = bNewValue;
}

// Linux XP2 RVA 0x265b2d0
GreatWorkListIndex Archaeology::GetGreatWorkIndex() const {
    return m_kVariants.m_iGreatWorkIndex;
}

// Linux XP2 RVA 0x26b22f0
bool Archaeology::IsChoosingArtifact() const {
    return m_kVariants.m_bChoosingArtifact;
}

// Linux XP2 RVA 0x26b2320
BuildingTypes Archaeology::GetHomeBuilding() const {
    return m_kVariants.m_eHomeBuilding;
}

// Linux XP2 RVA 0x297aba0
void Archaeology::SetArtifactIndex(int iValue) {
    m_kVariants.m_iArtifactIndex = iValue;
}

// Linux XP2 RVA 0x297abb0
void Archaeology::SetGreatWorkIndex(GreatWorkListIndex iValue) {
    m_kVariants.m_iGreatWorkIndex = iValue;
}

// Linux XP2 RVA 0x2b59770
void Archaeology::SetChoosingArtifact(bool bNewValue) {
    m_kVariants.m_bChoosingArtifact = bNewValue;
}

// Linux XP2 RVA 0x2c12090
void Archaeology::Initialize(Instance* pUnit) {
    m_pUnit = pUnit;
    Reset();
}

// Linux XP2 RVA 0x2d9dc90
int Archaeology::GetArtifactIndex() const {
    return m_kVariants.m_iArtifactIndex;
}

// Linux XP2 RVA 0x2c12010
Archaeology::Archaeology() = default;

// Linux XP2 RVA 0x2c39e90
Archaeology& Archaeology::operator=(Archaeology && rhs) = default;

// Linux XP2 RVA 0x2c120d0
void Archaeology::Reset() {
    m_kVariants = {~0u, BuildingTypes::NO_BUILDING, -1, GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM, false, false};
    m_homeCityDestroyed.Unsubscribe();
}

// Linux XP2 RVA 0x2c120f0
void Archaeology::OnHomeCityDestroyed(City::Instance* city, BuildingTypes building, int, bool) {
    if (city && m_pUnit != nullptr && city->GetOwner() == m_pUnit->GetOwner() &&
        city->GetID() == m_kVariants.m_kHomeCityID && building == m_kVariants.m_eHomeBuilding) {
        Manager::Edit().DestroyUnit(m_pUnit.edit(), true);
    }
}

} // namespace GameCore::Unit
