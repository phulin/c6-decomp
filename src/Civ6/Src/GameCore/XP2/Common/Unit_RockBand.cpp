#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/GameCore_IndexTypes_Serializer.parts/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Unit/RockBand.cpp.h"

namespace Serialization {

static const int CurrentVersion_Unit_RockBand = 10;

// Linux XP2 RVA 0x2c44af0
OStream& operator<<(OStream& stream, const GameCore::Unit::RockBand& value) {
    stream << CurrentVersion_Unit_RockBand;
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

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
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
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.parts/PlotEntry.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "au/GameCore/Unit/RockBand.cpp.h"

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
