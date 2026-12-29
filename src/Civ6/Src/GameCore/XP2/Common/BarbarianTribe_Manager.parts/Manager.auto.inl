#pragma once
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
namespace GameCore::Barbarian {
inline const TribeInstanceVector & Manager::GetTribes() const {
    return m_tribes.get();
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
inline const GameCore::Barbarian::ClansManager & GameCore::Barbarian::Manager::GetClansManager() const {
    return m_kClansManager.get();
}
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BarbarianCampParameters.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.parts/BarbarianTribe.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.parts/BarbarianTribeName.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorEraseRange.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.parts/WeightedVector.inl"
#include "Reconstruction/src/ASL/StdLib/Lower_bound.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Reconstruction/inc/AutoVariableBodies.hpp"
namespace GameCore::Barbarian {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline const Instance * Manager::GetTribeByCampLocation(PlotCoord kLocation) const {
    if (!kLocation.IsValid()) return nullptr;
    for (auto& tribe : m_tribes.get())
        if (tribe.GetCampLocation() == kLocation) return &tribe;
    return nullptr;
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
