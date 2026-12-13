#include "c6/blocking.hpp"
#include "c6/policies.hpp"

#include <algorithm>
#include <bit>
#include <stdexcept>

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
std::int32_t PlayerDecisions::CommandUnitCount() const {
    UnitCounts counts;
    if (player != -1 && human) {
        GetUnitCounts(units, human, counts);
    }
    return std::bit_cast<std::int32_t>(counts.movable - counts.excluded);
}

// Linux XP2 RVA 0x1fcd080
std::uint32_t PlayerDecisions::CityCount() const {
    return static_cast<std::uint32_t>(cities.size());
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

// Linux XP2 RVA 0x2d2b730
void Notification::InitializeDecision(DecisionType kind, const PlayerDecisions& player) {
    switch (kind) {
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
    can_user_dismiss = false;
    check_expiry_on_add = true;
    expire_delta = 0;
}

bool Notification::IsAutoActivate(bool network) const {
    return activated || (!network && force_offline_activation) || auto_activate;
}

// Linux XP2 RVA 0x2d2b760
bool Notification::IsExpired(const PlayerDecisions& player) const {
    switch (static_cast<DecisionType>(type)) {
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
        // The native deadline wraps at 32 bits before the signed comparison.
        const auto deadline = static_cast<std::uint32_t>(added_turn) +
                              static_cast<std::uint32_t>(expire_delta);
        return expire_delta > 0 && player.turn >= std::bit_cast<std::int32_t>(deadline);
    }
}

// Linux XP2 RVA 0x2d2b820
bool Notification::IsValidForPhase(const PlayerDecisions& player) const {
    switch (static_cast<DecisionType>(type)) {
    case DecisionType::FillCivicSlot:
        return FillCivicSlot::IsValidForPhase(player);
    case DecisionType::ChooseCityProduction:
    case DecisionType::ChooseCivic:
    case DecisionType::ChooseTech:
        return player.strategic_commands;
    case DecisionType::ConsiderRazeCity:
    case DecisionType::CommandUnits:
        return player.tactical_commands;
    default:
        return true;
    }
}

// Linux XP2 RVA 0x2d2e290
// Linux XP2 RVA 0x2d2c9f0 (FillCivicSlot jumps directly to the base predicate)
bool Notification::IsNeeded(const PlayerDecisions& player) const {
    return !check_expiry_on_add || !IsExpired(player);
}

bool Notification::IsDuplicate(const Notification& existing) const {
    return type == existing.type && location == existing.location && target == existing.target &&
           !allow_duplicates && duplicate_key == existing.duplicate_key &&
           (type != static_cast<std::uint32_t>(DecisionType::CommandUnits) || count == existing.count);
}

std::int32_t Notification::GetEndTurnBlocking(const PlayerDecisions& player) const {
    return dismissed || IsExpired(player) ? 0 : blocking;
}

const Notification* PlayerNotifications::Find(std::uint32_t id) const {
    auto it = std::ranges::find(records, id, &Notification::id);
    return it == records.end() ? nullptr : &*it;
}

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
            (!best || record.severity > best->severity)) {
            best = &record;
        }
    }
    return best ? best->GetEndTurnBlocking(player) : 0;
}

bool PlayerNotifications::IsRedundant(const Notification& candidate, const PlayerDecisions& player) const {
    return !candidate.IsNeeded(player) ||
           std::ranges::any_of(records, [&](const Notification& existing) {
               return !existing.dismissed && candidate.IsDuplicate(existing);
           });
}

bool PlayerNotifications::CanUserDismiss(std::uint32_t id) const {
    const auto* record = Find(id);
    return record && record->can_user_dismiss;
}

Notification* PlayerNotifications::FindAutoActivate(std::int32_t minimum_severity, bool network) {
    Notification* first = nullptr;
    for (auto& record : records) {
        if (!record.IsAutoActivate(network) ||
            (!record.bypass_severity && std::bit_cast<std::int32_t>(record.severity) < minimum_severity)) {
            continue;
        }
        if (record.locks > 0) {
            return &record;
        }
        if (!first && !record.activated) {
            first = &record;
        }
    }
    return first;
}

