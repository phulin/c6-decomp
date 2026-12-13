#include "c6/blocking.hpp"
#include "c6/initialization.hpp"
#include "c6/starting_grants.hpp"
#include "c6/reporting_notification.hpp"
#include "c6/unit_activation.hpp"
#include "c6/city_command_requests.hpp"
#include "c6/deal_messages.hpp"
#include "c6/decision_expiry.hpp"
#include "c6/governors.hpp"
#include "c6/quests.hpp"
#include "c6/diplomacy_messages.hpp"
#include "c6/policies.hpp"

#include <algorithm>
#include <bit>
#include <ranges>
#include <stdexcept>
#include <utility>

namespace c6 {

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

// Linux XP2 RVA 0x2cd1450
void Notification::SetMessage(const std::string& value) {
    message = value;
}

// Linux XP2 RVA 0x2cd1460
void Notification::SetSummary(const std::string& value) {
    summary = value;
}

// Linux XP2 RVA 0x2d28fe0
void Notification::SetLocation(PlotCoord value) {
    location = value;
}

// Linux XP2 RVA 0x2d2dd10
void Notification::InitializeText(const AutoDecision* definition) {
    if (!definition || static_cast<std::uint32_t>(definition->kind) != type) return;
    if (definition->message) message = definition->message->c_str();
    if (definition->summary) summary = definition->summary->c_str();
}

// Linux XP2 RVA 0x2d2ef80
PlayerNotifications NotificationManager::CreatePlayerNotification() {
    return {.records = {}, .owner = 0};
}

// Linux XP2 RVA 0x2d2f1f0
NotificationTarget NotificationManager::Send(DecisionType type, std::uint32_t,
                                             std::span<const AutoDecision> definitions,
                                             const PlayerDecisions& player, const NotificationUpdate& update,
                                             NotificationEffects& effects) {
    const auto definition = std::ranges::find(definitions, type, &AutoDecision::kind);
    if (definition == definitions.end() || !AcceptsNotifications(update)) return {-1, 0, UINT32_MAX};
    const PlayerDecisions detached{};
    auto record = update.create ? update.create(*definition, detached)
                                : Create(*definition, detached, update, {.automatic = false});
    const bool known = record && std::ranges::find(definitions, static_cast<DecisionType>(record->type),
                                                   &AutoDecision::kind) != definitions.end();
    return Send(std::move(record), known, player, update, effects);
}

// Linux XP2 RVA 0x2d2d6a0
Notification Notification::Construct(std::uint32_t type) {
    return Notification{.type = type, .count = -1};
}

// Linux XP2 RVA 0x2d2e5b0
Notification Notification::Create(const std::shared_ptr<NotificationPool>& pool,
                                  const AutoDecision& definition, const PlayerDecisions& player,
                                  bool base, const NotificationRequest& request) {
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
void Notification::Release() {
    // The caller destroys or unlinks this occurrence after release.
    if (pool) {
        auto destination = std::move(pool);
        destination->available.push_back(std::move(*this));
    }
}

// Linux XP2 RVA 0x2d2d640
std::uint32_t Notification::GetSeverityTypeFromHash(std::uint32_t hash) {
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
void Notification::Initialize(std::uint32_t hash, const PlayerDecisions& player, bool is_automatic,
                              const AutoDecision* definition, const NotificationParameters& parameters,
                              const Map* map) {
    const auto previous_id = GetID();
    auto previous_target = promotion ? promotion->GetTarget() : target;
    previous_target.Reset();
    *this = Notification{.type = hash, .id = previous_id.id, .owner = previous_id.owner,
                         .component_type = previous_id.type, .automatic = is_automatic};
    target = previous_target;
    if (const auto* pair = std::get_if<NotificationParameters::Coordinates>(&parameters.location)) {
        const PlotCoord plot{pair->x.value_or(-9999), pair->y.value_or(-9999)};
        if (plot.IsValid()) location = plot;
    } else if (const auto* plot = std::get_if<PlotCoord>(&parameters.location)) {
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
void Notification::SetID(std::int32_t player, std::uint32_t number) {
    SetPlayerID(player);
    id = number;
}

// Linux XP2 RVA 0x2913620
bool DiplomacyNotification::IsStatementTypeInGroup(std::uint32_t type, std::uint32_t group) {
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
std::uint32_t DiplomacyNotification::GetStatementType() const {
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
void DiplomacyNotification::Initialize(Notification& record) const {
    record.type = 0xe661da67;
    record.can_user_dismiss = record.check_expiry_on_add = false;
    record.expire_delta = record.blocking = 0;
    const auto other = diplomacy::NoticeOtherPlayer(fields, record.owner);
    record.target = {static_cast<std::int16_t>(other), 0x12, 0};
    record.diplomacy = this;
    notice.expired = false;
}

// Linux XP2 RVA 0x2aa9300
void DiplomacyNotification::RemoveOlderPendingNotificationsForAction(
    std::uint32_t action, std::int32_t from, std::int32_t to, NotificationTarget except) const {
    const auto excluded = [except](std::int32_t player) -> std::optional<std::uint32_t> {
        if (except.owner == player && except.type == 0x26) return except.id;
        return {};
    };
    game.RemoveDirectionalNotification(action, from, to, excluded(from));
    game.RemoveDirectionalNotification(action, to, from, excluded(to));
}

// Linux XP2 RVA 0x2c75900
void DiplomacyNotification::OnNotificationAdded(const Notification* record) const {
    if (!record) return;
    const auto statement = diplomacy::CreateNoticeStatement(fields, game.war_types);
    // Both MakeDeal and its MakeDemand subclass return the same action hash.
    if (!statement || !deal_messages::IsDeal(statement->type)) return;
    const auto from = statement->from, to = statement->to;
    game.RemovePendingDeal(from, to);
    if (game.players.contains(from)) {
        RemoveOlderPendingNotificationsForAction(0x00eb1858, from, to, record->GetID());
        RemoveOlderPendingNotificationsForAction(0x03d12c08, from, to, record->GetID());
    }
}

// Linux XP2 RVA 0x2d2c180
// Linux XP2 RVA 0x2d2e4b0
void Notification::OnAdd() {
    if (diplomacy) diplomacy->OnNotificationAdded(this);
}

// Linux XP2 RVA 0x2d2bf40
void DiplomacyNotification::ExpireIfSupersededBy(const Notification& self, const Notification& incoming) const {
    if (incoming.type != 0xe661da67 || !incoming.diplomacy) return;
    const auto& other = *incoming.diplomacy;
    const auto statement = other.GetStatementType();
    if (diplomacy::NoticeSender(other.fields) != diplomacy::NoticeSender(fields)) return;
    if (IsStatementTypeInGroup(statement, 0x054a5044) &&
        IsStatementTypeInGroup(GetStatementType(), 0x054a5044) && self.added_turn >= incoming.added_turn)
        return;
    notice.expired = true;
}

// Linux XP2 RVA 0x2d2e4c0
void Notification::ExpireIfSupersededBy(const Notification& incoming) {
    if (diplomacy) diplomacy->ExpireIfSupersededBy(*this, incoming);
}

// Linux XP2 RVA 0x291b100
bool DiplomacyNotification::HasDealItems(const diplomacy::Statement& statement) {
    return !statement.terms.empty();
}

// Linux XP2 RVA 0x2d2be40
bool DiplomacyNotification::IsNeeded() const {
    const auto statement = diplomacy::CreateNoticeStatement(fields, game.war_types);
    return !statement || !deal_messages::IsDeal(statement->type) || HasDealItems(*statement);
}

// Linux XP2 RVA 0x2d2bbc0
bool DiplomacyNotification::IsExpired(const Notification& record) const {
    if (notice.expired) return true;
    const auto statement = GetStatementType();
    const auto from = diplomacy::NoticeSender(fields), to = diplomacy::NoticeRecipient(fields);
    const auto alive = [&](std::int32_t id) {
        const auto it = game.players.find(id);
        return it != game.players.end() && it->second.alive;
    };
    if (!alive(from) && (!alive(to) || statement != 0x07ad627c)) return true;
    if (const auto war = war_changed_turn(from, to)) {
        if (record.added_turn < *war || (record.added_turn == *war &&
            !IsStatementTypeInGroup(statement, 0x054a5044))) return true;
    }
    if (statement != deal_messages::make_deal) return notice.expired;
    const auto proposal = diplomacy::CreateNoticeStatement(fields, game.war_types);
    if (!proposal || !HasDealItems(*proposal)) return notice.expired;
    deals::Instance deal{deals};
    deal_messages::FromVariants(deal, proposal->terms);
    record.GetLock();
    const auto valid = deal.IsValid();
    record.ReleaseLock();
    return valid != 1 || notice.expired;
}

// Linux XP2 RVA 0x2d2dd80
void Notification::Activate(std::int32_t player, bool flag, NotificationEffects& effects) {
    if (diplomacy) {
        if (!diplomacy->IsExpired(*this))
            diplomacy::ActivateNotice(diplomacy->notice, diplomacy->fields, diplomacy->game,
                                       diplomacy->queue, diplomacy->paused);
        return;
    }
    if (!base_only && type == static_cast<std::uint32_t>(DecisionType::PlayerDefeated))
        return ActivateDefeat(player, effects);
    activated = true;
    effects.Activated(player, *this, flag);
}

// Linux XP2 RVA 0x2d2e450
void Notification::Dismiss(std::int32_t player, NotificationEffects& effects) {
    dismissed = true;
    effects.Dismissed(player, *this);
}

// Linux XP2 RVA 0x2a59e30
std::uint32_t PlayerDecisions::GetFirstRangedAttackCityID() const {
    for (const auto& city : cities) {
        const auto* manager = city.center_commands;
        if (!manager) continue;
        if (!command_definitions) throw std::invalid_argument("missing city command definitions");
        city_command_requests::Request request;
        if (manager->handlers.MakeRequest(CityCommand::range_attack, {{}, *command_definitions}, request) &&
            manager->CanStart(request.Decode(nullptr), false, nullptr)) return city.id;
    }
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2d2a4d0
void CityRangeAttackNotice::Initialize(Notification& record) {
    record.type = static_cast<std::uint32_t>(DecisionType::CityRangeAttack);
    record.can_user_dismiss = true;
    record.check_expiry_on_add = true;
    record.expire_delta = record.count = record.blocking = 0;
}

// Linux XP2 RVA 0x2d2a540
bool CityRangeAttackNotice::IsExpired(const PlayerDecisions& player) {
    return player.player == -1 || player.GetFirstRangedAttackCityID() == UINT32_MAX;
}

// Linux XP2 RVA 0x2d2a570
bool CityRangeAttackNotice::IsValidForPhase(const PlayerDecisions& player) {
    return player.strategic_commands;
}

// Linux XP2 RVA 0x2b2bf50
bool PlayerDecisions::GetStartingGovernmentNotification() const {
    if (!has_era || !has_start_era) return false;
    const auto elapsed = static_cast<std::uint32_t>(turn) - static_cast<std::uint32_t>(start_turn);
    return std::bit_cast<std::int32_t>(elapsed) <= 1 && human &&
           std::ranges::any_of(starting_government_changes, [](bool change) { return change; });
}

// Linux XP2 RVA 0x2d2b540
void ConsiderGovernmentChange::Initialize(Notification& record) {
    record.type = static_cast<std::uint32_t>(DecisionType::ConsiderGovernmentChange);
    record.can_user_dismiss = false;
    record.check_expiry_on_add = true;
    record.expire_delta = 0;
    record.blocking = 0x57bcfe42;
}

// Linux XP2 RVA 0x2d2b570
bool ConsiderGovernmentChange::IsExpired(const PlayerDecisions& player) {
    const bool starting = player.GetStartingGovernmentNotification();
    if (!player.CityCount()) return true;
    if (!player.policies) throw std::invalid_argument("missing government decision state");
    const auto& [state, context] = *player.policies;
    if (!context.player.CivicCompletedThisTurn()) return true;
    const bool unlocked = state.CivicUnlocksGovernment(context.rules, context.player.GetCivicCompletedThisTurn());
    return !(starting || unlocked) || context.player.GovernmentChangeConsidered();
}

// Linux XP2 RVA 0x2d2b5f0
bool ConsiderGovernmentChange::IsValidForPhase(const PlayerDecisions& player) {
    return player.strategic_commands;
}

// Linux XP2 RVA 0x2d2c910
void FillCivicSlot::Initialize(Notification& record) {
    record.type = static_cast<std::uint32_t>(DecisionType::FillCivicSlot);
    record.can_user_dismiss = false;
    record.check_expiry_on_add = true;
    record.expire_delta = 0;
    record.blocking = std::bit_cast<std::int32_t>(0xa0064eeau);
}

// Linux XP2 RVA 0x2d2c940
bool FillCivicSlot::IsExpired(const PlayerDecisions& player) {
    if (!player.policies) throw std::invalid_argument("FillCivicSlot needs the owner's policy state");
    const auto& [state, context] = *player.policies;
    const bool no_cities = context.rules.PolicyRequireCities() && player.CityCount() == 0;
    if (civics::PlayerCulture::IsInAnarchy(state) || no_cities) return true;

    bool needs_cards = state.GetNumPolicySlotsOpen() > 0;
    if (context.rules.GovernmentAllowEmptyPolicySlots()) {
        needs_cards = state.GetNumPolicySlotsOpen() == state.GetNumPolicySlots();
    }
    return !state.CanFillAllPolicySlots(context) || !needs_cards;
}

// Linux XP2 RVA 0x2d2c9e0
bool FillCivicSlot::IsValidForPhase(const PlayerDecisions& player) {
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
void Notification::InitializeDecision(DecisionType kind, const PlayerDecisions& player) {
    switch (kind) {
    case DecisionType::ForeignCityBecameFreeCity:
        // This class inherits the base initializer unchanged.
        type = static_cast<std::uint32_t>(kind);
        return;
    case DecisionType::PromoteUnit:
        promotion.emplace();
        promotion->target = target;
        promotion->units.reserve(8);
        [[fallthrough]];
    case DecisionType::PlayerDefeated:
        type = static_cast<std::uint32_t>(kind);
        can_user_dismiss = true;
        check_expiry_on_add = false;
        expire_delta = blocking = 0;
        return;
    case DecisionType::AcknowledgeEmergency:
        blocking = std::bit_cast<std::int32_t>(0x7014723au);
        break;
    case DecisionType::ChooseArtifactPlayer:
        blocking = std::bit_cast<std::int32_t>(0xf1ff2b17u);
        break;
    case DecisionType::ChooseBelief:
        blocking = std::bit_cast<std::int32_t>(0x09bf97d5u);
        break;
    case DecisionType::ChooseDragnetPriority:
        blocking = std::bit_cast<std::int32_t>(0x7a1a0383u);
        break;
    case DecisionType::ChooseEscapeRoute:
        blocking = std::bit_cast<std::int32_t>(0x52971241u);
        break;
    case DecisionType::ChoosePantheon:
        blocking = std::bit_cast<std::int32_t>(0x9be487a6u);
        break;
    case DecisionType::ChooseReligion:
        blocking = std::bit_cast<std::int32_t>(0xa94fbfc2u);
        break;
    case DecisionType::ClaimGreatPerson:
        blocking = std::bit_cast<std::int32_t>(0xc44c30aeu);
        break;
    case DecisionType::CommemorationAvailable:
        blocking = std::bit_cast<std::int32_t>(0x31782ea7u);
        break;
    case DecisionType::CongressInSession:
        blocking = std::bit_cast<std::int32_t>(0xb8251565u);
        break;
    case DecisionType::CongressResults:
        blocking = std::bit_cast<std::int32_t>(0xf7c224a5u);
        break;
    case DecisionType::ConsiderCongress:
        blocking = std::bit_cast<std::int32_t>(0x672ed501u);
        break;
    case DecisionType::ConsiderDisloyalCity:
        blocking = std::bit_cast<std::int32_t>(0xdb118dc0u);
        break;
    case DecisionType::GiveInfluenceToken:
        blocking = std::bit_cast<std::int32_t>(0xf7228303u);
        break;
    case DecisionType::GovernorAppointment:
        blocking = std::bit_cast<std::int32_t>(0x37acd856u);
        break;
    case DecisionType::GovernorIdleNotification:
        blocking = std::bit_cast<std::int32_t>(0x2e8dba23u);
        break;
    case DecisionType::GovernorOpportunity:
        blocking = std::bit_cast<std::int32_t>(0x4a1de3c5u);
        break;
    case DecisionType::GovernorPromotionNotification:
        blocking = std::bit_cast<std::int32_t>(0x764af0dcu);
        break;
    case DecisionType::CityRangeAttack:
        return CityRangeAttackNotice::Initialize(*this);
    case DecisionType::ConsiderGovernmentChange:
        return ConsiderGovernmentChange::Initialize(*this);
    case DecisionType::FillCivicSlot:
        return FillCivicSlot::Initialize(*this);
    case DecisionType::ConsiderRazeCity:
        blocking = std::bit_cast<std::int32_t>(0xf510ddc3u);
        break;
    case DecisionType::ChooseCityProduction:
        blocking = std::bit_cast<std::int32_t>(0xe162694fu);
        break;
    case DecisionType::ChooseCivic:
        blocking = std::bit_cast<std::int32_t>(0x86bfebd1u);
        break;
    case DecisionType::ChooseTech:
        blocking = std::bit_cast<std::int32_t>(0xeef11bf9u);
        break;
    case DecisionType::CommandUnits:
        count = player.CommandUnitCount();
        blocking = 0x0169297f;
        break;
    default:
        throw std::invalid_argument("unsupported decision type");
    }
    type = static_cast<std::uint32_t>(kind);
    can_user_dismiss = kind == DecisionType::ConsiderCongress || kind == DecisionType::GovernorIdleNotification;
    check_expiry_on_add = true;
    if (kind != DecisionType::CongressResults) expire_delta = 0;
}

// Linux XP2 RVA 0x2d2e4d0
std::int32_t Notification::GetLock() const {
    locks = std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(locks) + 1);
    return locks;
}

// Linux XP2 RVA 0x2d2e4e0
std::int32_t Notification::ReleaseLock() const {
    locks = locks > 1 ? locks - 1 : 0;
    return locks;
}

// Linux XP2 RVA 0x2d2e1f0
bool Notification::IsAutoActivate(bool network) const {
    return HasBeenActivated() || (!network && force_offline_activation) || auto_activate;
}

// Linux XP2 RVA 0x2d29800
// Linux XP2 RVA 0x2d299d0
// Linux XP2 RVA 0x2d2a320
// Linux XP2 RVA 0x2d2aab0
// Linux XP2 RVA 0x2d2b760
bool Notification::IsExpired(const PlayerDecisions& player) const {
    if (diplomacy) return diplomacy->IsExpired(*this);
    switch (static_cast<DecisionType>(base_only ? 0 : type)) {
    case DecisionType::AcknowledgeEmergency:
        return decisions::AcknowledgeEmergencyExpired(player);
    case DecisionType::ChooseArtifactPlayer:
        return decisions::ChooseArtifactPlayerExpired(player);
    case DecisionType::ChooseBelief:
        return decisions::ChooseBeliefExpired(player);
    case DecisionType::ChooseDragnetPriority:
        return decisions::ChooseDragnetPriorityExpired(player);
    case DecisionType::ChooseEscapeRoute:
        return decisions::ChooseEscapeRouteExpired(player);
    case DecisionType::ChoosePantheon:
        return decisions::ChoosePantheonExpired(player);
    case DecisionType::ChooseReligion:
        return decisions::ChooseReligionExpired(player);
    case DecisionType::ClaimGreatPerson:
        return decisions::ClaimGreatPersonExpired(player);
    case DecisionType::CommemorationAvailable:
        if (!player.sources || !player.sources->eras) throw std::invalid_argument("missing eras");
        return quests::CommemorationAvailable{player.player}.IsExpired(*player.sources->eras);
    case DecisionType::CongressInSession:
        return decisions::CongressInSessionExpired(player);
    case DecisionType::CongressResults:
        return decisions::CongressResultsExpired();
    case DecisionType::ConsiderCongress:
        return decisions::ConsiderCongressExpired(player);
    case DecisionType::ConsiderDisloyalCity:
        return decisions::ConsiderDisloyalCityExpired(player);
    case DecisionType::ForeignCityBecameFreeCity:
        return decisions::ForeignCityBecameFreeCityExpired(*this, player);
    case DecisionType::GiveInfluenceToken:
        return decisions::GiveInfluenceTokenExpired(player);
    case DecisionType::GovernorAppointment:
        if (!player.human) return true;
        if (!player.sources || !player.sources->governors) throw std::invalid_argument("missing governors");
        return player.sources->governors->AppointmentExpired(player.human);
    case DecisionType::GovernorIdleNotification:
        return decisions::GovernorIdleExpired(player);
    case DecisionType::GovernorOpportunity:
        return decisions::GovernorOpportunityExpired(player);
    case DecisionType::GovernorPromotionNotification:
        return decisions::GovernorPromotionExpired(player);
    case DecisionType::PlayerDefeated:
        return decisions::PlayerDefeatedExpired(*this);
    case DecisionType::PromoteUnit:
        return decisions::PromoteUnitExpired(promotion.value());
    case DecisionType::CityRangeAttack:
        return CityRangeAttackNotice::IsExpired(player);
    case DecisionType::ConsiderGovernmentChange:
        return ConsiderGovernmentChange::IsExpired(player);
    case DecisionType::FillCivicSlot:
        return FillCivicSlot::IsExpired(player);
    case DecisionType::ConsiderRazeCity:
        return std::ranges::none_of(player.cities, [](const CityDecision& city) {
            return city.just_conquered_from != -1;
        });
    case DecisionType::ChooseCityProduction: {
        const auto city = std::ranges::find(player.cities, target.id, &CityDecision::id);
        return city == player.cities.end() || city->delayed_death || !city->queue_empty;
    }
    case DecisionType::ChooseCivic:
        return player.cities.empty() || !player.more_civics ||
               (player.progressing_civic != -1 && player.can_progress_current);
    case DecisionType::ChooseTech:
        return player.cities.empty() || !player.human || !player.more_to_research ||
               (player.researching_tech != -1 && player.can_research_current);
    case DecisionType::CommandUnits: {
        const auto current = player.CommandUnitCount();
        return current <= 0 || current != count;
    }
    default:
        return BaseExpired(player);
    }
}

// Linux XP2 RVA 0x2d2e250
// Linux XP2 RVA 0x2d2e2b0
bool Notification::BaseExpired(const PlayerDecisions& player) const {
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
bool Notification::IsValidForPhase(const PlayerDecisions& player) const {
    if (diplomacy) return player.strategic_commands;
    switch (static_cast<DecisionType>(base_only ? 0 : type)) {
    case DecisionType::CityRangeAttack:
        return CityRangeAttackNotice::IsValidForPhase(player);
    case DecisionType::ConsiderGovernmentChange:
        return ConsiderGovernmentChange::IsValidForPhase(player);
    case DecisionType::FillCivicSlot:
        return FillCivicSlot::IsValidForPhase(player);
    case DecisionType::ChooseCityProduction:
    case DecisionType::ChooseCivic:
    case DecisionType::AcknowledgeEmergency:
    case DecisionType::ChooseBelief:
    case DecisionType::ChooseDragnetPriority:
    case DecisionType::ChooseEscapeRoute:
    case DecisionType::ChoosePantheon:
    case DecisionType::ChooseReligion:
    case DecisionType::ClaimGreatPerson:
    case DecisionType::ConsiderCongress:
    case DecisionType::GiveInfluenceToken:
    case DecisionType::GovernorAppointment:
    case DecisionType::GovernorIdleNotification:
    case DecisionType::GovernorOpportunity:
    case DecisionType::GovernorPromotionNotification:
    case DecisionType::PlayerDefeated:
    case DecisionType::ChooseTech:
        return player.strategic_commands;
    case DecisionType::ConsiderRazeCity:
    case DecisionType::ChooseArtifactPlayer:
    case DecisionType::CommemorationAvailable:
    case DecisionType::ConsiderDisloyalCity:
    case DecisionType::PromoteUnit:
    case DecisionType::CommandUnits:
        return player.tactical_commands;
    case DecisionType::CongressInSession:
    case DecisionType::CongressResults:
    case DecisionType::ForeignCityBecameFreeCity:
    default:
        return true;
    }
}

// Linux XP2 RVA 0x2d2e290
// Linux XP2 RVA 0x2d2b600
// Linux XP2 RVA 0x2d2c9f0
bool Notification::IsNeeded(const PlayerDecisions& player) const {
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
bool Notification::IsDuplicate(const Notification& existing) const {
    if (diplomacy) return false;
    if (duplicate_check) return duplicate_check(*this, existing);
    if (!base_only && type == static_cast<std::uint32_t>(DecisionType::PlayerDefeated) &&
        defeated_player != existing.defeated_player) return false;
    const bool compare_count = !base_only &&
        (type == static_cast<std::uint32_t>(DecisionType::PromoteUnit) ||
         type == static_cast<std::uint32_t>(DecisionType::CommandUnits) ||
         type == static_cast<std::uint32_t>(DecisionType::CityRangeAttack));
    return BaseDuplicate(existing) && (!compare_count || count == existing.count);
}

bool Notification::BaseDuplicate(const Notification& existing) const {
    const auto& current_target = promotion ? promotion->GetTarget() : target;
    const auto& other_target = existing.promotion ? existing.promotion->GetTarget() : existing.target;
    return type == existing.type && location == existing.location && current_target == other_target &&
           !allow_duplicates && duplicate_key == existing.duplicate_key;
}

// Linux XP2 RVA 0x2d2e3b0
std::int32_t Notification::GetEndTurnBlocking(const PlayerDecisions& player) const {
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
Notification* PlayerNotifications::Find(std::uint32_t id) {
    auto it = std::ranges::find(records, id, &Notification::id);
    return it == records.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2d30cd0
const Notification* PlayerNotifications::Find(std::uint32_t id) const {
    auto it = std::ranges::find(records, id, &Notification::id);
    return it == records.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2d30fd0
const Notification* PlayerNotifications::FindType(std::uint32_t type) const {
    auto it = std::ranges::find(records, type, &Notification::type);
    return it == records.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2d30d80
const Notification* PlayerNotifications::FindEndTurnBlocking(std::int32_t state,
                                                              const PlayerDecisions& player) const {
    for (const auto& record : records) {
        if (record.GetEndTurnBlocking(player) == state) {
            return &record;
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2d30e20
bool PlayerNotifications::HasEndTurnBlocking(std::int32_t state, const PlayerDecisions& player) const {
    return FindEndTurnBlocking(state, player) != nullptr;
}

// Linux XP2 RVA 0x2d31060
std::int32_t PlayerNotifications::GetEndTurnBlocking(const PlayerDecisions& player) const {
    const Notification* best = nullptr;
    for (const auto& record : records) {
        if (record.IsValidForPhase(player) && record.GetEndTurnBlocking(player) != 0 &&
            (!best || record.GetSeverity() > best->GetSeverity())) {
            best = &record;
        }
    }
    return best ? best->GetEndTurnBlocking(player) : 0;
}

// Linux XP2 RVA 0x2d30ad0
bool PlayerNotifications::IsRedundant(const Notification& candidate, const PlayerDecisions& player) const {
    return !candidate.IsNeeded(player) ||
           std::ranges::any_of(records, [&](const Notification& existing) {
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
Notification* PlayerNotifications::FindAutoActivate(std::int32_t minimum_severity, bool network) {
    return FindAutoActivate(records | std::views::transform([](Notification& n) { return &n; }),
                            minimum_severity, network);
}

// Linux XP2 RVA 0x2d30b90
NotificationTarget PlayerNotifications::Add(Notification record, const PlayerDecisions& player,
                                             NotificationEffects& effects) {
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
void PlayerNotifications::ExpireAllSupersededBy(const Notification& incoming) {
    for (auto& record : records) {
        if (&record != &incoming) record.ExpireIfSupersededBy(incoming);
    }
}

// Linux XP2 RVA 0x2d309f0
bool PlayerNotifications::Activate(std::int32_t player, std::uint32_t id, bool activation_flag,
                                    NotificationEffects& effects) {
    auto it = std::ranges::find(records, id, &Notification::id);
    if (it == records.end()) {
        return false;
    }
    if (!it->IsDismissed()) {
        it->Activate(player, activation_flag, effects);
    }
    return true;
}

// Linux XP2 RVA 0x2d30850
bool PlayerNotifications::Dismiss(std::int32_t player, std::uint32_t id, NotificationEffects& effects) {
    auto it = std::ranges::find(records, id, &Notification::id);
    if (it == records.end()) {
        return false;
    }
    if (!it->IsDismissed()) {
        it->Dismiss(player, effects);
    }
    return true;
}

// Linux XP2 RVA 0x2d31130
void PlayerNotifications::DismissExpired(const PlayerDecisions& player, NotificationEffects& effects) {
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

namespace {

bool IsNotification(NotificationTarget target) {
    return target.IsValid() && target.type == 0x26;
}

} // namespace

// Linux XP2 RVA 0x2722d50
const std::list<Notification>& PlayerNotifications::GetList() const { return records; }

// Linux XP2 RVA 0x2cd02f0
const PlotCoord& Notification::GetLocation() const { return location; }

// Linux XP2 RVA 0x2cd0330
const std::map<std::uint32_t, std::int32_t>& Notification::GetParameters() const { return integers; }

// Linux XP2 RVA 0x2cd0410
std::int32_t Notification::GetAddedTurn() const { return added_turn; }

// Linux XP2 RVA 0x2cd0420
std::int32_t Notification::GetCount() const { return count; }

// Linux XP2 RVA 0x2cd0560
std::int32_t Notification::GetPlayerID() const { return GetID().GetPlayer(); }

// Linux XP2 RVA 0x2d2e1e0
const initialization::Player* Notification::GetPlayer(const initialization::Initializer& game) const {
    return game.GetPlayer(GetPlayerID());
}

// Linux XP2 RVA 0x2d2de80
Notification& Notification::Assign(const Notification& other) {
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
const NotificationManager* NotificationManager::Get(const components::Game& game) {
    return dynamic_cast<const NotificationManager*>(game.GetComponentByIndex(game.notifications_index));
}

// Linux XP2 RVA 0x2d2ec60
NotificationManager* NotificationManager::Edit(components::Game& game) {
    return dynamic_cast<NotificationManager*>(game.EditComponentByIndex(game.notifications_index));
}

// Linux XP2 RVA 0x2d2ec80
void NotificationManager::RegisterComponent(components::Game& game, const char* name, components::Factory create) {
    game.notifications_index = game.RegisterComponent(name, std::move(create));
    game.notifications_hash = initialization::MakeHash(name);
}

// Linux XP2 RVA 0x2d2ed00
std::unique_ptr<NotificationManager> NotificationManager::CreateComponent() {
    return std::make_unique<NotificationManager>();
}

// Linux XP2 RVA 0x2d2f040
NotificationTarget NotificationManager::Send(const Notification& entry, std::span<const AutoDecision> definitions,
                                             const PlayerDecisions& player, const NotificationUpdate& update,
                                             NotificationEffects& effects) {
    if (!IsInitialized() || update.game_uninitializing) return {};
    const auto kind = static_cast<DecisionType>(entry.type);
    const auto it = std::ranges::find(definitions, kind, &AutoDecision::kind);
    if (!AcceptsNotifications(update) || it == definitions.end()) return {};
    auto& destination = EditPlayerNotifications(player.player);
    if (destination.IsRedundant(entry, player)) return {};
    auto copy = Create(*it, PlayerDecisions{}, update, NotificationRequest{.automatic = false});
    if (!copy) return {};
    copy->Assign(entry);
    return destination.Add(std::move(*copy), player, effects);
}

// Linux XP2 RVA 0x2d2e670
void NotificationPool::Clear() { available.clear(); }

// Linux XP2 RVA 0x2d2e660
void Notification::UnregisterDefault(NotificationPool& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d2ef70
void NotificationManager::UnregisterNotifications() {
    if (base_pool) Notification::UnregisterDefault(*base_pool);
}

// Linux XP2 RVA 0x2d7bd50
void NotificationManager::UnregisterXP2Notifications() {
    UnregisterNotifications();
    const auto clear = [this](DecisionType kind, void (*release)(NotificationPool&)) {
        if (const auto it = pools.find(kind); it != pools.end() && it->second) release(*it->second);
    };
    clear(DecisionType::ChooseArtifactPlayer, notification_pools::ChooseArtifactPlayer::Unregister);
    clear(DecisionType::ChooseBelief, notification_pools::ChooseBelief::Unregister);
    clear(DecisionType::ChooseCivic, notification_pools::ChooseCivic::Unregister);
    clear(DecisionType::ChooseDragnetPriority, notification_pools::ChooseDragnetPriority::Unregister);
    clear(DecisionType::ChooseEscapeRoute, notification_pools::ChooseEscapeRoute::Unregister);
    clear(DecisionType::ChooseCityProduction, notification_pools::ChooseCityProduction::Unregister);
    clear(DecisionType::ChoosePantheon, notification_pools::ChoosePantheon::Unregister);
    clear(DecisionType::ChooseReligion, notification_pools::ChooseReligion::Unregister);
    clear(DecisionType::ChooseTech, notification_pools::ChooseTech::Unregister);
    clear(DecisionType::ClaimGreatPerson, notification_pools::ClaimGreatPerson::Unregister);
    clear(DecisionType::ConsiderGovernmentChange, notification_pools::ConsiderGovernmentChange::Unregister);
    clear(DecisionType::ConsiderRazeCity, notification_pools::ConsiderRazeCity::Unregister);
    clear(DecisionType::CommandUnits, notification_pools::CommandUnits::Unregister);
    clear(DecisionType::CityRangeAttack, notification_pools::CityRangeAttack::Unregister);
    clear(DecisionType::FillCivicSlot, notification_pools::FillCivicSlot::Unregister);
    clear(DecisionType::GiveInfluenceToken, notification_pools::GiveInfluenceToken::Unregister);
    clear(DecisionType::PromoteUnit, notification_pools::PromoteUnit::Unregister);
    clear(DecisionType::DiplomacySession, notification_pools::DiplomacySession::Unregister);
    clear(DecisionType::PlayerDefeated, notification_pools::PlayerDefeated::Unregister);
    clear(static_cast<DecisionType>(0x492b0432u), notification_pools::ReciprocalPlayer::Unregister);
    clear(static_cast<DecisionType>(0xf94c970du), notification_pools::BoostCivic::Unregister);
    clear(static_cast<DecisionType>(0x223fbe46u), notification_pools::BoostTech::Unregister);
    clear(static_cast<DecisionType>(0xb73826b0u), notification_pools::CivicDiscovered::Unregister);
    clear(static_cast<DecisionType>(0x715a6581u), notification_pools::TechDiscovered::Unregister);
    clear(static_cast<DecisionType>(0x0c19b649u), notification_pools::PrideMomentRecorded::Unregister);
    clear(DecisionType::GovernorAppointment, notification_pools::GovernorAppointment::Unregister);
    clear(DecisionType::GovernorOpportunity, notification_pools::GovernorOpportunity::Unregister);
    clear(DecisionType::GovernorPromotionNotification, notification_pools::GovernorPromotionNotification::Unregister);
    clear(DecisionType::GovernorIdleNotification, notification_pools::GovernorIdleNotification::Unregister);
    clear(DecisionType::ConsiderDisloyalCity, notification_pools::ConsiderDisloyalCity::Unregister);
    clear(DecisionType::AcknowledgeEmergency, notification_pools::AcknowledgeEmergency::Unregister);
    clear(static_cast<DecisionType>(0xb5dc4ce3u), notification_pools::EmergencyHappenings::Unregister);
    clear(DecisionType::CommemorationAvailable, [](NotificationPool& pool) { pool.Clear(); });
    clear(static_cast<DecisionType>(0xb620cc6au), notification_pools::DedicationQuest::Unregister);
    clear(DecisionType::ForeignCityBecameFreeCity, notification_pools::ForeignCityBecameFreeCity::Unregister);
    clear(DecisionType::ConsiderCongress, notification_pools::ConsiderCongress::Unregister);
    clear(DecisionType::CongressInSession, notification_pools::CongressInSession::Unregister);
    clear(DecisionType::CongressResults, notification_pools::CongressResults::Unregister);
}

// Linux XP2 RVA 0x2d2ee00
void NotificationManager::Initialize(bool has_game) {
    game_attached = has_game;
    for (std::size_t i = 0; i < players.size(); ++i) {
        players[i] = CreatePlayerNotification();
        players[i].Initialize(static_cast<std::int32_t>(i));
    }
    initialized = true;
    pools.clear();
    base_pool = std::make_shared<NotificationPool>();
    creators.clear();
    // Stock subclass registrations represented by this simulator.
    for (const auto kind : {DecisionType::ChooseCityProduction, DecisionType::ChooseTech,
                            DecisionType::ChooseCivic, DecisionType::CommandUnits,
                            DecisionType::ConsiderRazeCity, DecisionType::FillCivicSlot,
                            DecisionType::CityRangeAttack, DecisionType::ConsiderGovernmentChange,
                            DecisionType::AcknowledgeEmergency, DecisionType::ChooseArtifactPlayer,
                            DecisionType::ChooseBelief, DecisionType::ChooseDragnetPriority,
                            DecisionType::ChooseEscapeRoute, DecisionType::ChoosePantheon,
                            DecisionType::ChooseReligion, DecisionType::ClaimGreatPerson,
                            DecisionType::CommemorationAvailable, DecisionType::CongressInSession,
                            DecisionType::CongressResults, DecisionType::ConsiderCongress,
                            DecisionType::ConsiderDisloyalCity, DecisionType::ForeignCityBecameFreeCity,
                            DecisionType::GiveInfluenceToken, DecisionType::GovernorAppointment,
                            DecisionType::GovernorIdleNotification, DecisionType::GovernorOpportunity,
                            DecisionType::GovernorPromotionNotification, DecisionType::PlayerDefeated}) {
        pools[kind] = std::make_shared<NotificationPool>();
        Register(kind, [pool = pools.at(kind)](
                           const AutoDecision& definition, const PlayerDecisions& player,
                           const NotificationRequest& request) {
            return Notification::Create(pool, definition, player, false, request);
        });
    }
    PromoteUnit::Register(*this);
    reporting::RegisterDuplicateChecks(*this);
}

// Linux XP2 RVA 0x2d2f7d0
bool NotificationManager::Register(DecisionType kind, Creator creator) {
    creators.emplace(kind, std::move(creator));
    return true;
}

// Linux XP2 RVA 0x2d2eef0
void NotificationManager::Uninitialize() {
    for (auto& player : players) player.Uninitialize();
    initialized = false;
    UnregisterXP2Notifications();
    pools.clear();
    creators.clear();
    base_pool.reset();
}

// Linux XP2 RVA 0x2d2f000
bool NotificationManager::AcceptsNotifications(const NotificationUpdate& update) const {
    return IsInitialized() && !update.game_uninitializing && update.configured_human;
}

// Linux XP2 RVA 0x2d2f350
const PlayerNotifications& NotificationManager::GetPlayerNotifications(std::int32_t player) const {
    return players.at(player);
}

// Linux XP2 RVA 0x2d2fa90
PlayerNotifications& NotificationManager::EditPlayerNotifications(std::int32_t player) {
    return players.at(player);
}

// Linux XP2 RVA 0x2d2f700
std::optional<Notification> NotificationManager::Create(const AutoDecision& definition,
                                                       const PlayerDecisions& player,
                                                       const NotificationUpdate& update,
                                                       const NotificationRequest& request) const {
    if (!IsInitialized() || update.game_uninitializing) return {};
    const auto creator = creators.find(definition.kind);
    if (creator != creators.end() && creator->second) {
        if (auto record = creator->second(definition, player, request)) return record;
    }
    return Notification::Create(base_pool, definition, player, true, request);
}

// Linux XP2 RVA 0x2d2f120
NotificationTarget NotificationManager::Send(std::optional<Notification> record, bool has_definition,
                                             const PlayerDecisions& player, const NotificationUpdate& update,
                                             NotificationEffects& effects) {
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
const Notification* NotificationManager::Find(NotificationTarget target) const {
    return IsNotification(target) ? GetPlayerNotifications(target.owner).Find(target.id) : nullptr;
}

// Linux XP2 RVA 0x2d2f270
bool NotificationManager::Activate(NotificationTarget target, NotificationEffects& effects) {
    return IsNotification(target) &&
           EditPlayerNotifications(target.owner).Activate(target.owner, target.id, false, effects);
}

// Linux XP2 RVA 0x2d2f2d0
bool NotificationManager::Dismiss(NotificationTarget target, NotificationEffects& effects) {
    return IsNotification(target) &&
           EditPlayerNotifications(target.owner).Dismiss(target.owner, target.id, effects);
}

// Linux XP2 RVA 0x2d2f480
const Notification* NotificationManager::FindType(std::uint32_t type, std::int32_t player) const {
    return player == -1 ? nullptr : GetPlayerNotifications(player).FindType(type);
}

// The same lookup on a mutable manager permits a subclass to update its group.
Notification* NotificationManager::FindType(std::uint32_t type, std::int32_t player) {
    return const_cast<Notification*>(std::as_const(*this).FindType(type, player));
}

// Linux XP2 RVA 0x2d2f430
const Notification* NotificationManager::FindEndTurnBlocking(std::int32_t state,
                                                             const PlayerDecisions& player) const {
    return player.player == -1 ? nullptr : GetPlayerNotifications(player.player).FindEndTurnBlocking(state, player);
}

// Linux XP2 RVA 0x2d2f450
bool NotificationManager::HasEndTurnBlocking(std::int32_t state, const PlayerDecisions& player) const {
    return player.player != -1 && GetPlayerNotifications(player.player).HasEndTurnBlocking(state, player);
}

// Linux XP2 RVA 0x2d2f330
std::int32_t NotificationManager::GetEndTurnBlocking(const PlayerDecisions& player) const {
    return GetPlayerNotifications(player.player).GetEndTurnBlocking(player);
}

// Linux XP2 RVA 0x2d2f4b0
void NotificationManager::SendAutoNotify(const PlayerDecisions& player, const NotificationUpdate& update,
                                         NotificationEffects& effects) {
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
void NotificationManager::ProcessAutoActivate(std::int32_t player, const NotificationUpdate& update,
                                              NotificationEffects& effects) {
    if (!AcceptsNotifications(update) || !update.turn_active) return;
    auto& owner = EditPlayerNotifications(player);
    const auto threshold = update.network ? 3 : 0;
    Notification* previous = nullptr;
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
void NotificationManager::DismissExpired(const PlayerDecisions& player, NotificationEffects& effects) {
    EditPlayerNotifications(player.player).DismissExpired(player, effects);
}

// Linux XP2 RVA 0x2d2f640
void NotificationManager::Cleanup(std::int32_t player) {
    EditPlayerNotifications(player).Cleanup();
}

// Linux XP2 RVA 0x2d2f360
void NotificationManager::Update(const PlayerDecisions& player, const NotificationUpdate& update,
                                 NotificationEffects& effects) {
    SendAutoNotify(player, update, effects);
    if (!update.play_by_cloud || (game_attached && player.player == update.local_player))
        ProcessAutoActivate(player.player, update, effects);
    DismissExpired(player, effects);
    Cleanup(player.player);
}

// Linux XP2 RVA 0x2b5bd70
std::int32_t NotificationManager::UpdateEndTurnBlockingState(std::int32_t& state, bool refresh,
                                                             const PlayerDecisions& player,
                                                             const NotificationUpdate& update,
                                                             NotificationEffects& effects) {
    auto next = GetEndTurnBlocking(player);
    if (refresh) {
        Update(player, update, effects);
        next = GetEndTurnBlocking(player);
    }
    SetEndTurnBlockingState(state, next, update.local_player == player.player, effects);
    return state;
}

// Linux XP2 RVA 0x2b5be10
void NotificationManager::SetEndTurnBlockingState(std::int32_t& state, std::int32_t next,
                                                  bool local, NotificationEffects& effects) {
    if (state == next) return;
    const auto previous = state;
    state = next;
    if (local) effects.LocalBlockingChanged(previous, next);
}

} // namespace c6

#if 0 // XP2 scaffold
// GameCore::Player::ComponentID
// XP2 pending 0x1fe21f0
c6::NotificationTarget::NotificationTarget() {
    throw "TODO: reconstruct 0x1fe21f0";
}
// XP2 pending 0x1fe4710
c6::NotificationTarget::NotificationTarget(GameCore::PlayerTypes playerID, uint objectID, c6::NotificationTarget::Type eType) {
    throw "TODO: reconstruct 0x1fe4710";
}
// XP2 pending 0x1ff8e80
c6::NotificationTarget::NotificationTarget(const GameCore::Player::ComponentID & rhs) {
    throw "TODO: reconstruct 0x1ff8e80";
}
// XP2 pending 0x2697520
c6::NotificationTarget::NotificationTarget(const GameCore::Player::ComponentID * prhs) {
    throw "TODO: reconstruct 0x2697520";
}
// XP2 pending 0x1fd0e20
c6::NotificationTarget::NotificationTarget(uint64 newBits) {
    throw "TODO: reconstruct 0x1fd0e20";
}
// XP2 pending 0x1fcd6d0
GameCore::Player::ComponentID & c6::NotificationTarget::operator=(const GameCore::Player::ComponentID & rhs) {
    throw "TODO: reconstruct 0x1fcd6d0";
}
// XP2 pending 0x2d56260
AutoVariableString c6::NotificationTarget::toString() const {
    throw "TODO: reconstruct 0x2d56260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::AcknowledgeEmergency
// XP2 pending 0x2d28fc0
GameCore::Reporting::Notification::AcknowledgeEmergency::~AcknowledgeEmergency() {
    throw "TODO: reconstruct 0x2d28fc0";
}
// XP2 pending 0x2d28e10
GameCore::Reporting::Notification::AcknowledgeEmergency::AcknowledgeEmergency() {
    throw "TODO: reconstruct 0x2d28e10";
}
// XP2 pending 0x2d28ed0
void GameCore::Reporting::Notification::AcknowledgeEmergency::Register() {
    throw "TODO: reconstruct 0x2d28ed0";
}
// XP2 pending 0x2d28eb0
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::AcknowledgeEmergency::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d28eb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ChooseArtifactPlayer
// XP2 pending 0x2d295c0
GameCore::Reporting::Notification::ChooseArtifactPlayer::~ChooseArtifactPlayer() {
    throw "TODO: reconstruct 0x2d295c0";
}
// XP2 pending 0x2d293a0
GameCore::Reporting::Notification::ChooseArtifactPlayer::ChooseArtifactPlayer() {
    throw "TODO: reconstruct 0x2d293a0";
}
// XP2 pending 0x2d29500
void GameCore::Reporting::Notification::ChooseArtifactPlayer::Register() {
    throw "TODO: reconstruct 0x2d29500";
}
// XP2 pending 0x2d294e0
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::ChooseArtifactPlayer::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d294e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ChooseBelief
// XP2 pending 0x2d29780
GameCore::Reporting::Notification::ChooseBelief::~ChooseBelief() {
    throw "TODO: reconstruct 0x2d29780";
}
// XP2 pending 0x2d295e0
GameCore::Reporting::Notification::ChooseBelief::ChooseBelief() {
    throw "TODO: reconstruct 0x2d295e0";
}
// XP2 pending 0x2d296c0
void GameCore::Reporting::Notification::ChooseBelief::Register() {
    throw "TODO: reconstruct 0x2d296c0";
}
// XP2 pending 0x2d296a0
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::ChooseBelief::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d296a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ChooseCityProduction
// XP2 pending 0x2d29960
c6::Notification::~Notification() {
    throw "TODO: reconstruct 0x2d29960";
}
// XP2 pending 0x2d298a0
void c6::Notification::Register() {
    throw "TODO: reconstruct 0x2d298a0";
}
// XP2 pending 0x2d29880
GameCore::Reporting::Notification::Instance * c6::Notification::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d29880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ChooseCivic
// XP2 pending 0x2d29bd0
c6::Notification::~Notification() {
    throw "TODO: reconstruct 0x2d29bd0";
}
// XP2 pending 0x2d29a70
void c6::Notification::Register() {
    throw "TODO: reconstruct 0x2d29a70";
}
// XP2 pending 0x2d29a50
GameCore::Reporting::Notification::Instance * c6::Notification::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d29a50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ChooseDragnetPriority
// XP2 pending 0x2d29d60
GameCore::Reporting::Notification::ChooseDragnetPriority::~ChooseDragnetPriority() {
    throw "TODO: reconstruct 0x2d29d60";
}
// XP2 pending 0x2d29bf0
GameCore::Reporting::Notification::ChooseDragnetPriority::ChooseDragnetPriority() {
    throw "TODO: reconstruct 0x2d29bf0";
}
// XP2 pending 0x2d29ca0
void GameCore::Reporting::Notification::ChooseDragnetPriority::Register() {
    throw "TODO: reconstruct 0x2d29ca0";
}
// XP2 pending 0x2d29c80
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::ChooseDragnetPriority::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d29c80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ChooseEscapeRoute
// XP2 pending 0x2d29f00
GameCore::Reporting::Notification::ChooseEscapeRoute::~ChooseEscapeRoute() {
    throw "TODO: reconstruct 0x2d29f00";
}
// XP2 pending 0x2d29d80
GameCore::Reporting::Notification::ChooseEscapeRoute::ChooseEscapeRoute() {
    throw "TODO: reconstruct 0x2d29d80";
}
// XP2 pending 0x2d29e40
void GameCore::Reporting::Notification::ChooseEscapeRoute::Register() {
    throw "TODO: reconstruct 0x2d29e40";
}
// XP2 pending 0x2d29e20
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::ChooseEscapeRoute::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d29e20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ChoosePantheon
// XP2 pending 0x2d2a0b0
GameCore::Reporting::Notification::ChoosePantheon::~ChoosePantheon() {
    throw "TODO: reconstruct 0x2d2a0b0";
}
// XP2 pending 0x2d29f20
GameCore::Reporting::Notification::ChoosePantheon::ChoosePantheon() {
    throw "TODO: reconstruct 0x2d29f20";
}
// XP2 pending 0x2d29ff0
void GameCore::Reporting::Notification::ChoosePantheon::Register() {
    throw "TODO: reconstruct 0x2d29ff0";
}
// XP2 pending 0x2d29fd0
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::ChoosePantheon::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d29fd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ChooseReligion
// XP2 pending 0x2d2a2b0
GameCore::Reporting::Notification::ChooseReligion::~ChooseReligion() {
    throw "TODO: reconstruct 0x2d2a2b0";
}
// XP2 pending 0x2d2a0d0
GameCore::Reporting::Notification::ChooseReligion::ChooseReligion() {
    throw "TODO: reconstruct 0x2d2a0d0";
}
// XP2 pending 0x2d2a1f0
void GameCore::Reporting::Notification::ChooseReligion::Register() {
    throw "TODO: reconstruct 0x2d2a1f0";
}
// XP2 pending 0x2d2a1d0
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::ChooseReligion::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d2a1d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ChooseTech
// XP2 pending 0x2d2a490
c6::Notification::~Notification() {
    throw "TODO: reconstruct 0x2d2a490";
}
// XP2 pending 0x2d2a3d0
void c6::Notification::Register() {
    throw "TODO: reconstruct 0x2d2a3d0";
}
// XP2 pending 0x2d2a3b0
GameCore::Reporting::Notification::Instance * c6::Notification::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d2a3b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::CityRangeAttack
// XP2 pending 0x2d2a660
c6::CityRangeAttackNotice::~CityRangeAttackNotice() {
    throw "TODO: reconstruct 0x2d2a660";
}
// XP2 pending 0x2d2a4b0
c6::CityRangeAttackNotice::CityRangeAttackNotice() {
    throw "TODO: reconstruct 0x2d2a4b0";
}
// XP2 pending 0x2d2a5a0
void c6::CityRangeAttackNotice::Register() {
    throw "TODO: reconstruct 0x2d2a5a0";
}
// XP2 pending 0x2d2a580
GameCore::Reporting::Notification::Instance * c6::CityRangeAttackNotice::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d2a580";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ClaimGreatPerson
// XP2 pending 0x2d2a9a0
GameCore::Reporting::Notification::ClaimGreatPerson::~ClaimGreatPerson() {
    throw "TODO: reconstruct 0x2d2a9a0";
}
// XP2 pending 0x2d2a810
GameCore::Reporting::Notification::ClaimGreatPerson::ClaimGreatPerson() {
    throw "TODO: reconstruct 0x2d2a810";
}
// XP2 pending 0x2d2a8e0
void GameCore::Reporting::Notification::ClaimGreatPerson::Register() {
    throw "TODO: reconstruct 0x2d2a8e0";
}
// XP2 pending 0x2d2a8c0
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::ClaimGreatPerson::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d2a8c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::CommandUnits
// XP2 pending 0x2d2abd0
c6::Notification::~Notification() {
    throw "TODO: reconstruct 0x2d2abd0";
}
// XP2 pending 0x2d2ab10
void c6::Notification::Register() {
    throw "TODO: reconstruct 0x2d2ab10";
}
// XP2 pending 0x2d2aaf0
GameCore::Reporting::Notification::Instance * c6::Notification::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d2aaf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::CongressInSession
// XP2 pending 0x2d2af30
GameCore::Reporting::Notification::CongressInSession::~CongressInSession() {
    throw "TODO: reconstruct 0x2d2af30";
}
// XP2 pending 0x2d2ada0
GameCore::Reporting::Notification::CongressInSession::CongressInSession() {
    throw "TODO: reconstruct 0x2d2ada0";
}
// XP2 pending 0x2d2ade0
void GameCore::Reporting::Notification::CongressInSession::Register() {
    throw "TODO: reconstruct 0x2d2ade0";
}
// XP2 pending 0x2d2adc0
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::CongressInSession::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d2adc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::CongressResults
// XP2 pending 0x2d2b090
GameCore::Reporting::Notification::CongressResults::~CongressResults() {
    throw "TODO: reconstruct 0x2d2b090";
}
// XP2 pending 0x2d2af50
GameCore::Reporting::Notification::CongressResults::CongressResults() {
    throw "TODO: reconstruct 0x2d2af50";
}
// XP2 pending 0x2d2af90
void GameCore::Reporting::Notification::CongressResults::Register() {
    throw "TODO: reconstruct 0x2d2af90";
}
// XP2 pending 0x2d2af70
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::CongressResults::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d2af70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ConsiderCongress
// XP2 pending 0x2d2b2e0
GameCore::Reporting::Notification::ConsiderCongress::~ConsiderCongress() {
    throw "TODO: reconstruct 0x2d2b2e0";
}
// XP2 pending 0x2d2b0b0
GameCore::Reporting::Notification::ConsiderCongress::ConsiderCongress() {
    throw "TODO: reconstruct 0x2d2b0b0";
}
// XP2 pending 0x2d2b210
void GameCore::Reporting::Notification::ConsiderCongress::Register() {
    throw "TODO: reconstruct 0x2d2b210";
}
// XP2 pending 0x2d2b1f0
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::ConsiderCongress::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d2b1f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ConsiderDisloyalCity
// XP2 pending 0x2d2b500
GameCore::Reporting::Notification::ConsiderDisloyalCity::~ConsiderDisloyalCity() {
    throw "TODO: reconstruct 0x2d2b500";
}
// XP2 pending 0x2d2b300
GameCore::Reporting::Notification::ConsiderDisloyalCity::ConsiderDisloyalCity() {
    throw "TODO: reconstruct 0x2d2b300";
}
// XP2 pending 0x2d2b440
void GameCore::Reporting::Notification::ConsiderDisloyalCity::Register() {
    throw "TODO: reconstruct 0x2d2b440";
}
// XP2 pending 0x2d2b420
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::ConsiderDisloyalCity::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d2b420";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ConsiderGovernmentChange
// XP2 pending 0x2d2b6f0
c6::ConsiderGovernmentChange::~ConsiderGovernmentChange() {
    throw "TODO: reconstruct 0x2d2b6f0";
}
// XP2 pending 0x2d2b520
c6::ConsiderGovernmentChange::ConsiderGovernmentChange() {
    throw "TODO: reconstruct 0x2d2b520";
}
// XP2 pending 0x2d2b630
void c6::ConsiderGovernmentChange::Register() {
    throw "TODO: reconstruct 0x2d2b630";
}
// XP2 pending 0x2d2b610
GameCore::Reporting::Notification::Instance * c6::ConsiderGovernmentChange::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d2b610";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ConsiderRazeCity
// XP2 pending 0x2d2b910
c6::Notification::~Notification() {
    throw "TODO: reconstruct 0x2d2b910";
}
// XP2 pending 0x2d2b710
c6::Notification::Notification() {
    throw "TODO: reconstruct 0x2d2b710";
}
// XP2 pending 0x2d2b850
void c6::Notification::Register() {
    throw "TODO: reconstruct 0x2d2b850";
}
// XP2 pending 0x2d2b830
GameCore::Reporting::Notification::Instance * c6::Notification::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d2b830";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::DiplomacySession
// XP2 pending 0x2d2c5a0
c6::DiplomacyNotification::~DiplomacyNotification() {
    throw "TODO: reconstruct 0x2d2c5a0";
}
// XP2 pending 0x2d2bb10
c6::DiplomacyNotification::DiplomacyNotification() {
    throw "TODO: reconstruct 0x2d2bb10";
}
// XP2 pending 0x2d2c0f0
GameCore::Diplomacy::Action::Types::Type c6::DiplomacyNotification::GetActionType() const {
    throw "TODO: reconstruct 0x2d2c0f0";
}
// XP2 pending 0x2d2c450
void c6::DiplomacyNotification::Register() {
    throw "TODO: reconstruct 0x2d2c450";
}
// XP2 pending 0x2d2c160
GameCore::Diplomacy::SessionID c6::DiplomacyNotification::GetSessionID() const {
    throw "TODO: reconstruct 0x2d2c160";
}
// XP2 pending 0x2d2c430
GameCore::Reporting::Notification::Instance * c6::DiplomacyNotification::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d2c430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::FillCivicSlot
// XP2 pending 0x2d2cb00
c6::FillCivicSlot::~FillCivicSlot() {
    throw "TODO: reconstruct 0x2d2cb00";
}
// XP2 pending 0x2d2c8f0
c6::FillCivicSlot::FillCivicSlot() {
    throw "TODO: reconstruct 0x2d2c8f0";
}
// XP2 pending 0x2d2ca20
void c6::FillCivicSlot::Register() {
    throw "TODO: reconstruct 0x2d2ca20";
}
// XP2 pending 0x2d2ca00
GameCore::Reporting::Notification::Instance * c6::FillCivicSlot::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d2ca00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::GiveInfluenceToken
// XP2 pending 0x2d2ce70
GameCore::Reporting::Notification::GiveInfluenceToken::~GiveInfluenceToken() {
    throw "TODO: reconstruct 0x2d2ce70";
}
// XP2 pending 0x2d2ccd0
GameCore::Reporting::Notification::GiveInfluenceToken::GiveInfluenceToken() {
    throw "TODO: reconstruct 0x2d2ccd0";
}
// XP2 pending 0x2d2cdb0
void GameCore::Reporting::Notification::GiveInfluenceToken::Register() {
    throw "TODO: reconstruct 0x2d2cdb0";
}
// XP2 pending 0x2d2cd90
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::GiveInfluenceToken::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d2cd90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::GovernorAppointment
// XP2 pending 0x2d2d030
GameCore::Reporting::Notification::GovernorAppointment::~GovernorAppointment() {
    throw "TODO: reconstruct 0x2d2d030";
}
// XP2 pending 0x2d2ce90
GameCore::Reporting::Notification::GovernorAppointment::GovernorAppointment() {
    throw "TODO: reconstruct 0x2d2ce90";
}
// XP2 pending 0x2d2cf70
void GameCore::Reporting::Notification::GovernorAppointment::Register() {
    throw "TODO: reconstruct 0x2d2cf70";
}
// XP2 pending 0x2d2cf50
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::GovernorAppointment::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d2cf50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::GovernorIdleNotification
// XP2 pending 0x2d2d1e0
GameCore::Reporting::Notification::GovernorIdleNotification::~GovernorIdleNotification() {
    throw "TODO: reconstruct 0x2d2d1e0";
}
// XP2 pending 0x2d2d050
GameCore::Reporting::Notification::GovernorIdleNotification::GovernorIdleNotification() {
    throw "TODO: reconstruct 0x2d2d050";
}
// XP2 pending 0x2d2d120
void GameCore::Reporting::Notification::GovernorIdleNotification::Register() {
    throw "TODO: reconstruct 0x2d2d120";
}
// XP2 pending 0x2d2d100
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::GovernorIdleNotification::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d2d100";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::GovernorOpportunity
// XP2 pending 0x2d2d3a0
GameCore::Reporting::Notification::GovernorOpportunity::~GovernorOpportunity() {
    throw "TODO: reconstruct 0x2d2d3a0";
}
// XP2 pending 0x2d2d200
GameCore::Reporting::Notification::GovernorOpportunity::GovernorOpportunity() {
    throw "TODO: reconstruct 0x2d2d200";
}
// XP2 pending 0x2d2d2e0
void GameCore::Reporting::Notification::GovernorOpportunity::Register() {
    throw "TODO: reconstruct 0x2d2d2e0";
}
// XP2 pending 0x2d2d2c0
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::GovernorOpportunity::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d2d2c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::GovernorPromotionNotification
// XP2 pending 0x2d2d560
GameCore::Reporting::Notification::GovernorPromotionNotification::~GovernorPromotionNotification() {
    throw "TODO: reconstruct 0x2d2d560";
}
// XP2 pending 0x2d2d3c0
GameCore::Reporting::Notification::GovernorPromotionNotification::GovernorPromotionNotification() {
    throw "TODO: reconstruct 0x2d2d3c0";
}
// XP2 pending 0x2d2d4a0
void GameCore::Reporting::Notification::GovernorPromotionNotification::Register() {
    throw "TODO: reconstruct 0x2d2d4a0";
}
// XP2 pending 0x2d2d480
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::GovernorPromotionNotification::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d2d480";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::Instance
// XP2 pending 0x2d2d780
c6::Notification::~Notification() {
    throw "TODO: reconstruct 0x2d2d780";
}
// XP2 pending 0x2d2d7c0
c6::Notification::~Notification() {
    throw "TODO: reconstruct 0x2d2d7c0";
}
// XP2 pending 0x2722dc0
GameCore::Notifications::Types c6::Notification::GetType() const {
    throw "TODO: reconstruct 0x2722dc0";
}
// XP2 pending 0x2cd04f0
GameCore::Notifications::Group::Types c6::Notification::GetGroup() const {
    throw "TODO: reconstruct 0x2cd04f0";
}
// XP2 pending 0x2cd0640
bool c6::Notification::IsAutoNotify() const {
    throw "TODO: reconstruct 0x2cd0640";
}
// XP2 pending 0x2d2e500
bool c6::Notification::IsVisibleInUI() const {
    throw "TODO: reconstruct 0x2d2e500";
}
// XP2 pending 0x2d2e550
bool c6::Notification::IsIconDisplayable() const {
    throw "TODO: reconstruct 0x2d2e550";
}
// XP2 pending 0x2cd0310
Localization::String & c6::Notification::GetMessageA() const {
    throw "TODO: reconstruct 0x2cd0310";
}
// XP2 pending 0x2cd0320
Localization::String & c6::Notification::GetSummary() const {
    throw "TODO: reconstruct 0x2cd0320";
}
// XP2 pending 0x2cd0650
bool c6::Notification::IsLocationValid() const {
    throw "TODO: reconstruct 0x2cd0650";
}
// XP2 pending 0x2cd0490
int c6::Notification::GetExpireTurn() const {
    throw "TODO: reconstruct 0x2cd0490";
}
// XP2 pending 0x2d2df60
bool c6::Notification::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x2d2df60";
}
// XP2 pending 0x2d2e0b0
bool c6::Notification::Write(Serialization::OStream & writeTo) const {
    throw "TODO: reconstruct 0x2d2e0b0";
}
// XP2 pending 0x2d2e4a0
void c6::Notification::SetPool(GameCore::Reporting::Notification::PoolType * pkPool) {
    throw "TODO: reconstruct 0x2d2e4a0";
}
// XP2 pending 0x2d2e650
void c6::Notification::RegisterDefault() {
    throw "TODO: reconstruct 0x2d2e650";
}
// XP2 pending 0x2d2e630
GameCore::Reporting::Notification::Instance * c6::Notification::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d2e630";
}
// XP2 pending 0x2d2e430
void c6::Notification::SetAddedTurn(int iTurn) {
    throw "TODO: reconstruct 0x2d2e430";
}
// XP2 pending 0x2d2e440
void c6::Notification::SetExpireTurnDelta(int iTurnDelta) {
    throw "TODO: reconstruct 0x2d2e440";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::Manager
// XP2 pending 0x2d2ed70
c6::NotificationManager::NotificationManager() {
    throw "TODO: reconstruct 0x2d2ed70";
}
// XP2 pending 0x2d2edb0
c6::NotificationManager::~NotificationManager() {
    throw "TODO: reconstruct 0x2d2edb0";
}
// XP2 pending 0x2d2ede0
c6::NotificationManager::~NotificationManager() {
    throw "TODO: reconstruct 0x2d2ede0";
}
// XP2 pending 0x2d2ef30
void c6::NotificationManager::Reset() {
    throw "TODO: reconstruct 0x2d2ef30";
}
// XP2 pending 0x2d2f650
bool c6::NotificationManager::RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence) {
    throw "TODO: reconstruct 0x2d2f650";
}
// XP2 pending 0x2d2ef60
void c6::NotificationManager::RegisterNotifications() {
    throw "TODO: reconstruct 0x2d2ef60";
}
// XP2 pending 0x2d2f690
void c6::NotificationManager::RestoreVisualState(GameCore::PlayerTypes ePlayer) {
    throw "TODO: reconstruct 0x2d2f690";
}
// XP2 pending 0x2d2f820
bool c6::NotificationManager::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x2d2f820";
}
// XP2 pending 0x2d2f890
bool c6::NotificationManager::Write(Serialization::OStream & writeTo) {
    throw "TODO: reconstruct 0x2d2f890";
}
// XP2 pending 0x2d2f900
void c6::NotificationManager::RegisterParameters() {
    throw "TODO: reconstruct 0x2d2f900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::PlayerDefeated
// XP2 pending 0x2d31600
GameCore::Reporting::Notification::PlayerDefeated::~PlayerDefeated() {
    throw "TODO: reconstruct 0x2d31600";
}
// XP2 pending 0x2d313d0
GameCore::Reporting::Notification::PlayerDefeated::PlayerDefeated() {
    throw "TODO: reconstruct 0x2d313d0";
}
// XP2 pending 0x2d31540
void GameCore::Reporting::Notification::PlayerDefeated::Register() {
    throw "TODO: reconstruct 0x2d31540";
}
// XP2 pending 0x2d31520
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::PlayerDefeated::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d31520";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::PlayerNotifications
// XP2 pending 0x2d2fa80
c6::PlayerNotifications::PlayerNotifications() {
    throw "TODO: reconstruct 0x2d2fa80";
}
// XP2 pending 0x2d2fe90
c6::PlayerNotifications::~PlayerNotifications() {
    throw "TODO: reconstruct 0x2d2fe90";
}
// XP2 pending 0x2d312b0
void c6::PlayerNotifications::RestoreVisualState() {
    throw "TODO: reconstruct 0x2d312b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::PromoteUnit
// XP2 pending 0x2d31df0
c6::PromoteUnit::~PromoteUnit() {
    throw "TODO: reconstruct 0x2d31df0";
}
// XP2 pending 0x2d31e20
c6::PromoteUnit::~PromoteUnit() {
    throw "TODO: reconstruct 0x2d31e20";
}
// XP2 pending 0x2d317b0
c6::PromoteUnit::PromoteUnit() {
    throw "TODO: reconstruct 0x2d317b0";
}
#endif // XP2 scaffold
