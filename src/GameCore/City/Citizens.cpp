#include "AutoVariable/ToString.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Optional.inl"
#include "GameCore/ParentPtr.inl"
#include "Types/Vector.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/City/Citizens.hpp"

namespace GameCore::City {

// XP2 forwards directly to ParentPtr while City::Instance is still incomplete.
// Linux XP2 RVA 0x2870f60
const GameCore::City::Instance & Citizens::GetCity() const {
    return *m_pCity;
}

} // namespace GameCore::City

#include "GameCore/City/Instance.inl"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/SimpleScoring.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/BoundedKnapsack.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "GameCore/Definitions/GetYieldDefinitions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Rules/Appeal/Functions.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "GameCore/PlotCoord.hpp"

#include <algorithm>

namespace GameCore {
extern int NUM_YIELD_TYPES;
extern YieldTypes YIELD_FOOD;
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::City {

// Linux XP2 RVA 0x286e990
Citizens::Citizens()
    : m_iNumUnassignedCitizens(0), m_iNumCitizensWorkingPlots(0), m_forceUpdatePlotAppeal(false) {
    Initialize(nullptr);
}

// Linux XP2 RVA 0x286ea40
void Citizens::Initialize(GameCore::City::Instance* pCity) {
    m_pCity = pCity;
    const auto numPlots = CityHexspace::GetNumPlots();
    m_aiWorkingPlot.clear();
    m_aiWorkingPlot.resize(numPlots, 0);
    m_aiForcedWorkingPlot.clear();
    m_aiForcedWorkingPlot.resize(numPlots, 0);
    m_forceUpdatePlotAppeal = false;
    m_iNumUnassignedCitizens = 0;
    m_iNumCitizensWorkingPlots = 0;
    m_favoredYields.resize(GameCore::Definitions::GetYieldDefinitions().GetCount(), false);
    m_disfavoredYields.resize(GameCore::Definitions::GetYieldDefinitions().GetCount(), false);
}

// Linux XP2 RVA 0x286eb60
void Citizens::InitializePostLoad() {
    if (!m_forceUpdatePlotAppeal) return;
    m_forceUpdatePlotAppeal = false;
    for (int i = 0; i < CityHexspace::GetNumPlots(); ++i) {
        auto* plot = CityHexspace::EditPlotFromCityIndex(m_pCity.get(), i);
        if (plot) {
            GameCore::Rules::Appeal::Get().Update(plot);
        }
    }
}

// Linux XP2 RVA 0x286ec00
void Citizens::AssignCitizenToWorkPlot(const GameCore::Map::Plot::Instance* pPlot,
    bool bUseUnassignedPool, bool sendEvents) {
    const int index = CityHexspace::GetCityIndexFromPlot(m_pCity.get(), pPlot);
    if (index < 0 || index >= static_cast<int>(CityHexspace::GetNumPlots())) return;
    if (bUseUnassignedPool && m_aiWorkingPlot[index] >= static_cast<int>(GetPlotWorkerCapacity(pPlot))) return;
    const int previousWorkers = GetPlotIndexWorkers(index);
    ++m_aiWorkingPlot[index];
    if (index != 0) {
        ++m_iNumCitizensWorkingPlots;
        if (bUseUnassignedPool) --m_iNumUnassignedCitizens;
    }
    if (sendEvents) SendPlotIndexWorkerChange(index, previousWorkers);
}

// Linux XP2 RVA 0x286ecc0
void Citizens::ReallocateCitizens() {
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> previous(m_aiWorkingPlot);
    RemoveAllCitizenWorkers(false);
    TryAssignAllWorkers(false);
    for (std::size_t i = 0; i < previous.size(); ++i) {
        SendPlotIndexWorkerChange(static_cast<int>(i), previous[i]);
    }
}

// Linux XP2 RVA 0x286ed80
void Citizens::RemoveAllCitizenWorkers(bool sendEvents) {
    m_iNumUnassignedCitizens = m_pCity->GetPopulation();
    for (uint i = 0; i < m_aiForcedWorkingPlot.size(); ++i) {
        if (m_aiForcedWorkingPlot[i] > 0) m_iNumUnassignedCitizens -= m_aiForcedWorkingPlot[i];
    }
    m_iNumCitizensWorkingPlots = 0;

    for (uint i = 0; i < m_aiForcedWorkingPlot.size(); ++i) {
        if (m_aiForcedWorkingPlot[i] <= 0) continue;
        const GameCore::Map::Plot::Instance* const plot =
            CityHexspace::GetPlotFromCityIndex(m_pCity.get(), static_cast<int>(i));
        if (!plot) continue;
        if (static_cast<int>(GetPlotWorkerCapacity(plot)) < m_aiForcedWorkingPlot[i]) {
            const int iPrevWorkers = GetPlotIndexWorkers(static_cast<int>(i));
            const int iNumToRemove = m_aiForcedWorkingPlot[i] - static_cast<int>(GetPlotWorkerCapacity(plot));
            m_aiForcedWorkingPlot[i] -= iNumToRemove;
            m_iNumUnassignedCitizens += iNumToRemove;
            if (sendEvents) SendPlotIndexWorkerChange(static_cast<int>(i), iPrevWorkers);
        }
    }

    if (m_iNumUnassignedCitizens < 0) {
        for (uint i = 0; i < m_aiForcedWorkingPlot.size(); ++i) {
            if (m_aiForcedWorkingPlot[i] <= 0) continue;
            const int iPrevWorkers = GetPlotIndexWorkers(static_cast<int>(i));
            int& forcedWorkers = m_aiForcedWorkingPlot[i];
            int iNumToRemove = -m_iNumUnassignedCitizens;
            if (forcedWorkers < iNumToRemove) iNumToRemove = m_aiForcedWorkingPlot[i];
            m_aiForcedWorkingPlot[i] -= iNumToRemove;
            m_iNumUnassignedCitizens += iNumToRemove;
            if (sendEvents) SendPlotIndexWorkerChange(static_cast<int>(i), iPrevWorkers);
            if (m_iNumUnassignedCitizens <= 0) break;
        }
        if (m_iNumUnassignedCitizens != 0) m_iNumUnassignedCitizens = 0;
    }

    for (uint i = 0; i < m_aiWorkingPlot.size(); ++i) {
        if (m_aiWorkingPlot[i] > 0 || (i == 0 && m_aiWorkingPlot[i] != 1)) {
            const int iPrevWorkers = GetPlotIndexWorkers(static_cast<int>(i));
            m_aiWorkingPlot[i] = i == 0 ? 1 : 0;
            if (sendEvents) SendPlotIndexWorkerChange(static_cast<int>(i), iPrevWorkers);
        }
    }
}

// Linux XP2 RVA 0x286f050
bool Citizens::TryAssignAllWorkers(bool sendEvents) {
    int foodNeeded = -GetCity().GetGrowth().GetFoodSurplus().AsInt();
    if (foodNeeded < 0) foodNeeded = 0;
    ::Types::Vector<SimpleScoring, ::Types::LinearAlloc::Default<1, 0>> availablePlots;
    GameCore::Player::CityID kCityID = GetCity().GetComponentID();
    const auto fnPlotEnum = [kCityID](const GameCore::Map::Plot::Instance* adjacent) {
        return adjacent->GetCityAttributes().GetOwningCity() != kCityID;
    };
    GameCore::Map::Plot::Instance* loopPlot;
    for (uint i = 0; i < CityHexspace::GetNumPlots(); ++i) {
        loopPlot = CityHexspace::EditPlotFromCityIndex(m_pCity.get(), i);
        GameCore::Rules::Appeal::Get().UpdateAndTestAdjacent(loopPlot, fnPlotEnum);
        if (!CanWork(loopPlot)) continue;
        SimpleScoring plotScore;
        plotScore.Initialize(loopPlot, m_favoredYields, m_disfavoredYields);
        int capacityAvailable = static_cast<int>(GetPlotWorkerCapacity(loopPlot))
            - GetPlotWorkers(loopPlot) - GetPlotForcedWorkers(loopPlot);
        for (int slot = 0; slot < capacityAvailable; ++slot) availablePlots.push_back(plotScore);
    }
    if (availablePlots.size() != 0) {
        SimpleScoring* lastWorkerSpot = GameCore::BOUNDEDKNAPSACK_ALGORITHM::bounded_knapsack(
            availablePlots.begin(), availablePlots.end(), m_iNumUnassignedCitizens,
            // Linux XP2 RVA 0x2870430
            [foodNeeded](const SimpleScoring& trial, const SimpleScoring& incumbent) {
                return (incumbent.NumFood < foodNeeded && trial.NumFood >= foodNeeded)
                    || trial > incumbent;
            });
        for (SimpleScoring* worker = availablePlots.begin(); worker != lastWorkerSpot; ++worker) {
            const GameCore::Map::Plot::Instance* const& plot = worker->Plot;
            AssignCitizenToWorkPlot(plot, true, sendEvents);
        }
    }
    return true;
}

// Linux XP2 RVA 0x286f2b0
void Citizens::SendPlotIndexWorkerChange(int index, int previousWorkers) const {
    const int iCurrentWorkers = GetPlotIndexWorkers(index);
    if (iCurrentWorkers == previousWorkers) return;
    const GameCore::Map::Plot::Instance* pPlot = CityHexspace::GetPlotFromCityIndex(m_pCity.get(), index);
    if (!pPlot) return;
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x67001fe1),
        m_pCity->GetComponentID(), pPlot->GetLocation(), iCurrentWorkers, 0);
    if (pPlot->GetImprovementType() != GameCore::ImprovementTypes::NO_IMPROVEMENT
        && pPlot->GetImprovementOwner() == m_pCity->GetOwner()) {
        if (iCurrentWorkers == 0)
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x30ae2a3d, 0xb973bf06), pPlot->GetLocation());
        else if (previousWorkers == 0)
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x30ae2a3d, 0x6461324a), pPlot->GetLocation());
    }
}

