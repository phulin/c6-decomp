#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Reporting/Notification/Decisions.hpp"
#include "GameCore/Reporting/Notification/DiplomacySession.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Simulation/Components/Game.hpp"
#include "Simulation/NotificationPools.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "Simulation/PlayerDecisions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Reporting/Notification.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Reporting/Notification/DecisionExpiry.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/Player/Culture/Policies.hpp"

#include <algorithm>
#include <bit>
#include <ranges>
#include <stdexcept>
#include <utility>

namespace Simulation {

// Linux XP2 RVA 0x2b5c0d0
void GetUnitCounts(std::span<const UnitDecision> units, bool human, UnitCounts& counts) {
    for (const auto& unit : units) {
        ++counts.total;
        if ((!human && unit.processed_turn) || unit.delayed_death) {
            continue;
        }
        if (unit.needs_attention) {
            ++counts.attention;
        }
        if (!unit.can_move || unit.can_cycle_past) {
            continue;
        }
        ++counts.movable;
        if (!unit.ready_to_move || (unit.automated && unit.ai_type != -1) ||
            (unit.formation_moved && !unit.needs_attention)) {
            ++counts.excluded;
        }
    }
}

// Linux XP2 RVA 0x2d2aa20
UnitCounts PlayerDecisions::CommandUnitCounts() const {
    UnitCounts counts;
    if (player != -1 && human) {
        if (unit_start) unit_start->GetUnitCounts(human, counts);
        else GetUnitCounts(units, human, counts);
    }
    return counts;
}

std::int32_t PlayerDecisions::CommandUnitCount() const {
    const auto counts = CommandUnitCounts();
    return std::bit_cast<std::int32_t>(counts.movable - counts.excluded);
}

// Linux XP2 RVA 0x1fcd080
std::uint32_t PlayerDecisions::CityCount() const {
    return static_cast<std::uint32_t>(cities.size());
}

}

namespace GameCore::Reporting::Notification {

Manager::Manager() { Initialize(); }

void Manager::Initialize() { Initialize(true); }

// Linux XP2 RVA 0x2d2ef40
bool Manager::IsInitialized() const { return initialized; }

// Linux XP2 RVA 0x2cd1450
void Instance::SetMessage(const std::string& value) {
    message = value;
}

// Linux XP2 RVA 0x2cd1460
void Instance::SetSummary(const std::string& value) {
    summary = value;
}

// Linux XP2 RVA 0x2d28fe0
void Instance::SetLocation(Simulation::PlotCoord value) {
    location = value;
}

// Linux XP2 RVA 0x2d2dd10
void Instance::InitializeText(const Simulation::AutoDecision* definition) {
    if (!definition || static_cast<std::uint32_t>(definition->kind) != type) return;
    if (definition->message) message = definition->message->c_str();
    if (definition->summary) summary = definition->summary->c_str();
}

// Linux XP2 RVA 0x2d2ef80
PlayerNotifications Manager::CreatePlayerNotification() {
    return {.records = {}, .owner = 0};
}

// Linux XP2 RVA 0x2d2f1f0
GameCore::Player::ComponentID Manager::Send(Simulation::DecisionType type, std::uint32_t,
                                             std::span<const Simulation::AutoDecision> definitions,
                                             const Simulation::PlayerDecisions& player, const Simulation::NotificationUpdate& update,
                                             Simulation::NotificationEffects& effects) {
    const auto definition = std::ranges::find(definitions, type, &Simulation::AutoDecision::kind);
    if (definition == definitions.end() || !AcceptsNotifications(update)) return {-1, 0, UINT32_MAX};
    const Simulation::PlayerDecisions detached{};
    auto record = update.create ? update.create(*definition, detached)
                                : Create(*definition, detached, update, {.automatic = false});
    const bool known = record && std::ranges::find(definitions, static_cast<Simulation::DecisionType>(record->type),
                                                   &Simulation::AutoDecision::kind) != definitions.end();
    return Send(std::move(record), known, player, update, effects);
}

// Linux XP2 RVA 0x2d2d6a0
Instance Instance::Construct(std::uint32_t type) {
    return Instance{.type = type, .count = -1};
}

// Linux XP2 RVA 0x2d2e5b0
Instance Instance::Create(const std::shared_ptr<PoolType>& pool,
                                  const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
                                  bool base, const Simulation::NotificationRequest& request) {
    if (!pool) throw std::invalid_argument("notification creation requires a pool");
    const auto hash = static_cast<std::uint32_t>(definition.kind);
    auto record = pool->available.empty() ? Construct(hash) : std::move(pool->available.back());
    if (!pool->available.empty()) pool->available.pop_back();
    record.Initialize(hash, player, request.automatic, &definition, request.parameters, request.map);
    record.base_only = base;
    if (!base) record.InitializeDecision(definition.kind, player);
    record.pool = pool;
    return record;
}

// Linux XP2 RVA 0x2d2de30
void Instance::Release() {
    // The caller destroys or unlinks this occurrence after release.
    if (pool) {
        auto destination = std::move(pool);
        destination->available.push_back(std::move(*this));
    }
}

// Linux XP2 RVA 0x2d2d640
std::uint32_t Instance::GetSeverityTypeFromHash(std::uint32_t hash) {
    switch (hash) {
    case 0xfbd0c5d4: return 0;
    case 0x28f649bb: return 1;
    case 0x386ff61e: return 2;
    case 0xba9f3062: return 3;
    case 0x6e897878: return 4;
    default: return hash < 5 ? hash : UINT32_MAX;
    }
}

// Linux XP2 RVA 0x2d2d7e0
void Instance::Initialize(std::uint32_t hash, const Simulation::PlayerDecisions& player, bool is_automatic,
                              const Simulation::AutoDecision* definition, const Simulation::NotificationParameters& parameters,
                              const GameCore::Map::IInstance* map) {
    const auto previous_id = GetID();
    auto previous_target = promotion ? promotion->GetTarget() : target;
    previous_target.Reset();
    *this = Instance{.type = hash, .id = previous_id.id, .owner = previous_id.owner,
                         .component_type = previous_id.type, .automatic = is_automatic};
    target = previous_target;
    if (const auto* pair = std::get_if<Simulation::NotificationParameters::Coordinates>(&parameters.location)) {
        const Simulation::PlotCoord plot{pair->x.value_or(-9999), pair->y.value_or(-9999)};
        if (plot.IsValid()) location = plot;
    } else if (const auto* plot = std::get_if<Simulation::PlotCoord>(&parameters.location)) {
        location = *plot;
    } else if (const auto* index = std::get_if<std::int32_t>(&parameters.location)) {
        if (!map) throw std::invalid_argument("notification plot index requires a map");
        location = map->GetPlotXY(*index);
    }
    if (parameters.target) {
        target.SetPlayer(parameters.target->GetPlayer());
        target.SetType(parameters.target->GetType());
        target.SetID(parameters.target->GetID());
    }
    if (player.player != -1) SetPlayerID(player.player);
    if (definition) {
        const auto level = GetSeverityTypeFromHash(definition->severity);
        if (level != UINT32_MAX) severity = level;
        group = definition->group;
        auto_activate = definition->auto_activate;
        force_offline_activation = definition->force_offline_activation;
        expire_delta = definition->expires_this_turn ? 1 : definition->expires_next_turn ? 2 : 0;
    }
    if (!is_automatic) InitializeText(definition);
    if (parameters.message) message = parameters.message->c_str();
    if (parameters.summary) summary = parameters.summary->c_str();
    integers = parameters.integers;
    bypass_severity = parameters.bypass_severity.value_or(false);
    auto_activate = parameters.auto_activate.value_or(parameters.bypass_severity.value_or(auto_activate));
    if (parameters.group) group = *parameters.group;
    if (parameters.severity) {
        const auto level = GetSeverityTypeFromHash(*parameters.severity);
        if (level != UINT32_MAX) severity = level;
    }
    check_expiry_on_add = parameters.check_expiry_on_add;
    if (parameters.expire_delta && *parameters.expire_delta > 0) expire_delta = *parameters.expire_delta;
    if (parameters.expires_this_turn) expire_delta = 1;
    if (parameters.expires_next_turn) expire_delta = 2;
    can_user_dismiss = parameters.can_user_dismiss;
    if (player.player != -1 && expire_delta > 0 && player.previously_active_this_turn)
        expire_delta = std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(expire_delta) + 1);
    allow_duplicates = parameters.allow_duplicates;
    duplicate_key = parameters.duplicate_key;
    defeated_player = parameters.defeated_player;
    request_defeat_session = parameters.request_defeat_session;
}

// Linux XP2 RVA 0x2d2e3e0
void Instance::SetID(std::int32_t player, std::uint32_t number) {
    SetPlayerID(player);
    id = number;
}

