#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Unit/Archaeology.cpp.h"

namespace Serialization {

static const int CurrentVersion_Unit_Archaeology = 4;

// Linux XP2 RVA 0x2c11e30
OStream& operator<<(OStream& stream, const GameCore::Unit::Archaeology& value) {
    stream << CurrentVersion_Unit_Archaeology;
    stream << value.m_kVariants.m_kHomeCityID;
    stream << value.m_kVariants.m_eHomeBuilding;
    stream << value.m_kVariants.m_iArtifactIndex;
    stream << value.m_kVariants.m_iGreatWorkIndex;
    stream << value.m_kVariants.m_bCanExtractSeaArtifacts;
    stream << value.m_kVariants.m_bChoosingArtifact;
    return stream;
}

// Linux XP2 RVA 0x2c11ea0
IStream& operator>>(IStream& stream, GameCore::Unit::Archaeology& value) {
    int version;
    stream >> version;
    auto& fields = value.m_kVariants;
    stream >> fields.m_kHomeCityID;
    stream >> fields.m_eHomeBuilding;
    stream >> fields.m_iArtifactIndex;
    if (version == 3) {
        GameCore::PlayerTypes oldPlayer;
        stream >> oldPlayer;
    }
    ReadVersioned(stream, fields.m_iGreatWorkIndex, version, 2,
                  GameCore::GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM);
    stream >> fields.m_bCanExtractSeaArtifacts;
    ReadVersioned(stream, fields.m_bChoosingArtifact, version, 3, false);
    if (fields.m_kHomeCityID != ~0u) value.SetHomeCityCallback();
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/GetResourceDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.parts/PlotEntry.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Unit/Archaeology.cpp.h"

#include <climits>

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c12090
void Archaeology::Initialize(Instance* pUnit) {
    m_pUnit = pUnit;
    Reset();
}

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
    if (range == -1) {
        const int plotCount = map.GetPlotCount();
        for (int i = 0; i < plotCount; ++i) visit(map.GetPlot(i));
    } else {
        map.IterateNeighbors(m_pUnit->GetPlot(), range, visit);
    }
}

// Linux XP2 RVA 0x2c12390
bool Archaeology::GetExtractArtifact(const Map::Plot::Instance* pkPlot) const {
    if (pkPlot == nullptr || m_pUnit == ParentPtr<Instance>(nullptr)) return false;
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
    return static_cast<uint>(pkPlot->GetResourceType()) == shipwreck ? m_pUnit->GetArchaeology().IsCanExtractSeaArtifacts() || resource == antiquitySite : isAntiquitySite;
}

} // namespace GameCore::Unit

// Linux XP2 RVA 0x2c12590
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::Archaeology & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Unit {
Archaeology::Archaeology() = default;
}
