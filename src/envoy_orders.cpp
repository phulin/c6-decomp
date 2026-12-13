#include "c6/envoy_orders.hpp"

#include "c6/congress.hpp"
#include "c6/deals.hpp"
#include "c6/dismissal_commands.hpp"
#include "c6/found_city.hpp"
#include "c6/policies.hpp"
#include "c6/relations.hpp"
#include "c6/religion.hpp"
#include "c6/trade.hpp"
#include "c6/visibility.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::influence {
namespace {

bool slot(Id id) { return id >= 0 && id < 64; }

Id add(Id a, Id b) { return Id(std::uint32_t(a) + std::uint32_t(b)); }
Id subtract(Id a, Id b) { return Id(std::uint32_t(a) - std::uint32_t(b)); }
Id product(Id a, Id b) { return Id(std::uint32_t(a) * std::uint32_t(b)); }

Id bonus(Id base, Id percent) {
    return percent > 0 ? product(base, percent) / 100 : 0;
}

} // namespace

// Linux XP2 RVA 0x2b21490
Id EnvoyOrders::GetVirtualTokensReceived(Id recipient, Id sender) const {
    if (!slot(sender)) return 0;
    const auto& p = players.at(recipient);
    const auto count = p.virtual_tokens[sender];
    return add(count, bonus(add(count, p.received[sender]), p.modifier[sender]));
}

// Linux XP2 RVA 0x2b21450
Id EnvoyOrders::GetTokensReceived(Id recipient, Id sender) const {
    if (!slot(sender)) return 0;
    return add(players.at(recipient).received[sender], GetVirtualTokensReceived(recipient, sender));
}

// Linux XP2 RVA 0x2b24e60
Id EnvoyOrders::GetMaxTokensReceived(Id recipient, Id sender) const {
    if (!slot(sender)) return 0;
    const auto& p = players.at(recipient);
    const auto count = p.maximum[sender];
    return add(count, bonus(count, p.modifier[sender]));
}

// Linux XP2 RVA 0x2b22c70
Id EnvoyOrders::GetMostTokensReceived(Id recipient) const {
    Id highest = 0;
    for (Id id : alive) highest = std::max(highest, GetTokensReceived(recipient, id));
    return highest;
}

// Linux XP2 RVA 0x2b22ce0
Id EnvoyOrders::GetTotalTokensReceived(Id recipient) const {
    Id total = 0;
    for (Id id : alive) total = add(total, GetTokensReceived(recipient, id));
    return total;
}

// Linux XP2 RVA 0x2b22d50
Id EnvoyOrders::GetEnemyNonVirtualTokensReceived(Id recipient, Id sender) const {
    Id total = 0;
    for (Id id : alive) {
        if (id == sender) continue;
        total = add(total, subtract(GetTokensReceived(recipient, id), GetVirtualTokensReceived(recipient, id)));
    }
    return total;
}

// Linux XP2 RVA 0x2b215d0
Id EnvoyOrders::CountTokensGivenToAnyPlayer(Id sender) const {
    Id total = 0;
    for (Id id : alive)
        if (players.contains(id)) total = add(total, GetTokensReceived(id, sender));
    return total;
}

Player EnvoyOrders::Owner(Id id) const {
    return {id, std::ranges::find(alive, id) != alive.end(), players.at(id).levy.level};
}

Recipient EnvoyOrders::Target(Id recipient, Id sender) const {
    return {Owner(recipient), players.at(recipient).blocked_from,
            relations.player(sender).HasMet(recipient, relations)};
}

Id EnvoyOrders::GetSuzerain(Id recipient) const {
    return players.at(recipient).levy.GetSuzerain();
}

namespace {

bool open(const diplomacy::DiplomaticRelations& game, Id other, Id recipient) {
    return game.player(other).open_borders_from.at(recipient) != 0 ||
           game.IsAllied(other, recipient) || game.IsPermanentlyAllied(other, recipient);
}

void change_visibility(diplomacy::RelationEffects& effects, Id recipient, Id player, bool grant) {
    if (effects.sight) {
        if (grant) effects.sight->AddOutgoingVisibility(recipient, player);
        else effects.sight->RemoveOutgoingVisibility(recipient, player);
    } else if (effects.visibility) {
        effects.visibility(recipient, player, grant);
    }
}

} // namespace