// Linux XP2 RVA 0x2913620
bool DiplomacySession::IsStatementTypeInGroup(std::uint32_t type, std::uint32_t group) {
    const auto matches = [type](std::initializer_list<std::uint32_t> members) {
        return std::ranges::find(members, type) != members.end();
    };
    switch (group) {
    case 0x054a5044:
        return matches({0x88f8e160, 0x919f99e7, 0x91baad6d, 0xc7cc3e5a, 0xd2ac55d6, 0xe23efec9,
                        0xe9c1ba7a, 0xeabd49ad, 0xf497b34e, 0xf74ee9fe, 0xfa030935, 0x05a47df8,
                        0x0701fca9, 0x07ad627c, 0x1751f19f, 0x1a57f59d, 0x1b1a5925, 0x33b505c6,
                        0x36f85323, 0x42922e43, 0x64022fc2, 0x7086c9f7, 0x750c7f21});
    case 0x01be2108: return matches({0x07ad627c, 0x19a71b70});
    case 0x2a94d35d:
        return matches({0x84e9dc8a, 0xc0b4a8bf, 0xcb570780, 0x0f46727f, 0x134ca13e,
                        0x19a71b70, 0x2b27c6b5, 0x3ab7164c, 0x4e5674c5});
    case 0x80f49d23:
        return matches({0x8e012493, 0x95fde458, 0x9ba93cc2, 0xbdc2fdab, 0xfd477c47,
                        0x20592d83, 0x379ac48b, 0x7e1dc89c});
    case 0x8aafc584: return matches({0x9ba93cc2, 0xfd477c47, 0x20592d83, 0x3bde59e3, 0x7e1dc89c});
    default: return false;
    }
}

// Linux XP2 RVA 0x2d2bda0
std::uint32_t DiplomacySession::GetStatementType() const {
    for (const auto& [key, value] : fields) {
        if (key != 0xbaef29be) continue;
        if (const auto* hash = std::get_if<std::uint32_t>(&value)) return *hash;
        if (const auto* id = std::get_if<std::int32_t>(&value)) return static_cast<std::uint32_t>(*id);
        if (const auto* flag = std::get_if<bool>(&value)) return *flag;
        throw std::invalid_argument("non-scalar diplomacy statement type");
    }
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2d2bb30
void DiplomacySession::Initialize(Instance& record) const {
    record.type = 0xe661da67;
    record.can_user_dismiss = record.check_expiry_on_add = false;
    record.expire_delta = record.blocking = 0;
    const auto other = Simulation::Diplomacy::NoticeOtherPlayer(fields, record.owner);
    record.target = {static_cast<std::int16_t>(other), 0x12, 0};
    record.diplomacy = this;
    notice.expired = false;
}

// Linux XP2 RVA 0x2aa9300
void DiplomacySession::RemoveOlderPendingNotificationsForAction(
    std::uint32_t action, std::int32_t from, std::int32_t to, GameCore::Player::ComponentID except) const {
    const auto excluded = [except](std::int32_t player) -> std::optional<std::uint32_t> {
        if (except.owner == player && except.type == 0x26) return except.id;
        return {};
    };
    game.RemoveDirectionalNotification(action, from, to, excluded(from));
    game.RemoveDirectionalNotification(action, to, from, excluded(to));
}

// Linux XP2 RVA 0x2c75900
void DiplomacySession::OnNotificationAdded(const Instance* record) const {
    if (!record) return;
    const auto statement = Simulation::Diplomacy::CreateNoticeStatement(fields, game.war_types);
    // Both MakeDeal and its MakeDemand subclass return the same action hash.
    if (!statement || !Simulation::DealMessages::IsDeal(statement->type)) return;
    const auto from = statement->from, to = statement->to;
    game.RemovePendingDeal(from, to);
    if (game.players.contains(from)) {
        RemoveOlderPendingNotificationsForAction(0x00eb1858, from, to, record->GetID());
        RemoveOlderPendingNotificationsForAction(0x03d12c08, from, to, record->GetID());
    }
}

// Linux XP2 RVA 0x2d2c180
// Linux XP2 RVA 0x2d2e4b0
void Instance::OnAdd() {
    if (diplomacy) diplomacy->OnNotificationAdded(this);
}

// Linux XP2 RVA 0x2d2bf40
void DiplomacySession::ExpireIfSupersededBy(const Instance& self, const Instance& incoming) const {
    if (incoming.type != 0xe661da67 || !incoming.diplomacy) return;
    const auto& other = *incoming.diplomacy;
    const auto statement = other.GetStatementType();
    if (Simulation::Diplomacy::NoticeSender(other.fields) != Simulation::Diplomacy::NoticeSender(fields)) return;
    if (IsStatementTypeInGroup(statement, 0x054a5044) &&
        IsStatementTypeInGroup(GetStatementType(), 0x054a5044) && self.added_turn >= incoming.added_turn)
        return;
    notice.expired = true;
}

// Linux XP2 RVA 0x2d2e4c0
void Instance::ExpireIfSupersededBy(const Instance& incoming) {
    if (diplomacy) diplomacy->ExpireIfSupersededBy(*this, incoming);
}

// Linux XP2 RVA 0x291b100
bool DiplomacySession::HasDealItems(const GameCore::Diplomacy::Statement::Instance& statement) {
    return !statement.terms.empty();
}

// Linux XP2 RVA 0x2d2be40
bool DiplomacySession::IsNeeded() const {
    const auto statement = Simulation::Diplomacy::CreateNoticeStatement(fields, game.war_types);
    return !statement || !Simulation::DealMessages::IsDeal(statement->type) || HasDealItems(*statement);
}

// Linux XP2 RVA 0x2d2bbc0
bool DiplomacySession::IsExpired(const Instance& record) const {
    if (notice.expired) return true;
    const auto statement = GetStatementType();
    const auto from = Simulation::Diplomacy::NoticeSender(fields), to = Simulation::Diplomacy::NoticeRecipient(fields);
    const auto alive = [&](std::int32_t id) {
        const auto it = game.players.find(id);
        return it != game.players.end() && it->second.alive;
    };
    if (!alive(from) && (!alive(to) || statement != 0x07ad627c)) return true;
    if (const auto war = war_changed_turn(from, to)) {
        if (record.added_turn < *war || (record.added_turn == *war &&
            !IsStatementTypeInGroup(statement, 0x054a5044))) return true;
    }
    if (statement != Simulation::DealMessages::make_deal) return notice.expired;
    const auto proposal = Simulation::Diplomacy::CreateNoticeStatement(fields, game.war_types);
    if (!proposal || !HasDealItems(*proposal)) return notice.expired;
    GameCore::Diplomacy::Deal::Instance deal{deals};
    Simulation::DealMessages::FromVariants(deal, proposal->terms);
    record.GetLock();
    const auto valid = deal.IsValid();
    record.ReleaseLock();
    return valid != 1 || notice.expired;
}

// Linux XP2 RVA 0x2d2dd80
void Instance::Activate(std::int32_t player, bool flag, Simulation::NotificationEffects& effects) {
    if (diplomacy) {
        if (!diplomacy->IsExpired(*this))
            Simulation::Diplomacy::ActivateNotice(diplomacy->notice, diplomacy->fields, diplomacy->game,
                                       diplomacy->queue, diplomacy->paused);
        return;
    }
    if (!base_only && type == static_cast<std::uint32_t>(Simulation::DecisionType::PlayerDefeated))
        return ActivateDefeat(player, effects);
    activated = true;
    effects.Activated(player, *this, flag);
}

// Linux XP2 RVA 0x2d2e450
void Instance::Dismiss(std::int32_t player, Simulation::NotificationEffects& effects) {
    dismissed = true;
    effects.Dismissed(player, *this);
}

} // namespace GameCore::Reporting::Notification

namespace Simulation {

// Linux XP2 RVA 0x2a59e30
std::uint32_t PlayerDecisions::GetFirstRangedAttackCityID() const {
    for (const auto& city : cities) {
        const auto* manager = city.center_commands;
        if (!manager) continue;
        if (!command_definitions) throw std::invalid_argument("missing city command definitions");
        CityCommandRequests::Request request;
        if (manager->handlers.MakeRequest(CityCommand::range_attack, {{}, *command_definitions}, request) &&
            manager->CanStart(request.Decode(nullptr), false, nullptr)) return city.id;
    }
    return UINT32_MAX;
}

}

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x2d2a4d0
void CityRangeAttack::Initialize(Instance& record) {
    record.type = static_cast<std::uint32_t>(Simulation::DecisionType::CityRangeAttack);
    record.can_user_dismiss = true;
    record.check_expiry_on_add = true;
    record.expire_delta = record.count = record.blocking = 0;
}

// Linux XP2 RVA 0x2d2a540
bool CityRangeAttack::IsExpired(const Simulation::PlayerDecisions& player) {
    return player.player == -1 || player.GetFirstRangedAttackCityID() == UINT32_MAX;
}

// Linux XP2 RVA 0x2d2a570
bool CityRangeAttack::IsValidForPhase(const Simulation::PlayerDecisions& player) {
    return player.strategic_commands;
}

} // namespace GameCore::Reporting::Notification

namespace Simulation {

// Linux XP2 RVA 0x2b2bf50
bool PlayerDecisions::GetStartingGovernmentNotification() const {
    if (!has_era || !has_start_era) return false;
    const auto elapsed = static_cast<std::uint32_t>(turn) - static_cast<std::uint32_t>(start_turn);
    return std::bit_cast<std::int32_t>(elapsed) <= 1 && human &&
           std::ranges::any_of(starting_government_changes, [](bool change) { return change; });
}

}

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x2d2b540
void ConsiderGovernmentChange::Initialize(Instance& record) {
    record.type = static_cast<std::uint32_t>(Simulation::DecisionType::ConsiderGovernmentChange);
    record.can_user_dismiss = false;
    record.check_expiry_on_add = true;
    record.expire_delta = 0;
    record.blocking = 0x57bcfe42;
}

