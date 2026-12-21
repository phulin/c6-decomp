#include "GameCore/AI/Operation/TeamDefinition.hpp"
#include "GameCore/AI/Operation/TeamRequirement.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/IndexList.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "Types/Vector.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/AI/Military.hpp"
#include "FAutoArchive.hpp"
#include "FAutoArchiveHeader.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/MilitaryDefense.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Operation/OperationDef.hpp"
#include "GameCore/AI/Operation/OperationEvaluator.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "Serialization/IStream.hpp"

// Linux XP2 RVA 0x206da10
bool GameCore::AI::Military::HasAnalyzedForces() const {
    return m_doneOffTurn;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x1fe2650
bool Military::CanConstructUnits() const {
    return m_allowUnitConstruction;
}

// Linux XP2 RVA 0x1fe4a80
bool Military::IsOnWarFooting() const {
    return m_onWarFooting;
}

// Linux XP2 RVA 0x2148990
bool Military::NeedsMoreMilitary() const {
    if (!m_player) return false;
    const unsigned own = m_regionalCombatStrength;
    return int(own + 20u) < m_regionalEnemyStrength || int(own + 60u) < m_regionalOtherStrength;
}

// Linux XP2 RVA 0x21490f0
void Military::WarUpdateOps() {
    for (auto& operation : m_activeOperations) {
        if (!operation.IsActive()) continue;
        operation.UpdateEnemyInfo();
        operation.UpdateUnits(false, true);
    }
}

// Linux XP2 RVA 0x214c670
GameCore::AI::Operation::Operation * Military::GetOperationForTree(GameCore::IDType treeId) {
    if (treeId != UINT32_MAX)
        for (auto& operation : m_activeOperations)
            if (operation.GetTreeControlId() == treeId) return &operation;
    return nullptr;
}

// Linux XP2 RVA 0x21d6320
GameCore::TechTypes Military::GetDesiredTech() const {
    return m_mostDesiredTech;
}

// Linux XP2 RVA 0x2147540
Military::~Military() = default;

} // namespace GameCore::AI

// Linux XP2 RVA 0x2702c10
const ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > & GameCore::AI::Military::GetLevyCosts() const { return m_levyMilitaryCost.get(); }

// Linux XP2 RVA 0x2702c20
const ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > & GameCore::AI::Military::GetLevyValues() const { return m_levyMilitaryValue.get(); }

namespace GameCore::AI {

// Linux XP2 RVA 0x214d2b0
void Military::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& ai = Context::Globals::GetGame()->GetGlobalAi();
    ai.GetOperationsHandler().ExecuteAgendaQuery(m_allowedOperationTypes.edit(), agenda, m_player->GetHandicap());
    ai.GetPerWarOperationsHandler().ExecuteAgendaQuery(m_perWarOperationTypes.edit(), agenda, m_player->GetHandicap());
    ai.GetUnitPreferenceHandler().ExecuteAgendaQuery(m_defaultUnitPreferences.edit(), agenda, m_player->GetHandicap());
    ai.GetScoutUseHandler().ExecuteAgendaQuery(m_scoutUsePreferences.edit().edit(), agenda, m_player->GetHandicap());
    if (agenda == AgendaTypes{-1}) return;
    const auto* row = Definitions::GetAgendaDefinitions().At(static_cast<unsigned>(agenda));
    (void)row->GetAgendaType();
    if (const char* list = row->GetOperationList())
        Operation::Operation::ModifyDefinitionList(list, m_allowedOperations);
}

// Linux XP2 RVA 0x2146360
void Military::InitArchive() {
    m_syncArchive.SetID(m_player->IsParticipant()
        ? Player::ComponentID{m_player->GetID(), 0, Player::ComponentID::AI_MILITARY}.GetBits()
        : UINT32_MAX);
    m_syncArchive.getHeader().SetPriority(4);
}

// Linux XP2 RVA 0x21490a0
void Military::OnCityConquered(GameCore::PlayerTypes previousOwner, const GameCore::City::Instance *) {
    if (previousOwner == m_player->GetID())
        m_turnsCitiesTaken.edit().push_back(Context::Globals::GetGame()->GetCurrentGameTurn());
}

} // namespace GameCore::AI
