#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/ParentPtr.inl"
#include "GameCore/IndexList.inl"
#include "Types/Vector.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Requirements/Results.hpp"
#include "GameCore/Rules/Tourism.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Movement/PlotEntry.inl"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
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
        if (plot == iPlotIndex) return true;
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
    if (range != -1) {
        map.IterateNeighbors(m_pUnit->GetPlot(), range, visit);
    } else {
        const int plotCount = map.GetPlotCount();
        for (int i = 0; i < plotCount; ++i) visit(map.GetPlot(i));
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
