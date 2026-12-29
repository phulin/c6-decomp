#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/SpyNodes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::AI::BehaviorTree {

class SpyAtCityEvaluator : public GameCore::AI::Control::UnitEvaluator {
    GameCore::PlotCoord m_destination;
public:
    // XP2 declaration 0x2704900
    SpyAtCityEvaluator(const GameCore::PlotCoord & destination);
    // XP2 declaration 0x2704a50
    virtual bool ChooseUnitsFrom(::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > & availableUnits);
};

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyTravelNewCity.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

namespace GameCore::AI::BehaviorTree {
inline SpyAtCityEvaluator::SpyAtCityEvaluator(const GameCore::PlotCoord & destination)
    : m_destination(destination) {}
}
namespace GameCore::AI::BehaviorTree {
inline bool SpyAtCityEvaluator::ChooseUnitsFrom(
    ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > & availableUnits) {
    ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > chosenUnits;
    chosenUnits.reserve(availableUnits.size());
    for (GameCore::Unit::Instance *& unit : availableUnits) {
        if (!(unit->GetLocation() == m_destination)) continue;
        if (unit->GetAiController() != 0xffffffffu) continue;
        if (!unit->GetDefinition()->IsSpy()) continue;
        chosenUnits.push_back(unit);
        break;
    }
    availableUnits = chosenUnits;
    return availableUnits.size() != 0;
}
}

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyGainSources.h"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x2703440
ACTION_STATE SpyMoveToCityNode::Update(NodeData & data, const Player::Instance & owner, BehaviorTree & currentTree) {
    SpyMoveToCityData & myData = data.SpyMoveToCity;
    if (!myData.CityLocation.Get() && !myData.GoHome.Get()) return ACTION_STATE::BT_ERROR;

    const PlotCoord destination = myData.CityLocation.Get() ? *myData.CityLocation.Get()
        : owner.GetCities().GetCapitalCity() ? owner.GetCities().GetCapitalCity()->GetLocation() : PlotCoord();
    if (!destination.IsValid() ||
        !Context::Globals::GetMap()->GetPlot(destination)->GetCityAttributes().IsCity())
        return ACTION_STATE::BT_FAILURE;

    bool isOnWay = false;
    IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    Interfaces::ILogFile1 * log = Context::Globals::GetLogging()->GetLogFile(0x20100190u);
    for (const unsigned int & unitId : myUnits) {
        const Unit::Instance * unit = owner.GetUnits().Find(unitId);
        if (!unit->GetDefinition()->IsSpy()) continue;
        if (unit->GetEspionage().GetOperationEndDestination().IsValid() &&
            unit->GetEspionage().GetOperationEndTurn() >= Context::Globals::GetGame()->GetCurrentGameTurn()) {
            if (log) {
                log->Message("%d, %d, %d, MOVE TO CITY, COMPLETE, %d:%d",
                             Context::Globals::GetGame()->GetCurrentGameTurn(), owner.GetID(), unit->GetID(),
                             unit->GetLocation().x, unit->GetLocation().y);
            }
            return ACTION_STATE::BT_SUCCESS;
        }
        if (unit->GetLocation() == destination) {
            if (log) {
                log->Message("%d, %d, %d, MOVE TO CITY (ALREADY THERE), COMPLETE, %d:%d",
                             Context::Globals::GetGame()->GetCurrentGameTurn(), owner.GetID(), unit->GetID(),
                             unit->GetLocation().x, unit->GetLocation().y);
            }
            return ACTION_STATE::BT_SUCCESS;
        }
        isOnWay = true;
    }

    if (myData.ReturnTurn <= 0) return isOnWay ? ACTION_STATE::BT_RUNNING : ACTION_STATE::BT_FAILURE;
    if (Context::Globals::GetGame()->GetCurrentGameTurn() < myData.ReturnTurn) return ACTION_STATE::BT_RUNNING;
    SpyAtCityEvaluator evaluator(destination);
    owner.GetAiControlManager().RecruitUnits(currentTree.GetRecruitPriority(), currentTree.GetControlId(), &evaluator,
                                             currentTree.GetPresentValue().AsInt(), false);
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    if (myUnits.size() > 0) return ACTION_STATE::BT_SUCCESS;

}

