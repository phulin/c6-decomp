#include "GameEffects/GameEventHandler.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/ImprovementReference.hpp"
#include "GameEffects/PlotGoodyHutReference.hpp"
#include "GameEffects/Slot.inl"
#include "GameEffects/UnitGoodyHutReference.hpp"

#include <utility>

namespace GameEffects {

// Linux XP2 RVA 0x23de2b0
GameEventHandler::GameEventHandler(Instance& gameEffects) : m_GameEffects(gameEffects) {
    auto& worldBuilder = GameCore::Context::Globals::GetContext()->GetWorldBuilder();
    if (worldBuilder.IsActive()) return;

    auto& signals = GameCore::Context::Globals::GetGame()->GetSignals();
    m_UnitMovedRouterHandle = signals.OnUnitMoved.Subscribe(
        // Linux XP2 RVA 0x2419f20
        [this](GameCore::Unit::Instance* unit, const GameCore::PlotCoord& from, const GameCore::PlotCoord& to) {
            if (!unit) return;
            auto it = m_UnitMovedSignals.find(unit->GetComponentID());
            if (it != m_UnitMovedSignals.end()) it->second.Dispatch(unit, from, to);
        });
    m_PlayerUnitMovedRouterHandle = signals.OnUnitMoved.Subscribe(
        // Linux XP2 RVA 0x241a060
        [this](GameCore::Unit::Instance* unit, const GameCore::PlotCoord& from, const GameCore::PlotCoord& to) {
            if (!unit) return;
            auto it = m_PlayerUnitMovedSignals.find(unit->GetOwner());
            if (it != m_PlayerUnitMovedSignals.end()) it->second.Dispatch(unit, from, to);
        });

    Listen(signals.OnBeliefAddedToReligion.Subscribe(
        Slot(this, &GameEventHandler::OnBeliefAddedToReligion_AttachGameEffects, &MakeBeliefReference, "Events::BeliefAddedToReligion")));
    Listen(signals.OnBeliefAddedToPantheon.Subscribe(
        Slot(this, &GameEventHandler::OnBeliefChosenForPantheon_AttachGameEffects, &MakeBeliefReference, "Events::BeliefAddedToPantheon")));
    Listen(signals.OnBuildingConstructed.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnBuildingConstructed_AttachGameEffects)));
    Listen(signals.OnBuildingDestroyed.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnBuildingDestroyed_DetachGameEffects)));
    Listen(signals.OnBuildingPillageChanged.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnBuildingPillageChanged_UpdateGameEffects)));
    Listen(signals.OnProjectAdvancedInCity.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnProjectCompleted_AttachGameEffects)));
    Listen(signals.OnCivicCulturevated.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnCivicCulturevated_AttachGameEffects)));
    Listen(signals.OnImprovementConstructed.Subscribe(
        Slot(this, &GameEventHandler::OnImprovementConstructed_AttachGameEffects, &ImprovementReference::Create, "Events::ImprovementCreated")));
    Listen(signals.OnImprovementDestroyed.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnImprovementDestroyed_DetachGameEffects)));
    Listen(signals.OnImprovementPillaged.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnImprovementPillaged_DetatchGameEffects)));
    Listen(signals.OnImprovementRepaired.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnImprovementRepaired_AttachGameEffects)));
    Listen(signals.OnCityDestroyed.Subscribe(
        Slot(this, &GameEventHandler::OnCityDestroyed_DetachGameEffects, &MakeCityReference, "Events::CityDestroyed")));
    Listen(signals.OnDistrictConstructed.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnDistrictConstructed_AttachGameEffects)));
    Listen(signals.OnDistrictDestroyed.Subscribe(
        Slot(this, &GameEventHandler::OnDistrictDestroyed_DetachGameEffects, &MakeDistrictReference, "Events::DistrictDestroyed")));
    Listen(signals.OnDistrictPillaged.Subscribe(
        Slot(this, &GameEventHandler::OnDistrictPillaged_DetachGameEffects, &MakeDistrictReference, "Events::DistrictPillaged")));
    Listen(signals.OnDistrictRepaired.Subscribe(
        Slot(this, &GameEventHandler::OnDistrictRepaired_AttachGameEffects, &MakeDistrictReference, "Events::DistrictRepaired")));
    Listen(signals.OnPlayerInitialized.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnPlayerInitialized_AttachGameEffects)));
    Listen(signals.OnPlayerAgendaAdded.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnPlayerAgendaAdded_AttachGameEffects)));
    Listen(signals.OnPolicyEnacted.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnPolicyEnacted_AttachGameEffects)));
    Listen(signals.OnPolicyRetracted.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnPolicyRetracted_DetachGameEffects)));
    Listen(signals.OnPolicyObsoleted.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnPolicyRetracted_DetachGameEffects)));
    Listen(signals.OnGameStarted.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnGameStarted_AttachGameEffects)));
    Listen(signals.OnGovernmentEnacted.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnGovernmentEnacted_AttachGameEffects)));
    Listen(signals.OnGovernmentRetracted.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnGovernmentRetracted_DetachGameEffects)));
    Listen(signals.OnTechnologyResearched.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnTechnologyResearched_AttachGameEffects)));
    Listen(signals.OnUnitDestroyed.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnUnitDestroyed_DetachGameEffects)));
    Listen(signals.OnUnitAbilityEarned.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnUnitAbilityEarned_AttachGameEffects)));
    Listen(signals.OnUnitAbilityRevoked.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnUnitAbilityRevoked_DetachGameEffects)));
    Listen(signals.OnUnitPromotionEarned.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnUnitPromotionEarned_AttachGameEffects)));
    Listen(signals.OnUnitPromotionRevoked.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnUnitPromotionRevoked_DetachGameEffects)));
    Listen(signals.OnUnitTriggerGoodyHut.Subscribe(
        Slot(this, &GameEventHandler::OnUnitGoodyHutTriggered_AttachGameEffects, &UnitGoodyHutReference::Create, "Events::UnitTriggerGoodyHut")));
    Listen(signals.OnPlotTriggerGoodyHut.Subscribe(
        Slot(this, &GameEventHandler::OnPlotGoodyHutTriggered_AttachGameEffects, &PlotGoodyHutReference::Create, "Events::PlotTriggerGoodyHut")));
    Listen(signals.OnGreatPersonCreated.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnGreatPersonCreated_AttachGameEffects)));
    Listen(signals.OnGreatPersonActivated.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnGreatPersonActivated_AttachGameEffects)));
    Listen(signals.OnGovernorEstablished.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnGovernorEstablished_AttachGameEffects)));
    Listen(signals.OnGovernorRemovedFromCity.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnGovernorRemovedFromCity_DetachGameEffects)));
    Listen(signals.OnGovernorPromoted.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnGovernorPromoted_AttachGameEffects)));
    Listen(signals.OnAllianceDeclared.Subscribe(
        Slot(this, &GameEventHandler::OnAllianceStarted_AttachGameEffects, &MakeAllianceReference, "Events::DeclareAlliance")));
    Listen(signals.OnAllianceEnded.Subscribe(
        Slot(this, &GameEventHandler::OnAllianceEnded_DetachGameEffects, &MakeAllianceReference, "Events::EndedAlliance")));
    Listen(signals.OnAllianceLeveled.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnAllianceLeveled_ReapplyGameEffects)));
    Listen(signals.OnCommemorationBegun.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnCommemorationBegun_AttachGameEffects)));
    Listen(signals.OnCommemorationEnded.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnCommemorationEnded_DetachGameEffects)));
    Listen(signals.OnPrideMomentComplimented.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnPrideMomentComplimented_AttachGameEffects)));
    Listen(signals.OnPlotAnnexed.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnPlotAnnexed_ReapplyGameEffects)));
    Listen(signals.OnGreatWorkAdded.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnGreatWorkAdded_AttachGameEffects)));
    Listen(signals.OnGreatWorkRemoved.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnGreatWorkRemoved_DetachGameEffects)));
}