// Linux XP2 RVA 0x2b22ea0
void EnvoyOrders::IncrementOpenBordersCount(Id recipient, Id other) {
    if (recipient == none || !slot(other)) return;
    auto& count = players.at(recipient).open_borders[other];
    count = add(count, 1);
    if (CanReceiveInfluence(Owner(recipient)) && count > 0 && !open(relations, other, recipient))
        relations.player(other).SetHasOpenBordersFrom(recipient, true, relations, turn);
}

// Linux XP2 RVA 0x2b22fa0
void EnvoyOrders::DecrementOpenBordersCount(Id recipient, Id other) {
    if (recipient == none || !slot(other)) return;
    auto& count = players.at(recipient).open_borders[other];
    count = add(count, -1);
    if (CanReceiveInfluence(Owner(recipient)) && count <= 0 && open(relations, other, recipient))
        relations.player(other).SetHasOpenBordersFrom(recipient, false, relations, turn);
}

// Linux XP2 RVA 0x2b24460
void EnvoyOrders::UpdateSuzerain(Id recipient) {
    auto& p = players.at(recipient);
    const auto old = p.levy.GetSuzerain();
    Id next = none;
    const auto owner = Owner(recipient);
    if (owner.alive) {
        if (!CanReceiveInfluence(owner)) return;
        Id best = -1;
        for (Id id : alive) {
            const Id total = GetTokensReceived(recipient, id);
            if (total < minimum) continue;
            if (total > best) {
                next = id;
                best = total;
            } else if (total == best) {
                next = none;
            }
        }
    }
    if (next == old || (old != none && !players.contains(old)) ||
        (next != none && !players.contains(next))) return;

    const auto eligible = [&](Id id) {
        if (id == recipient || !players.contains(id)) return false;
        const auto kind = players.at(id).kind;
        return kind != Kind::barbarian && kind != Kind::free_cities;
    };
    auto& effects = relations.effects;
    if (old != none) {
        for (Id id : alive) {
            if (!eligible(id) || !relations.IsAtWar(recipient, id) || id == old) continue;
            if (players.at(id).kind == Kind::major && relations.StartedWarWith(id, recipient)) continue;
            make_peace(recipient, id, false);
            relations.pairs.at(relations.index(id, recipient)).war_turn = none;
        }
        change_visibility(effects, recipient, old, false);
        DecrementOpenBordersCount(recipient, old);
        if (p.levy.HasLevyActive()) {
            if (levies) levies->ReturnLeviedMilitary(old, recipient);
            else return_levied(old, recipient);
        }
        if (effects.notify) effects.notify(0x167aade4, old, recipient);
    }

    p.levy.suzerain = next;
    p.suzerain_changes = add(p.suzerain_changes, 1);
    // Keep the other managers' views of the same native player current.
    if (p.faith) p.faith->suzerain = next;
    if (p.congress_minor) p.congress_minor->suzerain = next;
    if (deals && deals->players.contains(recipient)) deals->players.at(recipient).suzerain = next;
    if (trade && trade->players.contains(recipient)) trade->players.at(recipient).suzerain = next;

    if (next != none) {
        for (Id id : alive) {
            if (eligible(id) && relations.IsAtWar(next, id))
                declare_war(recipient, id, 0x5064ce64, false, false, false);
        }
        change_visibility(effects, recipient, next, true);
        IncrementOpenBordersCount(recipient, next);
    }
    for (Id resource : resources) {
        if (!deals) throw std::logic_error("envoy resource transfer needs the deals context");
        if (deals->Accumulates(resource)) continue;
        const auto& stock = deals->players.at(recipient).resources;
        if (old != none) {
            const auto n = stock.GetResourceAmount(resource, ResourceOwnership::Owned, true);
            if (n > 0) deals->players.at(old).EndImportResource(resource, n);
        }
        if (next != none) {
            const auto n = stock.GetResourceAmount(resource, ResourceOwnership::Owned, true);
            if (n > 0) deals->players.at(next).BeginImportResource(resource, n);
        }
    }
}