// Linux XP2 RVA 0x27038d0
void SpyMoveToCityNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, Player::Instance & player) {
    SpyMoveToCityData & myData = data.SpyMoveToCity;
    const PlotCoord destination = myData.CityLocation.Get()
        ? *myData.CityLocation.Get() : player.GetCities().GetCapitalCity()->GetLocation();
    if (player.IsHuman()) return;

    IdList myUnits;
    player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    Interfaces::ILogFile1 * log = Context::Globals::GetLogging()->GetLogFile(0x20100190u);
    for (const unsigned int & unitId : myUnits) {
        Unit::Instance * unit = player.GetUnits().Find(unitId);
        if (!unit->GetDefinition()->IsSpy()) continue;
        if (!unit->GetEspionage().GetOperationEndDestination().IsValid() && unit->GetLocation() != destination) {
            if (!unit->GetEspionage().IsEscapingSpy()) {
                const Player::Espionage & espionage = player.GetEspionage();
                const int spiesOffMap = espionage.GetNumSpiesOffMap();
                Unit::Operations::Request request;
                Unit::Operations::SpyTravelNewCity::MakeRequest(destination, &request);
                if (log) {
                    log->Message("%d, %d, %d, MOVE TO CITY(%d %d), BEGIN, %d:%d",
                                 Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(), unit->GetID(),
                                 destination.x, destination.y, unit->GetLocation().x, unit->GetLocation().y);
                }
                Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
                unit->SetProcessedTurn(true);
                const int newSpiesOffMap = espionage.GetNumSpiesOffMap();
                if (newSpiesOffMap > spiesOffMap)
                    myData.ReturnTurn = espionage.GetNthOffMapSpy(newSpiesOffMap - 1)->m_iReturnTurn;
            } else {
                Random::RandomNumberDelegate random = fastdelegate::MakeDelegate(
                    Context::Globals::GetGame(), &Game::Instance::GetRandNum);
                Utilities::WeightedVector<DistrictTypes, 1> escapeRoutes;
                const City::Instance * city =
                    City::CManager::GetCity(unit->GetPlot()->GetCityAttributes().GetOwningCity());
                if (city) {
                    for (const auto & districtId : city->GetDistricts()) {
                        const District::Instance * district = city->GetDistricts().GetDistrictByID(districtId);
                        if (district) {
                            const int travelTime = district->GetDefinition()->GetTravelTime();
                            if (travelTime > 0) escapeRoutes.push_back(district->GetType(), 1);
                        }
                    }
                }
                if (escapeRoutes.size() > 0) {
                    const DistrictTypes escapeRoute = escapeRoutes.ChooseAtRandom(&random, "Spy EscapeRoute");
                    Player::Operations::Request request;
                    Player::Operations::ParameterMap parameters;
                    parameters.SetVariant(0x5fae19efu, static_cast<int>(escapeRoute));
                    parameters.SetVariant(0xc26f6f5bu, unit->GetID());
                    Player::Operations::Manager::MakeRequest(
                        player.GetID(), Player::Operations::Types::SET_ESCAPE_ROUTE, parameters, &request);
                    if (Player::Operations::Manager::CanStart(player.GetID(), request, false, nullptr)) {
                        Messages::PlayerOperation operation(player.GetID(), request);
                        operation.Execute();
                    }
                }
            }
            break;
        }
        if (unit->GetLocation() == destination) unit->SetProcessedTurn(true);
    }
}

