#include "FAutoVariableAccess.inl"
#include "GameCore/IndexList.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/TechTreeAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameEffects/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2185920
bool GameCore::AI::Research::IsInitialized() const {
    return m_Initialized;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x210ce40
::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > & Research::EditFavoredTechs() {
    return m_favoredTechs.edit().edit();
}

// Linux XP2 RVA 0x2185090
bool Research::Initialize(GameCore::Player::Instance * pPlayer) {
    if (!m_Initialized) {
        m_pPlayer = pPlayer;
        InitArchive();
        InitializeLists(m_pPlayer);
        m_researchTarget.edit() = TechTypes{-1};
        m_turnsRemainingOnCurrentResearch.edit() = 0;
        m_Initialized = true;
    }
    return true;
}

// Linux XP2 RVA 0x2185930
void Research::Uninitialize() {
    if (!m_Initialized) return;
    m_Initialized = false;
    m_syncArchive.SetID(UINT32_MAX);
    m_managedContracts.edit().clear();
    m_boostManager.edit().Uninitialize();
    if (!m_pPlayer) return;
    m_techAddedSignal.Unsubscribe();
    m_turnActivatedSignal.Unsubscribe();
    m_turnDeactivatedSignal.Unsubscribe();
    m_startNewTurnSignal.Unsubscribe();
    m_offTurnProcessingSignal.Unsubscribe();
    m_receivedContractSignal.Unsubscribe();
    m_getEfficiencySignal.Unsubscribe();
}

// Linux XP2 RVA 0x2186af0
void Research::AnalyzeMilitaryTech() {
    auto& global = Context::Globals::GetGame()->GetGlobalAi();
    (void)Definitions::GetTechnologyDefinitions().GetCount();
    global.SubmitJob(m_treeAnalyzer, "Tech Tree Analysis");
    global.RunJobs();
}

// Linux XP2 RVA 0x2186d90
void Research::SetResearchTarget(GameCore::TechTypes tech) {
    m_researchTarget.edit() = tech;
}

// Linux XP2 RVA 0x2187100
void Research::AddFavoredTech(GameCore::TechTypes tech, bool favored) {
    if (IsFavoredTech(tech) != favored) m_favoredTechs.edit()[static_cast<int>(tech)] = favored;
}

// Linux XP2 RVA 0x21871b0
void Research::InitializePostLoad() {
    for (auto& contract : m_managedContracts.edit()) contract.InitializePostLoad();
}

// Linux XP2 RVA 0x2189660
const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & Research::GetTechModifierAnalyzers() const {
    return m_techModifiers;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x2184fa0
Research::~Research() = default;

// Linux XP2 RVA 0x2187200
void Research::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& handler = Context::Globals::GetGame()->GetGlobalAi().GetTechsHandler();
    handler.ExecuteAgendaQuery(m_favoredTechs.edit().edit(), agenda, m_pPlayer->GetHandicap());
    m_boostManager.edit().AddPlayerAgenda(agenda);
}

// Linux XP2 RVA 0x2186b40
GameCore::PlayerTypes Research::GetOwner() const {
    return m_pPlayer->GetID();
}

// Linux XP2 RVA 0x2186d70
GameCore::TechTypes Research::GetCurrentResearch() const {
    return m_pPlayer->GetTechs().GetResearchingTech();
}

// Linux XP2 RVA 0x2186db0
bool Research::HasTech(GameCore::TechTypes tech) const {
    return m_pPlayer->GetTechs().HasTech(tech);
}

// Linux XP2 RVA 0x2187040
bool Research::HasTechBoostFor(GameCore::TechTypes tech) const {
    return m_pPlayer->GetTechs().HasBoostBeenTriggered(tech);
}

// Linux XP2 RVA 0x2185100
void Research::InitArchive() {
    m_syncArchive.SetID(m_pPlayer->IsParticipant()
        ? Player::ComponentID{m_pPlayer->GetID(), 0, Player::ComponentID::AI_RESEARCH}.GetBits()
        : UINT32_MAX);
}

} // namespace GameCore::AI