// Linux XP2 RVA 0x23dfe20
void GameEventHandler::Listen(GameCore::Message::Handle&& handle) {
    m_Handles.push_back(std::move(handle));
}

// Linux XP2 RVA 0x23e7cf0
GameEventHandler::~GameEventHandler() {
    m_PlayerUnitMovedRouterHandle.Unsubscribe();
    m_UnitMovedRouterHandle.Unsubscribe();
    for (auto& handle : m_Handles) handle.Unsubscribe();
    m_PlayerUnitMovedSignals.clear();
    m_UnitMovedSignals.clear();
}

// Linux XP2 RVA 0x238c0a0
GameCore::Message::Handle GameEventHandler::WhenUnitMoves(
    GameCore::Player::ComponentID unitId,
    std::function<void(GameCore::Unit::Instance*, const GameCore::PlotCoord&, const GameCore::PlotCoord&)> func) {
    return m_UnitMovedSignals[unitId].Subscribe(func);
}

// Linux XP2 RVA 0x23e7dd0
GameCore::Message::Handle GameEventHandler::WhenPlayerUnitMoves(
    GameCore::PlayerTypes player,
    std::function<void(GameCore::Unit::Instance*, const GameCore::PlotCoord&, const GameCore::PlotCoord&)> func) {
    return m_PlayerUnitMovedSignals[player].Subscribe(func);
}

} // namespace GameEffects