// Linux XP2 RVA 0x2703e30
ACTION_STATE SpyDoOperationNode::Update(NodeData & data, const Player::Instance & owner, BehaviorTree & currentTree) {
    SpyDoOperationData & myData = data.SpyDoOperation;
    if (!myData.SpyOperation.Get()) return ACTION_STATE::BT_ERROR;
    const EspionageAct act = static_cast<EspionageAct>(*myData.SpyOperation.Get());
    if (act == static_cast<EspionageAct>(-1)) return ACTION_STATE::BT_SUCCESS;

    IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    Interfaces::ILogFile1 * log = Context::Globals::GetLogging()->GetLogFile(0x20100190u);
    bool hasSpy = false;
    for (const unsigned int & unitId : myUnits) {
        const Unit::Instance * unit = owner.GetUnits().Find(unitId);
        if (unit->GetDefinition()->IsSpy()) {
            const Player::CityID cityId = unit->GetPlot()->GetCityAttributes().GetOwningCity();
            if (cityId.IsInvalid()) continue;

            if (myData.GainingSources &&
                unit->GetEspionage().GetOperationEndTurn() <= Context::Globals::GetGame()->GetCurrentGameTurn())
                myData.GainingSources = false;
            if (myData.HasStartedOp) {
                if (unit->GetEspionage().GetOperationEndTurn() > Context::Globals::GetGame()->GetCurrentGameTurn())
                    return ACTION_STATE::BT_RUNNING;
                if (log) {
                    const char * const & operationName = Definitions::GetUnitOperationDefinitions().Find(
                        static_cast<unsigned int>(Espionage::GetUnitOperationType(act)))->GetOperationType();
                    log->Message("%d, %d, %d, %s, COMPLETE, %d:%d",
                                 Context::Globals::GetGame()->GetCurrentGameTurn(), owner.GetID(), unit->GetID(),
                                 operationName, unit->GetLocation().x, unit->GetLocation().y);
                }
                if (unit->GetEspionage().IsEscapingSpy()) return ACTION_STATE::BT_FAILURE;
                return ACTION_STATE::BT_SUCCESS;
            }
            if (!myData.GainingSources && myData.MinimumOdds.Get()) {
                const UnitOperationTypes operation = Espionage::GetUnitOperationType(act);
                const FixedPoint success =
                    Rules::Espionage::Get().GetResultProbability(Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_MUST_ESCAPE,
                                                                 operation, unit, nullptr, unit->GetLocation()) +
                    Rules::Espionage::Get().GetResultProbability(Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_UNDETECTED,
                                                                 operation, unit, nullptr, unit->GetLocation());
                if ((success * FixedPoint(100)).AsInt() < *myData.MinimumOdds.Get()) {
                    if ((!myData.AllowGainSources.Get() || *myData.AllowGainSources.Get()) &&
                        !owner.GetEspionage().IsCityWithSources(cityId)) {
                        myData.GainingSources = true;
                        return ACTION_STATE::BT_RUNNING;
                    }
                    return ACTION_STATE::BT_FAILURE;
                }
            }
            hasSpy = true;
        }
    }
    if (!hasSpy) return ACTION_STATE::BT_FAILURE;
    return ACTION_STATE::BT_RUNNING;
}