// Linux XP2 RVA 0x28996a0
void EnvoyOrders::OnCityToken(found_city::World& world, found_city::Record& city,
                              Id sender, Id recipient, Id delta) const {
    if (!players.contains(sender) || !players.contains(recipient) || city.key.owner != recipient) return;
    auto& owner = world.players.at(recipient);
    owner.tokens[sender] = GetTokensReceived(recipient, sender);
    owner.most_tokens = GetMostTokensReceived(recipient);
    world.OnPlayerGaveInfluenceToken(&city, sender, delta);
    city.faith.OnPlayerGaveInfluenceToken(world.religions);
}

// Linux XP2 RVA 0x29eb580
Id EnvoyPlayer::GetSuzerainChangedCount() const { return suzerain_changes; }

// Linux XP2 RVA 0x29e24a0
void EnvoyOrders::OnHistoryToken(Id sender, Id recipient, Id previous, bool had_levy,
                                 const std::function<void(EnvoyMoment)>& handle) const {
    if (!handle || !players.contains(sender) || !players.contains(recipient) ||
        !Owner(sender).alive || !Owner(recipient).alive) return;
    const auto& p = players.at(recipient);
    const auto current = p.levy.GetSuzerain();
    const bool active = p.levy.HasLevyActive();
    if (current == previous) return;
    if (current == sender && p.GetSuzerainChangedCount() == 1)
        handle({0x37de0b86, sender, recipient});
    if (previous == none) return;
    if (had_levy && !active && sender != previous)
        handle({0x1cf1771b, sender, recipient, previous});
    if (players.contains(previous) && Owner(previous).alive && relations.IsAtWar(sender, previous))
        handle({0xa3f70005, sender, recipient, previous});
}

// Linux XP2 RVA 0x2b25b20
Id EnvoyReligion::GetAwardsEnvoyReligiousPressure() const { return pressure; }

// Linux XP2 RVA 0x2b25b30
Id EnvoyPlayer::GetSendInfluenceTokenFavorByBonusType(Id bonus) const {
    return favor_by_bonus.at(bonus);
}

void EnvoyOrders::Dispatch(Id recipient, Id sender, Id delta, Id previous, bool levy) {
    if (signals.game) signals.game(sender, recipient, delta, previous, levy);
    if (signals.sent) signals.sent(sender, recipient, delta);
    if (signals.received) signals.received(recipient, sender, delta);
    if (signals.report) signals.report(0x65c1d0a2, recipient);
}

// Linux XP2 RVA 0x2b22710
void EnvoyOrders::SetTokensReceived(Id recipient, Id sender, Id value) {
    if (!slot(sender)) return;
    auto& p = players.at(recipient);
    // The event multiplier discards fractional hundreds before multiplying.
    const Id delta = product(subtract(value, p.received[sender]), 1 + p.modifier[sender] / 100);
    if (delta != 0) {
        const auto old = p.levy.GetSuzerain();
        const bool levy = p.levy.HasLevyActive();
        p.received[sender] = value;
        UpdateSuzerain(recipient);

        const auto& from = players.at(sender);
        if (religions && from.faith) {
            const auto type = from.faith->GetReligionTypeCreated(*religions);
            if (type != none && religions->GetReligionCreatedByPlayer(sender) && p.capital) {
                const auto rule = religion_rules.find(type);
                if (rule != religion_rules.end()) {
                    const Id pressure = product(rule->second.GetAwardsEnvoyReligiousPressure(), 256);
                    if (pressure > 0) p.capital->AddReligiousPressure(type, pressure, sender, *religions);
                }
            }
        }
        if (delta > 0 && p.kind == Kind::minor && p.minor_bonus != none) {
            if (!from.congress) throw std::logic_error("missing envoy sender's Congress state");
            const Id favor = from.GetSendInfluenceTokenFavorByBonusType(p.minor_bonus);
            from.congress->ChangeDiplomaticFavor(product(delta, favor), 1);
        }
        Dispatch(recipient, sender, delta, old, levy);
    }
    p.maximum[sender] = std::max(p.maximum[sender], value);
}