void PlayerNotifications::Add(Notification record, const PlayerDecisions& player, NotificationEffects& effects) {
    if (record.added_turn == -1) {
        record.added_turn = player.turn;
    }
    record.id = next_id++;
    records.push_back(record);
    effects.Added(player.player, records.back());
}

bool PlayerNotifications::Activate(std::int32_t player, std::uint32_t id, bool activation_flag,
                                    NotificationEffects& effects) {
    auto it = std::ranges::find(records, id, &Notification::id);
    if (it == records.end()) {
        return false;
    }
    if (!it->dismissed) {
        it->activated = true;
        effects.Activated(player, *it, activation_flag);
    }
    return true;
}

bool PlayerNotifications::Dismiss(std::int32_t player, std::uint32_t id, NotificationEffects& effects) {
    auto it = std::ranges::find(records, id, &Notification::id);
    if (it == records.end()) {
        return false;
    }
    if (!it->dismissed) {
        it->dismissed = true;
        effects.Dismissed(player, *it);
    }
    return true;
}

void PlayerNotifications::DismissExpired(const PlayerDecisions& player, NotificationEffects& effects) {
    for (auto& record : records) {
        if (!record.dismissed && record.IsExpired(player)) {
            record.dismissed = true;
            effects.Dismissed(player.player, record);
        }
    }
}

void PlayerNotifications::Cleanup() {
    records.remove_if([](const Notification& record) { return record.dismissed; });
}

namespace {

bool IsNotification(NotificationTarget target) {
    return target.IsValid() && target.type == 0x26;
}

} // namespace

const Notification* NotificationManager::Find(NotificationTarget target) const {
    return IsNotification(target) ? players.at(target.owner).Find(target.id) : nullptr;
}

bool NotificationManager::Activate(NotificationTarget target, NotificationEffects& effects) {
    return IsNotification(target) &&
           players.at(target.owner).Activate(target.owner, target.id, false, effects);
}

bool NotificationManager::Dismiss(NotificationTarget target, NotificationEffects& effects) {
    return IsNotification(target) &&
           players.at(target.owner).Dismiss(target.owner, target.id, effects);
}

const Notification* NotificationManager::FindType(std::uint32_t type, std::int32_t player) const {
    return player == -1 ? nullptr : players.at(player).FindType(type);
}

// Linux XP2 RVA 0x2d2f430
const Notification* NotificationManager::FindEndTurnBlocking(std::int32_t state,
                                                             const PlayerDecisions& player) const {
    return player.player == -1 ? nullptr : players.at(player.player).FindEndTurnBlocking(state, player);
}

// Linux XP2 RVA 0x2d2f450
bool NotificationManager::HasEndTurnBlocking(std::int32_t state, const PlayerDecisions& player) const {
    return player.player != -1 && players.at(player.player).HasEndTurnBlocking(state, player);
}

// Linux XP2 RVA 0x2d2f330
std::int32_t NotificationManager::GetEndTurnBlocking(const PlayerDecisions& player) const {
    return players.at(player.player).GetEndTurnBlocking(player);
}

// Linux XP2 RVA 0x2d2f360
void NotificationManager::Update(const PlayerDecisions& player, const NotificationUpdate& update,
                                 NotificationEffects& effects) {
    auto& owner = players.at(player.player);
    if (update.configured_human) {
        for (const auto& definition : update.automatic) {
            Notification record;
            record.severity = definition.severity;
            record.auto_activate = definition.auto_activate;
            record.force_offline_activation = definition.force_offline_activation;
            record.InitializeDecision(definition.kind, player);
            if (!owner.IsRedundant(record, player)) {
                owner.Add(record, player, effects);
            }
        }
        if ((!update.play_by_cloud || player.player == update.local_player) && update.turn_active) {
            while (auto* record = owner.FindAutoActivate(update.network ? 3 : 0, update.network)) {
                if (record->locks > 0) {
                    break;
                }
                // Automatic dispatch calls the instance directly, even if dismissed.
                record->activated = true;
                effects.Activated(player.player, *record, false);
            }
        }
    }
    owner.DismissExpired(player, effects);
    owner.Cleanup();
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