// Linux XP2 RVA 0x27042a0
void SpyDoOperationNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, Player::Instance & player) {
    SpyDoOperationData & myData = data.SpyDoOperation;
    const EspionageAct act = static_cast<EspionageAct>(*myData.SpyOperation.Get());
    if (player.IsHuman()) return;

    IdList myUnits;
    player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    Interfaces::ILogFile1 * log = Context::Globals::GetLogging()->GetLogFile(0x20100190u);
    for (const unsigned int & unitId : myUnits) {
        Unit::Instance * unit = player.GetUnits().Find(unitId);
        if (!unit->GetDefinition()->IsSpy()) continue;
        const Player::CityID cityId = unit->GetPlot()->GetCityAttributes().GetOwningCity();
        if (cityId.IsInvalid()) continue;

        if (!myData.HasStartedOp && unit->GetOperationQueue().IsEmpty()) {
            if (!myData.GainingSources || player.GetEspionage().IsCityWithSources(cityId)) {
                Unit::Operations::Request request(Espionage::GetUnitOperationOperationType(act));
                Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
                myData.HasStartedOp = true;
                if (log) {
                    const char * const & operationName = Definitions::GetUnitOperationDefinitions().Find(
                        static_cast<unsigned int>(Espionage::GetUnitOperationType(act)))->GetOperationType();
                    log->Message("%d, %d, %d, %s, BEGIN, %d:%d",
                                 Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(), unit->GetID(),
                                 operationName, unit->GetLocation().x, unit->GetLocation().y);
                }
            } else {
                Unit::Operations::Request request(Unit::Operations::SpyGainSources::GetOperationType());
                Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
                if (!log) continue;
                log->Message("%d, %d, %d, GAIN SOURCES, BEGIN, %d:%d",
                             Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(), unit->GetID(),
                             unit->GetLocation().x, unit->GetLocation().y);

            }
        }
        unit->SetProcessedTurn(true);
    }
}

// Linux XP2 RVA 0x2704610
ACTION_STATE SpyChooseMissionNode::Update(NodeData & data, ACTION_STATE, bool, const Player::Instance & owner,
                                          BehaviorTree & currentTree) {
    SpyChooseMissionData & myData = data.SpyChooseMission;
    if (!myData.SpyOperation.Get()) return ACTION_STATE::BT_ERROR;

    IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    for (const unsigned int & unitId : myUnits) {
        const Unit::Instance * unit = owner.GetUnits().Find(unitId);
        if (unit && unit->GetDefinition()->IsSpy() && unit->GetPlot()) {
            const Player::CityID cityId = unit->GetPlot()->GetCityAttributes().GetOwningCity();
            if (cityId.IsInvalid()) continue;
            const EspionageAct act = owner.GetEspionageAI().GetBestOpFor(cityId, unit);
            if (act != static_cast<EspionageAct>(-1)) {
                if (myData.MinimumOdds.Get()) {
                    const UnitOperationTypes operation = Espionage::GetUnitOperationType(act);
                    const FixedPoint success =
                        Rules::Espionage::Get().GetResultProbability(
                            Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_MUST_ESCAPE, operation, unit, nullptr,
                            unit->GetLocation()) +
                        Rules::Espionage::Get().GetResultProbability(
                            Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_UNDETECTED, operation, unit, nullptr,
                            unit->GetLocation());
                    if (success < FixedPoint(*myData.MinimumOdds.Get())) return ACTION_STATE::BT_FAILURE;
                }
                *myData.SpyOperation.Get() = static_cast<int>(act);
                return ACTION_STATE::BT_SUCCESS;
            }
        }
    }
    return ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x2703860
const char* SpyMoveToCityNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.SpyMoveToCity;
    if (result != ACTION_STATE::BT_ERROR) {
        if (myData.CityLocation.Get()) {
            const PlotCoord location = *myData.CityLocation.Get();
            output.Format("Moving to %d %d", location.x, location.y);
        } else {
            output = "Moving to capital";
        }
    }
    return output.c_str();
}

// Linux XP2 RVA 0x2704240
const char* SpyDoOperationNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.SpyDoOperation;
    if (result != ACTION_STATE::BT_ERROR) {
        const int* operation = myData.SpyOperation.Get();
        if (myData.HasStartedOp)
            output.Format("Running operation %d", *operation);
        else if (myData.GainingSources)
            output = "Gaining sources";
    }
    return output.c_str();
}

// Linux XP2 RVA 0x2704880
const char* SpyChooseMissionNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.SpyChooseMission;
    if (result != ACTION_STATE::BT_ERROR)
        output.Format("Choose operation %d", myData.SpyOperation.Get() ? *myData.SpyOperation.Get() : -1);
    return output.c_str();
}

} // namespace GameCore::AI::BehaviorTree
