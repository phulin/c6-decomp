#include "FixedPointT.inl"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Signals.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityPlanner.hpp"
#include "GameCore/AI/CityPlotEvaluation.hpp"
#include "GameCore/AI/CityPlotReservationInfo.hpp"
#include "GameCore/AI/Control/Contract.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Economic.hpp"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Operations/Build.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/City/Operations/Operation.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuilding.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "GameCore/Definitions/GetProjectDefinitions.hpp"
#include "GameCore/Definitions/GetResourceDefinitions.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/InvalidID.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Message/ISignal.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x21d52e0
int CityBuild::GetCityThreat() const { return static_cast<int>(m_cityThreat.get()); }

// Linux XP2 RVA 0x1fd74c0
void CityBuild::Initialize(GameCore::City::Instance* pCity, bool bIsPreUnserialize) {
    m_doneOffTurn = false;
    m_pCity = pCity;
    m_cityId = m_pCity->GetID();
    m_playerOwner = m_pCity->GetOwner();
    m_cityTrade.edit().Initialize(pCity);
    InitializeArchive();
    m_cityThreat = GameCore::AI::Control::ControlPriority(-1);
    m_underAttack = false;
    m_desiredDefenders = 0;

    GameCore::Player::Instance& player = Context::Globals::GetPlayer(m_pCity->GetOwner());
    m_numDistricts = Definitions::GetDistrictDefinitions().GetCount();
    m_numBuildings = Definitions::GetBuildingDefinitions().GetCount();
    m_numImprovements = Definitions::GetImprovementDefinitions().GetCount();
    m_eventTrees.edit().assign(6, GameCore::INVALID_ID);

    int numPlots = GameCore::City::CityHexspace::GetNumPlots();
    m_currentGpps.edit().Reset(GameCore::FixedPoint(0));
    m_currentYields.edit().Reset(GameCore::FixedPoint(0));
    m_currentBaseYields.edit().Reset(GameCore::FixedPoint(0));
    m_plotEvaluations.resize(numPlots);
    m_districtEvaluations.edit().assign(m_numDistricts.get() * numPlots, GameCore::FixedPoint(0));
    m_buildingEvaluations.edit().assign(m_numBuildings.get() * numPlots, GameCore::FixedPoint(0));
    m_improvementEvaluations.edit().assign(m_numImprovements.get() * numPlots, GameCore::FixedPoint(0));
    m_unitEvaluations.edit().assign(Definitions::GetUnitDefinitions().GetCount(), GameCore::FixedPoint(0));
    m_cachedUnitEvaluations.edit().assign(Definitions::GetUnitDefinitions().GetCount(), GameCore::FixedPoint(0));
    m_projectEvaluations.edit().assign(Definitions::GetProjectDefinitions().GetCount(), GameCore::FixedPoint(0));
    m_reservations.edit().assign(numPlots, CityPlotReservationInfo());
    m_unimprovedResources.edit().assign(Definitions::GetResourceDefinitions().GetCount(), 0);
    m_powerSurplus = GameCore::FixedPoint(0);
    m_defaultBuildPresentValue = GameCore::FixedPoint(0);

    if (m_pCity->GetLocation().IsValid()) InitializePlotAnalyzers();

    m_threadedEvaluator.Initialize(m_plotEvaluations);
    m_cityPlanner = &player.GetGrandStrategicAI().GetCityPlanner();

    m_receivedContractSignal = player.GetSignals().OnReceivedNewContract.Subscribe(
        Message::Slot(this, &CityBuild::ReceiveContract));
    m_districtStartedSignal = player.GetSignals().OnStartDistrictConstruction.Subscribe(
        Message::Slot(this, &CityBuild::ReconsiderDistrictConstruction));

    GameCore::Game::Signals& gameSignals = Context::Globals::GetGame()->GetSignals();
    m_buildingStartedSignal = gameSignals.OnWonderStarted.Subscribe(
        Message::Slot(this, &CityBuild::ReconsiderWonderConstruction));
    m_tradeRouteStartedCallback = gameSignals.OnTradeRouteStarted.Subscribe(
        // Linux XP2 RVA 0x1fe1040
        [this](const GameCore::Player::CityID& origin, const GameCore::Player::CityID& destination) {
            m_cityTrade.edit().StartTradeRouteFrom(origin, destination);
        });
    m_tradeRouteEndedCallback = gameSignals.OnTradeRouteEnded.Subscribe(
        // Linux XP2 RVA 0x1fe1190
        [this](GameCore::Player::Instance* fromPlayer, GameCore::Player::Instance* toPlayer,
               GameCore::Player::CityID origin, GameCore::Player::CityID, bool) {
            m_cityTrade.edit().EndTradeRouteFrom(fromPlayer, toPlayer, origin);
        });

    if (!bIsPreUnserialize) InitializeLists();
}