// Linux XP2 RVA 0x286f4e0
int Citizens::GetPlotForcedWorkers(const GameCore::Map::Plot::Instance* pPlot) const {
    const int index = CityHexspace::GetCityIndexFromPlot(m_pCity.get(), pPlot);
    if (index < 0) return 0;
    if (index >= static_cast<int>(m_aiForcedWorkingPlot.size())) return 0;
    return m_aiForcedWorkingPlot[index];
}

// Linux XP2 RVA 0x286f530
void Citizens::ForceWorkerToPlot(const GameCore::Map::Plot::Instance* pPlot) {
    int iIndex = CityHexspace::GetCityIndexFromPlot(m_pCity.get(), pPlot);
    int maxPop = m_pCity->GetPopulation();
    const GameCore::Map::Plot::Instance* loopPlot;
    for (uint i = 0; i < CityHexspace::GetNumPlots() && maxPop > 0; ++i) {
        loopPlot = CityHexspace::GetPlotFromCityIndex(m_pCity.get(), i);
        if (loopPlot) {
            int forcedWorkersOnOtherPlot = GetPlotForcedWorkers(loopPlot);
            if (iIndex == static_cast<int>(i)) forcedWorkersOnOtherPlot = 0;
            maxPop -= forcedWorkersOnOtherPlot;
        }
    }
    const bool hasPopulation = maxPop > 0;
    if (iIndex < 0 || !hasPopulation || iIndex >= static_cast<int>(m_aiForcedWorkingPlot.size())) return;
    const int iForcedWorkersHere = GetPlotForcedWorkers(pPlot);
    const int capacity = static_cast<int>(GetPlotWorkerCapacity(pPlot));
    const int iPrevWorkers = GetPlotIndexWorkers(iIndex);
    int& forcedWorkers = m_aiForcedWorkingPlot[iIndex];
    ++forcedWorkers;
    if (iForcedWorkersHere >= capacity || maxPop <= iForcedWorkersHere) forcedWorkers = 0;
    SendPlotIndexWorkerChange(iIndex, iPrevWorkers);
    ReallocateCitizens();
}

