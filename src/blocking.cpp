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
    clear(DecisionType::CommemorationAvailable, quests::CommemorationAvailable::Unregister);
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
    /* XP2 assembly
    0x1fe21f0: movabs rax,0xffffffff0000ffff
    0x1fe21fa: mov    QWORD PTR [rdi],rax
    0x1fe21fd: ret
    */
    throw "TODO: reconstruct 0x1fe21f0";
}
// XP2 pending 0x1fe4710
c6::NotificationTarget::NotificationTarget(GameCore::PlayerTypes playerID, uint objectID, c6::NotificationTarget::Type eType) {
    /* XP2 assembly
    0x1fe4710: mov    WORD PTR [rdi],si
    0x1fe4713: mov    WORD PTR [rdi+0x2],cx
    0x1fe4717: mov    DWORD PTR [rdi+0x4],edx
    0x1fe471a: ret
    */
    throw "TODO: reconstruct 0x1fe4710";
}
// XP2 pending 0x1ff8e80
c6::NotificationTarget::NotificationTarget(const GameCore::Player::ComponentID & rhs) {
    /* XP2 assembly
    0x1ff8e80: movzx  eax,WORD PTR [rsi]
    0x1ff8e83: mov    WORD PTR [rdi],ax
    0x1ff8e86: movzx  eax,WORD PTR [rsi+0x2]
    0x1ff8e8a: mov    WORD PTR [rdi+0x2],ax
    0x1ff8e8e: mov    eax,DWORD PTR [rsi+0x4]
    0x1ff8e91: mov    DWORD PTR [rdi+0x4],eax
    0x1ff8e94: ret
    */
    throw "TODO: reconstruct 0x1ff8e80";
}
// XP2 pending 0x2697520
c6::NotificationTarget::NotificationTarget(const GameCore::Player::ComponentID * prhs) {
    /* XP2 assembly
    0x2697520: movabs rax,0xffffffff0000ffff
    0x269752a: mov    QWORD PTR [rdi],rax
    0x269752d: test   rsi,rsi
    0x2697530: je     2697546
    0x2697532: movzx  eax,WORD PTR [rsi]
    0x2697535: mov    WORD PTR [rdi],ax
    0x2697538: movzx  eax,WORD PTR [rsi+0x2]
    0x269753c: mov    WORD PTR [rdi+0x2],ax
    0x2697540: mov    eax,DWORD PTR [rsi+0x4]
    0x2697543: mov    DWORD PTR [rdi+0x4],eax
    0x2697546: ret
    */
    throw "TODO: reconstruct 0x2697520";
}
// XP2 pending 0x1fd0e20
c6::NotificationTarget::NotificationTarget(uint64 newBits) {
    /* XP2 assembly
    0x1fd0e20: mov    QWORD PTR [rdi],rsi
    0x1fd0e23: ret
    */
    throw "TODO: reconstruct 0x1fd0e20";
}
// XP2 pending 0x1fcd6d0
GameCore::Player::ComponentID & c6::NotificationTarget::operator=(const GameCore::Player::ComponentID & rhs) {
    /* XP2 assembly
    0x1fcd6d0: movzx  eax,WORD PTR [rsi]
    0x1fcd6d3: mov    WORD PTR [rdi],ax
    0x1fcd6d6: mov    eax,DWORD PTR [rsi+0x4]
    0x1fcd6d9: mov    DWORD PTR [rdi+0x4],eax
    0x1fcd6dc: movzx  eax,WORD PTR [rsi+0x2]
    0x1fcd6e0: mov    WORD PTR [rdi+0x2],ax
    0x1fcd6e4: mov    rax,rdi
    0x1fcd6e7: ret
    */
    throw "TODO: reconstruct 0x1fcd6d0";
}
// XP2 pending 0x2d56260
AutoVariableString c6::NotificationTarget::toString() const {
    /* XP2 assembly
    0x2d56260: push   r14
    0x2d56262: push   rbx
    0x2d56263: push   rax
    0x2d56264: mov    rbx,rsi
    0x2d56267: mov    r14,rdi
    0x2d5626a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2d5626f: mov    esi,0x40
    0x2d56274: mov    rdi,r14
    0x2d56277: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2d5627c: movsx  edx,WORD PTR [rbx+0x2]
    0x2d56280: movsx  ecx,WORD PTR [rbx]
    0x2d56283: mov    r8d,DWORD PTR [rbx+0x4]
    0x2d56287: lea    rsi,[rip+0x232f33]        # 2f891c1 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1a1>
    0x2d5628e: xor    eax,eax
    0x2d56290: mov    rdi,r14
    0x2d56293: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2d56298: mov    rax,r14
    0x2d5629b: add    rsp,0x8
    0x2d5629f: pop    rbx
    0x2d562a0: pop    r14
    0x2d562a2: ret
    0x2d562a3: mov    rbx,rax
    0x2d562a6: mov    rdi,r14
    0x2d562a9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2d562ae: mov    rdi,rbx
    0x2d562b1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d56260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::AcknowledgeEmergency
// XP2 pending 0x2d28fc0
GameCore::Reporting::Notification::AcknowledgeEmergency::~AcknowledgeEmergency() {
    /* XP2 assembly
    0x2d28fc0: push   rbx
    0x2d28fc1: mov    rbx,rdi
    0x2d28fc4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d28fc9: mov    rdi,rbx
    0x2d28fcc: pop    rbx
    0x2d28fcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d28fc0";
}
// XP2 pending 0x2d28e10
GameCore::Reporting::Notification::AcknowledgeEmergency::AcknowledgeEmergency() {
    /* XP2 assembly
    0x2d28e10: push   rbx
    0x2d28e11: mov    rbx,rdi
    0x2d28e14: mov    esi,0x7dc3b971
    0x2d28e19: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d28e1e: mov    rax,QWORD PTR [rip+0xde060b]        # 3b09430 <vtable for GameCore::Reporting::Notification::AcknowledgeEmergency+0x14cd0>
    0x2d28e25: add    rax,0x10
    0x2d28e29: mov    QWORD PTR [rbx],rax
    0x2d28e2c: pop    rbx
    0x2d28e2d: ret
    */
    throw "TODO: reconstruct 0x2d28e10";
}
// XP2 pending 0x2d28ed0
void GameCore::Reporting::Notification::AcknowledgeEmergency::Register() {
    /* XP2 assembly
    0x2d28ed0: push   rax
    0x2d28ed1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d28ed6: mov    rcx,QWORD PTR [rax]
    0x2d28ed9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d28ee0: mov    rdx,QWORD PTR [rip+0xddfb39]        # 3b08a20 <GameCore::Reporting::Notification::AcknowledgeEmergency::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xddfb70>
    0x2d28ee7: mov    esi,0x7dc3b971
    0x2d28eec: mov    rdi,rax
    0x2d28eef: pop    rax
    0x2d28ef0: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d28ed0";
}
// XP2 pending 0x2d28eb0
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::AcknowledgeEmergency::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d28eb0: mov    eax,edx
    0x2d28eb2: mov    ecx,esi
    0x2d28eb4: mov    edx,edi
    0x2d28eb6: lea    rdi,[rip+0x53]        # 2d28f10 <GameCore::Reporting::Notification::AcknowledgeEmergency::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d28ebd: lea    rsi,[rip+0xede4bc]        # 3c07380 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d28ec4: xor    r9d,r9d
    0x2d28ec7: mov    r8d,eax
    0x2d28eca: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d28eb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ChooseArtifactPlayer
// XP2 pending 0x2d295c0
GameCore::Reporting::Notification::ChooseArtifactPlayer::~ChooseArtifactPlayer() {
    /* XP2 assembly
    0x2d295c0: push   rbx
    0x2d295c1: mov    rbx,rdi
    0x2d295c4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d295c9: mov    rdi,rbx
    0x2d295cc: pop    rbx
    0x2d295cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d295c0";
}
// XP2 pending 0x2d293a0
GameCore::Reporting::Notification::ChooseArtifactPlayer::ChooseArtifactPlayer() {
    /* XP2 assembly
    0x2d293a0: push   rbx
    0x2d293a1: mov    rbx,rdi
    0x2d293a4: mov    esi,0x6819cf98
    0x2d293a9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d293ae: mov    rax,QWORD PTR [rip+0xde23ab]        # 3b0b760 <vtable for GameCore::Reporting::Notification::ChooseArtifactPlayer+0x16d90>
    0x2d293b5: add    rax,0x10
    0x2d293b9: mov    QWORD PTR [rbx],rax
    0x2d293bc: pop    rbx
    0x2d293bd: ret
    */
    throw "TODO: reconstruct 0x2d293a0";
}
// XP2 pending 0x2d29500
void GameCore::Reporting::Notification::ChooseArtifactPlayer::Register() {
    /* XP2 assembly
    0x2d29500: push   rax
    0x2d29501: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d29506: mov    rcx,QWORD PTR [rax]
    0x2d29509: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d29510: mov    rdx,QWORD PTR [rip+0xded201]        # 3b16718 <GameCore::Reporting::Notification::ChooseArtifactPlayer::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xded238>
    0x2d29517: mov    esi,0x6819cf98
    0x2d2951c: mov    rdi,rax
    0x2d2951f: pop    rax
    0x2d29520: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d29500";
}
// XP2 pending 0x2d294e0
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::ChooseArtifactPlayer::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d294e0: mov    eax,edx
    0x2d294e2: mov    ecx,esi
    0x2d294e4: mov    edx,edi
    0x2d294e6: lea    rdi,[rip+0x53]        # 2d29540 <GameCore::Reporting::Notification::ChooseArtifactPlayer::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d294ed: lea    rsi,[rip+0xeddeec]        # 3c073e0 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d294f4: xor    r9d,r9d
    0x2d294f7: mov    r8d,eax
    0x2d294fa: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d294e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ChooseBelief
// XP2 pending 0x2d29780
GameCore::Reporting::Notification::ChooseBelief::~ChooseBelief() {
    /* XP2 assembly
    0x2d29780: push   rbx
    0x2d29781: mov    rbx,rdi
    0x2d29784: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d29789: mov    rdi,rbx
    0x2d2978c: pop    rbx
    0x2d2978d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d29780";
}
// XP2 pending 0x2d295e0
GameCore::Reporting::Notification::ChooseBelief::ChooseBelief() {
    /* XP2 assembly
    0x2d295e0: push   rbx
    0x2d295e1: mov    rbx,rdi
    0x2d295e4: mov    esi,0x276cf66c
    0x2d295e9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d295ee: mov    rax,QWORD PTR [rip+0xdf27d3]        # 3b1bdc8 <vtable for GameCore::Reporting::Notification::ChooseBelief+0x27328>
    0x2d295f5: add    rax,0x10
    0x2d295f9: mov    QWORD PTR [rbx],rax
    0x2d295fc: pop    rbx
    0x2d295fd: ret
    */
    throw "TODO: reconstruct 0x2d295e0";
}
// XP2 pending 0x2d296c0
void GameCore::Reporting::Notification::ChooseBelief::Register() {
    /* XP2 assembly
    0x2d296c0: push   rax
    0x2d296c1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d296c6: mov    rcx,QWORD PTR [rax]
    0x2d296c9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d296d0: mov    rdx,QWORD PTR [rip+0xdeb639]        # 3b14d10 <GameCore::Reporting::Notification::ChooseBelief::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdeb670>
    0x2d296d7: mov    esi,0x276cf66c
    0x2d296dc: mov    rdi,rax
    0x2d296df: pop    rax
    0x2d296e0: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d296c0";
}
// XP2 pending 0x2d296a0
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::ChooseBelief::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d296a0: mov    eax,edx
    0x2d296a2: mov    ecx,esi
    0x2d296a4: mov    edx,edi
    0x2d296a6: lea    rdi,[rip+0x53]        # 2d29700 <GameCore::Reporting::Notification::ChooseBelief::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d296ad: lea    rsi,[rip+0xeddd4c]        # 3c07400 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d296b4: xor    r9d,r9d
    0x2d296b7: mov    r8d,eax
    0x2d296ba: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d296a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ChooseCityProduction
// XP2 pending 0x2d29960
c6::Notification::~Notification() {
    /* XP2 assembly
    0x2d29960: push   rbx
    0x2d29961: mov    rbx,rdi
    0x2d29964: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d29969: mov    rdi,rbx
    0x2d2996c: pop    rbx
    0x2d2996d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d29960";
}
// XP2 pending 0x2d298a0
void c6::Notification::Register() {
    /* XP2 assembly
    0x2d298a0: push   rax
    0x2d298a1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d298a6: mov    rcx,QWORD PTR [rax]
    0x2d298a9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d298b0: mov    rdx,QWORD PTR [rip+0xdf5c39]        # 3b1f4f0 <GameCore::Reporting::Notification::ChooseCityProduction::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdf5c70>
    0x2d298b7: mov    esi,0x40fb81ed
    0x2d298bc: mov    rdi,rax
    0x2d298bf: pop    rax
    0x2d298c0: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d298a0";
}
// XP2 pending 0x2d29880
GameCore::Reporting::Notification::Instance * c6::Notification::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d29880: mov    eax,edx
    0x2d29882: mov    ecx,esi
    0x2d29884: mov    edx,edi
    0x2d29886: lea    rdi,[rip+0x53]        # 2d298e0 <GameCore::Reporting::Notification::ChooseCityProduction::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2988d: lea    rsi,[rip+0xeddb8c]        # 3c07420 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d29894: xor    r9d,r9d
    0x2d29897: mov    r8d,eax
    0x2d2989a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d29880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ChooseCivic
// XP2 pending 0x2d29bd0
c6::Notification::~Notification() {
    /* XP2 assembly
    0x2d29bd0: push   rbx
    0x2d29bd1: mov    rbx,rdi
    0x2d29bd4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d29bd9: mov    rdi,rbx
    0x2d29bdc: pop    rbx
    0x2d29bdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d29bd0";
}
// XP2 pending 0x2d29a70
void c6::Notification::Register() {
    /* XP2 assembly
    0x2d29a70: push   rax
    0x2d29a71: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d29a76: mov    rcx,QWORD PTR [rax]
    0x2d29a79: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d29a80: mov    rdx,QWORD PTR [rip+0xde9e11]        # 3b13898 <GameCore::Reporting::Notification::ChooseCivic::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xde9e48>
    0x2d29a87: mov    esi,0xe1d3d3ac
    0x2d29a8c: mov    rdi,rax
    0x2d29a8f: pop    rax
    0x2d29a90: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d29a70";
}
// XP2 pending 0x2d29a50
GameCore::Reporting::Notification::Instance * c6::Notification::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d29a50: mov    eax,edx
    0x2d29a52: mov    ecx,esi
    0x2d29a54: mov    edx,edi
    0x2d29a56: lea    rdi,[rip+0xb3]        # 2d29b10 <GameCore::Reporting::Notification::ChooseCivic::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d29a5d: lea    rsi,[rip+0xedd9dc]        # 3c07440 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d29a64: xor    r9d,r9d
    0x2d29a67: mov    r8d,eax
    0x2d29a6a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d29a50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ChooseDragnetPriority
// XP2 pending 0x2d29d60
GameCore::Reporting::Notification::ChooseDragnetPriority::~ChooseDragnetPriority() {
    /* XP2 assembly
    0x2d29d60: push   rbx
    0x2d29d61: mov    rbx,rdi
    0x2d29d64: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d29d69: mov    rdi,rbx
    0x2d29d6c: pop    rbx
    0x2d29d6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d29d60";
}
// XP2 pending 0x2d29bf0
GameCore::Reporting::Notification::ChooseDragnetPriority::ChooseDragnetPriority() {
    /* XP2 assembly
    0x2d29bf0: push   rbx
    0x2d29bf1: mov    rbx,rdi
    0x2d29bf4: mov    esi,0x652183a2
    0x2d29bf9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d29bfe: mov    rax,QWORD PTR [rip+0xde3923]        # 3b0d528 <vtable for GameCore::Reporting::Notification::ChooseDragnetPriority+0x18818>
    0x2d29c05: add    rax,0x10
    0x2d29c09: mov    QWORD PTR [rbx],rax
    0x2d29c0c: pop    rbx
    0x2d29c0d: ret
    */
    throw "TODO: reconstruct 0x2d29bf0";
}
// XP2 pending 0x2d29ca0
void GameCore::Reporting::Notification::ChooseDragnetPriority::Register() {
    /* XP2 assembly
    0x2d29ca0: push   rax
    0x2d29ca1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d29ca6: mov    rcx,QWORD PTR [rax]
    0x2d29ca9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d29cb0: mov    rdx,QWORD PTR [rip+0xdf3231]        # 3b1cee8 <GameCore::Reporting::Notification::ChooseDragnetPriority::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdf3268>
    0x2d29cb7: mov    esi,0x652183a2
    0x2d29cbc: mov    rdi,rax
    0x2d29cbf: pop    rax
    0x2d29cc0: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d29ca0";
}
// XP2 pending 0x2d29c80
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::ChooseDragnetPriority::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d29c80: mov    eax,edx
    0x2d29c82: mov    ecx,esi
    0x2d29c84: mov    edx,edi
    0x2d29c86: lea    rdi,[rip+0x53]        # 2d29ce0 <GameCore::Reporting::Notification::ChooseDragnetPriority::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d29c8d: lea    rsi,[rip+0xedd7cc]        # 3c07460 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d29c94: xor    r9d,r9d
    0x2d29c97: mov    r8d,eax
    0x2d29c9a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d29c80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ChooseEscapeRoute
// XP2 pending 0x2d29f00
GameCore::Reporting::Notification::ChooseEscapeRoute::~ChooseEscapeRoute() {
    /* XP2 assembly
    0x2d29f00: push   rbx
    0x2d29f01: mov    rbx,rdi
    0x2d29f04: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d29f09: mov    rdi,rbx
    0x2d29f0c: pop    rbx
    0x2d29f0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d29f00";
}
// XP2 pending 0x2d29d80
GameCore::Reporting::Notification::ChooseEscapeRoute::ChooseEscapeRoute() {
    /* XP2 assembly
    0x2d29d80: push   rbx
    0x2d29d81: mov    rbx,rdi
    0x2d29d84: mov    esi,0x23d49db5
    0x2d29d89: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d29d8e: mov    rax,QWORD PTR [rip+0xdf6713]        # 3b204a8 <vtable for GameCore::Reporting::Notification::ChooseEscapeRoute+0x2b6c8>
    0x2d29d95: add    rax,0x10
    0x2d29d99: mov    QWORD PTR [rbx],rax
    0x2d29d9c: pop    rbx
    0x2d29d9d: ret
    */
    throw "TODO: reconstruct 0x2d29d80";
}
// XP2 pending 0x2d29e40
void GameCore::Reporting::Notification::ChooseEscapeRoute::Register() {
    /* XP2 assembly
    0x2d29e40: push   rax
    0x2d29e41: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d29e46: mov    rcx,QWORD PTR [rax]
    0x2d29e49: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d29e50: mov    rdx,QWORD PTR [rip+0xdece69]        # 3b16cc0 <GameCore::Reporting::Notification::ChooseEscapeRoute::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdecea0>
    0x2d29e57: mov    esi,0x23d49db5
    0x2d29e5c: mov    rdi,rax
    0x2d29e5f: pop    rax
    0x2d29e60: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d29e40";
}
// XP2 pending 0x2d29e20
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::ChooseEscapeRoute::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d29e20: mov    eax,edx
    0x2d29e22: mov    ecx,esi
    0x2d29e24: mov    edx,edi
    0x2d29e26: lea    rdi,[rip+0x53]        # 2d29e80 <GameCore::Reporting::Notification::ChooseEscapeRoute::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d29e2d: lea    rsi,[rip+0xedd64c]        # 3c07480 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d29e34: xor    r9d,r9d
    0x2d29e37: mov    r8d,eax
    0x2d29e3a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d29e20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ChoosePantheon
// XP2 pending 0x2d2a0b0
GameCore::Reporting::Notification::ChoosePantheon::~ChoosePantheon() {
    /* XP2 assembly
    0x2d2a0b0: push   rbx
    0x2d2a0b1: mov    rbx,rdi
    0x2d2a0b4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2a0b9: mov    rdi,rbx
    0x2d2a0bc: pop    rbx
    0x2d2a0bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d2a0b0";
}
// XP2 pending 0x2d29f20
GameCore::Reporting::Notification::ChoosePantheon::ChoosePantheon() {
    /* XP2 assembly
    0x2d29f20: push   rbx
    0x2d29f21: mov    rbx,rdi
    0x2d29f24: mov    esi,0x9456ed4a
    0x2d29f29: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d29f2e: mov    rax,QWORD PTR [rip+0xde4f0b]        # 3b0ee40 <vtable for GameCore::Reporting::Notification::ChoosePantheon+0x19f90>
    0x2d29f35: add    rax,0x10
    0x2d29f39: mov    QWORD PTR [rbx],rax
    0x2d29f3c: pop    rbx
    0x2d29f3d: ret
    */
    throw "TODO: reconstruct 0x2d29f20";
}
// XP2 pending 0x2d29ff0
void GameCore::Reporting::Notification::ChoosePantheon::Register() {
    /* XP2 assembly
    0x2d29ff0: push   rax
    0x2d29ff1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d29ff6: mov    rcx,QWORD PTR [rax]
    0x2d29ff9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2a000: mov    rdx,QWORD PTR [rip+0xde0d01]        # 3b0ad08 <GameCore::Reporting::Notification::ChoosePantheon::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xde0d38>
    0x2d2a007: mov    esi,0x9456ed4a
    0x2d2a00c: mov    rdi,rax
    0x2d2a00f: pop    rax
    0x2d2a010: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d29ff0";
}
// XP2 pending 0x2d29fd0
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::ChoosePantheon::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d29fd0: mov    eax,edx
    0x2d29fd2: mov    ecx,esi
    0x2d29fd4: mov    edx,edi
    0x2d29fd6: lea    rdi,[rip+0x53]        # 2d2a030 <GameCore::Reporting::Notification::ChoosePantheon::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d29fdd: lea    rsi,[rip+0xedd4bc]        # 3c074a0 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d29fe4: xor    r9d,r9d
    0x2d29fe7: mov    r8d,eax
    0x2d29fea: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d29fd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ChooseReligion
// XP2 pending 0x2d2a2b0
GameCore::Reporting::Notification::ChooseReligion::~ChooseReligion() {
    /* XP2 assembly
    0x2d2a2b0: push   rbx
    0x2d2a2b1: mov    rbx,rdi
    0x2d2a2b4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2a2b9: mov    rdi,rbx
    0x2d2a2bc: pop    rbx
    0x2d2a2bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d2a2b0";
}
// XP2 pending 0x2d2a0d0
GameCore::Reporting::Notification::ChooseReligion::ChooseReligion() {
    /* XP2 assembly
    0x2d2a0d0: push   rbx
    0x2d2a0d1: mov    rbx,rdi
    0x2d2a0d4: mov    esi,0xa6fdd52e
    0x2d2a0d9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2a0de: mov    rax,QWORD PTR [rip+0xde5a1b]        # 3b0fb00 <vtable for GameCore::Reporting::Notification::ChooseReligion+0x1ab80>
    0x2d2a0e5: add    rax,0x10
    0x2d2a0e9: mov    QWORD PTR [rbx],rax
    0x2d2a0ec: pop    rbx
    0x2d2a0ed: ret
    */
    throw "TODO: reconstruct 0x2d2a0d0";
}
// XP2 pending 0x2d2a1f0
void GameCore::Reporting::Notification::ChooseReligion::Register() {
    /* XP2 assembly
    0x2d2a1f0: push   rax
    0x2d2a1f1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2a1f6: mov    rcx,QWORD PTR [rax]
    0x2d2a1f9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2a200: mov    rdx,QWORD PTR [rip+0xde7c49]        # 3b11e50 <GameCore::Reporting::Notification::ChooseReligion::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xde7c80>
    0x2d2a207: mov    esi,0xa6fdd52e
    0x2d2a20c: mov    rdi,rax
    0x2d2a20f: pop    rax
    0x2d2a210: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d2a1f0";
}
// XP2 pending 0x2d2a1d0
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::ChooseReligion::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d2a1d0: mov    eax,edx
    0x2d2a1d2: mov    ecx,esi
    0x2d2a1d4: mov    edx,edi
    0x2d2a1d6: lea    rdi,[rip+0x53]        # 2d2a230 <GameCore::Reporting::Notification::ChooseReligion::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2a1dd: lea    rsi,[rip+0xedd2dc]        # 3c074c0 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2a1e4: xor    r9d,r9d
    0x2d2a1e7: mov    r8d,eax
    0x2d2a1ea: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d2a1d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ChooseTech
// XP2 pending 0x2d2a490
c6::Notification::~Notification() {
    /* XP2 assembly
    0x2d2a490: push   rbx
    0x2d2a491: mov    rbx,rdi
    0x2d2a494: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2a499: mov    rdi,rbx
    0x2d2a49c: pop    rbx
    0x2d2a49d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d2a490";
}
// XP2 pending 0x2d2a3d0
void c6::Notification::Register() {
    /* XP2 assembly
    0x2d2a3d0: push   rax
    0x2d2a3d1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2a3d6: mov    rcx,QWORD PTR [rax]
    0x2d2a3d9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2a3e0: mov    rdx,QWORD PTR [rip+0xded4d1]        # 3b178b8 <GameCore::Reporting::Notification::ChooseTech::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xded508>
    0x2d2a3e7: mov    esi,0x592df4c8
    0x2d2a3ec: mov    rdi,rax
    0x2d2a3ef: pop    rax
    0x2d2a3f0: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d2a3d0";
}
// XP2 pending 0x2d2a3b0
GameCore::Reporting::Notification::Instance * c6::Notification::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d2a3b0: mov    eax,edx
    0x2d2a3b2: mov    ecx,esi
    0x2d2a3b4: mov    edx,edi
    0x2d2a3b6: lea    rdi,[rip+0x53]        # 2d2a410 <GameCore::Reporting::Notification::ChooseTech::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2a3bd: lea    rsi,[rip+0xedd11c]        # 3c074e0 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2a3c4: xor    r9d,r9d
    0x2d2a3c7: mov    r8d,eax
    0x2d2a3ca: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d2a3b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::CityRangeAttack
// XP2 pending 0x2d2a660
c6::CityRangeAttackNotice::~CityRangeAttackNotice() {
    /* XP2 assembly
    0x2d2a660: push   rbx
    0x2d2a661: mov    rbx,rdi
    0x2d2a664: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2a669: mov    rdi,rbx
    0x2d2a66c: pop    rbx
    0x2d2a66d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d2a660";
}
// XP2 pending 0x2d2a4b0
c6::CityRangeAttackNotice::CityRangeAttackNotice() {
    /* XP2 assembly
    0x2d2a4b0: push   rbx
    0x2d2a4b1: mov    rbx,rdi
    0x2d2a4b4: mov    esi,0xb9985c59
    0x2d2a4b9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2a4be: mov    rax,QWORD PTR [rip+0xdeb54b]        # 3b15a10 <vtable for GameCore::Reporting::Notification::CityRangeAttack+0x208f0>
    0x2d2a4c5: add    rax,0x10
    0x2d2a4c9: mov    QWORD PTR [rbx],rax
    0x2d2a4cc: pop    rbx
    0x2d2a4cd: ret
    */
    throw "TODO: reconstruct 0x2d2a4b0";
}
// XP2 pending 0x2d2a5a0
void c6::CityRangeAttackNotice::Register() {
    /* XP2 assembly
    0x2d2a5a0: push   rax
    0x2d2a5a1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2a5a6: mov    rcx,QWORD PTR [rax]
    0x2d2a5a9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2a5b0: mov    rdx,QWORD PTR [rip+0xdf1329]        # 3b1b8e0 <GameCore::Reporting::Notification::CityRangeAttack::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdf1360>
    0x2d2a5b7: mov    esi,0xb9985c59
    0x2d2a5bc: mov    rdi,rax
    0x2d2a5bf: pop    rax
    0x2d2a5c0: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d2a5a0";
}
// XP2 pending 0x2d2a580
GameCore::Reporting::Notification::Instance * c6::CityRangeAttackNotice::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d2a580: mov    eax,edx
    0x2d2a582: mov    ecx,esi
    0x2d2a584: mov    edx,edi
    0x2d2a586: lea    rdi,[rip+0x53]        # 2d2a5e0 <GameCore::Reporting::Notification::CityRangeAttack::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2a58d: lea    rsi,[rip+0xedcf6c]        # 3c07500 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2a594: xor    r9d,r9d
    0x2d2a597: mov    r8d,eax
    0x2d2a59a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d2a580";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ClaimGreatPerson
// XP2 pending 0x2d2a9a0
GameCore::Reporting::Notification::ClaimGreatPerson::~ClaimGreatPerson() {
    /* XP2 assembly
    0x2d2a9a0: push   rbx
    0x2d2a9a1: mov    rbx,rdi
    0x2d2a9a4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2a9a9: mov    rdi,rbx
    0x2d2a9ac: pop    rbx
    0x2d2a9ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d2a9a0";
}
// XP2 pending 0x2d2a810
GameCore::Reporting::Notification::ClaimGreatPerson::ClaimGreatPerson() {
    /* XP2 assembly
    0x2d2a810: push   rbx
    0x2d2a811: mov    rbx,rdi
    0x2d2a814: mov    esi,0xeb9cfe56
    0x2d2a819: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2a81e: mov    rax,QWORD PTR [rip+0xde66a3]        # 3b10ec8 <vtable for GameCore::Reporting::Notification::ClaimGreatPerson+0x1bc08>
    0x2d2a825: add    rax,0x10
    0x2d2a829: mov    QWORD PTR [rbx],rax
    0x2d2a82c: pop    rbx
    0x2d2a82d: ret
    */
    throw "TODO: reconstruct 0x2d2a810";
}
// XP2 pending 0x2d2a8e0
void GameCore::Reporting::Notification::ClaimGreatPerson::Register() {
    /* XP2 assembly
    0x2d2a8e0: push   rax
    0x2d2a8e1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2a8e6: mov    rcx,QWORD PTR [rax]
    0x2d2a8e9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2a8f0: mov    rdx,QWORD PTR [rip+0xdef7b1]        # 3b1a0a8 <GameCore::Reporting::Notification::ClaimGreatPerson::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdef7e8>
    0x2d2a8f7: mov    esi,0xeb9cfe56
    0x2d2a8fc: mov    rdi,rax
    0x2d2a8ff: pop    rax
    0x2d2a900: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d2a8e0";
}
// XP2 pending 0x2d2a8c0
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::ClaimGreatPerson::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d2a8c0: mov    eax,edx
    0x2d2a8c2: mov    ecx,esi
    0x2d2a8c4: mov    edx,edi
    0x2d2a8c6: lea    rdi,[rip+0x53]        # 2d2a920 <GameCore::Reporting::Notification::ClaimGreatPerson::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2a8cd: lea    rsi,[rip+0xedcc6c]        # 3c07540 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2a8d4: xor    r9d,r9d
    0x2d2a8d7: mov    r8d,eax
    0x2d2a8da: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d2a8c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::CommandUnits
// XP2 pending 0x2d2abd0
c6::Notification::~Notification() {
    /* XP2 assembly
    0x2d2abd0: push   rbx
    0x2d2abd1: mov    rbx,rdi
    0x2d2abd4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2abd9: mov    rdi,rbx
    0x2d2abdc: pop    rbx
    0x2d2abdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d2abd0";
}
// XP2 pending 0x2d2ab10
void c6::Notification::Register() {
    /* XP2 assembly
    0x2d2ab10: push   rax
    0x2d2ab11: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2ab16: mov    rcx,QWORD PTR [rax]
    0x2d2ab19: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2ab20: mov    rdx,QWORD PTR [rip+0xdf01e1]        # 3b1ad08 <GameCore::Reporting::Notification::CommandUnits::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdf0218>
    0x2d2ab27: mov    esi,0xfe4d413d
    0x2d2ab2c: mov    rdi,rax
    0x2d2ab2f: pop    rax
    0x2d2ab30: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d2ab10";
}
// XP2 pending 0x2d2aaf0
GameCore::Reporting::Notification::Instance * c6::Notification::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d2aaf0: mov    eax,edx
    0x2d2aaf2: mov    ecx,esi
    0x2d2aaf4: mov    edx,edi
    0x2d2aaf6: lea    rdi,[rip+0x53]        # 2d2ab50 <GameCore::Reporting::Notification::CommandUnits::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2aafd: lea    rsi,[rip+0xedca5c]        # 3c07560 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2ab04: xor    r9d,r9d
    0x2d2ab07: mov    r8d,eax
    0x2d2ab0a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d2aaf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::CongressInSession
// XP2 pending 0x2d2af30
GameCore::Reporting::Notification::CongressInSession::~CongressInSession() {
    /* XP2 assembly
    0x2d2af30: push   rbx
    0x2d2af31: mov    rbx,rdi
    0x2d2af34: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2af39: mov    rdi,rbx
    0x2d2af3c: pop    rbx
    0x2d2af3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d2af30";
}
// XP2 pending 0x2d2ada0
GameCore::Reporting::Notification::CongressInSession::CongressInSession() {
    /* XP2 assembly
    0x2d2ada0: push   rbx
    0x2d2ada1: mov    rbx,rdi
    0x2d2ada4: mov    esi,0x3b627e38
    0x2d2ada9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2adae: mov    rax,QWORD PTR [rip+0xdf12b3]        # 3b1c068 <vtable for GameCore::Reporting::Notification::CongressInSession+0x26b38>
    0x2d2adb5: add    rax,0x10
    0x2d2adb9: mov    QWORD PTR [rbx],rax
    0x2d2adbc: pop    rbx
    0x2d2adbd: ret
    */
    throw "TODO: reconstruct 0x2d2ada0";
}
// XP2 pending 0x2d2ade0
void GameCore::Reporting::Notification::CongressInSession::Register() {
    /* XP2 assembly
    0x2d2ade0: push   rax
    0x2d2ade1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2ade6: mov    rcx,QWORD PTR [rax]
    0x2d2ade9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2adf0: mov    rdx,QWORD PTR [rip+0xdec869]        # 3b17660 <GameCore::Reporting::Notification::CongressInSession::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdec8a0>
    0x2d2adf7: mov    esi,0x3b627e38
    0x2d2adfc: mov    rdi,rax
    0x2d2adff: pop    rax
    0x2d2ae00: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d2ade0";
}
// XP2 pending 0x2d2adc0
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::CongressInSession::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d2adc0: mov    r9,rcx
    0x2d2adc3: mov    eax,edx
    0x2d2adc5: mov    ecx,esi
    0x2d2adc7: mov    edx,edi
    0x2d2adc9: lea    rdi,[rip+0xd0]        # 2d2aea0 <GameCore::Reporting::Notification::CongressInSession::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2add0: lea    rsi,[rip+0xedc7c9]        # 3c075a0 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2add7: mov    r8d,eax
    0x2d2adda: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d2adc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::CongressResults
// XP2 pending 0x2d2b090
GameCore::Reporting::Notification::CongressResults::~CongressResults() {
    /* XP2 assembly
    0x2d2b090: push   rbx
    0x2d2b091: mov    rbx,rdi
    0x2d2b094: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2b099: mov    rdi,rbx
    0x2d2b09c: pop    rbx
    0x2d2b09d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d2b090";
}
// XP2 pending 0x2d2af50
GameCore::Reporting::Notification::CongressResults::CongressResults() {
    /* XP2 assembly
    0x2d2af50: push   rbx
    0x2d2af51: mov    rbx,rdi
    0x2d2af54: mov    esi,0x5c859e1
    0x2d2af59: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2af5e: mov    rax,QWORD PTR [rip+0xde3473]        # 3b0e3d8 <vtable for GameCore::Reporting::Notification::CongressResults+0x18dd8>
    0x2d2af65: add    rax,0x10
    0x2d2af69: mov    QWORD PTR [rbx],rax
    0x2d2af6c: pop    rbx
    0x2d2af6d: ret
    */
    throw "TODO: reconstruct 0x2d2af50";
}
// XP2 pending 0x2d2af90
void GameCore::Reporting::Notification::CongressResults::Register() {
    /* XP2 assembly
    0x2d2af90: push   rax
    0x2d2af91: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2af96: mov    rcx,QWORD PTR [rax]
    0x2d2af99: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2afa0: mov    rdx,QWORD PTR [rip+0xdec209]        # 3b171b0 <GameCore::Reporting::Notification::CongressResults::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdec240>
    0x2d2afa7: mov    esi,0x5c859e1
    0x2d2afac: mov    rdi,rax
    0x2d2afaf: pop    rax
    0x2d2afb0: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d2af90";
}
// XP2 pending 0x2d2af70
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::CongressResults::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d2af70: mov    r9,rcx
    0x2d2af73: mov    eax,edx
    0x2d2af75: mov    ecx,esi
    0x2d2af77: mov    edx,edi
    0x2d2af79: lea    rdi,[rip+0x90]        # 2d2b010 <GameCore::Reporting::Notification::CongressResults::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2af80: lea    rsi,[rip+0xedc639]        # 3c075c0 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2af87: mov    r8d,eax
    0x2d2af8a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d2af70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ConsiderCongress
// XP2 pending 0x2d2b2e0
GameCore::Reporting::Notification::ConsiderCongress::~ConsiderCongress() {
    /* XP2 assembly
    0x2d2b2e0: push   rbx
    0x2d2b2e1: mov    rbx,rdi
    0x2d2b2e4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2b2e9: mov    rdi,rbx
    0x2d2b2ec: pop    rbx
    0x2d2b2ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d2b2e0";
}
// XP2 pending 0x2d2b0b0
GameCore::Reporting::Notification::ConsiderCongress::ConsiderCongress() {
    /* XP2 assembly
    0x2d2b0b0: push   rbx
    0x2d2b0b1: mov    rbx,rdi
    0x2d2b0b4: mov    esi,0x35600c64
    0x2d2b0b9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2b0be: mov    rax,QWORD PTR [rip+0xdee5eb]        # 3b196b0 <vtable for GameCore::Reporting::Notification::ConsiderCongress+0x23fe0>
    0x2d2b0c5: add    rax,0x10
    0x2d2b0c9: mov    QWORD PTR [rbx],rax
    0x2d2b0cc: pop    rbx
    0x2d2b0cd: ret
    */
    throw "TODO: reconstruct 0x2d2b0b0";
}
// XP2 pending 0x2d2b210
void GameCore::Reporting::Notification::ConsiderCongress::Register() {
    /* XP2 assembly
    0x2d2b210: push   rax
    0x2d2b211: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2b216: mov    rcx,QWORD PTR [rax]
    0x2d2b219: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2b220: mov    rdx,QWORD PTR [rip+0xded929]        # 3b18b50 <GameCore::Reporting::Notification::ConsiderCongress::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xded960>
    0x2d2b227: mov    esi,0x35600c64
    0x2d2b22c: mov    rdi,rax
    0x2d2b22f: pop    rax
    0x2d2b230: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d2b210";
}
// XP2 pending 0x2d2b1f0
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::ConsiderCongress::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d2b1f0: mov    eax,edx
    0x2d2b1f2: mov    ecx,esi
    0x2d2b1f4: mov    edx,edi
    0x2d2b1f6: lea    rdi,[rip+0x53]        # 2d2b250 <GameCore::Reporting::Notification::ConsiderCongress::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2b1fd: lea    rsi,[rip+0xedc3dc]        # 3c075e0 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2b204: xor    r9d,r9d
    0x2d2b207: mov    r8d,eax
    0x2d2b20a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d2b1f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ConsiderDisloyalCity
// XP2 pending 0x2d2b500
GameCore::Reporting::Notification::ConsiderDisloyalCity::~ConsiderDisloyalCity() {
    /* XP2 assembly
    0x2d2b500: push   rbx
    0x2d2b501: mov    rbx,rdi
    0x2d2b504: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2b509: mov    rdi,rbx
    0x2d2b50c: pop    rbx
    0x2d2b50d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d2b500";
}
// XP2 pending 0x2d2b300
GameCore::Reporting::Notification::ConsiderDisloyalCity::ConsiderDisloyalCity() {
    /* XP2 assembly
    0x2d2b300: push   rbx
    0x2d2b301: mov    rbx,rdi
    0x2d2b304: mov    esi,0x291bf084
    0x2d2b309: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2b30e: mov    rax,QWORD PTR [rip+0xde4e9b]        # 3b101b0 <vtable for GameCore::Reporting::Notification::ConsiderDisloyalCity+0x1aa10>
    0x2d2b315: add    rax,0x10
    0x2d2b319: mov    QWORD PTR [rbx],rax
    0x2d2b31c: pop    rbx
    0x2d2b31d: ret
    */
    throw "TODO: reconstruct 0x2d2b300";
}
// XP2 pending 0x2d2b440
void GameCore::Reporting::Notification::ConsiderDisloyalCity::Register() {
    /* XP2 assembly
    0x2d2b440: push   rax
    0x2d2b441: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2b446: mov    rcx,QWORD PTR [rax]
    0x2d2b449: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2b450: mov    rdx,QWORD PTR [rip+0xdf20d1]        # 3b1d528 <GameCore::Reporting::Notification::ConsiderDisloyalCity::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdf2108>
    0x2d2b457: mov    esi,0x291bf084
    0x2d2b45c: mov    rdi,rax
    0x2d2b45f: pop    rax
    0x2d2b460: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d2b440";
}
// XP2 pending 0x2d2b420
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::ConsiderDisloyalCity::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d2b420: mov    eax,edx
    0x2d2b422: mov    ecx,esi
    0x2d2b424: mov    edx,edi
    0x2d2b426: lea    rdi,[rip+0x53]        # 2d2b480 <GameCore::Reporting::Notification::ConsiderDisloyalCity::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2b42d: lea    rsi,[rip+0xedc1cc]        # 3c07600 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2b434: xor    r9d,r9d
    0x2d2b437: mov    r8d,eax
    0x2d2b43a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d2b420";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ConsiderGovernmentChange
// XP2 pending 0x2d2b6f0
c6::ConsiderGovernmentChange::~ConsiderGovernmentChange() {
    /* XP2 assembly
    0x2d2b6f0: push   rbx
    0x2d2b6f1: mov    rbx,rdi
    0x2d2b6f4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2b6f9: mov    rdi,rbx
    0x2d2b6fc: pop    rbx
    0x2d2b6fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d2b6f0";
}
// XP2 pending 0x2d2b520
c6::ConsiderGovernmentChange::ConsiderGovernmentChange() {
    /* XP2 assembly
    0x2d2b520: push   rbx
    0x2d2b521: mov    rbx,rdi
    0x2d2b524: mov    esi,0xb6bfb191
    0x2d2b529: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2b52e: mov    rax,QWORD PTR [rip+0xddd043]        # 3b08578 <vtable for GameCore::Reporting::Notification::ConsiderGovernmentChange+0x12d08>
    0x2d2b535: add    rax,0x10
    0x2d2b539: mov    QWORD PTR [rbx],rax
    0x2d2b53c: pop    rbx
    0x2d2b53d: ret
    */
    throw "TODO: reconstruct 0x2d2b520";
}
// XP2 pending 0x2d2b630
void c6::ConsiderGovernmentChange::Register() {
    /* XP2 assembly
    0x2d2b630: push   rax
    0x2d2b631: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2b636: mov    rcx,QWORD PTR [rax]
    0x2d2b639: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2b640: mov    rdx,QWORD PTR [rip+0xde2a29]        # 3b0e070 <GameCore::Reporting::Notification::ConsiderGovernmentChange::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xde2a60>
    0x2d2b647: mov    esi,0xb6bfb191
    0x2d2b64c: mov    rdi,rax
    0x2d2b64f: pop    rax
    0x2d2b650: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d2b630";
}
// XP2 pending 0x2d2b610
GameCore::Reporting::Notification::Instance * c6::ConsiderGovernmentChange::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d2b610: mov    eax,edx
    0x2d2b612: mov    ecx,esi
    0x2d2b614: mov    edx,edi
    0x2d2b616: lea    rdi,[rip+0x53]        # 2d2b670 <GameCore::Reporting::Notification::ConsiderGovernmentChange::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2b61d: lea    rsi,[rip+0xedbffc]        # 3c07620 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2b624: xor    r9d,r9d
    0x2d2b627: mov    r8d,eax
    0x2d2b62a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d2b610";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ConsiderRazeCity
// XP2 pending 0x2d2b910
c6::Notification::~Notification() {
    /* XP2 assembly
    0x2d2b910: push   rbx
    0x2d2b911: mov    rbx,rdi
    0x2d2b914: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2b919: mov    rdi,rbx
    0x2d2b91c: pop    rbx
    0x2d2b91d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d2b910";
}
// XP2 pending 0x2d2b710
c6::Notification::Notification() {
    /* XP2 assembly
    0x2d2b710: push   rbx
    0x2d2b711: mov    rbx,rdi
    0x2d2b714: mov    esi,0xdac0133b
    0x2d2b719: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2b71e: mov    rax,QWORD PTR [rip+0xdef65b]        # 3b1ad80 <vtable for GameCore::Reporting::Notification::ConsiderRazeCity+0x25440>
    0x2d2b725: add    rax,0x10
    0x2d2b729: mov    QWORD PTR [rbx],rax
    0x2d2b72c: pop    rbx
    0x2d2b72d: ret
    */
    throw "TODO: reconstruct 0x2d2b710";
}
// XP2 pending 0x2d2b850
void c6::Notification::Register() {
    /* XP2 assembly
    0x2d2b850: push   rax
    0x2d2b851: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2b856: mov    rcx,QWORD PTR [rax]
    0x2d2b859: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2b860: mov    rdx,QWORD PTR [rip+0xde24e1]        # 3b0dd48 <GameCore::Reporting::Notification::ConsiderRazeCity::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xde2518>
    0x2d2b867: mov    esi,0xdac0133b
    0x2d2b86c: mov    rdi,rax
    0x2d2b86f: pop    rax
    0x2d2b870: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d2b850";
}
// XP2 pending 0x2d2b830
GameCore::Reporting::Notification::Instance * c6::Notification::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d2b830: mov    eax,edx
    0x2d2b832: mov    ecx,esi
    0x2d2b834: mov    edx,edi
    0x2d2b836: lea    rdi,[rip+0x53]        # 2d2b890 <GameCore::Reporting::Notification::ConsiderRazeCity::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2b83d: lea    rsi,[rip+0xedbdfc]        # 3c07640 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2b844: xor    r9d,r9d
    0x2d2b847: mov    r8d,eax
    0x2d2b84a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d2b830";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::DiplomacySession
// XP2 pending 0x2d2c5a0
c6::DiplomacyNotification::~DiplomacyNotification() {
    /* XP2 assembly
    0x2d2c5a0: push   rbx
    0x2d2c5a1: mov    rbx,rdi
    0x2d2c5a4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2c5a9: mov    rdi,rbx
    0x2d2c5ac: pop    rbx
    0x2d2c5ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d2c5a0";
}
// XP2 pending 0x2d2bb10
c6::DiplomacyNotification::DiplomacyNotification() {
    /* XP2 assembly
    0x2d2bb10: push   rbx
    0x2d2bb11: mov    rbx,rdi
    0x2d2bb14: mov    esi,0xe661da67
    0x2d2bb19: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2bb1e: mov    rax,QWORD PTR [rip+0xde46c3]        # 3b101e8 <vtable for GameCore::Reporting::Notification::DiplomacySession+0x1a708>
    0x2d2bb25: add    rax,0x10
    0x2d2bb29: mov    QWORD PTR [rbx],rax
    0x2d2bb2c: pop    rbx
    0x2d2bb2d: ret
    */
    throw "TODO: reconstruct 0x2d2bb10";
}
// XP2 pending 0x2d2c0f0
GameCore::Diplomacy::Action::Types::Type c6::DiplomacyNotification::GetActionType() const {
    /* XP2 assembly
    0x2d2c0f0: push   rbp
    0x2d2c0f1: push   rbx
    0x2d2c0f2: push   rax
    0x2d2c0f3: mov    rax,rdi
    0x2d2c0f6: mov    rdi,rsp
    0x2d2c0f9: mov    rsi,rax
    0x2d2c0fc: call   1e1cb70 <GameCore::Reporting::Notification::DiplomacySession::CreateStatement() const@plt>
    0x2d2c101: mov    rbx,QWORD PTR [rsp]
    0x2d2c105: test   rbx,rbx
    0x2d2c108: je     2d2c128
    0x2d2c10a: mov    rax,QWORD PTR [rbx]
    0x2d2c10d: mov    rdi,rbx
    0x2d2c110: call   QWORD PTR [rax+0x50]
    0x2d2c113: mov    ebp,eax
    0x2d2c115: mov    QWORD PTR [rsp],0x0
    0x2d2c11d: mov    rax,QWORD PTR [rbx]
    0x2d2c120: mov    rdi,rbx
    0x2d2c123: call   QWORD PTR [rax+0x8]
    0x2d2c126: jmp    2d2c135
    0x2d2c128: mov    QWORD PTR [rsp],0x0
    0x2d2c130: mov    ebp,0xffffffff
    0x2d2c135: mov    eax,ebp
    0x2d2c137: add    rsp,0x8
    0x2d2c13b: pop    rbx
    0x2d2c13c: pop    rbp
    0x2d2c13d: ret
    0x2d2c13e: mov    rbp,rax
    0x2d2c141: mov    rax,QWORD PTR [rbx]
    0x2d2c144: mov    rdi,rbx
    0x2d2c147: call   QWORD PTR [rax+0x8]
    0x2d2c14a: mov    rdi,rbp
    0x2d2c14d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d2c0f0";
}
// XP2 pending 0x2d2c450
void c6::DiplomacyNotification::Register() {
    /* XP2 assembly
    0x2d2c450: push   rax
    0x2d2c451: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2c456: mov    rcx,QWORD PTR [rax]
    0x2d2c459: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2c460: mov    rdx,QWORD PTR [rip+0xde7b61]        # 3b13fc8 <GameCore::Reporting::Notification::DiplomacySession::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xde7b98>
    0x2d2c467: mov    esi,0xe661da67
    0x2d2c46c: mov    rdi,rax
    0x2d2c46f: pop    rax
    0x2d2c470: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d2c450";
}
// XP2 pending 0x2d2c160
GameCore::Diplomacy::SessionID c6::DiplomacyNotification::GetSessionID() const {
    /* XP2 assembly
    0x2d2c160: push   rax
    0x2d2c161: add    rdi,0x140
    0x2d2c168: mov    esi,0xb4d092a9
    0x2d2c16d: call   1f69040 <Data::TypedVariantVectorMap::GetVariant(unsigned int) const@plt>
    0x2d2c172: mov    rdi,rax
    0x2d2c175: pop    rax
    0x2d2c176: jmp    1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    */
    throw "TODO: reconstruct 0x2d2c160";
}
// XP2 pending 0x2d2c430
GameCore::Reporting::Notification::Instance * c6::DiplomacyNotification::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d2c430: mov    r9,rcx
    0x2d2c433: mov    eax,edx
    0x2d2c435: mov    ecx,esi
    0x2d2c437: mov    edx,edi
    0x2d2c439: lea    rdi,[rip+0x50]        # 2d2c490 <GameCore::Reporting::Notification::DiplomacySession::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2c440: lea    rsi,[rip+0xedb239]        # 3c07680 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2c447: mov    r8d,eax
    0x2d2c44a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d2c430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::FillCivicSlot
