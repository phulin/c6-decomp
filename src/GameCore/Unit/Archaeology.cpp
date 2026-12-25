#include "AutoVariableString.hpp"
#include "GameCore/Unit/Archaeology.hpp"
#include "GameCore/ParentPtr.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetResourceDefinitions.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Requirements/Results.hpp"
#include "GameCore/Unit/Movement/PlotEntry.inl"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"

#include <climits>

namespace GameCore::Unit {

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

// Linux XP2 RVA 0x2c12040
Archaeology::~Archaeology() {
    m_homeCityDestroyed.Unsubscribe();
}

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

// Linux XP2 RVA 0x2c11f70
void Archaeology::SetHomeCityCallback() {
    m_homeCityDestroyed.Unsubscribe();
    m_homeCityDestroyed = Context::Globals::GetGame()->GetSignals().OnBuildingDestroyed.Subscribe(
        Message::Slot(this, &Archaeology::OnHomeCityDestroyed));
}

// Linux XP2 RVA 0x2c121d0
void Archaeology::GetActivationPlots(Movement::PlotList& plotList, int range) const {
    plotList.clear();
    const auto& map = Map::GetInstance();
    const auto& visibility = Context::Globals::GetPlayerVisibility(m_pUnit->GetOwner());
    // Linux XP2 RVA 0x2c122d0
    const auto visit = [this, &visibility, &plotList](const Map::Plot::Instance* plot) {
        if (plot == nullptr) return;
        if (!visibility.IsRevealed(plot->GetLocation())) return;
        Requirements::Results results;
        if (!GetExtractArtifact(plot)) return;
        plotList.push_back(Movement::PlotEntry(plot->GetIndex()));
    };
    if (range != -1) {
        map.IterateNeighbors(m_pUnit->GetPlot(), range, visit);
    } else {
        const int plotCount = map.GetPlotCount();
        for (int i = 0; i < plotCount; ++i) visit(map.GetPlot(i));
    }
}

// Linux XP2 RVA 0x2c12390
bool Archaeology::GetExtractArtifact(const Map::Plot::Instance* pkPlot) const {
    if (pkPlot == nullptr) return false;
    if (m_pUnit == ParentPtr<Instance>(nullptr)) return false;
    const auto* unit = m_pUnit.get();
    const auto location = pkPlot->GetLocation();
    if (!Placement::IsValidLocation(unit, location, 0, nullptr, INT_MAX, {})) return false;
    const auto* definition = Definitions::GetUnitDefinitions().Find(static_cast<uint>(m_pUnit->GetType()));
    if (definition == nullptr || !definition->IsExtractsArtifacts()) return false;
    const auto& resources = Definitions::GetResourceDefinitions();
    const auto antiquitySite = resources.Find(Utilities::MakeHash("RESOURCE_ANTIQUITY_SITE"))->GetCollectionIndex();
    const auto resource = static_cast<uint>(pkPlot->GetResourceType());
    const bool isAntiquitySite = resource == antiquitySite;
    const auto shipwreck = resources.Find(Utilities::MakeHash("RESOURCE_SHIPWRECK"))->GetCollectionIndex();
    if (static_cast<uint>(pkPlot->GetResourceType()) == shipwreck)
        return m_pUnit->GetArchaeology().IsCanExtractSeaArtifacts() || resource == antiquitySite;
    return isAntiquitySite;
}

// Linux XP2 RVA 0x28bcd60
void Archaeology::SetHomeCityID(IDType iValue) {
    m_kVariants.m_kHomeCityID = iValue;
}

// Linux XP2 RVA 0x28bcd70
void Archaeology::SetHomeBuilding(BuildingTypes eNewValue) {
    m_kVariants.m_eHomeBuilding = eNewValue;
    SetHomeCityCallback();
}

// Linux XP2 RVA 0x2c12520
AutoVariableString Archaeology::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_kHomeCityID: %i m_eHomeBuilding: %i m_iArtifactIndex: %i m_iGreatWorkIndex: %i m_bCanExtractSeaArtifacts: %i: m_bChoosingArtifact: %i",
        m_kVariants.m_kHomeCityID, m_kVariants.m_eHomeBuilding, m_kVariants.m_iArtifactIndex,
        m_kVariants.m_iGreatWorkIndex, m_kVariants.m_bCanExtractSeaArtifacts,
        m_kVariants.m_bChoosingArtifact);
    return text;
}

} // namespace GameCore::Unit

// Linux XP2 RVA 0x2c12590
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::Archaeology & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