// Linux XP2 RVA 0x2d2b570
bool ConsiderGovernmentChange::IsExpired(const Simulation::PlayerDecisions& player) {
    const bool starting = player.GetStartingGovernmentNotification();
    if (!player.CityCount()) return true;
    if (!player.policies) throw std::invalid_argument("missing government decision state");
    const auto& [state, context] = *player.policies;
    if (!context.player.CivicCompletedThisTurn()) return true;
    const bool unlocked = state.CivicUnlocksGovernment(context.rules, context.player.GetCivicCompletedThisTurn());
    return !(starting || unlocked) || context.player.GovernmentChangeConsidered();
}

// Linux XP2 RVA 0x2d2b5f0
bool ConsiderGovernmentChange::IsValidForPhase(const Simulation::PlayerDecisions& player) {
    return player.strategic_commands;
}

// Linux XP2 RVA 0x2d2c910
void FillCivicSlot::Initialize(Instance& record) {
    record.type = static_cast<std::uint32_t>(Simulation::DecisionType::FillCivicSlot);
    record.can_user_dismiss = false;
    record.check_expiry_on_add = true;
    record.expire_delta = 0;
    record.blocking = std::bit_cast<std::int32_t>(0xa0064eeau);
}

// Linux XP2 RVA 0x2d2c940
bool FillCivicSlot::IsExpired(const Simulation::PlayerDecisions& player) {
    if (!player.policies) throw std::invalid_argument("FillCivicSlot needs the owner's policy state");
    const auto& [state, context] = *player.policies;
    const bool no_cities = context.rules.PolicyRequireCities() && player.CityCount() == 0;
    if (GameCore::Player::Culture::IsInAnarchy(state) || no_cities) return true;

    bool needs_cards = state.GetNumPolicySlotsOpen() > 0;
    if (context.rules.GovernmentAllowEmptyPolicySlots()) {
        needs_cards = state.GetNumPolicySlotsOpen() == state.GetNumPolicySlots();
    }
    return !state.CanFillAllPolicySlots(context) || !needs_cards;
}

// Linux XP2 RVA 0x2d2c9e0
bool FillCivicSlot::IsValidForPhase(const Simulation::PlayerDecisions& player) {
    return player.strategic_commands;
}

// Linux XP2 RVA 0x2d297a0
// Linux XP2 RVA 0x2d297c0
// Linux XP2 RVA 0x2d29980
// Linux XP2 RVA 0x2d299a0
// Linux XP2 RVA 0x2d2a2d0
// Linux XP2 RVA 0x2d2a2f0
// Linux XP2 RVA 0x2d2a9c0
// Linux XP2 RVA 0x2d2a9e0
// Linux XP2 RVA 0x2d2b730
// Linux XP2 RVA 0x2d28e30
// Linux XP2 RVA 0x2d293c0
// Linux XP2 RVA 0x2d29600
// Linux XP2 RVA 0x2d29c10
// Linux XP2 RVA 0x2d29da0
// Linux XP2 RVA 0x2d29f40
// Linux XP2 RVA 0x2d2a0f0
// Linux XP2 RVA 0x2d2a830
// Linux XP2 RVA 0x2d2ac10
// Linux XP2 RVA 0x2d2ae20
// Linux XP2 RVA 0x2d2afd0
// Linux XP2 RVA 0x2d2b0d0
// Linux XP2 RVA 0x2d2b320
// Linux XP2 RVA 0x2d2ccf0
// Linux XP2 RVA 0x2d2ceb0
// Linux XP2 RVA 0x2d2d070
// Linux XP2 RVA 0x2d2d220
// Linux XP2 RVA 0x2d2d3e0
// Linux XP2 RVA 0x2d313f0
// Linux XP2 RVA 0x2d31800
void Instance::InitializeDecision(Simulation::DecisionType kind, const Simulation::PlayerDecisions& player) {
    switch (kind) {
    case Simulation::DecisionType::ForeignCityBecameFreeCity:
        // This class inherits the base initializer unchanged.
        type = static_cast<std::uint32_t>(kind);
        return;
    case Simulation::DecisionType::PromoteUnit:
        promotion.emplace();
        promotion->target = target;
        promotion->units.reserve(8);
        [[fallthrough]];
    case Simulation::DecisionType::PlayerDefeated:
        type = static_cast<std::uint32_t>(kind);
        can_user_dismiss = true;
        check_expiry_on_add = false;
        expire_delta = blocking = 0;
        return;
    case Simulation::DecisionType::AcknowledgeEmergency:
        blocking = std::bit_cast<std::int32_t>(0x7014723au);
        break;
    case Simulation::DecisionType::ChooseArtifactPlayer:
        blocking = std::bit_cast<std::int32_t>(0xf1ff2b17u);
        break;
    case Simulation::DecisionType::ChooseBelief:
        blocking = std::bit_cast<std::int32_t>(0x09bf97d5u);
        break;
    case Simulation::DecisionType::ChooseDragnetPriority:
        blocking = std::bit_cast<std::int32_t>(0x7a1a0383u);
        break;
    case Simulation::DecisionType::ChooseEscapeRoute:
        blocking = std::bit_cast<std::int32_t>(0x52971241u);
        break;
    case Simulation::DecisionType::ChoosePantheon:
        blocking = std::bit_cast<std::int32_t>(0x9be487a6u);
        break;
    case Simulation::DecisionType::ChooseReligion:
        blocking = std::bit_cast<std::int32_t>(0xa94fbfc2u);
        break;
    case Simulation::DecisionType::ClaimGreatPerson:
        blocking = std::bit_cast<std::int32_t>(0xc44c30aeu);
        break;
    case Simulation::DecisionType::CommemorationAvailable:
        blocking = std::bit_cast<std::int32_t>(0x31782ea7u);
        break;
    case Simulation::DecisionType::CongressInSession:
        blocking = std::bit_cast<std::int32_t>(0xb8251565u);
        break;
    case Simulation::DecisionType::CongressResults:
        blocking = std::bit_cast<std::int32_t>(0xf7c224a5u);
        break;
    case Simulation::DecisionType::ConsiderCongress:
        blocking = std::bit_cast<std::int32_t>(0x672ed501u);
        break;
    case Simulation::DecisionType::ConsiderDisloyalCity:
        blocking = std::bit_cast<std::int32_t>(0xdb118dc0u);
        break;
    case Simulation::DecisionType::GiveInfluenceToken:
        blocking = std::bit_cast<std::int32_t>(0xf7228303u);
        break;
    case Simulation::DecisionType::GovernorAppointment:
        blocking = std::bit_cast<std::int32_t>(0x37acd856u);
        break;
    case Simulation::DecisionType::GovernorIdleNotification:
        blocking = std::bit_cast<std::int32_t>(0x2e8dba23u);
        break;
    case Simulation::DecisionType::GovernorOpportunity:
        blocking = std::bit_cast<std::int32_t>(0x4a1de3c5u);
        break;
    case Simulation::DecisionType::GovernorPromotionNotification:
        blocking = std::bit_cast<std::int32_t>(0x764af0dcu);
        break;
    case Simulation::DecisionType::CityRangeAttack:
        return CityRangeAttack::Initialize(*this);
    case Simulation::DecisionType::ConsiderGovernmentChange:
        return ConsiderGovernmentChange::Initialize(*this);
    case Simulation::DecisionType::FillCivicSlot:
        return FillCivicSlot::Initialize(*this);
    case Simulation::DecisionType::ConsiderRazeCity:
        blocking = std::bit_cast<std::int32_t>(0xf510ddc3u);
        break;
    case Simulation::DecisionType::ChooseCityProduction:
        blocking = std::bit_cast<std::int32_t>(0xe162694fu);
        break;
    case Simulation::DecisionType::ChooseCivic:
        blocking = std::bit_cast<std::int32_t>(0x86bfebd1u);
        break;
    case Simulation::DecisionType::ChooseTech:
        blocking = std::bit_cast<std::int32_t>(0xeef11bf9u);
        break;
    case Simulation::DecisionType::CommandUnits:
        count = player.CommandUnitCount();
        blocking = 0x0169297f;
        break;
    default:
        throw std::invalid_argument("unsupported decision type");
    }
    type = static_cast<std::uint32_t>(kind);
    can_user_dismiss = kind == Simulation::DecisionType::ConsiderCongress || kind == Simulation::DecisionType::GovernorIdleNotification;
    check_expiry_on_add = true;
    if (kind != Simulation::DecisionType::CongressResults) expire_delta = 0;
}

// Linux XP2 RVA 0x2d2e4d0
std::int32_t Instance::GetLock() const {
    locks = std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(locks) + 1);
    return locks;
}

// Linux XP2 RVA 0x2d2e4e0
std::int32_t Instance::ReleaseLock() const {
    locks = locks > 1 ? locks - 1 : 0;
    return locks;
}

// Linux XP2 RVA 0x2d2e1f0
bool Instance::IsAutoActivate(bool network) const {
    return HasBeenActivated() || (!network && force_offline_activation) || auto_activate;
}