// Linux XP2 RVA 0x1fe0940
GameCore::FixedPoint CityBuild::BestExpectedYieldFor(GameCore::BuildingTypes building) const {
    if (!m_plotEvaluations.size()) return ValueManager::INVALID_PV;
    const GameCore::AI::CityPlotInfo& evaluation = m_plotEvaluations[0].GetEvaluation();
    return evaluation.BuildingAdjacencyBonuses[static_cast<int>(building)];
}

// Linux XP2 RVA 0x1fdf810
GameCore::PlotCoord CityBuild::GetReservedPlot(GameCore::IDType controller, uint tag) const {
    GameCore::PlotCoord reservedLocation;
    for (const GameCore::AI::CityPlotEvaluation& eval : m_plotEvaluations) {
        if (eval.GetEvaluation().Reservation &&
            eval.GetEvaluation().Reservation->Controller == controller &&
            (!tag || eval.GetEvaluation().Reservation->Tag == tag)) {
            reservedLocation = eval.GetEvaluation().Location;
        }
    }
    return reservedLocation;
}

// Linux XP2 RVA 0x1fde4e0
bool CityBuild::DoTurn(GameCore::AI::Control::ControlPriority priority) {
    if (m_priority == priority) {
        const GameCore::City::BuildQueue& queue = m_pCity->GetBuildQueue();
        if (queue.Front()) {
            if (static_cast<int>(m_cityThreat.get()) == -1) return true;
        } else {
            QueueNextBuild();
            if (static_cast<int>(m_cityThreat.get()) == -1) return true;
        }
        {
            GameCore::Player::Instance& player = Context::Globals::GetPlayer(m_pCity->GetOwner());
            GameCore::UnitTypes bestUnit = GetBestUnitToBuild(GameCore::DomainTypes(-1));
            if (!player.IsHuman()) {
                while (bestUnit != GameCore::UnitTypes(-1) &&
                       player.GetEconomicAI().TryPurchaseUnit(
                           m_pCity, bestUnit, GameCore::MilitaryFormationTypes(0))) {
                    bestUnit = GetBestUnitToBuild(GameCore::DomainTypes(-1));
                }
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x1fdc450
GameCore::DistrictTypes CityBuild::GetBestDistrict(GameCore::PlotCoord& location) const {
    const int numDistricts = Definitions::GetDistrictDefinitions().GetCount();
    GameCore::FixedPoint bestPresentValue = ValueManager::INVALID_PV;
    GameCore::DistrictTypes bestDistrict = GameCore::DistrictTypes(-1);
    for (const GameCore::AI::CityPlotEvaluation& plotEval : m_plotEvaluations) {
        const GameCore::AI::CityPlotInfo& eval = plotEval.GetEvaluation();
        if (!eval.CanBuildDistrict || (!eval.Owned && !eval.CanPurchase)) continue;
        const GameCore::FixedPoint reservationValue = IsValidReservation(*eval.Reservation)
            ? eval.Reservation->Value : ValueManager::INVALID_PV;
        for (int i = 0; i < numDistricts; ++i) {
            const GameCore::FixedPoint& presentValue = eval.DistrictPresentValue[i];
            if (presentValue > reservationValue && presentValue >= bestPresentValue) {
                if (presentValue == bestPresentValue &&
                    !Context::Globals::GetGame()->GetRandNum(2, "City Build District Choice")) continue;
                bestPresentValue = presentValue;
                location = eval.Location;
                bestDistrict = GameCore::DistrictTypes(i);
            }
        }
    }
    return bestDistrict;
}

// Linux XP2 RVA 0x1fde8c0
const GameCore::Map::Plot::Instance* CityBuild::GetBestLocationFor(
        GameCore::DistrictTypes district, bool mustBeClear) const {
    if (m_pCity->GetDistricts().GetNumDistrictsOfType(district, false, true) > 0) {
        const GameCore::District::Instance* existingDistrict =
            m_pCity->GetDistricts().GetDistrict(district, false);
        if (existingDistrict && existingDistrict->IsPillaged()) return existingDistrict->GetPlot();
        return nullptr;
    }

    const int numHexes = GameCore::City::CityHexspace::GetNumPlots();
    (void)numHexes;
    GameCore::PlotCoord bestHexIndex;
    GameCore::FixedPoint bestAdjacencyBonus(0);
    bool bestSpotIsOwned = false;
    bool bestSpotIsAlreadyClear = true;
    const int districtIndex = static_cast<int>(district);
    for (const GameCore::AI::CityPlotEvaluation& eval : m_plotEvaluations) {
        const GameCore::AI::CityPlotInfo& curEval = eval.GetEvaluation();
        if (!curEval.Location.IsValid() || !curEval.Reservation ||
            IsValidReservation(*curEval.Reservation) ||
            (!curEval.Owned && !curEval.CanPurchase) || !curEval.CanBuildDistrict) continue;
        const GameCore::FixedPoint& presentValue = curEval.DistrictPresentValue[districtIndex];
        if (!(presentValue > ValueManager::INVALID_PV)) continue;
        if (bestHexIndex.IsValid() && !(presentValue > bestAdjacencyBonus)) continue;

        bestHexIndex = curEval.Location;
        bestSpotIsAlreadyClear = curEval.Feature == GameCore::FeatureTypes(-1);
        bestAdjacencyBonus = presentValue;
        bestSpotIsOwned = curEval.Owned;
    }
    if (!bestHexIndex.IsValid()) return nullptr;
    if (mustBeClear && !bestSpotIsAlreadyClear && !bestSpotIsOwned) return nullptr;
    return Context::Globals::GetMap()->GetPlot(bestHexIndex);
}

// Linux XP2 RVA 0x1fdee50
bool CityBuild::BuildDistrict(GameCore::DistrictTypes district,
                              GameCore::FixedPoint presentValue, GameCore::PlotCoord location) {
    if (district == GameCore::DistrictTypes(-1)) {
        const auto* definition = Definitions::GetDistrictDefinitions().At(
            static_cast<unsigned>(district));
        if (definition->IsOnePerCity()) {
            if (m_pCity->GetDistricts().GetNumDistrictsOfType(district, false, true)) {
                if (!m_pCity->GetDistricts().GetDistrictAt(location)) return false;
                if (m_pCity->GetDistricts().GetDistrictAt(location)->GetType() != district) return false;
                if (m_pCity->GetDistricts().GetDistrictAt(location)->IsComplete() &&
                    !m_pCity->GetDistricts().AreAllPillaged(district)) return false;
            }
        }
    }
    if (!location.IsValid()) {
        if (const GameCore::Map::Plot::Instance* best = GetBestLocationFor(district, true))
            location = best->GetLocation();
    }
    const GameCore::City::BuildQueue& queue = m_pCity->GetBuildQueue();
    if (!location.IsValid() || !queue.CanZone(district, false, location, nullptr)) return false;

    GameCore::City::Operations::Request request;
    GameCore::City::Operations::Build::MakeRequest(district, location, &request);
    const GameCore::City::Operations::Manager& manager = GameCore::City::Operations::Manager::Get();
    if (!manager.CanStart(m_pCity, request, false, nullptr)) return false;
    GameCore::City::Operations::Manager::Edit().Add(
        m_pCity, request, GameCore::City::Operations::Request::USE_REQUEST);
    m_defaultBuildPresentValue = presentValue;
    return true;
}

// Linux XP2 RVA 0x1fde5f0
const GameCore::Map::Plot::Instance* CityBuild::GetBestLocationFor(
        GameCore::BuildingTypes building, GameCore::PlotCoord* districtLocation,
        GameCore::FixedPoint* currentValue) const {
    const auto buildingDef = Definitions::GetBuildingDefinitions().At(static_cast<unsigned>(building));
    if (!buildingDef->IsRequiresPlacement()) return nullptr;
    GameCore::DistrictTypes requiredDistrict = GameCore::DistrictTypes(-1);
    if (buildingDef->GetAdjacentDistrictReference()) {
        requiredDistrict = GameCore::DistrictTypes(
            buildingDef->GetAdjacentDistrictReference()->GetCollectionIndex());
    }
    const bool districtPositionNeeded = requiredDistrict != GameCore::DistrictTypes(-1) &&
        !m_pCity->GetDistricts().GetNumDistrictsOfType(requiredDistrict, false, true);
    GameCore::FixedPoint bestBonus(0);
    GameCore::PlotCoord bestHex;
    GameCore::PlotCoord districtPos;
    for (const GameCore::AI::CityPlotEvaluation& eval : m_plotEvaluations) {
        const GameCore::AI::CityPlotInfo& plotEval = eval.GetEvaluation();
        if (!plotEval.Location.IsValid() || IsValidReservation(*plotEval.Reservation) ||
            !plotEval.Owned || !plotEval.CanPlaceBuilding) continue;
        const GameCore::FixedPoint& curBonus = plotEval.BuildingAdjacencyBonuses[static_cast<int>(building)];
        if (!(curBonus > ValueManager::INVALID_PV) ||
            (bestHex.IsValid() && !(curBonus > bestBonus))) continue;

        if (districtPositionNeeded) {
            bool foundDistrictPosition = false;
            for (int dir = 0; dir < 6; ++dir) {
                const int neighborIndex = plotEval.Neighbors[dir];
                if (neighborIndex < 0) continue;
                const GameCore::AI::CityPlotInfo& neighbor =
                    m_plotEvaluations[neighborIndex].GetEvaluation();
                if (neighbor.CanBuildDistrict &&
                    neighbor.DistrictPresentValue[static_cast<int>(requiredDistrict)] > ValueManager::INVALID_PV) {
                    districtPos = neighbor.Location;
                    foundDistrictPosition = true;
                    break;
                }
            }
            if (!foundDistrictPosition) continue;
        }
        bestHex = plotEval.Location;
        bestBonus = curBonus;
    }
    if (!bestHex.IsValid()) return nullptr;
    if (districtPositionNeeded && districtLocation) *districtLocation = districtPos;
    if (currentValue) *currentValue = bestBonus;
    return Context::Globals::GetMap()->GetPlot(bestHex);
}

// Linux XP2 RVA 0x1fd9590
void CityBuild::QueueNextBuild() {
    const GameCore::Player::Instance& owner = Context::Globals::GetPlayer(m_pCity->GetOwner());
    if (owner.IsHuman()) return;
    if (m_pCity->EditBuildQueue().Front()) return;
    const GameCore::AI::Control::Manager& controlManager =
        Context::Globals::GetPlayer(m_pCity->GetOwner()).GetAiControlManager();
    (void)controlManager;
    m_managedWorkingContract.edit().Release();
    GameCore::Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_CITY_BUILD_LOGGING);

    for (GameCore::AI::Control::Handle& contract : m_managedContracts.edit()) {
        if (contract == nullptr || contract->GetProgress() !=
            GameCore::AI::Control::Contract::ContractProgress::CP_ACCEPTED ||
            !contract->Validate(*this)) {
            contract.Release();
            continue;
        }
        contract->Update(*this);
        if (m_managedWorkingContract.get() == nullptr ||
            contract->GetPresentValue() > m_managedWorkingContract.get()->GetPresentValue()) {
            m_managedWorkingContract = contract;
        }
    }
    auto& contracts = m_managedContracts.edit();
    contracts.erase(std::remove(contracts.begin(), contracts.end(), nullptr), contracts.end());

    GameCore::City::Operations::Request request;
    GameCore::FixedPoint bestBuildingValue(0);
    GameCore::FixedPoint bestProjectValue(0);
    GameCore::FixedPoint bestUnitValue(0);
    const bool defensive = owner.GetMilitaryAI().IsOnWarFooting() ||
        (IsUnderThreat() && (m_pCity->GetDistrict().GetDamage(
            GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON) > 0 || m_underAttack.get()));
    const GameCore::BuildingTypes bestBuilding = GetBestBuilding(bestBuildingValue, true, defensive);
    const GameCore::ProjectTypes bestProject = defensive
        ? GameCore::ProjectTypes(-1) : GetBestProject(bestProjectValue);
    const GameCore::UnitTypes bestUnit = GetBestUnit(bestUnitValue, true, defensive);
    if (m_managedWorkingContract.get() != nullptr &&
        m_managedWorkingContract.get()->GetPresentValue() >= bestUnitValue - GameCore::FixedPoint(1) &&
        m_managedWorkingContract.get()->GetPresentValue() >= bestProjectValue &&
        m_managedWorkingContract.edit()->Execute(*this)) return;
    m_managedWorkingContract.edit().Release();
    const GameCore::City::BuildQueue& kQueue = m_pCity->GetBuildQueue();

    if (bestBuilding != GameCore::BuildingTypes(-1) &&
        bestBuildingValue >= bestUnitValue && bestBuildingValue >= bestProjectValue) {
        GameCore::PlotCoord location;
        if (BuildBuilding(bestBuilding, bestBuildingValue, location)) {
            if (log) {
                const auto definition = Definitions::GetBuildingDefinitions().At(
                    static_cast<unsigned>(bestBuilding));
                log->Message("%d, %d, %s, , , %s, %s, , , Value %3.1f",
                    Context::Globals::GetGame()->GetCurrentGameTurn(), m_pCity->GetOwner(), m_pCity->GetName(),
                    definition->GetBuildingType(), "Default Specialization", bestBuildingValue.AsFloat());
            }
            return;
        }
    } else if (bestUnit != GameCore::UnitTypes(-1) && bestUnitValue >= bestProjectValue) {
        if (BuildUnit(bestUnit, bestUnitValue)) {
            if (log) {
                const auto definition = Definitions::GetUnitDefinitions().At(static_cast<unsigned>(bestUnit));
                log->Message("%d, %d, %s, , , %s, %s, , , Value %3.1f",
                    Context::Globals::GetGame()->GetCurrentGameTurn(), m_pCity->GetOwner(), m_pCity->GetName(),
                    definition->GetUnitType(), "Default Specialization", bestUnitValue.AsFloat());
            }
            return;
        }
    } else if (bestProject != GameCore::ProjectTypes(-1) && BuildProject(bestProject, bestProjectValue)) {
        if (log) {
            const auto definition = Definitions::GetProjectDefinitions().At(static_cast<unsigned>(bestProject));
            log->Message("%d, %d, %s, , , %s, %s, , , Value %3.1f",
                Context::Globals::GetGame()->GetCurrentGameTurn(), m_pCity->GetOwner(), m_pCity->GetName(),
                definition->GetProjectType(), "Default Specialization", bestProjectValue.AsFloat());
        }
        return;
    }

    const GameCore::UnitTypes bestUnitFallback = GetBestUnitToBuild(GameCore::DomainTypes(-1));
    if (bestUnitFallback != GameCore::UnitTypes(-1) && owner.IsMajor()) {
        const GameCore::MilitaryFormationTypes bestFormation = kQueue.GetBestFormationFor(bestUnitFallback);
        GameCore::City::Operations::Build::MakeRequest(bestUnitFallback, bestFormation, &request);
        GameCore::City::Operations::Manager::Edit().Add(
            m_pCity, request, GameCore::City::Operations::Request::USE_REQUEST);
        if (log) {
            const auto definition = Definitions::GetUnitDefinitions().At(
                static_cast<unsigned>(bestUnitFallback));
            log->Message("%d, %d, %s, , , %s, %s",
                Context::Globals::GetGame()->GetCurrentGameTurn(), m_pCity->GetOwner(), m_pCity->GetName(),
                definition->GetUnitType(), "Generic Offense");
        }
    } else if (log) {
        log->Message("%d, %d, %s, , , %s, %s",
            Context::Globals::GetGame()->GetCurrentGameTurn(), m_pCity->GetOwner(), m_pCity->GetName(),
            "NO BUILDS AT ALL (maybe city was nuked?)", "Generic Offense");
    }
}

// Linux XP2 RVA 0x1fd1090
FAutoArchive & CityBuild::GetAutoArchive() { return m_syncArchive; }

// Linux XP2 RVA 0x1fe23b0
const GameCore::AI::CityPlanner * CityBuild::GetCityPlanner() const {
    return m_cityPlanner;
}

// Linux XP2 RVA 0x1fe4a90
bool CityBuild::IsUnderThreat() const { return static_cast<int>(m_cityThreat.get()) >= 0; }

// Linux XP2 RVA 0x200dc70
GameCore::City::Instance * CityBuild::GetCity() { return m_pCity; }

// Linux XP2 RVA 0x200dce0
const GameCore::City::Instance * CityBuild::GetCity() const { return m_pCity; }

} // namespace GameCore::AI

// Linux XP2 RVA 0x1fe4ff0
GameCore::ImprovementTypes GameCore::AI::CityBuild::GetBestImprovementToMake() const { return m_bestImprovementToMake.get(); }

// Linux XP2 RVA 0x20a8e40
const GameCore::PlotCoord & GameCore::AI::CityBuild::GetBestPlotToBuy() const { return m_bestPlotToBuy.get(); }

// Linux XP2 RVA 0x20039b0
const GameCore::AI::Trade::City & GameCore::AI::CityBuild::GetTrade() const { return m_cityTrade.get(); }

// Linux XP2 RVA 0x214f1e0
int GameCore::AI::CityBuild::DefendersNeeded() const { return m_defendersNeeded.get(); }

// Linux XP2 RVA 0x1fde5b0
void GameCore::AI::CityBuild::DoTurnDeactivate(GameCore::AI::Control::ControlPriority) {}

namespace GameCore::AI {

// Linux XP2 RVA 0x1fd81c0
void CityBuild::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& player = Player::Manager::GetInstance().GetPlayer(m_pCity->GetOwner());
    auto& handler = Context::Globals::GetGame()->GetGlobalAi().GetCityEventHandler();
    handler.ExecuteAgendaQuery(m_eventHandles.edit(), agenda, player.GetHandicap());
}

// Linux XP2 RVA 0x1fe08f0
void CityBuild::AssignDefender(GameCore::Unit::Instance * defender) {
    defender->SetAiController(UINT32_MAX);
    defender->SetAIType(UnitAITypes::UNITAI_DEFENDER);
    defender->SetBarbarianTribeIndex(int(m_pCity->GetID()));
}

} // namespace GameCore::AI
