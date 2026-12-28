#pragma once
#include "GameCore/AI/Economic.hpp"
#include "FAutoVariableAccess.inl"
#include "Types/VectorAt.inl"
#include "c6elems.hpp"
#include "GameCore/AI/CityPlotReservationInfo.hpp"
#include "GameCore/AI/CivicAnalysis.hpp"
#include "GameCore/AI/PlotEvaluation.hpp"
#include "GameCore/AI/PolicyAnalysis.hpp"
#include "GameCore/AI/ResolutionAnalysis.hpp"
#include "GameCore/AI/RockBandAnalysis.hpp"
#include "GameCore/AI/TechTreeAnalysis.hpp"
#include "GameCore/Game/GrievanceLogItem.hpp"
#include "GameCore/Pathfinder/ResultNode.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "RecycledIDContainer.inl"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Definition/UnitMaintenance.inl"
#include "GameCore/Definition/GreatPersonClass.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "FAutoVariableArithmetic.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableDestructor.inl"
#include "AutoVariable/Functions.hpp"
#include "FixedPointT.inl"
#include "Serialization/Array.inl"
#include "Serialization/FieldStreams.inl"
#include "Types/Vector.inl"
#include "Data/TypedVariantVectorMap.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/Control/Contract.inl"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Control/Handle.inl"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Commands/Purchase.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Operations/Operation.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuilding.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Message/ISignal.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "GameCore/Player/Operations/Types/TypeHash.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Commands/Delete.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Upgrade.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
namespace GameCore::AI {
inline void Economic::InitArchive() {
    m_syncArchive.SetID(m_player->IsParticipant()
        ? Player::ComponentID{m_player->GetID(), 0, Player::ComponentID::AI_ECONOMIC}.GetBits()
        : UINT32_MAX);
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint Economic::YieldBonus(GameCore::YieldTypes yield) const {
    return m_yieldPriorityBoost.get()[static_cast<int>(yield)];
}
}
inline bool GameCore::AI::Economic::IsInitialized() const {
    return m_Initialized;
}
namespace GameCore::AI {
inline void Economic::PayOffTribes() {
    bool hasCityUnderThreat = false;
    for (const GameCore::City::Instance & city : m_player->GetCities()) {
        if (city.GetCityBuildAI().IsUnderThreat()) {
            hasCityUnderThreat = true;
            break;
        }
    }
    if (!hasCityUnderThreat) return;

    const GameCore::Map::Instance * const map = Context::Globals::GetMap();
    const GameCore::Barbarian::Manager & barbManager = GameCore::Barbarian::Manager::Get();
    const GameCore::Barbarian::Instance * const attackingTribe =
        barbManager.GetAttackingTribe(m_player->GetID());
    if (attackingTribe) {
        const int tribePlotIndex = map->GetPlotIndex(attackingTribe->GetCampLocation());
        GameCore::Player::Operations::Request bribeRequest;
        GameCore::Player::Operations::ParameterMap tribeData;
        tribeData.SetVariant(0xd893a64u, tribePlotIndex);
        GameCore::Player::Operations::Manager::MakeRequest(
            m_player->GetID(), GameCore::Player::Operations::Types::BRIBE_CLAN,
            tribeData, &bribeRequest);
        if (GameCore::Player::Operations::Manager::CanStart(
                m_player->GetID(), bribeRequest, false, nullptr)) {
            GameCore::Messages::PlayerOperation bribeOp(m_player->GetID(), bribeRequest);
            bribeOp.Execute();
            return;
        }
    }

    const GameCore::Barbarian::Instance * const raidingTribe =
        barbManager.GetRaidingTribe(m_player->GetID());
    if (raidingTribe) {
        const int tribePlotIndex = map->GetPlotIndex(raidingTribe->GetCampLocation());
        GameCore::Player::Operations::Request bribeRequest;
        GameCore::Player::Operations::ParameterMap tribeData;
        tribeData.SetVariant(0xd893a64u, tribePlotIndex);
        GameCore::Player::Operations::Manager::MakeRequest(
            m_player->GetID(), GameCore::Player::Operations::Types::BRIBE_CLAN,
            tribeData, &bribeRequest);
        if (GameCore::Player::Operations::Manager::CanStart(
                m_player->GetID(), bribeRequest, false, nullptr)) {
            GameCore::Messages::PlayerOperation bribeOp(m_player->GetID(), bribeRequest);
            bribeOp.Execute();
        }
    }
}
}