// Linux XP2 RVA 0x286f660
uint Citizens::GetPlotWorkerCapacity(const GameCore::Map::Plot::Instance* pPlot) const {
    int capacity = 0;
    if (!pPlot) return capacity;
    if (pPlot->GetLocation() == GetCity().GetLocation()) return capacity;
    if (GameCore::Map::GetInstance().GetCityPlots().GetWorkingCity(pPlot->GetLocation()) != m_pCity.get()) return capacity;
    if (pPlot->GetCityAttributes().GetWonderType() != GameCore::BuildingTypes::NO_BUILDING) return capacity;
    if (pPlot->IsImpassable()) {
        if (pPlot->GetOwner() == GameCore::PlayerTypes::NO_PLAYER) return capacity;
        const GameCore::Player::Instance& kPlayer = GameCore::Context::Globals::GetPlayer(pPlot->GetOwner());
        if (!kPlayer.GetTerrainWorkImpassable(pPlot->GetTerrainType())) return capacity;
    }
    const GameCore::PlayerTypes ePlayer = GetCity().GetOwner();
    const auto& fallout = GameCore::Game::Fallout::Manager::GetInstance();
    if (fallout.HasFallout(pPlot->GetIndex())
        && !GameCore::Rules::Players::Get().IsAllowedToWorkFallout(pPlot->GetOwner(), pPlot->GetIndex())) return capacity;
    bool bHasYield = false;
    for (int i = 0; i < GameCore::NUM_YIELD_TYPES && !bHasYield; ++i) {
        if (pPlot->GetYield(static_cast<GameCore::YieldTypes>(i), ePlayer, false) > 0) bHasYield = true;
    }
    if (!bHasYield) return capacity;
    const auto& improvementRef = GameCore::Definitions::GetImprovementDefinitions().Find(
        static_cast<unsigned int>(pPlot->GetImprovementType()));
    if (improvementRef && !improvementRef->IsWorkable()) return capacity;
    if (pPlot->GetCityAttributes().GetDistrictType() != GameCore::DistrictTypes::NO_DISTRICT) {
        if (!pPlot->GetCityAttributes().IsDistrictComplete()) return capacity;
        const GameCore::District::Instance* pkDistrict = m_pCity->GetDistricts().GetDistrictAt(pPlot->GetLocation());
        if (pkDistrict && pkDistrict->IsPillaged()) return capacity;
        const auto& districtRef = GameCore::Definitions::GetDistrictDefinitions().At(
            static_cast<unsigned int>(pPlot->GetCityAttributes().GetDistrictType()));
        if (districtRef && districtRef->GetCitizenSlots().IsValid()) {
            capacity = districtRef->GetCitizenSlots().Get();
        }
        ::Types::Vector<GameCore::BuildingTypes,
            ::Types::LinearAlloc::DefaultInline<GameCore::BuildingTypes, 3, 1, 0>> districtBuildings;
        GetCity().GetBuildings().GetBuildingsAtLocation(pPlot->GetIndex(), districtBuildings);
        for (const GameCore::BuildingTypes buildingType : districtBuildings) {
            if (GetCity().GetBuildings().IsPillaged(buildingType)) continue;
            const auto& buildingRef = GameCore::Definitions::GetBuildingDefinitions().At(
                static_cast<unsigned int>(buildingType));
            if (buildingRef && buildingRef->GetCitizenSlots().IsValid()) {
                capacity += buildingRef->GetCitizenSlots().Get();
            }
        }
        return static_cast<uint>(capacity);
    }
    return GameCore::Context::Globals::GetParameters()->CITY_NORMAL_PLOT_WORKER_CAPACITY();
}