// Linux XP2 RVA 0x2d29800
// Linux XP2 RVA 0x2d299d0
// Linux XP2 RVA 0x2d2a320
// Linux XP2 RVA 0x2d2aab0
// Linux XP2 RVA 0x2d2b760
bool Instance::IsExpired(const Simulation::PlayerDecisions& player) const {
    if (diplomacy) return diplomacy->IsExpired(*this);
    switch (static_cast<Simulation::DecisionType>(base_only ? 0 : type)) {
    case Simulation::DecisionType::AcknowledgeEmergency:
        return Simulation::Decisions::AcknowledgeEmergencyExpired(player);
    case Simulation::DecisionType::ChooseArtifactPlayer:
        return Simulation::Decisions::ChooseArtifactPlayerExpired(player);
    case Simulation::DecisionType::ChooseBelief:
        return Simulation::Decisions::ChooseBeliefExpired(player);
    case Simulation::DecisionType::ChooseDragnetPriority:
        return Simulation::Decisions::ChooseDragnetPriorityExpired(player);
    case Simulation::DecisionType::ChooseEscapeRoute:
        return Simulation::Decisions::ChooseEscapeRouteExpired(player);
    case Simulation::DecisionType::ChoosePantheon:
        return Simulation::Decisions::ChoosePantheonExpired(player);
    case Simulation::DecisionType::ChooseReligion:
        return Simulation::Decisions::ChooseReligionExpired(player);
    case Simulation::DecisionType::ClaimGreatPerson:
        return Simulation::Decisions::ClaimGreatPersonExpired(player);
    case Simulation::DecisionType::CommemorationAvailable:
        if (!player.sources || !player.sources->eras) throw std::invalid_argument("missing eras");
        return CommemorationAvailable{player.player}.IsExpired(*player.sources->eras);
    case Simulation::DecisionType::CongressInSession:
        return Simulation::Decisions::CongressInSessionExpired(player);
    case Simulation::DecisionType::CongressResults:
        return Simulation::Decisions::CongressResultsExpired();
    case Simulation::DecisionType::ConsiderCongress:
        return Simulation::Decisions::ConsiderCongressExpired(player);
    case Simulation::DecisionType::ConsiderDisloyalCity:
        return Simulation::Decisions::ConsiderDisloyalCityExpired(player);
    case Simulation::DecisionType::ForeignCityBecameFreeCity:
        return Simulation::Decisions::ForeignCityBecameFreeCityExpired(*this, player);
    case Simulation::DecisionType::GiveInfluenceToken:
        return Simulation::Decisions::GiveInfluenceTokenExpired(player);
    case Simulation::DecisionType::GovernorAppointment:
        if (!player.human) return true;
        if (!player.sources || !player.sources->governors) throw std::invalid_argument("missing governors");
        return player.sources->governors->AppointmentExpired(player.human);
    case Simulation::DecisionType::GovernorIdleNotification:
        return Simulation::Decisions::GovernorIdleExpired(player);
    case Simulation::DecisionType::GovernorOpportunity:
        return Simulation::Decisions::GovernorOpportunityExpired(player);
    case Simulation::DecisionType::GovernorPromotionNotification:
        return Simulation::Decisions::GovernorPromotionExpired(player);
    case Simulation::DecisionType::PlayerDefeated:
        return Simulation::Decisions::PlayerDefeatedExpired(*this);
    case Simulation::DecisionType::PromoteUnit:
        return Simulation::Decisions::PromoteUnitExpired(promotion.value());
    case Simulation::DecisionType::CityRangeAttack:
        return CityRangeAttack::IsExpired(player);
    case Simulation::DecisionType::ConsiderGovernmentChange:
        return ConsiderGovernmentChange::IsExpired(player);
    case Simulation::DecisionType::FillCivicSlot:
        return FillCivicSlot::IsExpired(player);
    case Simulation::DecisionType::ConsiderRazeCity:
        return std::ranges::none_of(player.cities, [](const Simulation::CityDecision& city) {
            return city.just_conquered_from != -1;
        });
    case Simulation::DecisionType::ChooseCityProduction: {
        const auto city = std::ranges::find(player.cities, target.id, &Simulation::CityDecision::id);
        return city == player.cities.end() || city->delayed_death || !city->queue_empty;
    }
    case Simulation::DecisionType::ChooseCivic:
        return player.cities.empty() || !player.more_civics ||
               (player.progressing_civic != -1 && player.can_progress_current);
    case Simulation::DecisionType::ChooseTech:
        return player.cities.empty() || !player.human || !player.more_to_research ||
               (player.researching_tech != -1 && player.can_research_current);
    case Simulation::DecisionType::CommandUnits: {
        const auto current = player.CommandUnitCount();
        return current <= 0 || current != count;
    }
    default:
        return BaseExpired(player);
    }
}

// Linux XP2 RVA 0x2d2e250
// Linux XP2 RVA 0x2d2e2b0
bool Instance::BaseExpired(const Simulation::PlayerDecisions& player) const {
    // The native deadline wraps at 32 bits before the signed comparison.
    const auto deadline = static_cast<std::uint32_t>(added_turn) + static_cast<std::uint32_t>(expire_delta);
    return expire_delta > 0 && player.turn >= std::bit_cast<std::int32_t>(deadline);
}

// Linux XP2 RVA 0x2d29200
// Linux XP2 RVA 0x2d29870
// Linux XP2 RVA 0x2d29a40
// Linux XP2 RVA 0x2d2a3a0
// Linux XP2 RVA 0x2d2aae0
// Linux XP2 RVA 0x2d2be30
// Linux XP2 RVA 0x2d2b820
// Linux XP2 RVA 0x2d28ea0
// Linux XP2 RVA 0x2d294d0
// Linux XP2 RVA 0x2d29690
// Linux XP2 RVA 0x2d29c70
// Linux XP2 RVA 0x2d29e10
// Linux XP2 RVA 0x2d29fc0
// Linux XP2 RVA 0x2d2a1c0
// Linux XP2 RVA 0x2d2a8b0
// Linux XP2 RVA 0x2d2ae90
// Linux XP2 RVA 0x2d2b000
// Linux XP2 RVA 0x2d2b1e0
// Linux XP2 RVA 0x2d2b410
// Linux XP2 RVA 0x2d2cd80
// Linux XP2 RVA 0x2d2cf40
// Linux XP2 RVA 0x2d2d0f0
// Linux XP2 RVA 0x2d2d2b0
// Linux XP2 RVA 0x2d2d470
// Linux XP2 RVA 0x2d31430
// Linux XP2 RVA 0x2d318b0
bool Instance::IsValidForPhase(const Simulation::PlayerDecisions& player) const {
    if (diplomacy) return player.strategic_commands;
    switch (static_cast<Simulation::DecisionType>(base_only ? 0 : type)) {
    case Simulation::DecisionType::CityRangeAttack:
        return CityRangeAttack::IsValidForPhase(player);
    case Simulation::DecisionType::ConsiderGovernmentChange:
        return ConsiderGovernmentChange::IsValidForPhase(player);
    case Simulation::DecisionType::FillCivicSlot:
        return FillCivicSlot::IsValidForPhase(player);
    case Simulation::DecisionType::ChooseCityProduction:
    case Simulation::DecisionType::ChooseCivic:
    case Simulation::DecisionType::AcknowledgeEmergency:
    case Simulation::DecisionType::ChooseBelief:
    case Simulation::DecisionType::ChooseDragnetPriority:
    case Simulation::DecisionType::ChooseEscapeRoute:
    case Simulation::DecisionType::ChoosePantheon:
    case Simulation::DecisionType::ChooseReligion:
    case Simulation::DecisionType::ClaimGreatPerson:
    case Simulation::DecisionType::ConsiderCongress:
    case Simulation::DecisionType::GiveInfluenceToken:
    case Simulation::DecisionType::GovernorAppointment:
    case Simulation::DecisionType::GovernorIdleNotification:
    case Simulation::DecisionType::GovernorOpportunity:
    case Simulation::DecisionType::GovernorPromotionNotification:
    case Simulation::DecisionType::PlayerDefeated:
    case Simulation::DecisionType::ChooseTech:
        return player.strategic_commands;
    case Simulation::DecisionType::ConsiderRazeCity:
    case Simulation::DecisionType::ChooseArtifactPlayer:
    case Simulation::DecisionType::CommemorationAvailable:
    case Simulation::DecisionType::ConsiderDisloyalCity:
    case Simulation::DecisionType::PromoteUnit:
    case Simulation::DecisionType::CommandUnits:
        return player.tactical_commands;
    case Simulation::DecisionType::CongressInSession:
    case Simulation::DecisionType::CongressResults:
    case Simulation::DecisionType::ForeignCityBecameFreeCity:
    default:
        return true;
    }
}

// Linux XP2 RVA 0x2d2e290
// Linux XP2 RVA 0x2d2b600
// Linux XP2 RVA 0x2d2c9f0
bool Instance::IsNeeded(const Simulation::PlayerDecisions& player) const {
    if (diplomacy) return diplomacy->IsNeeded();
    return !check_expiry_on_add || !IsExpired(player);
}

