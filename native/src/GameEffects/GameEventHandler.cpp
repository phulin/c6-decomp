#include "GameEffects/GameEventHandler.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/GoodyHutSubType.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Moment.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameEffects/AttachModifierResult.hpp"
#include "GameEffects/DatabaseUtility.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/GameSubType.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/ImprovementReference.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Logging/Functions.hpp"
#include "GameEffects/ModifierSystem.hpp"
#include "GameEffects/PlotGoodyHutReference.hpp"
#include "GameEffects/Slot.inl"
#include "GameEffects/UnitGoodyHutReference.hpp"

#include <sstream>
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

// Linux XP2 RVA 0x23dfe50
void GameEventHandler::OnBeliefAddedToReligion_AttachGameEffects(const GameEffects::BeliefReference& belief) {
    const auto type = std::get<0>(belief);
    const auto religionReference = std::get<1>(belief);
    const auto player = std::get<0>(religionReference);
    const auto religion = std::get<1>(religionReference);
    if (type == GameCore::BeliefTypes::NO_BELIEF || player == GameCore::PlayerTypes::NO_PLAYER
        || religion == GameCore::ReligionTypes::NO_RELIGION) return;
    const auto* definition = GameCore::Definitions::GetBeliefDefinitions().At(static_cast<unsigned>(type));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from BeliefModifiers where BeliefType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetBeliefType());
    if (modifiers.size() > 0) {
        auto object = MakeObject(belief);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal && modifiers.size() > 0) {
            std::stringstream message;
            message << "Belief Added to Religion - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e0120
void GameEventHandler::OnBeliefChosenForPantheon_AttachGameEffects(const GameEffects::BeliefReference& belief) {
    const auto type = std::get<0>(belief);
    const auto religionReference = std::get<1>(belief);
    const auto player = std::get<0>(religionReference);
    const auto religion = std::get<1>(religionReference);
    if (type == GameCore::BeliefTypes::NO_BELIEF || player == GameCore::PlayerTypes::NO_PLAYER
        || religion == GameCore::ReligionTypes::NO_RELIGION) return;
    const auto* definition = GameCore::Definitions::GetBeliefDefinitions().Find(static_cast<unsigned>(type));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from BeliefModifiers where BeliefType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetBeliefType());
    if (modifiers.size() > 0) {
        auto object = MakeObject(belief);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal && modifiers.size() > 0) {
            std::stringstream message;
            message << "Belief Chosen For Pantheon - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e10e0
void GameEventHandler::OnCivicCulturevated_AttachGameEffects(const GameCore::Player::Instance* player, GameCore::CivicTypes civic) {
    if (!player || civic == GameCore::CivicTypes(-1)) return;
    const auto* definition = GameCore::Definitions::GetCivicDefinitions().At(static_cast<unsigned>(civic));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from CivicModifiers where CivicType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetCivicType());
    if (modifiers.size() > 0) {
        auto object = MakeObject(player, civic);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
            std::stringstream message;
            message << "Civic Researched - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e2fc0
void GameEventHandler::OnPolicyEnacted_AttachGameEffects(const GameCore::Player::Instance* player, GameCore::PolicyTypes policy) {
    if (!player || policy == GameCore::PolicyTypes(-1)) return;
    const auto* definition = GameCore::Definitions::GetPolicyDefinitions().At(static_cast<unsigned>(policy));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from PolicyModifiers where PolicyType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetPolicyType());
    if (modifiers.size() > 0) {
        auto object = MakeObject(player, policy);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
            std::stringstream message;
            message << "Policy Enacted - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e3290
void GameEventHandler::OnPolicyRetracted_DetachGameEffects(const GameCore::Player::Instance* player, GameCore::PolicyTypes policy) {
    if (!player || policy == GameCore::PolicyTypes(-1)) return;

    auto& system = m_GameEffects.GetModifierSystem();
    auto object = MakeObject(player, policy);
    if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
        std::stringstream message;
        message << "Policy Retracted - Detaching modifiers from <" << object->ToString() << ">.";
        Logging::LogMessage(message.str());
    }
    system.ObjectDestroyed(object);
}

// Linux XP2 RVA 0x23e3700
void GameEventHandler::OnGovernmentEnacted_AttachGameEffects(const GameCore::Player::Instance* player, GameCore::GovernmentTypes government) {
    if (!player || government == GameCore::GovernmentTypes(-1)) return;
    const auto* definition = GameCore::Definitions::GetGovernmentDefinitions().At(static_cast<unsigned>(government));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from GovernmentModifiers where GovernmentType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetGovernmentType());
    if (modifiers.size() > 0) {
        auto object = MakeObject(player, government);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
            std::stringstream message;
            message << "Government Enacted - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e39d0
void GameEventHandler::OnGovernmentRetracted_DetachGameEffects(const GameCore::Player::Instance* player, GameCore::GovernmentTypes government) {
    if (!player || government == GameCore::GovernmentTypes(-1)) return;

    auto& system = m_GameEffects.GetModifierSystem();
    auto object = MakeObject(player, government);
    if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
        std::stringstream message;
        message << "Government Retracted - Detaching modifiers from <" << object->ToString() << ">.";
        Logging::LogMessage(message.str());
    }
    system.ObjectDestroyed(object);
}

// Linux XP2 RVA 0x23e3bd0
void GameEventHandler::OnTechnologyResearched_AttachGameEffects(const GameCore::Player::Instance* player, GameCore::TechTypes tech) {
    if (!player || tech == GameCore::TechTypes(-1)) return;
    const auto* definition = GameCore::Definitions::GetTechnologyDefinitions().At(static_cast<unsigned>(tech));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from TechnologyModifiers where TechnologyType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetTechnologyType());
    if (modifiers.size() > 0) {
        auto object = MakeObject(player, tech);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
            std::stringstream message;
            message << "Technology Researched - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e4180
void GameEventHandler::OnUnitAbilityEarned_AttachGameEffects(const GameCore::Unit::Instance* unit, GameCore::UnitAbilityTypes ability) {
    if (!unit || ability == GameCore::UnitAbilityTypes(-1)) return;
    const auto* definition = GameCore::Definitions::GetUnitAbilityDefinitions().At(static_cast<unsigned>(ability));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from UnitAbilityModifiers where UnitAbilityType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetUnitAbilityType());
    if (modifiers.size() > 0) {
        auto object = MakeObject(unit, ability);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
            std::stringstream message;
            message << "Unit Ability Earned - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e4450
void GameEventHandler::OnUnitAbilityRevoked_DetachGameEffects(const GameCore::Unit::Instance* unit, GameCore::UnitAbilityTypes ability) {
    if (!unit || ability == GameCore::UnitAbilityTypes(-1)) return;

    auto& system = m_GameEffects.GetModifierSystem();
    auto object = MakeObject(unit, ability);
    if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
        std::stringstream message;
        message << "Unit Ability Revoked - Detaching modifiers from <" << object->ToString() << ">.";
        Logging::LogMessage(message.str());
    }
    system.ObjectDestroyed(object);
}

// Linux XP2 RVA 0x23e4650
void GameEventHandler::OnUnitPromotionEarned_AttachGameEffects(const GameCore::Unit::Instance* unit, GameCore::UnitPromotionTypes promotion) {
    if (!unit || promotion == GameCore::UnitPromotionTypes(-1)) return;
    const auto* definition = GameCore::Definitions::GetUnitPromotionDefinitions().At(static_cast<unsigned>(promotion));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from UnitPromotionModifiers where UnitPromotionType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetUnitPromotionType());
    if (modifiers.size() > 0) {
        auto object = MakeObject(unit, promotion);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
            std::stringstream message;
            message << "Unit Promotion Earned - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e4920
void GameEventHandler::OnUnitPromotionRevoked_DetachGameEffects(const GameCore::Unit::Instance* unit, GameCore::UnitPromotionTypes promotion) {
    if (!unit || promotion == GameCore::UnitPromotionTypes(-1)) return;

    auto& system = m_GameEffects.GetModifierSystem();
    auto object = MakeObject(unit, promotion);
    if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
        std::stringstream message;
        message << "Unit Promotion Revoked - Detaching modifiers from <" << object->ToString() << ">.";
        Logging::LogMessage(message.str());
    }
    system.ObjectDestroyed(object);
}

// Linux XP2 RVA 0x23e0e20
void GameEventHandler::OnProjectCompleted_AttachGameEffects(GameCore::City::Instance* city, GameCore::ProjectTypes project) {
    if (!city || project == GameCore::ProjectTypes(-1)) return;
    const auto* definition = GameCore::Definitions::GetProjectDefinitions().At(static_cast<unsigned>(project));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from ProjectCompletionModifiers where ProjectType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetProjectType());
    if (modifiers.size() > 0) {
        auto object = MakeObject(city);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal && modifiers.size() > 0) {
            std::stringstream message;
            message << "Project Completed - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e13b0
void GameEventHandler::OnImprovementConstructed_AttachGameEffects(const GameEffects::ImprovementReference& improvement) {
    const auto type = improvement.eImprovement;
    if (type == GameCore::ImprovementTypes(-1) || improvement.PlotIndex == -1) return;
    const auto* definition = GameCore::Definitions::GetImprovementDefinitions().At(static_cast<unsigned>(type));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from ImprovementModifiers where ImprovementType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetImprovementType());
    if (modifiers.size() > 0) {
        auto object = MakeObject(improvement);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal && modifiers.size() > 0) {
            std::stringstream message;
            message << "Improvement Constructed - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e1670
void GameEventHandler::OnImprovementDestroyed_DetachGameEffects(GameCore::Map::Plot::Instance* pkPlot, GameCore::PlayerTypes ePreviousOwner, GameCore::ImprovementTypes eImprovement, bool) {
    const ImprovementReference improvement(pkPlot, eImprovement, ePreviousOwner);
    if (improvement.PlotIndex == -1 || improvement.eImprovement == GameCore::ImprovementTypes(-1)) return;

    auto object = MakeObject(improvement);
    auto& system = m_GameEffects.GetModifierSystem();
    if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
        std::stringstream message;
        message << "Improvement Destroyed - Detaching modifiers from <" << object->ToString() << ">.";
        Logging::LogMessage(message.str());
    }
    system.ObjectDestroyed(object);
}

// Linux XP2 RVA 0x23e1890
void GameEventHandler::OnImprovementPillaged_DetatchGameEffects(GameCore::Map::Plot::Instance* pkPlot, GameCore::ImprovementTypes eImprovement) {
    const ImprovementReference improvement(pkPlot, eImprovement);
    if (improvement.PlotIndex == -1 || improvement.eImprovement == GameCore::ImprovementTypes(-1)) return;

    auto object = MakeObject(improvement);
    auto& system = m_GameEffects.GetModifierSystem();
    if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
        std::stringstream message;
        message << "Improvement Pillaged - Detaching modifiers from <" << object->ToString() << ">.";
        Logging::LogMessage(message.str());
    }
    system.ClearModifiers(object);
}

// Linux XP2 RVA 0x23e1ab0
void GameEventHandler::OnImprovementRepaired_AttachGameEffects(GameCore::Map::Plot::Instance* pkPlot, GameCore::ImprovementTypes eImprovement) {
    const ImprovementReference improvement(pkPlot, eImprovement);
    if (improvement.PlotIndex == -1 || improvement.eImprovement == GameCore::ImprovementTypes(-1)) return;
    const auto* definition = GameCore::Definitions::GetImprovementDefinitions().At(static_cast<unsigned>(eImprovement));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from ImprovementModifiers where ImprovementType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetImprovementType());
    if (modifiers.size() > 0) {
        auto object = MakeObject(improvement);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal && modifiers.size() > 0) {
            std::stringstream message;
            message << "Improvement Repaired - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e2080
void GameEventHandler::OnDistrictConstructed_AttachGameEffects(const GameEffects::DistrictReference& district, bool) {
    const auto* definition = GameCore::Definitions::GetDistrictDefinitions().Find(static_cast<unsigned>(district->GetType()));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from DistrictModifiers where DistrictType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetDistrictType());
    if (modifiers.size() > 0) {
        auto object = MakeObject(district);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal && modifiers.size() > 0) {
            std::stringstream message;
            message << "District Constructed - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e25e0
void GameEventHandler::OnDistrictPillaged_DetachGameEffects(const GameEffects::DistrictReference& district) {
    if (!district) return;

    auto object = MakeObject(district);
    auto& system = m_GameEffects.GetModifierSystem();
    if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
        std::stringstream message;
        message << "District Pillaged - Detaching modifiers from <" << object->ToString() << ">.";
        Logging::LogMessage(message.str());
    }
    system.ClearModifiers(object);
}

// Linux XP2 RVA 0x23e27d0
void GameEventHandler::OnDistrictRepaired_AttachGameEffects(const GameEffects::DistrictReference& district) {
    const auto* definition = GameCore::Definitions::GetDistrictDefinitions().Find(static_cast<unsigned>(district->GetType()));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from DistrictModifiers where DistrictType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetDistrictType());
    if (modifiers.size() > 0) {
        auto object = MakeObject(district);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal && modifiers.size() > 0) {
            std::stringstream message;
            message << "District Repaired - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e3490
void GameEventHandler::OnGameStarted_AttachGameEffects() {
    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from GameModifiers ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query);
    if (modifiers.size() > 0) {
        auto object = MakeGameObject(GameSubType::Base, 0);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
            std::stringstream message;
            message << "Game Started - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e4b20
void GameEventHandler::OnUnitGoodyHutTriggered_AttachGameEffects(const GameEffects::UnitGoodyHutReference& goodyHut) {
    if (!goodyHut.Unit || goodyHut.eGoodyHut == GameCore::GoodyHutTypes(-1)) return;
    const auto* definition = GameCore::Definitions::GetGoodyHutSubTypeDefinitions().At(static_cast<unsigned>(goodyHut.eGoodyHut));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from GoodyHutSubTypes where SubTypeGoodyHut = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetSubTypeGoodyHut());
    if (modifiers.size() > 0) {
        auto object = MakeObject(goodyHut.Unit);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
            std::stringstream message;
            message << "Goody Hut Triggered - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e68c0
void GameEventHandler::OnAllianceEnded_DetachGameEffects(const GameEffects::AllianceReference& alliance) {
    const auto& [first, second, type] = alliance;
    if (second == GameCore::PlayerTypes::NO_PLAYER || first == GameCore::PlayerTypes::NO_PLAYER
        || type == GameCore::AllianceTypes(-1)) return;

    auto object = MakeObject(alliance);
    auto& system = m_GameEffects.GetModifierSystem();
    if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
        std::stringstream message;
        message << "Alliance ended - Detaching modifiers from <" << object << ">.";
        Logging::LogMessage(message.str());
    }
    system.ObjectDestroyed(object);
}

// Linux XP2 RVA 0x23e6b20
void GameEventHandler::OnCommemorationBegun_AttachGameEffects(GameCore::CommemorationTypes commemorationType, GameCore::PlayerTypes player) {
    if (commemorationType == GameCore::CommemorationTypes(-1) || player == GameCore::PlayerTypes::NO_PLAYER) return;
    const auto* definition = GameCore::Definitions::GetCommemorationTypeDefinitions().Find(static_cast<unsigned>(commemorationType));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from CommemorationModifiers where CommemorationType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetCommemorationType());
    if (modifiers.size() > 0) {
        auto& owner = GameCore::Context::Globals::GetPlayer(player);
        auto object = MakeObject(&owner, commemorationType);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
            std::stringstream message;
            message << "Commemoration Begun - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e6df0
void GameEventHandler::OnCommemorationEnded_DetachGameEffects(GameCore::CommemorationTypes commemorationType, GameCore::PlayerTypes player) {
    if (commemorationType == GameCore::CommemorationTypes(-1) || player == GameCore::PlayerTypes::NO_PLAYER) return;

    auto& system = m_GameEffects.GetModifierSystem();
    auto object = MakeObject(&GameCore::Context::Globals::GetPlayer(player), commemorationType);
    if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
        std::stringstream message;
        message << "Commemoration Ended - Detaching modifiers from <" << object->ToString() << ">.";
        Logging::LogMessage(message.str());
    }
    system.ObjectDestroyed(object);
}

// Linux XP2 RVA 0x23e6ff0
void GameEventHandler::OnPrideMomentComplimented_AttachGameEffects(int momentID, GameCore::MomentTypes momentType, GameCore::PlayerTypes player, GameCore::PlayerTypes recipient) {
    if (momentID == -1 || momentType == GameCore::MomentTypes(-1)
        || player == GameCore::PlayerTypes::NO_PLAYER || recipient == GameCore::PlayerTypes::NO_PLAYER) return;
    const auto* definition = GameCore::Definitions::GetMomentDefinitions().Find(static_cast<unsigned>(momentType));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from ComplimentModifiers where CommemorationType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetCommemorationType());
    if (modifiers.size() > 0) {
        auto& owner = GameCore::Context::Globals::GetPlayer(player);
        auto object = MakeObject(&owner);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
            std::stringstream message;
            message << "Pride Moment Complimented - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

} // namespace GameEffects