// Linux XP2 RVA 0x286fa30
void Citizens::SetFavoredYield(GameCore::YieldTypes yield, bool favored) {
    m_favoredYields[static_cast<unsigned long long>(yield)] = favored;
    ReallocateCitizens();
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0xe808a01e), GetCity().GetComponentID());
}

// Linux XP2 RVA 0x286fa90
void Citizens::SetDisfavoredYield(GameCore::YieldTypes yield, bool disfavored) {
    m_disfavoredYields[static_cast<unsigned long long>(yield)] = disfavored;
    ReallocateCitizens();
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0xe808a01e), GetCity().GetComponentID());
}

// Linux XP2 RVA 0x286faf0
bool Citizens::IsYieldFavored(GameCore::YieldTypes yield) const {
    return m_favoredYields[static_cast<unsigned long long>(yield)];
}

// Linux XP2 RVA 0x286fb10
bool Citizens::IsYieldDisfavored(GameCore::YieldTypes yield) const {
    return m_disfavoredYields[static_cast<unsigned long long>(yield)];
}

// Linux XP2 RVA 0x286ed70
void Citizens::AssignCitizens() {
    ReallocateCitizens();
}

// Linux XP2 RVA 0x289c470
int Citizens::GetNumUnassignedCitizens() const {
    return m_iNumUnassignedCitizens;
}

// Linux XP2 RVA 0x286fb30
void Citizens::ChangeNumCitizens(int change) {
    m_iNumUnassignedCitizens += change;
    if (m_iNumUnassignedCitizens < 0)
        ReallocateCitizens();
    else
        TryAssignAllWorkers(true);
}

// Linux XP2 RVA 0x286eb20
Citizens::~Citizens() = default;

// Linux XP2 RVA 0x286f3e0
bool Citizens::IsPlotWorked(const GameCore::PlotCoord & kLocation) const {
    return GetPlotWorkers(kLocation) > 0;
}

