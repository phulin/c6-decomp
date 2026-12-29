#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

static const int CurrentVersion = 4;

// Linux XP2 RVA 0x2c11e30
OStream& operator<<(OStream& stream, const GameCore::Unit::Archaeology& value) {
    stream << CurrentVersion;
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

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

namespace GameCore::Unit {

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
