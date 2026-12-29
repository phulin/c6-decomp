#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/GameCore_IndexTypes_Serializer.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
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
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

static const int CurrentVersion = 10;

// Linux XP2 RVA 0x2c44af0
OStream& operator<<(OStream& stream, const GameCore::Unit::RockBand& value) {
    stream << CurrentVersion;
    stream << value.m_bMaxLevel;
    stream << value.m_bMaxPromotions;
    stream << value.m_iLevel;
    stream << value.m_iAlbumSales;
    stream << value.m_iPostTourismBombForeignLoyalty;
    stream << value.m_iModifiedRockbandLevelNationalPark;
    stream << value.m_iModifiedTourismBombValueNationalPark;
    stream << value.m_iModifiedRockbandLevelNaturalWonder;
    stream << value.m_iModifiedTourismBombValueNaturalWonder;
    stream << value.m_iModifiedTourismBombPlayerRange;
    stream << value.m_iModifiedTourismBombValueAtRange;
    stream << value.m_iModifiedTourismBombConvertCity;
    stream << value.m_iModifiedTourismBombValueTargetPeace;
    stream << value.m_aModifiedYieldPerTourismBomb;
    stream << value.m_aiConcertPlots;
    WriteIndexHashArray(stream, &value.m_aiModifiedRockbandLevelDistrict.front(),
                        GameCore::Definitions::GetDistrictDefinitions());
    WriteIndexHashArray(stream, &value.m_aiModifiedRockbandLevelImprovement.front(),
                        GameCore::Definitions::GetImprovementDefinitions());
    WriteIndexHashArray(stream, &value.m_aiModifiedTourismBombValueDistrict.front(),
                        GameCore::Definitions::GetDistrictDefinitions());
    WriteIndexHashArray(stream, &value.m_aiModifiedTourismBombValueImprovement.front(),
                        GameCore::Definitions::GetImprovementDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2c44c50
IStream& operator>>(IStream& stream, GameCore::Unit::RockBand& value) {
    int version;
    stream >> version;
    ReadVersioned(stream, value.m_bMaxLevel, version, 8, false);
    ReadVersioned(stream, value.m_bMaxPromotions, version, 8, false);
    stream >> value.m_iLevel;
    stream >> value.m_iAlbumSales;
    ReadVersioned(stream, value.m_iPostTourismBombForeignLoyalty, version, 3, 0);
    ReadVersioned(stream, value.m_iModifiedRockbandLevelNationalPark, version, 4, 0);
    ReadVersioned(stream, value.m_iModifiedTourismBombValueNationalPark, version, 4, 0);
    ReadVersioned(stream, value.m_iModifiedRockbandLevelNaturalWonder, version, 10, 0);
    ReadVersioned(stream, value.m_iModifiedTourismBombValueNaturalWonder, version, 10, 0);
    ReadVersioned(stream, value.m_iModifiedTourismBombPlayerRange, version, 5, 0);
    ReadVersioned(stream, value.m_iModifiedTourismBombValueAtRange, version, 5, 0);
    ReadVersioned(stream, value.m_iModifiedTourismBombConvertCity, version, 5, 0);
    ReadVersioned(stream, value.m_iModifiedTourismBombValueTargetPeace, version, 9, 0);
    auto& modifiedYieldPerTourismBomb = value.m_aModifiedYieldPerTourismBomb;
    if (version >= 6) {
        GameCore::IndexSerializer::YieldTypes_ReadArray(
            stream, modifiedYieldPerTourismBomb, false);
    } else {
        const int zero = 0;
        modifiedYieldPerTourismBomb.Reset(zero);
    }
    ReadVersioned(stream, value.m_aiConcertPlots, version, 7, value.m_aiConcertPlots);

    const auto& districtDefinitions = GameCore::Definitions::GetDistrictDefinitions();
    const auto& improvementDefinitions = GameCore::Definitions::GetImprovementDefinitions();
    value.m_aiModifiedRockbandLevelDistrict.resize(districtDefinitions.GetCount());
    ReadIndexHashArrayVersioned(
        stream, &value.m_aiModifiedRockbandLevelDistrict.front(), districtDefinitions,
        version, 2, false);
    value.m_aiModifiedRockbandLevelImprovement.resize(improvementDefinitions.GetCount());
    ReadIndexHashArrayVersioned(
        stream, &value.m_aiModifiedRockbandLevelImprovement.front(), improvementDefinitions,
        version, 4, false);
    value.m_aiModifiedTourismBombValueDistrict.resize(districtDefinitions.GetCount());
    ReadIndexHashArrayVersioned(
        stream, &value.m_aiModifiedTourismBombValueDistrict.front(), districtDefinitions,
        version, 4, false);
    value.m_aiModifiedTourismBombValueImprovement.resize(improvementDefinitions.GetCount());
    ReadIndexHashArrayVersioned(
        stream, &value.m_aiModifiedTourismBombValueImprovement.front(), improvementDefinitions,
        version, 4, false);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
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
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c44fe0
RockBand::RockBand() : m_pUnit(nullptr) { Reset(); }

// Linux XP2 RVA 0x2c451f0
void RockBand::Initialize(Instance* pUnit) {
    m_pUnit = pUnit;
    Reset();
}

// Linux XP2 RVA 0x2c45280
void RockBand::AddConcertPlot(int iPlotIndex) {
    m_aiConcertPlots.push_back(iPlotIndex);
}

// Linux XP2 RVA 0x2c452a0
bool RockBand::GetRockBandPlayedAtPlot(int iPlotIndex) const {
    auto plots = m_aiConcertPlots;
    for (int plot : plots) {
        if (iPlotIndex == plot) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c45310
void RockBand::GetActivationPlots(Movement::PlotList & plotList, int range) const {
    plotList.clear();
    const auto & map = Map::GetInstance();
    const auto & visibility = Context::Globals::GetPlayerVisibility(m_pUnit->GetOwner());
    // Linux XP2 RVA 0x2c45410
    const auto visit = [this, &visibility, &plotList](const Map::Plot::Instance * plot) {
        if (plot == nullptr) return;
        if (!visibility.IsRevealed(plot->GetLocation())) return;
        Requirements::Results results;
        if (!Rules::Tourism::CanTourismBomb(plot, m_pUnit.get(), results)) return;
        plotList.push_back(Movement::PlotEntry(plot->GetIndex()));
    };
    if (range == -1) {
        for (int i = 0, n_end = map.GetPlotCount(); i < n_end; ++i) visit(map.GetPlot(i));
    } else {
        map.IterateNeighbors(m_pUnit->GetPlot(), range, visit);
    }
}

// Linux XP2 RVA 0x2c45230
int RockBand::GetAlbumSales() const {
    int sales = m_iAlbumSales;
    if (m_pUnit->GetOwner() != PlayerTypes::NO_PLAYER) {
        sales += Context::Globals::GetPlayer(m_pUnit->GetOwner()).GetUnits().GetRockBandAlbumSalesModifier();
    }
    return sales;
}

// Linux XP2 RVA 0x2c450d0
void RockBand::Reset() {
    m_bMaxLevel = false;
    m_bMaxPromotions = false;
    m_iLevel = 1;
    m_iAlbumSales = 0;
    m_iPostTourismBombForeignLoyalty = 0;
    m_iModifiedRockbandLevelNationalPark = 0;
    m_iModifiedTourismBombValueNationalPark = 0;
    m_iModifiedRockbandLevelNaturalWonder = 0;
    m_iModifiedTourismBombValueNaturalWonder = 0;
    m_iModifiedTourismBombPlayerRange = 0;
    m_iModifiedTourismBombValueAtRange = 0;
    m_iModifiedTourismBombConvertCity = 0;
    m_iModifiedTourismBombValueTargetPeace = 0;
    m_aModifiedYieldPerTourismBomb.Reset(0);
    m_aiConcertPlots.clear();
    m_aiModifiedRockbandLevelDistrict.clear();
    m_aiModifiedRockbandLevelDistrict.resize(Definitions::GetDistrictDefinitions().GetCount(), 0);
    m_aiModifiedRockbandLevelImprovement.clear();
    m_aiModifiedRockbandLevelImprovement.resize(Definitions::GetImprovementDefinitions().GetCount(), 0);
    m_aiModifiedTourismBombValueDistrict.clear();
    m_aiModifiedTourismBombValueDistrict.resize(Definitions::GetDistrictDefinitions().GetCount(), 0);
    m_aiModifiedTourismBombValueImprovement.clear();
    m_aiModifiedTourismBombValueImprovement.resize(Definitions::GetImprovementDefinitions().GetCount(), 0);
}

// Linux XP2 RVA 0x2c454e0
AutoVariableString RockBand::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_iLevel: %i, m_iAlbumSales: %i, m_iPostTourismBombForeignLoyalty: %i, m_iModifiedRockbandLevelNationalPark: %i, m_iModifiedTourismBombValueNationalPark: %i, m_iModifiedRockbandLevelNaturalWonder: %i, m_iModifiedTourismBombValueNaturalWonder: %i, m_iModifiedTourismBombPlayerRange: %i, m_ModifiedTourismBombValueAtRange: %i, m_iModifiedTourismBombConvertCity: %i, m_iModifiedTourismBombValueTargetPeace: %i",
        m_iLevel, m_iAlbumSales, m_iPostTourismBombForeignLoyalty,
        m_iModifiedRockbandLevelNationalPark, m_iModifiedTourismBombValueNationalPark,
        m_iModifiedRockbandLevelNaturalWonder, m_iModifiedTourismBombValueNaturalWonder,
        m_iModifiedTourismBombPlayerRange, m_iModifiedTourismBombValueAtRange,
        m_iModifiedTourismBombConvertCity, m_iModifiedTourismBombValueTargetPeace);
    return text;
}

} // namespace GameCore::Unit

// Linux XP2 RVA 0x2c45580
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::RockBand & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
