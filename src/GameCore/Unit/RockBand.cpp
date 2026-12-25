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

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c44fe0
RockBand::RockBand() : m_pUnit(nullptr) { Reset(); }

// Linux XP2 RVA 0x203efd0
int RockBand::GetModifiedTourismBombValueDistrict(DistrictTypes eDistrict) const {
    return m_aiModifiedTourismBombValueDistrict[static_cast<int>(eDistrict)];
}

// Linux XP2 RVA 0x203f000
int RockBand::GetModifiedRockbandLevelImprovement(ImprovementTypes eImprovement) const {
    return m_aiModifiedRockbandLevelImprovement[static_cast<int>(eImprovement)];
}

// Linux XP2 RVA 0x203f030
int RockBand::GetModifiedRockbandLevelNationaPark() const {
    return m_iModifiedRockbandLevelNationalPark;
}

// Linux XP2 RVA 0x203f040
int RockBand::GetModifiedRockbandLevelNaturalWonder() const {
    return m_iModifiedRockbandLevelNaturalWonder;
}

// Linux XP2 RVA 0x242cb90
void RockBand::ChangeModifiedRockbandLevelDistrict(DistrictTypes eDistrict, int iAmount) {
    m_aiModifiedRockbandLevelDistrict[static_cast<int>(eDistrict)] += iAmount;
}

// Linux XP2 RVA 0x242cbc0
void RockBand::ChangeModifiedRockbandLevelImprovement(ImprovementTypes eImprovement, int iAmount) {
    m_aiModifiedRockbandLevelImprovement[static_cast<int>(eImprovement)] += iAmount;
}

// Linux XP2 RVA 0x242cbf0
void RockBand::ChangeModifiedRockbandLevelNationalPark(int iAmount) {
    m_iModifiedRockbandLevelNationalPark += iAmount;
}

// Linux XP2 RVA 0x242cc10
void RockBand::ChangeModifiedRockbandLevelNaturalWonder(int iAmount) {
    m_iModifiedRockbandLevelNaturalWonder += iAmount;
}

// Linux XP2 RVA 0x242cc30
void RockBand::ChangeModifiedTourismBombValueTargetPeace(int iAmount) {
    m_iModifiedTourismBombValueTargetPeace += iAmount;
}

// Linux XP2 RVA 0x242ccd0
void RockBand::AddTourismBombCityConvertCity() {
    ++m_iModifiedTourismBombConvertCity;
}

// Linux XP2 RVA 0x242cce0
void RockBand::RemoveTourismBombCityConvertCity() {
    --m_iModifiedTourismBombConvertCity;
}

// Linux XP2 RVA 0x242cd00
void RockBand::ChangeModifiedTourismBombValueDistrict(DistrictTypes eDistrict, int iAmount) {
    m_aiModifiedTourismBombValueDistrict[static_cast<int>(eDistrict)] += iAmount;
}

// Linux XP2 RVA 0x242cd30
void RockBand::ChangeModifiedTourismBombValueNationalPark(int iAmount) {
    m_iModifiedTourismBombValueNationalPark += iAmount;
}

// Linux XP2 RVA 0x242cd50
void RockBand::ChangeModifiedTourismBombValueNaturalWonder(int iAmount) {
    m_iModifiedTourismBombValueNaturalWonder += iAmount;
}

// Linux XP2 RVA 0x242cd70
void RockBand::ChangeModifiedTourismBombPlayerRange(int iAmount) {
    m_iModifiedTourismBombPlayerRange += iAmount;
}

// Linux XP2 RVA 0x242cd80
void RockBand::ChangeModifiedTourismBombValueAtRange(int iAmount) {
    m_iModifiedTourismBombValueAtRange += iAmount;
}

// Linux XP2 RVA 0x242cda0
void RockBand::ChangeModifiedTourismBombValueImprovement(ImprovementTypes eImprovement, int iAmount) {
    m_aiModifiedTourismBombValueImprovement[static_cast<int>(eImprovement)] += iAmount;
}

// Linux XP2 RVA 0x242cfc0
void RockBand::ChangePostTourismBombForeignLoyalty(int iDelta) {
    m_iPostTourismBombForeignLoyalty += iDelta;
}

// Linux XP2 RVA 0x2808190
int RockBand::GetLevel() const {
    return m_iLevel;
}

// Linux XP2 RVA 0x28081a0
bool RockBand::IsMaxLevel() const {
    return m_bMaxLevel;
}

// Linux XP2 RVA 0x28081b0
bool RockBand::IsMaxPromotions() const {
    return m_bMaxPromotions;
}

// Linux XP2 RVA 0x2bf3ba0
int RockBand::GetModifiedTourismBombValueImprovement(ImprovementTypes eImprovement) const {
    return m_aiModifiedTourismBombValueImprovement[static_cast<int>(eImprovement)];
}

// Linux XP2 RVA 0x2bf3bc0
int RockBand::GetModifiedTourismBombValueNationalPark() const {
    return m_iModifiedTourismBombValueNationalPark;
}

// Linux XP2 RVA 0x2bf3bd0
int RockBand::GetModifiedTourismBombValueNaturalWonder() const {
    return m_iModifiedTourismBombValueNaturalWonder;
}

// Linux XP2 RVA 0x2bf3c80
void RockBand::ChangeAlbumSales(int iChange) {
    m_iAlbumSales += iChange;
}

// Linux XP2 RVA 0x2bf3cc0
void RockBand::ChangeLevel(int iChange) {
    m_iLevel += iChange;
}

// Linux XP2 RVA 0x2bf3cd0
void RockBand::ChangeMaxLevel(bool bNewValue) {
    m_bMaxLevel = bNewValue;
}

// Linux XP2 RVA 0x2bf3ce0
int RockBand::GetPostTourismBombForeignLoyalty() const {
    return m_iPostTourismBombForeignLoyalty;
}

// Linux XP2 RVA 0x2bf3cf0
int RockBand::GetModifiedTourismBombPlayerRange() const {
    return m_iModifiedTourismBombPlayerRange;
}

// Linux XP2 RVA 0x2bf3d00
int RockBand::GetModifiedTourismBombValueAtRange() const {
    return m_iModifiedTourismBombValueAtRange;
}

// Linux XP2 RVA 0x2bf3d10
bool RockBand::IsTourismBombConvertCity() const {
    return m_iModifiedTourismBombConvertCity > 0;
}

// Linux XP2 RVA 0x2bf3d80
int RockBand::GetModifiedRockbandLevelDistrict(DistrictTypes eDistrict) const {
    return m_aiModifiedRockbandLevelDistrict[static_cast<int>(eDistrict)];
}

// Linux XP2 RVA 0x2bf3db0
void RockBand::ChangeMaxPromotions(bool bNewValue) {
    m_bMaxPromotions = bNewValue;
}

// Linux XP2 RVA 0x2c451f0
void RockBand::Initialize(Instance* pUnit) {
    m_pUnit = pUnit;
    Reset();
}

// Linux XP2 RVA 0x2dca8f0
int RockBand::GetModifiedTourismBombValueTargetPeace() const {
    return m_iModifiedTourismBombValueTargetPeace;
}

// Linux XP2 RVA 0x242d080
void RockBand::ChangeModifiedYieldPerTourismBomb(YieldTypes eYield, int iDelta) {
    m_aModifiedYieldPerTourismBomb.edit()[static_cast<int>(eYield)] += iDelta;
}

// Linux XP2 RVA 0x2bf3d20
int RockBand::GetModifiedYieldPerTourismBomb(YieldTypes eYield) const {
    return m_aModifiedYieldPerTourismBomb.get()[static_cast<int>(eYield)];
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
