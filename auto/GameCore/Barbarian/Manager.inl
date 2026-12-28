#pragma once
#include "GameCore/Barbarian/Manager.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Barbarian/Instance.inl"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Barbarian/Manager.inl"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Definition/Unit.hpp"
namespace GameCore::Barbarian {
inline GameCore::Barbarian::Instance * Manager::GetTribe(int index) {
    return EditTribe(index);
}
}
namespace GameCore::Barbarian {
inline const TribeInstanceVector & Manager::GetTribes() const {
    return m_tribes.get();
}
}
namespace GameCore::Barbarian {
inline const Instance * Manager::GetTribe(int iTribeIndex) const {
    if (iTribeIndex < 0 || iTribeIndex >= int(m_tribes.get().size())) return nullptr;
    return &m_tribes.get()[iTribeIndex];
}
}
namespace GameCore::Barbarian {
inline Instance * Manager::EditTribeByCampLocation(PlotCoord kLocation) {
    if (!kLocation.IsValid()) return nullptr;
    for (auto& tribe : m_tribes.edit())
        if (tribe.GetCampLocation() == kLocation) return &tribe;
    return nullptr;
}
}
namespace GameCore::Barbarian {
inline Instance* Manager::GetTribeByCampLocation(PlotCoord location) {
    return EditTribeByCampLocation(location);
}
}
namespace GameCore::Barbarian {
inline const Instance * Manager::GetRaidingTribe(PlayerTypes player) const {
    for (const auto& tribe : m_tribes.get())
        if (tribe.GetRaidingTarget() == player) return &tribe;
    return nullptr;
}
}
namespace GameCore::Barbarian {
inline const Instance * Manager::GetAttackingTribe(PlayerTypes player) const {
    for (const auto& tribe : m_tribes.get())
        if (tribe.GetAttackTarget() == player) return &tribe;
    return nullptr;
}
}
namespace GameCore::Barbarian {
inline const bool Manager::IsPlotBarbarianCamp(const Map::Plot::Instance * pkPlot) const {
    return pkPlot && pkPlot->GetImprovementType() == m_campImprovement.get();
}
}
namespace GameCore::Barbarian {
inline void Manager::OnGameStarted() {
    InitializeCampEvaluators();
    if (GetClansManager().IsActive()) EditClansManager().OnGameStarted();
}
}
namespace GameCore::Barbarian {
inline void Manager::InitializePostLoad() {
    if (GetClansManager().IsActive()) EditClansManager().InitializePostLoad();
}
}
namespace GameCore::Barbarian {
inline void Manager::OnPillage(const Unit::Instance * unit, ImprovementTypes improvement, BuildingTypes bulding, DistrictTypes district, int plotIndex) {
    if (unit && unit->GetOwner() == m_player->GetID() && unit->GetBarbarianTribeIndex() >= 0)
        m_tribes.edit()[unit->GetBarbarianTribeIndex()].m_raidingScore += 5;
}
}
inline const GameCore::Barbarian::ClansManager & GameCore::Barbarian::Manager::GetClansManager() const {
    return m_kClansManager.get();
}
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/BarbarianCampParameters.inl"
#include "c6elems.hpp"
#include "GameCore/AI/BehaviorTree/DecisionState.hpp"
#include "GameCore/AI/BehaviorTree/NodeDefinition.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Operation/OperationTeam.hpp"
#include "GameCore/AI/Operation/TeamDefinition.hpp"
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "GameCore/Definition/BarbarianTribe.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/BarbarianTribeName.inl"
#include "GameCore/Context/Logging.inl"
#include "FixedPointT.inl"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/ParentPtr.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "Types/VectorEraseRange.inl"
#include "AutoVariable/Functions.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Map/Area/Container.hpp"
#include "GameCore/Map/Region/Container.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/List.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/CampLocationEvaluation.hpp"
#include "GameCore/AI/RegionEvaluator.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Definition/BarbarianTribeName.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "ASL/StdLib/Lower_bound.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "Localization/Functions.hpp"
#include "Platform/Functions.hpp"
#include "Platform/Memory.hpp"
#include "String/Base.inl"
#include "String/Functions.hpp"
#include "fastdelegate/FastDelegate2.inl"
#include "fastdelegate/MakeDelegate.inl"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "AutoVariableBodies.hpp"
namespace GameCore::Barbarian {
inline const Instance * Manager::GetTribeByCampLocation(PlotCoord kLocation) const {
    if (!kLocation.IsValid()) return nullptr;
    for (auto& tribe : m_tribes.get())
        if (tribe.GetCampLocation() == kLocation) return &tribe;
    return nullptr;
}
}
namespace GameCore::Barbarian {
inline Instance * Manager::EditTribe(int iTribeIndex) {
    if (iTribeIndex < 0 || iTribeIndex >= int(m_tribes.get().size())) return nullptr;
    return &m_tribes.edit()[iTribeIndex];
}
}
namespace GameCore::Barbarian {
inline void Manager::IncrementTurnsInTerritory(int tribe, bool resetToZero) {
    auto& turns = m_tribes.edit()[tribe].m_turnsInEnemyTerritory;
    turns = resetToZero ? 0 : int(unsigned(turns) + 1u);
}
}
namespace GameCore::Barbarian {
inline void Manager::RemoveTribe(int iTribeIndex) {
    if (iTribeIndex < 0 || iTribeIndex >= int(m_tribes.get().size())) return;
    for (auto& tribe : m_tribes.edit()) {
        if (tribe.GetTribeIndex() != iTribeIndex) continue;
        auto* plot = Context::Globals::EditMap()->EditPlot(tribe.m_campLocation);
        m_managingCampsDirectly = true;
        Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementType(
            plot, ImprovementTypes(-1), PlayerTypes::NO_PLAYER, DirectionTypes(-1), false);
        m_numCamps -= 1u;
        m_managingCampsDirectly = false;
        tribe.SetAlive(false);
        break;
    }
}
}
namespace GameCore::Barbarian {
inline bool Manager::CanTribeTrainUnitNow(int iTribeIndex, UnitTypes eUnitType) const {
    if (iTribeIndex < 0 || iTribeIndex >= int(m_tribes.get().size())) return false;
    const auto& tribe = m_tribes.get()[iTribeIndex];
    if (int(eUnitType) == -1) return false;
    const auto* unit = Definitions::GetUnitDefinitions().At(uint(eUnitType));
    if (!unit || !m_player->GetUnits().CanEverTrain(eUnitType)) return false;
    const auto* expansion = Definitions::GetUnit_XP2Definitions().Find(unit->GetTypeHash());
    if (expansion && expansion->IsMajorCivOnly()) return false;
    if (unit->GetPrereqTechReference()) {
        const auto tech = TechTypes(unit->GetPrereqTechReference()->GetCollectionIndex());
        if (!m_player->GetTechs().HasTech(tech) && !(GetClansManager().IsActive() && tribe.HasClanTech(tech)))
            return false;
    }
    if (unit->GetPrereqCivicReference()) {
        if (!m_player->GetCulture().HasCivic(CivicTypes(unit->GetPrereqCivicReference()->GetCollectionIndex())))
            return false;
    }
    return true;
}
}
namespace GameCore::Barbarian {
inline void Manager::OnImprovementDestroyed(Map::Plot::Instance* plot, PlayerTypes,
                                     ImprovementTypes improvement, bool) {
    if (m_managingCampsDirectly.get() || improvement != m_campImprovement.get()) return;

    --m_numCamps;
    for (auto& tribe : m_tribes.edit()) {
        if (tribe.m_campLocation == plot->GetLocation()) {
            tribe.SetAlive(false);

            const auto& unitIDs = Map::GetInstance().GetUnits().GetUnits(plot->GetLocation(), uint(0));
            for (const auto& unitId : unitIDs) {
                const auto* const unit = Unit::CManager::GetUnit(unitId);
                if (unit && unit->GetOwner() != m_player->GetID()) {
                    tribe.m_rampageTarget = unit->GetOwner();
                    break;
                }
            }

            auto& units = m_player->EditUnits();
            for (auto& unit : units) {
                if (unit.GetAIType() == UnitAITypes::UNITAI_DEFENDER &&
                    unit.GetBarbarianTribeIndex() == tribe.GetTribeIndex())
                    unit.SetAIType(UnitAITypes::UNITAI_COMBAT);
            }
            Context::Globals::GetGame()->GetSignals().OnBarbarianTribeDestroyed.Dispatch(&tribe);
        }
    }
}
}