// Linux XP2 RVA 0x2d2bf30
// Linux XP2 RVA 0x2d297f0
// Linux XP2 RVA 0x2d2aa70
// Linux XP2 RVA 0x2d2a500
// Linux XP2 RVA 0x2d2e2d0
// Linux XP2 RVA 0x2d31440
// Linux XP2 RVA 0x2d31850
bool Instance::IsDuplicate(const Instance& existing) const {
    if (diplomacy) return false;
    if (duplicate_check) return duplicate_check(*this, existing);
    if (!base_only && type == static_cast<std::uint32_t>(Simulation::DecisionType::PlayerDefeated) &&
        defeated_player != existing.defeated_player) return false;
    const bool compare_count = !base_only &&
        (type == static_cast<std::uint32_t>(Simulation::DecisionType::PromoteUnit) ||
         type == static_cast<std::uint32_t>(Simulation::DecisionType::CommandUnits) ||
         type == static_cast<std::uint32_t>(Simulation::DecisionType::CityRangeAttack));
    return BaseDuplicate(existing) && (!compare_count || count == existing.count);
}

bool Instance::BaseDuplicate(const Instance& existing) const {
    const auto& current_target = promotion ? promotion->GetTarget() : target;
    const auto& other_target = existing.promotion ? existing.promotion->GetTarget() : existing.target;
    return type == existing.type && location == existing.location && current_target == other_target &&
           !allow_duplicates && duplicate_key == existing.duplicate_key;
}

// Linux XP2 RVA 0x2d2e3b0
std::int32_t Instance::GetEndTurnBlocking(const Simulation::PlayerDecisions& player) const {
    return IsDismissed() || IsExpired(player) ? 0 : blocking;
}

// Linux XP2 RVA 0x2d30840
void PlayerNotifications::Initialize(std::int32_t player) {
    owner = player;
    next_id = 0;
}

// Linux XP2 RVA 0x2d307a0
void PlayerNotifications::Uninitialize() {
    for (auto& record : records) record.Release();
    records.clear();
}