// XP2 pending 0x2d2cb00
c6::FillCivicSlot::~FillCivicSlot() {
    /* XP2 assembly
    0x2d2cb00: push   rbx
    0x2d2cb01: mov    rbx,rdi
    0x2d2cb04: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2cb09: mov    rdi,rbx
    0x2d2cb0c: pop    rbx
    0x2d2cb0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d2cb00";
}
// XP2 pending 0x2d2c8f0
c6::FillCivicSlot::FillCivicSlot() {
    /* XP2 assembly
    0x2d2c8f0: push   rbx
    0x2d2c8f1: mov    rbx,rdi
    0x2d2c8f4: mov    esi,0x6331a2b6
    0x2d2c8f9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2c8fe: mov    rax,QWORD PTR [rip+0xdde4d3]        # 3b0add8 <vtable for GameCore::Reporting::Notification::FillCivicSlot+0x15158>
    0x2d2c905: add    rax,0x10
    0x2d2c909: mov    QWORD PTR [rbx],rax
    0x2d2c90c: pop    rbx
    0x2d2c90d: ret
    */
    throw "TODO: reconstruct 0x2d2c8f0";
}
// XP2 pending 0x2d2ca20
void c6::FillCivicSlot::Register() {
    /* XP2 assembly
    0x2d2ca20: push   rax
    0x2d2ca21: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2ca26: mov    rcx,QWORD PTR [rax]
    0x2d2ca29: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2ca30: mov    rdx,QWORD PTR [rip+0xde6519]        # 3b12f50 <GameCore::Reporting::Notification::FillCivicSlot::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xde6550>
    0x2d2ca37: mov    esi,0x6331a2b6
    0x2d2ca3c: mov    rdi,rax
    0x2d2ca3f: pop    rax
    0x2d2ca40: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d2ca20";
}
// XP2 pending 0x2d2ca00
GameCore::Reporting::Notification::Instance * c6::FillCivicSlot::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d2ca00: mov    eax,edx
    0x2d2ca02: mov    ecx,esi
    0x2d2ca04: mov    edx,edi
    0x2d2ca06: lea    rdi,[rip+0x53]        # 2d2ca60 <GameCore::Reporting::Notification::FillCivicSlot::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2ca0d: lea    rsi,[rip+0xedacac]        # 3c076c0 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2ca14: xor    r9d,r9d
    0x2d2ca17: mov    r8d,eax
    0x2d2ca1a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d2ca00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::GiveInfluenceToken
// XP2 pending 0x2d2ce70
GameCore::Reporting::Notification::GiveInfluenceToken::~GiveInfluenceToken() {
    /* XP2 assembly
    0x2d2ce70: push   rbx
    0x2d2ce71: mov    rbx,rdi
    0x2d2ce74: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2ce79: mov    rdi,rbx
    0x2d2ce7c: pop    rbx
    0x2d2ce7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d2ce70";
}
// XP2 pending 0x2d2ccd0
GameCore::Reporting::Notification::GiveInfluenceToken::GiveInfluenceToken() {
    /* XP2 assembly
    0x2d2ccd0: push   rbx
    0x2d2ccd1: mov    rbx,rdi
    0x2d2ccd4: mov    esi,0x579b28d1
    0x2d2ccd9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2ccde: mov    rax,QWORD PTR [rip+0xddff2b]        # 3b0cc10 <vtable for GameCore::Reporting::Notification::GiveInfluenceToken+0x16df0>
    0x2d2cce5: add    rax,0x10
    0x2d2cce9: mov    QWORD PTR [rbx],rax
    0x2d2ccec: pop    rbx
    0x2d2cced: ret
    */
    throw "TODO: reconstruct 0x2d2ccd0";
}
// XP2 pending 0x2d2cdb0
void GameCore::Reporting::Notification::GiveInfluenceToken::Register() {
    /* XP2 assembly
    0x2d2cdb0: push   rax
    0x2d2cdb1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2cdb6: mov    rcx,QWORD PTR [rax]
    0x2d2cdb9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2cdc0: mov    rdx,QWORD PTR [rip+0xde6561]        # 3b13328 <GameCore::Reporting::Notification::GiveInfluenceToken::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xde6598>
    0x2d2cdc7: mov    esi,0x579b28d1
    0x2d2cdcc: mov    rdi,rax
    0x2d2cdcf: pop    rax
    0x2d2cdd0: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d2cdb0";
}
// XP2 pending 0x2d2cd90
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::GiveInfluenceToken::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d2cd90: mov    eax,edx
    0x2d2cd92: mov    ecx,esi
    0x2d2cd94: mov    edx,edi
    0x2d2cd96: lea    rdi,[rip+0x53]        # 2d2cdf0 <GameCore::Reporting::Notification::GiveInfluenceToken::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2cd9d: lea    rsi,[rip+0xeda95c]        # 3c07700 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2cda4: xor    r9d,r9d
    0x2d2cda7: mov    r8d,eax
    0x2d2cdaa: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d2cd90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::GovernorAppointment
// XP2 pending 0x2d2d030
GameCore::Reporting::Notification::GovernorAppointment::~GovernorAppointment() {
    /* XP2 assembly
    0x2d2d030: push   rbx
    0x2d2d031: mov    rbx,rdi
    0x2d2d034: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2d039: mov    rdi,rbx
    0x2d2d03c: pop    rbx
    0x2d2d03d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d2d030";
}
// XP2 pending 0x2d2ce90
GameCore::Reporting::Notification::GovernorAppointment::GovernorAppointment() {
    /* XP2 assembly
    0x2d2ce90: push   rbx
    0x2d2ce91: mov    rbx,rdi
    0x2d2ce94: mov    esi,0x77af5297
    0x2d2ce99: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2ce9e: mov    rax,QWORD PTR [rip+0xdeaf4b]        # 3b17df0 <vtable for GameCore::Reporting::Notification::GovernorAppointment+0x21f00>
    0x2d2cea5: add    rax,0x10
    0x2d2cea9: mov    QWORD PTR [rbx],rax
    0x2d2ceac: pop    rbx
    0x2d2cead: ret
    */
    throw "TODO: reconstruct 0x2d2ce90";
}
// XP2 pending 0x2d2cf70
void GameCore::Reporting::Notification::GovernorAppointment::Register() {
    /* XP2 assembly
    0x2d2cf70: push   rax
    0x2d2cf71: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2cf76: mov    rcx,QWORD PTR [rax]
    0x2d2cf79: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2cf80: mov    rdx,QWORD PTR [rip+0xdf4fe1]        # 3b21f68 <GameCore::Reporting::Notification::GovernorAppointment::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdf5018>
    0x2d2cf87: mov    esi,0x77af5297
    0x2d2cf8c: mov    rdi,rax
    0x2d2cf8f: pop    rax
    0x2d2cf90: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d2cf70";
}
// XP2 pending 0x2d2cf50
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::GovernorAppointment::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d2cf50: mov    eax,edx
    0x2d2cf52: mov    ecx,esi
    0x2d2cf54: mov    edx,edi
    0x2d2cf56: lea    rdi,[rip+0x53]        # 2d2cfb0 <GameCore::Reporting::Notification::GovernorAppointment::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2cf5d: lea    rsi,[rip+0xeda7bc]        # 3c07720 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2cf64: xor    r9d,r9d
    0x2d2cf67: mov    r8d,eax
    0x2d2cf6a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d2cf50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::GovernorIdleNotification
// XP2 pending 0x2d2d1e0
GameCore::Reporting::Notification::GovernorIdleNotification::~GovernorIdleNotification() {
    /* XP2 assembly
    0x2d2d1e0: push   rbx
    0x2d2d1e1: mov    rbx,rdi
    0x2d2d1e4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2d1e9: mov    rdi,rbx
    0x2d2d1ec: pop    rbx
    0x2d2d1ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d2d1e0";
}
// XP2 pending 0x2d2d050
GameCore::Reporting::Notification::GovernorIdleNotification::GovernorIdleNotification() {
    /* XP2 assembly
    0x2d2d050: push   rbx
    0x2d2d051: mov    rbx,rdi
    0x2d2d054: mov    esi,0x22508f03
    0x2d2d059: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2d05e: mov    rax,QWORD PTR [rip+0xddf9a3]        # 3b0ca08 <vtable for GameCore::Reporting::Notification::GovernorIdleNotification+0x16a48>
    0x2d2d065: add    rax,0x10
    0x2d2d069: mov    QWORD PTR [rbx],rax
    0x2d2d06c: pop    rbx
    0x2d2d06d: ret
    */
    throw "TODO: reconstruct 0x2d2d050";
}
// XP2 pending 0x2d2d120
void GameCore::Reporting::Notification::GovernorIdleNotification::Register() {
    /* XP2 assembly
    0x2d2d120: push   rax
    0x2d2d121: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2d126: mov    rcx,QWORD PTR [rax]
    0x2d2d129: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2d130: mov    rdx,QWORD PTR [rip+0xde76a9]        # 3b147e0 <GameCore::Reporting::Notification::GovernorIdleNotification::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xde76e0>
    0x2d2d137: mov    esi,0x22508f03
    0x2d2d13c: mov    rdi,rax
    0x2d2d13f: pop    rax
    0x2d2d140: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d2d120";
}
// XP2 pending 0x2d2d100
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::GovernorIdleNotification::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d2d100: mov    eax,edx
    0x2d2d102: mov    ecx,esi
    0x2d2d104: mov    edx,edi
    0x2d2d106: lea    rdi,[rip+0x53]        # 2d2d160 <GameCore::Reporting::Notification::GovernorIdleNotification::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2d10d: lea    rsi,[rip+0xeda62c]        # 3c07740 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2d114: xor    r9d,r9d
    0x2d2d117: mov    r8d,eax
    0x2d2d11a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d2d100";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::GovernorOpportunity
// XP2 pending 0x2d2d3a0
GameCore::Reporting::Notification::GovernorOpportunity::~GovernorOpportunity() {
    /* XP2 assembly
    0x2d2d3a0: push   rbx
    0x2d2d3a1: mov    rbx,rdi
    0x2d2d3a4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2d3a9: mov    rdi,rbx
    0x2d2d3ac: pop    rbx
    0x2d2d3ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d2d3a0";
}
// XP2 pending 0x2d2d200
GameCore::Reporting::Notification::GovernorOpportunity::GovernorOpportunity() {
    /* XP2 assembly
    0x2d2d200: push   rbx
    0x2d2d201: mov    rbx,rdi
    0x2d2d204: mov    esi,0x66b458a0
    0x2d2d209: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2d20e: mov    rax,QWORD PTR [rip+0xdd8c2b]        # 3b05e40 <vtable for GameCore::Reporting::Notification::GovernorOpportunity+0xfdb0>
    0x2d2d215: add    rax,0x10
    0x2d2d219: mov    QWORD PTR [rbx],rax
    0x2d2d21c: pop    rbx
    0x2d2d21d: ret
    */
    throw "TODO: reconstruct 0x2d2d200";
}
// XP2 pending 0x2d2d2e0
void GameCore::Reporting::Notification::GovernorOpportunity::Register() {
    /* XP2 assembly
    0x2d2d2e0: push   rax
    0x2d2d2e1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2d2e6: mov    rcx,QWORD PTR [rax]
    0x2d2d2e9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2d2f0: mov    rdx,QWORD PTR [rip+0xdf2af9]        # 3b1fdf0 <GameCore::Reporting::Notification::GovernorOpportunity::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdf2b30>
    0x2d2d2f7: mov    esi,0x66b458a0
    0x2d2d2fc: mov    rdi,rax
    0x2d2d2ff: pop    rax
    0x2d2d300: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d2d2e0";
}
// XP2 pending 0x2d2d2c0
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::GovernorOpportunity::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d2d2c0: mov    eax,edx
    0x2d2d2c2: mov    ecx,esi
    0x2d2d2c4: mov    edx,edi
    0x2d2d2c6: lea    rdi,[rip+0x53]        # 2d2d320 <GameCore::Reporting::Notification::GovernorOpportunity::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2d2cd: lea    rsi,[rip+0xeda48c]        # 3c07760 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2d2d4: xor    r9d,r9d
    0x2d2d2d7: mov    r8d,eax
    0x2d2d2da: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d2d2c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::GovernorPromotionNotification
// XP2 pending 0x2d2d560
GameCore::Reporting::Notification::GovernorPromotionNotification::~GovernorPromotionNotification() {
    /* XP2 assembly
    0x2d2d560: push   rbx
    0x2d2d561: mov    rbx,rdi
    0x2d2d564: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2d569: mov    rdi,rbx
    0x2d2d56c: pop    rbx
    0x2d2d56d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d2d560";
}
// XP2 pending 0x2d2d3c0
GameCore::Reporting::Notification::GovernorPromotionNotification::GovernorPromotionNotification() {
    /* XP2 assembly
    0x2d2d3c0: push   rbx
    0x2d2d3c1: mov    rbx,rdi
    0x2d2d3c4: mov    esi,0xe713cfb6
    0x2d2d3c9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2d3ce: mov    rax,QWORD PTR [rip+0xdee2a3]        # 3b1b678 <vtable for GameCore::Reporting::Notification::GovernorPromotionNotification+0x25518>
    0x2d2d3d5: add    rax,0x10
    0x2d2d3d9: mov    QWORD PTR [rbx],rax
    0x2d2d3dc: pop    rbx
    0x2d2d3dd: ret
    */
    throw "TODO: reconstruct 0x2d2d3c0";
}
// XP2 pending 0x2d2d4a0
void GameCore::Reporting::Notification::GovernorPromotionNotification::Register() {
    /* XP2 assembly
    0x2d2d4a0: push   rax
    0x2d2d4a1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2d4a6: mov    rcx,QWORD PTR [rax]
    0x2d2d4a9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2d4b0: mov    rdx,QWORD PTR [rip+0xde3151]        # 3b10608 <GameCore::Reporting::Notification::GovernorPromotionNotification::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xde3188>
    0x2d2d4b7: mov    esi,0xe713cfb6
    0x2d2d4bc: mov    rdi,rax
    0x2d2d4bf: pop    rax
    0x2d2d4c0: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d2d4a0";
}
// XP2 pending 0x2d2d480
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::GovernorPromotionNotification::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d2d480: mov    eax,edx
    0x2d2d482: mov    ecx,esi
    0x2d2d484: mov    edx,edi
    0x2d2d486: lea    rdi,[rip+0x53]        # 2d2d4e0 <GameCore::Reporting::Notification::GovernorPromotionNotification::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2d48d: lea    rsi,[rip+0xeda2ec]        # 3c07780 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2d494: xor    r9d,r9d
    0x2d2d497: mov    r8d,eax
    0x2d2d49a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d2d480";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::Instance
// XP2 pending 0x2d2d780
c6::Notification::~Notification() {
    /* XP2 assembly
    0x2d2d780: push   rbx
    0x2d2d781: mov    rbx,rdi
    0x2d2d784: mov    rax,QWORD PTR [rip+0xdf19a5]        # 3b1f130 <vtable for GameCore::Reporting::Notification::Instance+0x28f08>
    0x2d2d78b: add    rax,0x10
    0x2d2d78f: mov    QWORD PTR [rbx],rax
    0x2d2d792: lea    rdi,[rbx+0x140]
    0x2d2d799: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2d2d79e: lea    rdi,[rbx+0xa0]
    0x2d2d7a5: call   1e2f960 <Localization::String::~String()@plt>
    0x2d2d7aa: add    rbx,0x20
    0x2d2d7ae: mov    rdi,rbx
    0x2d2d7b1: pop    rbx
    0x2d2d7b2: jmp    1e2f960 <Localization::String::~String()@plt>
    */
    throw "TODO: reconstruct 0x2d2d780";
}
// XP2 pending 0x2d2d7c0
c6::Notification::~Notification() {
    /* XP2 assembly
    0x2d2d7c0: push   rbx
    0x2d2d7c1: mov    rbx,rdi
    0x2d2d7c4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2d7c9: mov    rdi,rbx
    0x2d2d7cc: pop    rbx
    0x2d2d7cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d2d7c0";
}
// XP2 pending 0x2722dc0
GameCore::Notifications::Types c6::Notification::GetType() const {
    /* XP2 assembly
    0x2722dc0: mov    eax,DWORD PTR [rdi+0x10]
    0x2722dc3: ret
    */
    throw "TODO: reconstruct 0x2722dc0";
}
// XP2 pending 0x2cd04f0
GameCore::Notifications::Group::Types c6::Notification::GetGroup() const {
    /* XP2 assembly
    0x2cd04f0: mov    eax,DWORD PTR [rdi+0x18]
    0x2cd04f3: ret
    */
    throw "TODO: reconstruct 0x2cd04f0";
}
// XP2 pending 0x2cd0640
bool c6::Notification::IsAutoNotify() const {
    /* XP2 assembly
    0x2cd0640: mov    al,BYTE PTR [rdi+0x19b]
    0x2cd0646: ret
    */
    throw "TODO: reconstruct 0x2cd0640";
}
// XP2 pending 0x2d2e500
bool c6::Notification::IsVisibleInUI() const {
    /* XP2 assembly
    0x2d2e500: push   rbx
    0x2d2e501: mov    rbx,rdi
    0x2d2e504: lea    rdi,[rbx+0x140]
    0x2d2e50b: mov    esi,0x7c60c60f
    0x2d2e510: call   1ec9460 <Data::TypedVariantVectorMap::FindVariant(unsigned int) const@plt>
    0x2d2e515: test   rax,rax
    0x2d2e518: je     2d2e523
    0x2d2e51a: mov    rdi,rax
    0x2d2e51d: pop    rbx
    0x2d2e51e: jmp    1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x2d2e523: call   1e24190 <GameCore::Definitions::GetNotificationDefinitions()@plt>
    0x2d2e528: mov    esi,DWORD PTR [rbx+0x10]
    0x2d2e52b: mov    rdi,rax
    0x2d2e52e: call   1ebd630 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::Find(unsigned int) const@plt>
    0x2d2e533: test   rax,rax
    0x2d2e536: je     2d2e541
    0x2d2e538: mov    rdi,rax
    0x2d2e53b: pop    rbx
    0x2d2e53c: jmp    1eb2f00 <GameCore::Definition::Notification::IsVisibleInUI() const@plt>
    0x2d2e541: mov    al,0x1
    0x2d2e543: pop    rbx
    0x2d2e544: ret
    */
    throw "TODO: reconstruct 0x2d2e500";
}
// XP2 pending 0x2d2e550
bool c6::Notification::IsIconDisplayable() const {
    /* XP2 assembly
    0x2d2e550: push   rbx
    0x2d2e551: mov    rbx,rdi
    0x2d2e554: lea    rdi,[rbx+0x140]
    0x2d2e55b: mov    esi,0xaf9f0e98
    0x2d2e560: call   1ec9460 <Data::TypedVariantVectorMap::FindVariant(unsigned int) const@plt>
    0x2d2e565: test   rax,rax
    0x2d2e568: je     2d2e573
    0x2d2e56a: mov    rdi,rax
    0x2d2e56d: pop    rbx
    0x2d2e56e: jmp    1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x2d2e573: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2d2e578: mov    rdi,rax
    0x2d2e57b: call   1f4b370 <GameCore::Configuration::Game::Instance::IsNetworkMultiplayer() const@plt>
    0x2d2e580: test   al,al
    0x2d2e582: jne    2d2e5a2
    0x2d2e584: call   1e24190 <GameCore::Definitions::GetNotificationDefinitions()@plt>
    0x2d2e589: mov    esi,DWORD PTR [rbx+0x10]
    0x2d2e58c: mov    rdi,rax
    0x2d2e58f: call   1ebd630 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::Find(unsigned int) const@plt>
    0x2d2e594: test   rax,rax
    0x2d2e597: je     2d2e5a2
    0x2d2e599: mov    rdi,rax
    0x2d2e59c: pop    rbx
    0x2d2e59d: jmp    1e48080 <GameCore::Definition::Notification::IsShowIconSinglePlayer() const@plt>
    0x2d2e5a2: mov    al,0x1
    0x2d2e5a4: pop    rbx
    0x2d2e5a5: ret
    */
    throw "TODO: reconstruct 0x2d2e550";
}
// XP2 pending 0x2cd0310
Localization::String & c6::Notification::GetMessageA() const {
    /* XP2 assembly
    0x2cd0310: lea    rax,[rdi+0x20]
    0x2cd0314: ret
    */
    throw "TODO: reconstruct 0x2cd0310";
}
// XP2 pending 0x2cd0320
Localization::String & c6::Notification::GetSummary() const {
    /* XP2 assembly
    0x2cd0320: lea    rax,[rdi+0xa0]
    0x2cd0327: ret
    */
    throw "TODO: reconstruct 0x2cd0320";
}
// XP2 pending 0x2cd0650
bool c6::Notification::IsLocationValid() const {
    /* XP2 assembly
    0x2cd0650: add    rdi,0x120
    0x2cd0657: jmp    1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    */
    throw "TODO: reconstruct 0x2cd0650";
}
// XP2 pending 0x2cd0490
int c6::Notification::GetExpireTurn() const {
    /* XP2 assembly
    0x2cd0490: mov    eax,DWORD PTR [rdi+0x18c]
    0x2cd0496: add    eax,DWORD PTR [rdi+0x188]
    0x2cd049c: ret
    */
    throw "TODO: reconstruct 0x2cd0490";
}
// XP2 pending 0x2d2df60
bool c6::Notification::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2d2df60: push   r14
    0x2d2df62: push   rbx
    0x2d2df63: push   rax
    0x2d2df64: mov    rbx,rsi
    0x2d2df67: mov    r14,rdi
    0x2d2df6a: lea    rsi,[rsp+0x4]
    0x2d2df6f: mov    rdi,rbx
    0x2d2df72: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2d2df77: lea    rsi,[r14+0x8]
    0x2d2df7b: mov    rdi,rbx
    0x2d2df7e: call   1f4f720 <Serialization::operator>>(Serialization::IStream&, GameCore::Player::NotificationID&)@plt>
    0x2d2df83: lea    rsi,[r14+0x10]
    0x2d2df87: mov    rdi,rbx
    0x2d2df8a: call   1f2b710 <Serialization::operator>>(Serialization::IStream&, GameCore::Notifications::Types&)@plt>
    0x2d2df8f: lea    rsi,[r14+0x14]
    0x2d2df93: mov    rdi,rbx
    0x2d2df96: call   1f25770 <Serialization::operator>>(Serialization::IStream&, GameCore::Notifications::Severity::Types&)@plt>
    0x2d2df9b: lea    rsi,[r14+0x20]
    0x2d2df9f: mov    rdi,rbx
    0x2d2dfa2: call   1f0f6b0 <Serialization::operator>>(Serialization::IStream&, Localization::String&)@plt>
    0x2d2dfa7: lea    rsi,[r14+0xa0]
    0x2d2dfae: mov    rdi,rbx
    0x2d2dfb1: call   1f0f6b0 <Serialization::operator>>(Serialization::IStream&, Localization::String&)@plt>
    0x2d2dfb6: lea    rsi,[r14+0x120]
    0x2d2dfbd: mov    rdi,rbx
    0x2d2dfc0: call   1f8f620 <Serialization::operator>>(Serialization::IStream&, GameCore::PlotCoord&)@plt>
    0x2d2dfc5: lea    rsi,[r14+0x128]
    0x2d2dfcc: mov    rdi,rbx
    0x2d2dfcf: call   1fa2730 <Serialization::operator>>(Serialization::IStream&, GameCore::Player::ComponentID&)@plt>
    0x2d2dfd4: lea    rsi,[r14+0x188]
    0x2d2dfdb: mov    rdi,rbx
    0x2d2dfde: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2d2dfe3: lea    rsi,[r14+0x18c]
    0x2d2dfea: mov    rdi,rbx
    0x2d2dfed: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2d2dff2: lea    rsi,[r14+0x198]
    0x2d2dff9: mov    rdi,rbx
    0x2d2dffc: call   1f3f970 <Serialization::IStream& Serialization::IStream::operator>><bool>(bool&)@plt>
    0x2d2e001: lea    rsi,[r14+0x199]
    0x2d2e008: mov    rdi,rbx
    0x2d2e00b: call   1f3f970 <Serialization::IStream& Serialization::IStream::operator>><bool>(bool&)@plt>
    0x2d2e010: lea    rsi,[r14+0x19a]
    0x2d2e017: mov    rdi,rbx
    0x2d2e01a: call   1f3f970 <Serialization::IStream& Serialization::IStream::operator>><bool>(bool&)@plt>
    0x2d2e01f: cmp    DWORD PTR [rsp+0x4],0x2
    0x2d2e024: jl     2d2e098
    0x2d2e026: lea    rsi,[r14+0x190]
    0x2d2e02d: mov    rdi,rbx
    0x2d2e030: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2d2e035: cmp    DWORD PTR [rsp+0x4],0x3
    0x2d2e03a: jl     2d2e098
    0x2d2e03c: lea    rsi,[r14+0x19b]
    0x2d2e043: mov    rdi,rbx
    0x2d2e046: call   1f3f970 <Serialization::IStream& Serialization::IStream::operator>><bool>(bool&)@plt>
    0x2d2e04b: cmp    DWORD PTR [rsp+0x4],0x4
    0x2d2e050: jl     2d2e098
    0x2d2e052: lea    rsi,[r14+0x19c]
    0x2d2e059: mov    rdi,rbx
    0x2d2e05c: call   1f3f970 <Serialization::IStream& Serialization::IStream::operator>><bool>(bool&)@plt>
    0x2d2e061: lea    rsi,[r14+0x140]
    0x2d2e068: mov    rdi,rbx
    0x2d2e06b: call   1f9da30 <Data::operator>>(Serialization::IStream&, Data::TypedVariantVectorMap&)@plt>
    0x2d2e070: cmp    DWORD PTR [rsp+0x4],0x5
    0x2d2e075: jl     2d2e098
    0x2d2e077: lea    rsi,[r14+0x19d]
    0x2d2e07e: mov    rdi,rbx
    0x2d2e081: call   1f3f970 <Serialization::IStream& Serialization::IStream::operator>><bool>(bool&)@plt>
    0x2d2e086: add    r14,0x19e
    0x2d2e08d: mov    rdi,rbx
    0x2d2e090: mov    rsi,r14
    0x2d2e093: call   1f3f970 <Serialization::IStream& Serialization::IStream::operator>><bool>(bool&)@plt>
    0x2d2e098: mov    al,0x1
    0x2d2e09a: add    rsp,0x8
    0x2d2e09e: pop    rbx
    0x2d2e09f: pop    r14
    0x2d2e0a1: ret
    */
    throw "TODO: reconstruct 0x2d2df60";
}
// XP2 pending 0x2d2e0b0
bool c6::Notification::Write(Serialization::OStream & writeTo) const {
    /* XP2 assembly
    0x2d2e0b0: push   r14
    0x2d2e0b2: push   rbx
    0x2d2e0b3: push   rax
    0x2d2e0b4: mov    rbx,rsi
    0x2d2e0b7: mov    r14,rdi
    0x2d2e0ba: lea    rsi,[rip+0x258d7f]        # 2f86e40 <GameCore::Reporting::Notification::CurrentVersion>
    0x2d2e0c1: mov    rdi,rbx
    0x2d2e0c4: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2d2e0c9: lea    rsi,[r14+0x8]
    0x2d2e0cd: mov    rdi,rbx
    0x2d2e0d0: call   1ef3a30 <Serialization::operator<<(Serialization::OStream&, GameCore::Player::NotificationID const&)@plt>
    0x2d2e0d5: lea    rsi,[r14+0x10]
    0x2d2e0d9: mov    rdi,rbx
    0x2d2e0dc: call   1e5f750 <Serialization::operator<<(Serialization::OStream&, GameCore::Notifications::Types const&)@plt>
    0x2d2e0e1: lea    rsi,[r14+0x14]
    0x2d2e0e5: mov    rdi,rbx
    0x2d2e0e8: call   1e853d0 <Serialization::operator<<(Serialization::OStream&, GameCore::Notifications::Severity::Types const&)@plt>
    0x2d2e0ed: lea    rsi,[r14+0x20]
    0x2d2e0f1: mov    rdi,rbx
    0x2d2e0f4: call   1f857a0 <Serialization::operator<<(Serialization::OStream&, Localization::String const&)@plt>
    0x2d2e0f9: lea    rsi,[r14+0xa0]
    0x2d2e100: mov    rdi,rbx
    0x2d2e103: call   1f857a0 <Serialization::operator<<(Serialization::OStream&, Localization::String const&)@plt>
    0x2d2e108: lea    rsi,[r14+0x120]
    0x2d2e10f: mov    rdi,rbx
    0x2d2e112: call   1f1db30 <Serialization::operator<<(Serialization::OStream&, GameCore::PlotCoord const&)@plt>
    0x2d2e117: lea    rsi,[r14+0x128]
    0x2d2e11e: mov    rdi,rbx
    0x2d2e121: call   1f446f0 <Serialization::operator<<(Serialization::OStream&, GameCore::Player::ComponentID const&)@plt>
    0x2d2e126: lea    rsi,[r14+0x188]
    0x2d2e12d: mov    rdi,rbx
    0x2d2e130: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2d2e135: lea    rsi,[r14+0x18c]
    0x2d2e13c: mov    rdi,rbx
    0x2d2e13f: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2d2e144: lea    rsi,[r14+0x198]
    0x2d2e14b: mov    rdi,rbx
    0x2d2e14e: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x2d2e153: lea    rsi,[r14+0x199]
    0x2d2e15a: mov    rdi,rbx
    0x2d2e15d: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x2d2e162: lea    rsi,[r14+0x19a]
    0x2d2e169: mov    rdi,rbx
    0x2d2e16c: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x2d2e171: lea    rsi,[r14+0x190]
    0x2d2e178: mov    rdi,rbx
    0x2d2e17b: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2d2e180: lea    rsi,[r14+0x19b]
    0x2d2e187: mov    rdi,rbx
    0x2d2e18a: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x2d2e18f: lea    rsi,[r14+0x19c]
    0x2d2e196: mov    rdi,rbx
    0x2d2e199: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x2d2e19e: lea    rdi,[r14+0x140]
    0x2d2e1a5: mov    edx,0x1
    0x2d2e1aa: mov    rsi,rbx
    0x2d2e1ad: call   1e24a60 <Data::TypedVariantVectorMap::Serialize(Serialization::OStream&, Data::VariantSerializationOptions) const@plt>
    0x2d2e1b2: lea    rsi,[r14+0x19d]
    0x2d2e1b9: mov    rdi,rbx
    0x2d2e1bc: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x2d2e1c1: lea    rsi,[r14+0x19e]
    0x2d2e1c8: mov    rdi,rbx
    0x2d2e1cb: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x2d2e1d0: mov    al,0x1
    0x2d2e1d2: add    rsp,0x8
    0x2d2e1d6: pop    rbx
    0x2d2e1d7: pop    r14
    0x2d2e1d9: ret
    */
    throw "TODO: reconstruct 0x2d2e0b0";
}
// XP2 pending 0x2d2e4a0
void c6::Notification::SetPool(GameCore::Reporting::Notification::PoolType * pkPool) {
    /* XP2 assembly
    0x2d2e4a0: mov    QWORD PTR [rdi+0x138],rsi
    0x2d2e4a7: ret
    */
    throw "TODO: reconstruct 0x2d2e4a0";
}
// XP2 pending 0x2d2e650
void c6::Notification::RegisterDefault() {
    /* XP2 assembly
    0x2d2e650: ret
    */
    throw "TODO: reconstruct 0x2d2e650";
}
// XP2 pending 0x2d2e630
GameCore::Reporting::Notification::Instance * c6::Notification::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d2e630: mov    r9,rcx
    0x2d2e633: mov    eax,edx
    0x2d2e635: mov    ecx,esi
    0x2d2e637: mov    edx,edi
    0x2d2e639: lea    rdi,[rip+0x80]        # 2d2e6c0 <GameCore::Reporting::Notification::Instance::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2e640: lea    rsi,[rip+0xed91b9]        # 3c07800 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2e647: mov    r8d,eax
    0x2d2e64a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d2e630";
}
// XP2 pending 0x2d2e430
void c6::Notification::SetAddedTurn(int iTurn) {
    /* XP2 assembly
    0x2d2e430: mov    DWORD PTR [rdi+0x188],esi
    0x2d2e436: ret
    */
    throw "TODO: reconstruct 0x2d2e430";
}
// XP2 pending 0x2d2e440
void c6::Notification::SetExpireTurnDelta(int iTurnDelta) {
    /* XP2 assembly
    0x2d2e440: mov    DWORD PTR [rdi+0x18c],esi
    0x2d2e446: ret
    */
    throw "TODO: reconstruct 0x2d2e440";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::Manager
// XP2 pending 0x2d2ed70
c6::NotificationManager::NotificationManager() {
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
    throw "TODO: reconstruct 0x2d2ed70";
}
// XP2 pending 0x2d2edb0
c6::NotificationManager::~NotificationManager() {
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
    throw "TODO: reconstruct 0x2d2edb0";
}
// XP2 pending 0x2d2ede0
c6::NotificationManager::~NotificationManager() {
    /* XP2 assembly
    0x2d2ede0: push   rbx
    0x2d2ede1: mov    rbx,rdi
    0x2d2ede4: call   1ee62f0 <GameCore::Reporting::Notification::Manager::~Manager()@plt>
    0x2d2ede9: mov    rdi,rbx
    0x2d2edec: pop    rbx
    0x2d2eded: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d2ede0";
}
// XP2 pending 0x2d2ef30
void c6::NotificationManager::Reset() {
    /* XP2 assembly
    0x2d2ef30: ret
    */
    throw "TODO: reconstruct 0x2d2ef30";
}
// XP2 pending 0x2d2f650
bool c6::NotificationManager::RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence) {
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
    throw "TODO: reconstruct 0x2d2f650";
}
// XP2 pending 0x2d2ef60
void c6::NotificationManager::RegisterNotifications() {
    /* XP2 assembly
    0x2d2ef60: jmp    1f22720 <GameCore::Reporting::Notification::Instance::RegisterDefault()@plt>
    */
    throw "TODO: reconstruct 0x2d2ef60";
}
// XP2 pending 0x2d2f690
void c6::NotificationManager::RestoreVisualState(GameCore::PlayerTypes ePlayer) {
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
    throw "TODO: reconstruct 0x2d2f690";
}
// XP2 pending 0x2d2f820
bool c6::NotificationManager::Read(Serialization::IStream & loadFrom) {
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
    throw "TODO: reconstruct 0x2d2f820";
}
// XP2 pending 0x2d2f890
bool c6::NotificationManager::Write(Serialization::OStream & writeTo) {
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
    throw "TODO: reconstruct 0x2d2f890";
}
// XP2 pending 0x2d2f900
void c6::NotificationManager::RegisterParameters() {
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
    throw "TODO: reconstruct 0x2d2f900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::PlayerDefeated
// XP2 pending 0x2d31600
GameCore::Reporting::Notification::PlayerDefeated::~PlayerDefeated() {
    /* XP2 assembly
    0x2d31600: push   rbx
    0x2d31601: mov    rbx,rdi
    0x2d31604: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d31609: mov    rdi,rbx
    0x2d3160c: pop    rbx
    0x2d3160d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d31600";
}
// XP2 pending 0x2d313d0
GameCore::Reporting::Notification::PlayerDefeated::PlayerDefeated() {
    /* XP2 assembly
    0x2d313d0: push   rbx
    0x2d313d1: mov    rbx,rdi
    0x2d313d4: mov    esi,0x85ace716
    0x2d313d9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d313de: mov    rax,QWORD PTR [rip+0xdd49f3]        # 3b05dd8 <vtable for GameCore::Reporting::Notification::PlayerDefeated+0xf988>
    0x2d313e5: add    rax,0x10
    0x2d313e9: mov    QWORD PTR [rbx],rax
    0x2d313ec: pop    rbx
    0x2d313ed: ret
    */
    throw "TODO: reconstruct 0x2d313d0";
}
// XP2 pending 0x2d31540
void GameCore::Reporting::Notification::PlayerDefeated::Register() {
    /* XP2 assembly
    0x2d31540: push   rax
    0x2d31541: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d31546: mov    rcx,QWORD PTR [rax]
    0x2d31549: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d31550: mov    rdx,QWORD PTR [rip+0xded071]        # 3b1e5c8 <GameCore::Reporting::Notification::PlayerDefeated::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xded0a8>
    0x2d31557: mov    esi,0x85ace716
    0x2d3155c: mov    rdi,rax
    0x2d3155f: pop    rax
    0x2d31560: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d31540";
}
// XP2 pending 0x2d31520
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::PlayerDefeated::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d31520: mov    r9,rcx
    0x2d31523: mov    eax,edx
    0x2d31525: mov    ecx,esi
    0x2d31527: mov    edx,edi
    0x2d31529: lea    rdi,[rip+0x50]        # 2d31580 <GameCore::Reporting::Notification::PlayerDefeated::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d31530: lea    rsi,[rip+0xed6319]        # 3c07850 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d31537: mov    r8d,eax
    0x2d3153a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d31520";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::PlayerNotifications
// XP2 pending 0x2d2fa80
c6::PlayerNotifications::PlayerNotifications() {
    /* XP2 assembly
    0x2d2fa80: add    rdi,0x8
    0x2d2fa84: jmp    1e2d200 <eastl::fixed_list<GameCore::Reporting::Notification::Instance*, 32ul, true, eastl::allocator>::fixed_list()@plt>
    */
    throw "TODO: reconstruct 0x2d2fa80";
}
// XP2 pending 0x2d2fe90
c6::PlayerNotifications::~PlayerNotifications() {
    /* XP2 assembly
    0x2d2fe90: add    rdi,0x8
    0x2d2fe94: jmp    1f07720 <eastl::ListBase<GameCore::Reporting::Notification::Instance*, eastl::fixed_node_allocator<24ul, 32ul, 8ul, 0ul, true, eastl::allocator> >::~ListBase()@plt>
    */
    throw "TODO: reconstruct 0x2d2fe90";
}
// XP2 pending 0x2d312b0
void c6::PlayerNotifications::RestoreVisualState() {
    /* XP2 assembly
    0x2d312b0: push   r15
    0x2d312b2: push   r14
    0x2d312b4: push   r12
    0x2d312b6: push   rbx
    0x2d312b7: sub    rsp,0x28
    0x2d312bb: mov    r14,rdi
    0x2d312be: lea    rdi,[rsp+0x20]
    0x2d312c3: mov    esi,0xb93df1b5
    0x2d312c8: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d312cd: mov    rdi,QWORD PTR [rsp+0x20]
    0x2d312d2: call   1ef19d0 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type)@plt>
    0x2d312d7: add    r14,0x8
    0x2d312db: lea    r15,[rsp+0x18]
    0x2d312e0: mov    rdi,r15
    0x2d312e3: mov    rsi,r14
    0x2d312e6: call   1e2e4f0 <eastl::list<GameCore::Reporting::Notification::Instance*, eastl::fixed_node_allocator<24ul, 32ul, 8ul, 0ul, true, eastl::allocator> >::begin()@plt>
    0x2d312eb: lea    rbx,[rsp+0x10]
    0x2d312f0: mov    rdi,rbx
    0x2d312f3: mov    rsi,r14
    0x2d312f6: call   1edb300 <eastl::list<GameCore::Reporting::Notification::Instance*, eastl::fixed_node_allocator<24ul, 32ul, 8ul, 0ul, true, eastl::allocator> >::end()@plt>
    0x2d312fb: mov    rdi,r15
    0x2d312fe: mov    rsi,rbx
    0x2d31301: call   1f4c1b0 <bool eastl::operator!=<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance**, GameCore::Reporting::Notification::Instance*&>(eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance**, GameCore::Reporting::Notification::Instance*&> const&, eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance**, GameCore::Reporting::Notification::Instance*&> const&)@plt>
    0x2d31306: test   al,al
    0x2d31308: je     2d31383
    0x2d3130a: lea    rbx,[rsp+0x18]
    0x2d3130f: lea    r15,[rsp+0x10]
    0x2d31314: lea    r12,[rsp+0x8]
    0x2d31319: nop    DWORD PTR [rax+0x0]
    0x2d31320: mov    rdi,rbx
    0x2d31323: call   1ea37f0 <eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance**, GameCore::Reporting::Notification::Instance*&>::operator*() const@plt>
    0x2d31328: mov    rdi,QWORD PTR [rax]
    0x2d3132b: call   1fb8d00 <GameCore::Reporting::Notification::Instance::IsDismissed() const@plt>
    0x2d31330: test   al,al
    0x2d31332: jne    2d31361
    0x2d31334: mov    esi,0xf26f3acf
    0x2d31339: mov    rdi,r12
    0x2d3133c: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d31341: mov    rdi,rbx
    0x2d31344: call   1ea37f0 <eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance**, GameCore::Reporting::Notification::Instance*&>::operator*() const@plt>
    0x2d31349: mov    rsi,QWORD PTR [rax]
    0x2d3134c: mov    rdi,r15
    0x2d3134f: call   1e413a0 <GameCore::Reporting::Notification::Instance::GetID() const@plt>
    0x2d31354: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d31359: mov    rsi,r15
    0x2d3135c: call   1eaf290 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&)@plt>
    0x2d31361: mov    rdi,rbx
    0x2d31364: call   1eca170 <eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance**, GameCore::Reporting::Notification::Instance*&>::operator++()@plt>
    0x2d31369: mov    rdi,r15
    0x2d3136c: mov    rsi,r14
    0x2d3136f: call   1edb300 <eastl::list<GameCore::Reporting::Notification::Instance*, eastl::fixed_node_allocator<24ul, 32ul, 8ul, 0ul, true, eastl::allocator> >::end()@plt>
    0x2d31374: mov    rdi,rbx
    0x2d31377: mov    rsi,r15
    0x2d3137a: call   1f4c1b0 <bool eastl::operator!=<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance**, GameCore::Reporting::Notification::Instance*&>(eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance**, GameCore::Reporting::Notification::Instance*&> const&, eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance**, GameCore::Reporting::Notification::Instance*&> const&)@plt>
    0x2d3137f: test   al,al
    0x2d31381: jne    2d31320
    0x2d31383: add    rsp,0x28
    0x2d31387: pop    rbx
    0x2d31388: pop    r12
    0x2d3138a: pop    r14
    0x2d3138c: pop    r15
    0x2d3138e: ret
    */
    throw "TODO: reconstruct 0x2d312b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::PromoteUnit
// XP2 pending 0x2d31df0
c6::PromoteUnit::~PromoteUnit() {
    /* XP2 assembly
    0x2d31df0: push   rbx
    0x2d31df1: mov    rbx,rdi
    0x2d31df4: mov    rax,QWORD PTR [rip+0xde4635]        # 3b16430 <vtable for GameCore::Reporting::Notification::PromoteUnit+0x1fe40>
    0x2d31dfb: add    rax,0x10
    0x2d31dff: mov    QWORD PTR [rbx],rax
    0x2d31e02: lea    rdi,[rbx+0x1a0]
    0x2d31e09: call   1f312c0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2d31e0e: mov    rdi,rbx
    0x2d31e11: pop    rbx
    0x2d31e12: jmp    1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    */
    throw "TODO: reconstruct 0x2d31df0";
}
// XP2 pending 0x2d31e20
c6::PromoteUnit::~PromoteUnit() {
    /* XP2 assembly
    0x2d31e20: push   rbx
    0x2d31e21: mov    rbx,rdi
    0x2d31e24: call   1eeae40 <GameCore::Reporting::Notification::PromoteUnit::~PromoteUnit()@plt>
    0x2d31e29: mov    rdi,rbx
    0x2d31e2c: pop    rbx
    0x2d31e2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d31e20";
}
// XP2 pending 0x2d317b0
c6::PromoteUnit::PromoteUnit() {
    /* XP2 assembly
    0x2d317b0: push   r14
    0x2d317b2: push   rbx
    0x2d317b3: push   rax
    0x2d317b4: mov    rbx,rdi
    0x2d317b7: mov    esi,0x2ba6e111
    0x2d317bc: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d317c1: mov    rax,QWORD PTR [rip+0xde4c68]        # 3b16430 <vtable for GameCore::Reporting::Notification::PromoteUnit+0x1fe40>
    0x2d317c8: add    rax,0x10
    0x2d317cc: mov    QWORD PTR [rbx],rax
    0x2d317cf: lea    rdi,[rbx+0x1a0]
    0x2d317d6: call   1f33080 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2d317db: add    rsp,0x8
    0x2d317df: pop    rbx
    0x2d317e0: pop    r14
    0x2d317e2: ret
    0x2d317e3: mov    r14,rax
    0x2d317e6: mov    rdi,rbx
    0x2d317e9: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d317ee: mov    rdi,r14
    0x2d317f1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d317b0";
}
#endif // XP2 scaffold