// Linux XP2 RVA 0x2b21510
void EnvoyOrders::ChangeTokensReceived(Id recipient, Id sender, Id delta) {
    if (!slot(sender)) return;
    SetTokensReceived(recipient, sender, add(players.at(recipient).received[sender], delta));
}

// Linux XP2 RVA 0x2b22ae0
void EnvoyOrders::SetVirtualTokensReceived(Id recipient, Id sender, Id value) {
    if (!slot(sender)) return;
    auto& p = players.at(recipient);
    const Id delta = product(subtract(value, p.virtual_tokens[sender]), 1 + p.modifier[sender] / 100);
    if (!delta) return;
    const auto old = p.levy.GetSuzerain();
    const bool levy = p.levy.HasLevyActive();
    p.virtual_tokens[sender] = value;
    UpdateSuzerain(recipient);
    Dispatch(recipient, sender, delta, old, levy);
}

// Linux XP2 RVA 0x2b22aa0
void EnvoyOrders::ChangeVirtualTokensReceived(Id recipient, Id sender, Id delta) {
    if (!slot(sender)) return;
    SetVirtualTokensReceived(recipient, sender, add(players.at(recipient).virtual_tokens[sender], delta));
}

// Linux XP2 RVA 0x2b24b50
void EnvoyOrders::ChangeTokensReceivedModifier(Id recipient, Id sender, Id delta) {
    if (!slot(sender) || !delta) return;
    const auto before = GetVirtualTokensReceived(recipient, sender);
    auto& p = players.at(recipient);
    const auto old = p.levy.GetSuzerain();
    const bool levy = p.levy.HasLevyActive();
    p.modifier[sender] = add(p.modifier[sender], delta);
    UpdateSuzerain(recipient);
    const Id change = subtract(GetVirtualTokensReceived(recipient, sender), before);
    if (change != 0) Dispatch(recipient, sender, change, old, levy);
}

// Linux XP2 RVA 0x2b22690
void EnvoyOrders::BlockInfluenceFrom(Id recipient, Id sender) {
    if (recipient == none || !slot(sender)) return;
    SetTokensReceived(recipient, sender, 0);
    players.at(recipient).blocked_from.set(sender);
}

// Linux XP2 RVA 0x2b22a20
void EnvoyOrders::UnblockInfluenceFrom(Id recipient, Id sender) {
    if (recipient != none && slot(sender)) players.at(recipient).blocked_from.reset(sender);
}

// Linux XP2 RVA 0x2a743e0
Id EnvoyOrders::GetCurrentGovernment(Id player) const {
    const auto* policies = players.at(player).policies;
    return policies ? policies->current : none;
}

// Linux XP2 RVA 0x2c0b710
bool EnvoyOrders::HasAnyRoute(Id sender, Id recipient) const {
    return trade && (diplomacy::CountOutgoingRoutesTo(*trade, sender, recipient) > 0 ||
                     diplomacy::CountOutgoingRoutesTo(*trade, recipient, sender) > 0);
}

Id EnvoyOrders::GetReligionInMajorityOfCities(Id player) const {
    const auto* faith = players.at(player).faith;
    return religions && faith ? faith->GetReligionInMajorityOfCities(*religions) : none;
}

void EnvoyOrders::LogTokenGiven(Id sender, Id recipient, bool was_suzerain) {
    if (signals.log) signals.log(sender, recipient, was_suzerain);
}

void EnvoyOrders::Bind(player_operations::Manager& manager) {
    if (!manager.calls.valid_player) {
        manager.calls.valid_player = [this](Id id) { return slot(id) && players.contains(id); };
    }
    manager.calls.give_token = [this, sender = manager.player](Id recipient) {
        auto& from = players.at(sender);
        (void)from.influence.GiveTokenToPlayer(Owner(sender), Target(recipient, sender), *this, from.observe);
    };
}

} // namespace c6::influence