// Linux XP2 RVA 0x2d30940
Instance* PlayerNotifications::Find(std::uint32_t id) {
    auto it = std::ranges::find(records, id, &Instance::id);
    return it == records.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2d30cd0
const Instance* PlayerNotifications::Find(std::uint32_t id) const {
    auto it = std::ranges::find(records, id, &Instance::id);
    return it == records.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2d30fd0
const Instance* PlayerNotifications::FindType(std::uint32_t type) const {
    auto it = std::ranges::find(records, type, &Instance::type);
    return it == records.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2d30d80
const Instance* PlayerNotifications::FindEndTurnBlocking(std::int32_t state,
                                                              const Simulation::PlayerDecisions& player) const {
    for (const auto& record : records) {
        if (record.GetEndTurnBlocking(player) == state) {
            return &record;
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2d30e20
bool PlayerNotifications::HasEndTurnBlocking(std::int32_t state, const Simulation::PlayerDecisions& player) const {
    return FindEndTurnBlocking(state, player) != nullptr;
}

// Linux XP2 RVA 0x2d31060
std::int32_t PlayerNotifications::GetEndTurnBlocking(const Simulation::PlayerDecisions& player) const {
    const Instance* best = nullptr;
    for (const auto& record : records) {
        if (record.IsValidForPhase(player) && record.GetEndTurnBlocking(player) != 0 &&
            (!best || record.GetSeverity() > best->GetSeverity())) {
            best = &record;
        }
    }
    return best ? best->GetEndTurnBlocking(player) : 0;
}

// Linux XP2 RVA 0x2d30ad0
bool PlayerNotifications::IsRedundant(const Instance& candidate, const Simulation::PlayerDecisions& player) const {
    return !candidate.IsNeeded(player) ||
           std::ranges::any_of(records, [&](const Instance& existing) {
               return !existing.IsDismissed() && candidate.IsDuplicate(existing);
           });
}

// Linux XP2 RVA 0x2d2e2c0
// Linux XP2 RVA 0x2d30920
bool PlayerNotifications::CanUserDismiss(std::uint32_t id) const {
    const auto* record = Find(id);
    return record && record->can_user_dismiss;
}

// Linux XP2 RVA 0x2d30ec0
Instance* PlayerNotifications::FindAutoActivate(std::int32_t minimum_severity, bool network) {
    return FindAutoActivate(records | std::views::transform([](Instance& n) { return &n; }),
                            minimum_severity, network);
}

// Linux XP2 RVA 0x2d30b90
GameCore::Player::ComponentID PlayerNotifications::Add(Instance record, const Simulation::PlayerDecisions& player,
                                             Simulation::NotificationEffects& effects) {
    if (record.added_turn == -1) record.SetAddedTurn(player);
    record.SetID(owner, next_id++);
    auto& attached = records.emplace_back(std::move(record));
    attached.OnAdd();
    const auto component = attached.GetID();
    effects.Added(component.owner, attached);
    ExpireAllSupersededBy(attached);
    return component;
}

// Linux XP2 RVA 0x2d30c40
void PlayerNotifications::ExpireAllSupersededBy(const Instance& incoming) {
    for (auto& record : records) {
        if (&record != &incoming) record.ExpireIfSupersededBy(incoming);
    }
}

// Linux XP2 RVA 0x2d309f0
bool PlayerNotifications::Activate(std::int32_t player, std::uint32_t id, bool activation_flag,
                                    Simulation::NotificationEffects& effects) {
    auto it = std::ranges::find(records, id, &Instance::id);
    if (it == records.end()) {
        return false;
    }
    if (!it->IsDismissed()) {
        it->Activate(player, activation_flag, effects);
    }
    return true;
}

// Linux XP2 RVA 0x2d30850
bool PlayerNotifications::Dismiss(std::int32_t player, std::uint32_t id, Simulation::NotificationEffects& effects) {
    auto it = std::ranges::find(records, id, &Instance::id);
    if (it == records.end()) {
        return false;
    }
    if (!it->IsDismissed()) {
        it->Dismiss(player, effects);
    }
    return true;
}

// Linux XP2 RVA 0x2d31130
void PlayerNotifications::DismissExpired(const Simulation::PlayerDecisions& player, Simulation::NotificationEffects& effects) {
    for (auto& record : records) {
        if (!record.IsDismissed() && record.IsExpired(player)) {
            record.Dismiss(player.player, effects);
        }
    }
}

// Linux XP2 RVA 0x2d311e0
void PlayerNotifications::Cleanup() {
    for (auto it = records.begin(); it != records.end();) {
        if (it->IsDismissed()) {
            it->Release();
            it = records.erase(it);
        } else {
            ++it;
        }
    }
}

} // namespace GameCore::Reporting::Notification

namespace Simulation {

namespace {

bool IsNotification(GameCore::Player::ComponentID target) {
    return target.IsValid() && target.type == 0x26;
}

} // namespace

}

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x2722d50
const std::list<Instance>& PlayerNotifications::GetList() const { return records; }

// Linux XP2 RVA 0x2cd02f0
const Simulation::PlotCoord& Instance::GetLocation() const { return location; }

// Linux XP2 RVA 0x2cd0330
const std::map<std::uint32_t, std::int32_t>& Instance::GetParameters() const { return integers; }

// Linux XP2 RVA 0x2cd0410
std::int32_t Instance::GetAddedTurn() const { return added_turn; }

// Linux XP2 RVA 0x2cd0420
std::int32_t Instance::GetCount() const { return count; }

// Linux XP2 RVA 0x2cd0560
std::int32_t Instance::GetPlayerID() const { return GetID().GetPlayer(); }

// Linux XP2 RVA 0x2d2e1e0
const GameCore::Player::Instance* Instance::GetPlayer(const Simulation::Initialization::Initializer& game) const {
    return game.GetPlayer(GetPlayerID());
}

// Linux XP2 RVA 0x2d2de80
Instance& Instance::Assign(const Instance& other) {
    owner = other.owner;
    component_type = other.component_type;
    id = other.id;
    type = other.type;
    severity = other.severity;
    message = other.message;
    summary = other.summary;
    location = other.location;
    target = other.target;
    added_turn = other.added_turn;
    expire_delta = other.expire_delta;
    dismissed = other.dismissed;
    can_user_dismiss = other.can_user_dismiss;
    blocks_turn_advancement = other.blocks_turn_advancement;
    expired = other.expired;
    auto_activate = other.auto_activate;
    activated = other.activated;
    return *this;
}

// Linux XP2 RVA 0x2d2ec40
const Manager* Manager::Get(const Simulation::Components::Game& game) {
    return dynamic_cast<const Manager*>(game.GetComponentByIndex(game.notifications_index));
}

// Linux XP2 RVA 0x2d2ec60
Manager* Manager::Edit(Simulation::Components::Game& game) {
    return dynamic_cast<Manager*>(game.EditComponentByIndex(game.notifications_index));
}

// Linux XP2 RVA 0x2d2ec80
void Manager::RegisterComponent(Simulation::Components::Game& game, const char* name, Simulation::Components::Factory create) {
    game.notifications_index = game.RegisterComponent(name, std::move(create));
    game.notifications_hash = GameCore::Utilities::MakeHash(name);
}

// Linux XP2 RVA 0x2d2ed00
std::unique_ptr<Manager> Manager::CreateComponent() {
    return std::make_unique<Manager>();
}

// Linux XP2 RVA 0x2d2f040
GameCore::Player::ComponentID Manager::Send(const Instance& entry, std::span<const Simulation::AutoDecision> definitions,
                                             const Simulation::PlayerDecisions& player, const Simulation::NotificationUpdate& update,
                                             Simulation::NotificationEffects& effects) {
    if (!IsInitialized() || update.game_uninitializing) return {};
    const auto kind = static_cast<Simulation::DecisionType>(entry.type);
    const auto it = std::ranges::find(definitions, kind, &Simulation::AutoDecision::kind);
    if (!AcceptsNotifications(update) || it == definitions.end()) return {};
    auto& destination = EditPlayerNotifications(player.player);
    if (destination.IsRedundant(entry, player)) return {};
    auto copy = Create(*it, Simulation::PlayerDecisions{}, update, Simulation::NotificationRequest{.automatic = false});
    if (!copy) return {};
    copy->Assign(entry);
    return destination.Add(std::move(*copy), player, effects);
}

// Linux XP2 RVA 0x2d2e670
void PoolType::Clear() { available.clear(); }

// Linux XP2 RVA 0x2d2e660
void Instance::UnregisterDefault(PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d2ef70
void Manager::UnregisterNotifications() {
    if (base_pool) Instance::UnregisterDefault(*base_pool);
}

// Linux XP2 RVA 0x2d7bd50
void Manager::UnregisterXP2Notifications() {
    UnregisterNotifications();
    const auto clear = [this](Simulation::DecisionType kind, void (*release)(PoolType&)) {
        if (const auto it = pools.find(kind); it != pools.end() && it->second) release(*it->second);
    };
    clear(Simulation::DecisionType::ChooseArtifactPlayer, Simulation::NotificationPools::ChooseArtifactPlayer::Unregister);
    clear(Simulation::DecisionType::ChooseBelief, Simulation::NotificationPools::ChooseBelief::Unregister);
    clear(Simulation::DecisionType::ChooseCivic, Simulation::NotificationPools::ChooseCivic::Unregister);
    clear(Simulation::DecisionType::ChooseDragnetPriority, Simulation::NotificationPools::ChooseDragnetPriority::Unregister);
    clear(Simulation::DecisionType::ChooseEscapeRoute, Simulation::NotificationPools::ChooseEscapeRoute::Unregister);
    clear(Simulation::DecisionType::ChooseCityProduction, Simulation::NotificationPools::ChooseCityProduction::Unregister);
    clear(Simulation::DecisionType::ChoosePantheon, Simulation::NotificationPools::ChoosePantheon::Unregister);
    clear(Simulation::DecisionType::ChooseReligion, Simulation::NotificationPools::ChooseReligion::Unregister);
    clear(Simulation::DecisionType::ChooseTech, Simulation::NotificationPools::ChooseTech::Unregister);
    clear(Simulation::DecisionType::ClaimGreatPerson, Simulation::NotificationPools::ClaimGreatPerson::Unregister);
    clear(Simulation::DecisionType::ConsiderGovernmentChange, Simulation::NotificationPools::ConsiderGovernmentChange::Unregister);
    clear(Simulation::DecisionType::ConsiderRazeCity, Simulation::NotificationPools::ConsiderRazeCity::Unregister);
    clear(Simulation::DecisionType::CommandUnits, Simulation::NotificationPools::CommandUnits::Unregister);
    clear(Simulation::DecisionType::CityRangeAttack, Simulation::NotificationPools::CityRangeAttack::Unregister);
    clear(Simulation::DecisionType::FillCivicSlot, Simulation::NotificationPools::FillCivicSlot::Unregister);
    clear(Simulation::DecisionType::GiveInfluenceToken, Simulation::NotificationPools::GiveInfluenceToken::Unregister);
    clear(Simulation::DecisionType::PromoteUnit, Simulation::NotificationPools::PromoteUnit::Unregister);
    clear(Simulation::DecisionType::DiplomacySession, Simulation::NotificationPools::DiplomacySession::Unregister);
    clear(Simulation::DecisionType::PlayerDefeated, Simulation::NotificationPools::PlayerDefeated::Unregister);
    clear(static_cast<Simulation::DecisionType>(0x492b0432u), Simulation::NotificationPools::ReciprocalPlayer::Unregister);
    clear(static_cast<Simulation::DecisionType>(0xf94c970du), Simulation::NotificationPools::BoostCivic::Unregister);
    clear(static_cast<Simulation::DecisionType>(0x223fbe46u), Simulation::NotificationPools::BoostTech::Unregister);
    clear(static_cast<Simulation::DecisionType>(0xb73826b0u), Simulation::NotificationPools::CivicDiscovered::Unregister);
    clear(static_cast<Simulation::DecisionType>(0x715a6581u), Simulation::NotificationPools::TechDiscovered::Unregister);
    clear(static_cast<Simulation::DecisionType>(0x0c19b649u), Simulation::NotificationPools::PrideMomentRecorded::Unregister);
    clear(Simulation::DecisionType::GovernorAppointment, Simulation::NotificationPools::GovernorAppointment::Unregister);
    clear(Simulation::DecisionType::GovernorOpportunity, Simulation::NotificationPools::GovernorOpportunity::Unregister);
    clear(Simulation::DecisionType::GovernorPromotionNotification, Simulation::NotificationPools::GovernorPromotionNotification::Unregister);
    clear(Simulation::DecisionType::GovernorIdleNotification, Simulation::NotificationPools::GovernorIdleNotification::Unregister);
    clear(Simulation::DecisionType::ConsiderDisloyalCity, Simulation::NotificationPools::ConsiderDisloyalCity::Unregister);
    clear(Simulation::DecisionType::AcknowledgeEmergency, Simulation::NotificationPools::AcknowledgeEmergency::Unregister);
    clear(static_cast<Simulation::DecisionType>(0xb5dc4ce3u), Simulation::NotificationPools::EmergencyHappenings::Unregister);
    clear(Simulation::DecisionType::CommemorationAvailable, CommemorationAvailable::Unregister);
    clear(static_cast<Simulation::DecisionType>(0xb620cc6au), Simulation::NotificationPools::DedicationQuest::Unregister);
    clear(Simulation::DecisionType::ForeignCityBecameFreeCity, ForeignCityBecameFreeCity::Unregister);
    clear(Simulation::DecisionType::ConsiderCongress, Simulation::NotificationPools::ConsiderCongress::Unregister);
    clear(Simulation::DecisionType::CongressInSession, Simulation::NotificationPools::CongressInSession::Unregister);
    clear(Simulation::DecisionType::CongressResults, Simulation::NotificationPools::CongressResults::Unregister);
}

// Linux XP2 RVA 0x2d2ee00
void Manager::Initialize(bool has_game) {
    game_attached = has_game;
    for (std::size_t i = 0; i < players.size(); ++i) {
        players[i] = CreatePlayerNotification();
        players[i].Initialize(static_cast<std::int32_t>(i));
    }
    initialized = true;
    pools.clear();
    base_pool = std::make_shared<PoolType>();
    creators.clear();
    // Stock subclass registrations represented by this simulator.
    for (const auto kind : {Simulation::DecisionType::ChooseCityProduction, Simulation::DecisionType::ChooseTech,
                            Simulation::DecisionType::ChooseCivic, Simulation::DecisionType::CommandUnits,
                            Simulation::DecisionType::ConsiderRazeCity, Simulation::DecisionType::FillCivicSlot,
                            Simulation::DecisionType::CityRangeAttack, Simulation::DecisionType::ConsiderGovernmentChange,
                            Simulation::DecisionType::AcknowledgeEmergency, Simulation::DecisionType::ChooseArtifactPlayer,
                            Simulation::DecisionType::ChooseBelief, Simulation::DecisionType::ChooseDragnetPriority,
                            Simulation::DecisionType::ChooseEscapeRoute, Simulation::DecisionType::ChoosePantheon,
                            Simulation::DecisionType::ChooseReligion, Simulation::DecisionType::ClaimGreatPerson,
                            Simulation::DecisionType::CommemorationAvailable, Simulation::DecisionType::CongressInSession,
                            Simulation::DecisionType::CongressResults, Simulation::DecisionType::ConsiderCongress,
                            Simulation::DecisionType::ConsiderDisloyalCity, Simulation::DecisionType::ForeignCityBecameFreeCity,
                            Simulation::DecisionType::GiveInfluenceToken, Simulation::DecisionType::GovernorAppointment,
                            Simulation::DecisionType::GovernorIdleNotification, Simulation::DecisionType::GovernorOpportunity,
                            Simulation::DecisionType::GovernorPromotionNotification, Simulation::DecisionType::PlayerDefeated}) {
        pools[kind] = std::make_shared<PoolType>();
        Register(kind, [pool = pools.at(kind)](
                           const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
                           const Simulation::NotificationRequest& request) {
            return Instance::Create(pool, definition, player, false, request);
        });
    }
    PromoteUnit::Register(*this);
    Simulation::Reporting::RegisterDuplicateChecks(*this);
}

// Linux XP2 RVA 0x2d2f7d0
bool Manager::Register(Simulation::DecisionType kind, Creator creator) {
    creators.emplace(kind, std::move(creator));
    return true;
}

// Linux XP2 RVA 0x2d2eef0
void Manager::Uninitialize() {
    for (auto& player : players) player.Uninitialize();
    initialized = false;
    UnregisterXP2Notifications();
    pools.clear();
    creators.clear();
    base_pool.reset();
}

// Linux XP2 RVA 0x2d2f000
bool Manager::AcceptsNotifications(const Simulation::NotificationUpdate& update) const {
    return IsInitialized() && !update.game_uninitializing && update.configured_human;
}

// Linux XP2 RVA 0x2d2f350
const PlayerNotifications& Manager::GetPlayerNotifications(std::int32_t player) const {
    return players.at(player);
}

// Linux XP2 RVA 0x2d2fa90
PlayerNotifications& Manager::EditPlayerNotifications(std::int32_t player) {
    return players.at(player);
}

// Linux XP2 RVA 0x2d2f700
std::optional<Instance> Manager::Create(const Simulation::AutoDecision& definition,
                                                       const Simulation::PlayerDecisions& player,
                                                       const Simulation::NotificationUpdate& update,
                                                       const Simulation::NotificationRequest& request) const {
    if (!IsInitialized() || update.game_uninitializing) return {};
    const auto creator = creators.find(definition.kind);
    if (creator != creators.end() && creator->second) {
        if (auto record = creator->second(definition, player, request)) return record;
    }
    return Instance::Create(base_pool, definition, player, true, request);
}

// Linux XP2 RVA 0x2d2f120
GameCore::Player::ComponentID Manager::Send(std::optional<Instance> record, bool has_definition,
                                             const Simulation::PlayerDecisions& player, const Simulation::NotificationUpdate& update,
                                             Simulation::NotificationEffects& effects) {
    if (!record) return {-1, 0, UINT32_MAX};
    if (AcceptsNotifications(update) && has_definition) {
        auto& owner = EditPlayerNotifications(player.player);
        record->SetPlayerID(player.player);
        if (!owner.IsRedundant(*record, player)) return owner.Add(std::move(*record), player, effects);
    }
    record->Release();
    return {-1, 0, UINT32_MAX};
}

// Linux XP2 RVA 0x2d2f3d0
const Instance* Manager::Find(GameCore::Player::ComponentID target) const {
    return Simulation::IsNotification(target) ? GetPlayerNotifications(target.owner).Find(target.id) : nullptr;
}

// Linux XP2 RVA 0x2d2f270
bool Manager::Activate(GameCore::Player::ComponentID target, Simulation::NotificationEffects& effects) {
    return Simulation::IsNotification(target) &&
           EditPlayerNotifications(target.owner).Activate(target.owner, target.id, false, effects);
}

// Linux XP2 RVA 0x2d2f2d0
bool Manager::Dismiss(GameCore::Player::ComponentID target, Simulation::NotificationEffects& effects) {
    return Simulation::IsNotification(target) &&
           EditPlayerNotifications(target.owner).Dismiss(target.owner, target.id, effects);
}

// Linux XP2 RVA 0x2d2f480
const Instance* Manager::FindType(std::uint32_t type, std::int32_t player) const {
    return player == -1 ? nullptr : GetPlayerNotifications(player).FindType(type);
}

// The same lookup on a mutable manager permits a subclass to update its group.
Instance* Manager::FindType(std::uint32_t type, std::int32_t player) {
    return const_cast<Instance*>(std::as_const(*this).FindType(type, player));
}

// Linux XP2 RVA 0x2d2f430
const Instance* Manager::FindEndTurnBlocking(std::int32_t state,
                                                             const Simulation::PlayerDecisions& player) const {
    return player.player == -1 ? nullptr : GetPlayerNotifications(player.player).FindEndTurnBlocking(state, player);
}

// Linux XP2 RVA 0x2d2f450
bool Manager::HasEndTurnBlocking(std::int32_t state, const Simulation::PlayerDecisions& player) const {
    return player.player != -1 && GetPlayerNotifications(player.player).HasEndTurnBlocking(state, player);
}

// Linux XP2 RVA 0x2d2f330
std::int32_t Manager::GetEndTurnBlocking(const Simulation::PlayerDecisions& player) const {
    return GetPlayerNotifications(player.player).GetEndTurnBlocking(player);
}

// Linux XP2 RVA 0x2d2f4b0
void Manager::SendAutoNotify(const Simulation::PlayerDecisions& player, const Simulation::NotificationUpdate& update,
                                         Simulation::NotificationEffects& effects) {
    if (!AcceptsNotifications(update)) return;
    for (const auto& definition : update.automatic) {
        if (!definition.auto_notify) continue;
        auto record = update.create ? update.create(definition, player) : Create(definition, player, update);
        if (!record) continue;
        auto& owner = EditPlayerNotifications(player.player);
        if (owner.IsRedundant(*record, player)) record->Release();
        else owner.Add(std::move(*record), player, effects);
    }
}

// Linux XP2 RVA 0x2d2f5a0
void Manager::ProcessAutoActivate(std::int32_t player, const Simulation::NotificationUpdate& update,
                                              Simulation::NotificationEffects& effects) {
    if (!AcceptsNotifications(update) || !update.turn_active) return;
    auto& owner = EditPlayerNotifications(player);
    const auto threshold = update.network ? 3 : 0;
    Instance* previous = nullptr;
    while (auto* record = owner.FindAutoActivate(threshold, update.network)) {
        if (record->IsLocked()) break;
        // A custom activation that leaves the same unlocked record eligible
        // indefinitely cannot complete the native rescan loop.
        if (record == previous) throw std::logic_error("notification activation made no progress");
        record->Activate(player, false, effects);
        previous = record;
    }
}

// Linux XP2 RVA 0x2d2f4a0
void Manager::DismissExpired(const Simulation::PlayerDecisions& player, Simulation::NotificationEffects& effects) {
    EditPlayerNotifications(player.player).DismissExpired(player, effects);
}

// Linux XP2 RVA 0x2d2f640
void Manager::Cleanup(std::int32_t player) {
    EditPlayerNotifications(player).Cleanup();
}

// Linux XP2 RVA 0x2d2f360
void Manager::Update(const Simulation::PlayerDecisions& player, const Simulation::NotificationUpdate& update,
                                 Simulation::NotificationEffects& effects) {
    SendAutoNotify(player, update, effects);
    if (!update.play_by_cloud || (game_attached && player.player == update.local_player))
        ProcessAutoActivate(player.player, update, effects);
    DismissExpired(player, effects);
    Cleanup(player.player);
}

// Linux XP2 RVA 0x2b5bd70
std::int32_t Manager::UpdateEndTurnBlockingState(std::int32_t& state, bool refresh,
                                                             const Simulation::PlayerDecisions& player,
                                                             const Simulation::NotificationUpdate& update,
                                                             Simulation::NotificationEffects& effects) {
    auto next = GetEndTurnBlocking(player);
    if (refresh) {
        Update(player, update, effects);
        next = GetEndTurnBlocking(player);
    }
    SetEndTurnBlockingState(state, next, update.local_player == player.player, effects);
    return state;
}

// Linux XP2 RVA 0x2b5be10
void Manager::SetEndTurnBlockingState(std::int32_t& state, std::int32_t next,
                                                  bool local, Simulation::NotificationEffects& effects) {
    if (state == next) return;
    const auto previous = state;
    state = next;
    if (local) effects.LocalBlockingChanged(previous, next);
}

} // namespace GameCore::Reporting::Notification

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d2ed70
void Manager::Construct() {
    /* XP2 assembly
    0x2d2ed70: push   r14
    0x2d2ed72: push   rbx
    0x2d2ed73: push   rax
    0x2d2ed74: mov    rbx,rdi
    0x2d2ed77: call   1f9d0c0 <GameCore::Game::Component::IInstance::IInstance()@plt>
    0x2d2ed7c: mov    rax,QWORD PTR [rip+0xde0985]        # 3b0f708 <vtable for GameCore::Reporting::Notification::Manager+0x19418>
    0x2d2ed83: add    rax,0x10
    0x2d2ed87: mov    QWORD PTR [rbx],rax
    0x2d2ed8a: lea    rdi,[rbx+0x18]
    0x2d2ed8e: call   1e66060 <eastl::fixed_vector<std::__1::unique_ptr<GameCore::Reporting::Notification::PlayerNotifications, std::__1::default_delete<GameCore::Reporting::Notification::PlayerNotifications> >, 64ul, true, eastl::allocator>::fixed_vector()@plt>
    0x2d2ed93: add    rsp,0x8
    0x2d2ed97: pop    rbx
    0x2d2ed98: pop    r14
    0x2d2ed9a: ret
    0x2d2ed9b: mov    r14,rax
    0x2d2ed9e: mov    rdi,rbx
    0x2d2eda1: call   1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    0x2d2eda6: mov    rdi,r14
    0x2d2eda9: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2d2ed70);
}

// XP2 pending 0x2d2edb0
// XP2 pending 0x2d2ede0
void Manager::Destruct() {
    /* XP2 assembly
    0x2d2edb0: push   rbx
    0x2d2edb1: mov    rbx,rdi
    0x2d2edb4: mov    rax,QWORD PTR [rip+0xde094d]        # 3b0f708 <vtable for GameCore::Reporting::Notification::Manager+0x19418>
    0x2d2edbb: add    rax,0x10
    0x2d2edbf: mov    QWORD PTR [rbx],rax
    0x2d2edc2: lea    rdi,[rbx+0x18]
    0x2d2edc6: call   1fae920 <eastl::vector<std::__1::unique_ptr<GameCore::Reporting::Notification::PlayerNotifications, std::__1::default_delete<GameCore::Reporting::Notification::PlayerNotifications> >, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x2d2edcb: mov    rdi,rbx
    0x2d2edce: pop    rbx
    0x2d2edcf: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2d2ede0: push   rbx
    0x2d2ede1: mov    rbx,rdi
    0x2d2ede4: call   1ee62f0 <GameCore::Reporting::Notification::Manager::~Manager()@plt>
    0x2d2ede9: mov    rdi,rbx
    0x2d2edec: pop    rbx
    0x2d2eded: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2d2edb0);
}

// XP2 pending 0x2d2ef30
void Manager::Reset() {
    /* XP2 assembly
    0x2d2ef30: ret
    */
    ::xp2::unimplemented(0x2d2ef30);
}

// XP2 pending 0x2d2ef60
void Manager::RegisterNotifications() {
    /* XP2 assembly
    0x2d2ef60: jmp    1f22720 <GameCore::Reporting::Notification::Instance::RegisterDefault()@plt>
    */
    ::xp2::unimplemented(0x2d2ef60);
}

// XP2 pending 0x2d2f650
bool Manager::RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence) {
    /* XP2 assembly
    0x2d2f650: push   r14
    0x2d2f652: push   rbx
    0x2d2f653: push   rax
    0x2d2f654: mov    rbx,rdi
    0x2d2f657: cmp    esi,0x1
    0x2d2f65a: jne    2d2f677
    0x2d2f65c: mov    rax,QWORD PTR [rbx]
    0x2d2f65f: mov    rdi,QWORD PTR [rbx+0x8]
    0x2d2f663: mov    r14,QWORD PTR [rax+0xe0]
    0x2d2f66a: call   1fb93a0 <GameCore::Game::Instance::GetLocalPlayer() const@plt>
    0x2d2f66f: mov    rdi,rbx
    0x2d2f672: mov    esi,eax
    0x2d2f674: call   r14
    0x2d2f677: mov    al,0x1
    0x2d2f679: add    rsp,0x8
    0x2d2f67d: pop    rbx
    0x2d2f67e: pop    r14
    0x2d2f680: ret
    */
    ::xp2::unimplemented(0x2d2f650);
}

// XP2 pending 0x2d2f690
void Manager::RestoreVisualState(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d2f690: push   r14
    0x2d2f692: push   rbx
    0x2d2f693: push   rax
    0x2d2f694: mov    ebx,esi
    0x2d2f696: mov    r14,rdi
    0x2d2f699: cmp    ebx,0xffffffff
    0x2d2f69c: je     2d2f6eb
    0x2d2f69e: mov    rdi,r14
    0x2d2f6a1: mov    esi,ebx
    0x2d2f6a3: call   1e6ecd0 <GameCore::Reporting::Notification::Manager::EditPlayerNotifications(GameCore::PlayerTypes)@plt>
    0x2d2f6a8: mov    rdi,rax
    0x2d2f6ab: call   1efdaa0 <GameCore::Reporting::Notification::PlayerNotifications::RestoreVisualState()@plt>
    0x2d2f6b0: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2d2f6b5: mov    rdi,rax
    0x2d2f6b8: call   1e0f3d0 <GameCore::Configuration::Game::Instance::IsPlayByCloud() const@plt>
    0x2d2f6bd: test   al,al
    0x2d2f6bf: je     2d2f6eb
    0x2d2f6c1: mov    rdi,QWORD PTR [r14+0x8]
    0x2d2f6c5: test   rdi,rdi
    0x2d2f6c8: je     2d2f6eb
    0x2d2f6ca: call   1fb93a0 <GameCore::Game::Instance::GetLocalPlayer() const@plt>
    0x2d2f6cf: cmp    eax,ebx
    0x2d2f6d1: jne    2d2f6eb
    0x2d2f6d3: mov    rax,QWORD PTR [r14]
    0x2d2f6d6: mov    rax,QWORD PTR [rax+0x118]
    0x2d2f6dd: mov    rdi,r14
    0x2d2f6e0: mov    esi,ebx
    0x2d2f6e2: add    rsp,0x8
    0x2d2f6e6: pop    rbx
    0x2d2f6e7: pop    r14
    0x2d2f6e9: jmp    rax
    0x2d2f6eb: add    rsp,0x8
    0x2d2f6ef: pop    rbx
    0x2d2f6f0: pop    r14
    0x2d2f6f2: ret
    */
    ::xp2::unimplemented(0x2d2f690);
}

// XP2 pending 0x2d2f820
bool Manager::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2d2f820: push   rbp
    0x2d2f821: push   r14
    0x2d2f823: push   rbx
    0x2d2f824: sub    rsp,0x10
    0x2d2f828: mov    rbx,rsi
    0x2d2f82b: mov    r14,rdi
    0x2d2f82e: lea    rsi,[rsp+0xc]
    0x2d2f833: mov    rdi,rbx
    0x2d2f836: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2d2f83b: lea    rsi,[rsp+0x8]
    0x2d2f840: mov    rdi,rbx
    0x2d2f843: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2d2f848: cmp    DWORD PTR [rsp+0x8],0x0
    0x2d2f84d: jle    2d2f883
    0x2d2f84f: xor    ebp,ebp
    0x2d2f851: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d2f860: mov    rdi,r14
    0x2d2f863: mov    esi,ebp
    0x2d2f865: call   1e6ecd0 <GameCore::Reporting::Notification::Manager::EditPlayerNotifications(GameCore::PlayerTypes)@plt>
    0x2d2f86a: mov    rdi,rbx
    0x2d2f86d: mov    rsi,rax
    0x2d2f870: call   1f531d0 <Serialization::operator>>(Serialization::IStream&, GameCore::Reporting::Notification::PlayerNotifications&)@plt>
    0x2d2f875: add    ebp,0x1
    0x2d2f878: cmp    ebp,0x3f
    0x2d2f87b: ja     2d2f883
    0x2d2f87d: cmp    ebp,DWORD PTR [rsp+0x8]
    0x2d2f881: jl     2d2f860
    0x2d2f883: mov    al,0x1
    0x2d2f885: add    rsp,0x10
    0x2d2f889: pop    rbx
    0x2d2f88a: pop    r14
    0x2d2f88c: pop    rbp
    0x2d2f88d: ret
    */
    ::xp2::unimplemented(0x2d2f820);
}

// XP2 pending 0x2d2f890
bool Manager::Write(Serialization::OStream & writeTo) {
    /* XP2 assembly
    0x2d2f890: push   rbp
    0x2d2f891: push   r14
    0x2d2f893: push   rbx
    0x2d2f894: sub    rsp,0x10
    0x2d2f898: mov    rbx,rsi
    0x2d2f89b: mov    r14,rdi
    0x2d2f89e: lea    rsi,[rip+0x25769b]        # 2f86f40 <GameCore::Reporting::Notification::CurrentVersion>
    0x2d2f8a5: mov    rdi,rbx
    0x2d2f8a8: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2d2f8ad: mov    DWORD PTR [rsp+0xc],0x40
    0x2d2f8b5: lea    rsi,[rsp+0xc]
    0x2d2f8ba: mov    rdi,rbx
    0x2d2f8bd: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2d2f8c2: xor    ebp,ebp
    0x2d2f8c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d2f8d0: mov    rdi,r14
    0x2d2f8d3: mov    esi,ebp
    0x2d2f8d5: call   1e6ecd0 <GameCore::Reporting::Notification::Manager::EditPlayerNotifications(GameCore::PlayerTypes)@plt>
    0x2d2f8da: mov    rdi,rbx
    0x2d2f8dd: mov    rsi,rax
    0x2d2f8e0: call   1e571f0 <Serialization::operator<<(Serialization::OStream&, GameCore::Reporting::Notification::PlayerNotifications const&)@plt>
    0x2d2f8e5: add    ebp,0x1
    0x2d2f8e8: cmp    ebp,0x40
    0x2d2f8eb: jne    2d2f8d0
    0x2d2f8ed: mov    al,0x1
    0x2d2f8ef: add    rsp,0x10
    0x2d2f8f3: pop    rbx
    0x2d2f8f4: pop    r14
    0x2d2f8f6: pop    rbp
    0x2d2f8f7: ret
    */
    ::xp2::unimplemented(0x2d2f890);
}

// XP2 pending 0x2d2f900
void Manager::RegisterParameters() {
    /* XP2 assembly
    0x2d2f900: push   rax
    0x2d2f901: lea    rdi,[rip+0x20008a]        # 2f2f992 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x72>
    0x2d2f908: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2d2f90d: mov    edi,0xc4d568d1
    0x2d2f912: mov    esi,eax
    0x2d2f914: call   1f29c10 <GameCore::Utilities::RegisterAlias(unsigned int, unsigned int)@plt>
    0x2d2f919: lea    rdi,[rip+0x1df249]        # 2f0eb69 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x279>
    0x2d2f920: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2d2f925: mov    edi,0xd0aca1c8
    0x2d2f92a: mov    esi,eax
    0x2d2f92c: pop    rax
    0x2d2f92d: jmp    1f29c10 <GameCore::Utilities::RegisterAlias(unsigned int, unsigned int)@plt>
    */
    ::xp2::unimplemented(0x2d2f900);
}

} // namespace GameCore::Reporting::Notification