// Linux XP2 RVA 0x286f440
bool Citizens::IsPlotWorked(const GameCore::Map::Plot::Instance * pPlot) const {
    return GetPlotWorkers(pPlot) > 0;
}

// Linux XP2 RVA 0x286f3f0
int Citizens::GetPlotWorkers(const GameCore::PlotCoord & kLocation) const {
    return GetPlotIndexWorkers(CityHexspace::GetCityIndexFromPlot(m_pCity.get(), kLocation));
}

// Linux XP2 RVA 0x286f450
int Citizens::GetPlotWorkers(const GameCore::Map::Plot::Instance * pPlot) const {
    return GetPlotIndexWorkers(CityHexspace::GetCityIndexFromPlot(m_pCity.get(), pPlot));
}

// Linux XP2 RVA 0x286f4d0
bool Citizens::IsPlotForceWorked(const GameCore::Map::Plot::Instance * pPlot) const {
    return GetPlotForcedWorkers(pPlot) > 0;
}

// Linux XP2 RVA 0x286fb50
bool Citizens::CanWork(const GameCore::Map::Plot::Instance * pPlot) const {
    return pPlot && GetPlotWorkerCapacity(pPlot) != 0;
}

// Linux XP2 RVA 0x286ebc0
void Citizens::DoFoundCity() {
    if (auto* center = CityHexspace::EditPlotFromCityIndex(m_pCity.get(), 0)) {
        AssignCitizenToWorkPlot(center, false, true);
        ReallocateCitizens();
    }
}

// Linux XP2 RVA 0x286f480
int Citizens::GetPlotIndexWorkers(int iCityPlotIndex) const {
    if (iCityPlotIndex < 0 || iCityPlotIndex >= int(m_aiWorkingPlot.size())) return 0;
    return m_aiWorkingPlot[iCityPlotIndex] + m_aiForcedWorkingPlot[iCityPlotIndex];
}

// Linux XP2 RVA 0x1fe4bd0
const GameCore::City::Citizens & Instance::GetCitizens() const {
    return m_kCitizens.get();
}

// Linux XP2 RVA 0x286fb70
GameCore::City::SimpleScoring SimpleScoring::operator+(
    const GameCore::City::SimpleScoring& rhs) const {
    SimpleScoring newScore;
    newScore.NumFood = NumFood + rhs.NumFood;
    newScore.NumDesiredYields = NumDesiredYields + rhs.NumDesiredYields;
    newScore.NumOtherYields = NumOtherYields + rhs.NumOtherYields;
    return newScore;
}

// Linux XP2 RVA 0x286fbb0
bool SimpleScoring::operator>(const GameCore::City::SimpleScoring& rhs) const {
    if (NumDesiredYields != rhs.NumDesiredYields)
        return NumDesiredYields > rhs.NumDesiredYields;
    return NumOtherYields > rhs.NumOtherYields;
}

// Linux XP2 RVA 0x286fbd0
void SimpleScoring::Initialize(
    const GameCore::Map::Plot::Instance* plot,
    const ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>& favoredYields,
    const ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>& disfavoredYields) {
    Plot = plot;
    const auto& yields = GameCore::Definitions::GetYieldDefinitions();
    for (const auto* yieldDef : yields) {
        const auto yieldType = static_cast<GameCore::YieldTypes>(yieldDef->GetCollectionIndex());
        const int numYields = plot->GetYield(yieldType, static_cast<GameCore::PlayerTypes>(-1), false);
        if (yieldType == GameCore::YIELD_FOOD) NumFood += numYields;
        const auto yieldIndex = static_cast<std::size_t>(static_cast<int>(yieldType));
        if (!disfavoredYields[yieldIndex]) {
            const int weightedYields = numYields << (yieldType != GameCore::YIELD_GOLD);
            if (favoredYields[yieldIndex])
                NumDesiredYields += weightedYields;
            else
                NumOtherYields += weightedYields;
        }
    }
}

// Linux XP2 RVA 0x286fd20
AutoVariableString Citizens::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("m_iNumUnassignedCitizens=%i, m_iNumCitizensWorkingPlots=%i",
        m_iNumUnassignedCitizens, m_iNumCitizensWorkingPlots);
    text += ", m_aiWorkingPlot=";
    text << m_aiWorkingPlot;
    text += ", m_aiForcedWorkingPlot=";
    text << m_aiForcedWorkingPlot;
    return text;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x286fdb0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::Citizens & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
