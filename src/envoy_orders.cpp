#include "c6/envoy_orders.hpp"

#include "c6/city_transfer.hpp"
#include "c6/congress.hpp"
#include "c6/deals.hpp"
#include "c6/diplomatic_collections.hpp"
#include "c6/dismissal_commands.hpp"
#include "c6/found_city.hpp"
#include "c6/policies.hpp"
#include "c6/player_events.hpp"
#include "c6/plot_yield.hpp"
#include "c6/power.hpp"
#include "c6/relations.hpp"
#include "c6/religion.hpp"
#include "c6/starting_grants.hpp"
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

// Linux XP2 RVA 0x2b202b0
void EnvoyPlayer::Reset(std::uint32_t yield_count) {
    // The considered flag is set only by construction and its explicit setter.
    influence.points_earned_q8 = 0;
    influence.base_points_per_turn_q8 = 0;
    influence.not_earning_points = false;
    influence.points_threshold = 0;
    influence.tokens_per_threshold = 0;
    influence.tokens_to_give = 0;
    influence.duplicate_first_tokens = 0;
    influence.tokens_on_first_to_meet = 0;
    influence.tokens_on_trade_route_started = 0;
    influence.duplicate_tokens_when_rival_government = 0;
    influence.duplicate_tokens_when_trade_route_to = 0;
    influence.duplicate_tokens_when_same_religion = 0;
    received.fill(0);
    virtual_tokens.fill(0);
    maximum.fill(0);
    modifier.fill(0);
    open_borders.fill(0);
    levy.discounts.clear();
    copy_luxuries.fill(0);
    copy_strategics.fill(0);
    blocked_from.reset();
    yield_per_given_token.assign(yield_count, 0);
    yield_per_tributary.assign(yield_count, 0);
    yield_modifier_per_tributary.assign(yield_count, 0);
    levy.suzerain = none;
    suzerain_changes = 0;
    unique_bonus_disabled = 0;
    levy.counter = none;
    levy.capital_sight = 0;
    levy_discount_percent = 0;
}

// Linux XP2 RVA 0x2b1f540
void EnvoyPlayer::Initialize(Id owner, std::uint32_t yield_count,
                             const std::function<void()>& initialize_log) {
    if (influence.initialized) return;
    influence.owner = owner;
    if (initialize_log) initialize_log();
    Reset(yield_count);
    influence.initialized = true;
}

// Linux XP2 RVA 0x2b206f0
void EnvoyPlayer::Uninitialize() {
    if (!influence.initialized) return;
    received.fill(0);
    virtual_tokens.fill(0);
    modifier.fill(0);
    maximum.fill(0);
    blocked_from.reset();
    influence.initialized = false;
}

// Linux XP2 RVA 0x2b21a40
Id EnvoyPlayer::GetYieldPerGivenToken(Id yield) const {
    return std::uint32_t(yield) < yield_per_given_token.size() ? yield_per_given_token[yield] : 0;
}

// Linux XP2 RVA 0x2b21a90
void EnvoyPlayer::SetYieldPerGivenToken(Id yield, Id value_q8) {
    if (std::uint32_t(yield) < yield_per_given_token.size()) yield_per_given_token[yield] = value_q8;
}

// Linux XP2 RVA 0x2422030
void EnvoyPlayer::ChangeYieldPerGivenToken(Id yield, Id delta_q8) {
    SetYieldPerGivenToken(yield, add(GetYieldPerGivenToken(yield), delta_q8));
}

// Linux XP2 RVA 0x2b21b70
Id EnvoyPlayer::GetYieldPerTributary(Id yield) const {
    return std::uint32_t(yield) < yield_per_tributary.size() ? yield_per_tributary[yield] : 0;
}

// Linux XP2 RVA 0x2b21bc0
void EnvoyPlayer::SetYieldPerTributary(Id yield, Id value_q8) {
    if (std::uint32_t(yield) < yield_per_tributary.size()) yield_per_tributary[yield] = value_q8;
}

// Linux XP2 RVA 0x2421fc0
void EnvoyPlayer::ChangeYieldPerTributary(Id yield, Id delta_q8) {
    SetYieldPerTributary(yield, add(GetYieldPerTributary(yield), delta_q8));
}

// Linux XP2 RVA 0x2b21ca0
Id EnvoyPlayer::GetYieldModifierPerTributary(Id yield) const {
    return std::uint32_t(yield) < yield_modifier_per_tributary.size() ? yield_modifier_per_tributary[yield] : 0;
}

// Linux XP2 RVA 0x2b21cf0
void EnvoyPlayer::SetYieldModifierPerTributary(Id yield, Id value_q8) {
    if (std::uint32_t(yield) < yield_modifier_per_tributary.size()) yield_modifier_per_tributary[yield] = value_q8;
}

// Linux XP2 RVA 0x2422110
void EnvoyPlayer::ChangeYieldModifierPerTributary(Id yield, Id delta_q8) {
    SetYieldModifierPerTributary(yield, add(GetYieldModifierPerTributary(yield), delta_q8));
}

namespace {

Id scaled_yield(Id rate, Id count) {
    if (count <= 0) return 0;
    return Id((std::int64_t{rate} * product(count, 256)) >> 8);
}

} // namespace

Id EnvoyOrders::Tributaries(Id sender) const {
    std::vector<Id> suzerains;
    for (Id id : alive)
        if (players.contains(id)) suzerains.push_back(GetSuzerain(id));
    return CountTributaries(sender, suzerains);
}

// Linux XP2 RVA 0x2b219b0
Id EnvoyOrders::GetYieldFromGivenTokens(Id sender, Id yield) const {
    const Id rate = players.at(sender).GetYieldPerGivenToken(yield);
    return rate > 0 ? scaled_yield(rate, CountTokensGivenToAnyPlayer(sender)) : 0;
}

// Linux XP2 RVA 0x2b21ae0
Id EnvoyOrders::GetYieldFromTributaries(Id sender, Id yield) const {
    const Id rate = players.at(sender).GetYieldPerTributary(yield);
    return rate > 0 ? scaled_yield(rate, Tributaries(sender)) : 0;
}

// Linux XP2 RVA 0x2b21c10
Id EnvoyOrders::GetYieldModifierFromTributaries(Id sender, Id yield) const {
    const Id rate = players.at(sender).GetYieldModifierPerTributary(yield);
    return rate > 0 ? scaled_yield(rate, Tributaries(sender)) : 0;
}

// Linux XP2 RVA 0x2b230a0
void EnvoyOrders::IncrementCopyStrategicsCount(Id owner, Id other) {
    if (owner == none || !slot(other) || owner == other) return;
    auto& count = players.at(owner).copy_strategics[other];
    count = add(count, 1);
}

// Linux XP2 RVA 0x2b23120
void EnvoyOrders::DecrementCopyStrategicsCount(Id owner, Id other) {
    if (owner == none || !slot(other) || owner == other) return;
    auto& count = players.at(owner).copy_strategics[other];
    count = subtract(count, 1);
}

// Linux XP2 RVA 0x2b231a0
Id EnvoyOrders::GetCopyStrategicsCount(Id owner, Id other) const {
    return slot(other) ? players.at(owner).copy_strategics[other] : 0;
}

std::uint32_t EnvoyOrders::ResourceClassHash(Id resource) const {
    if (!deals || !deals->definitions) throw std::logic_error("envoy resource copies need definitions");
    return initialization::MakeHash(deals->definitions->resources.at(resource).class_name.c_str());
}

// Linux XP2 RVA 0x21f1880
bool EnvoyOrders::IsResourceStrategic(Id resource) const {
    static const auto strategic = initialization::MakeHash("RESOURCECLASS_STRATEGIC");
    return resource != none && ResourceClassHash(resource) == strategic;
}

// Linux XP2 RVA 0x21f17f0
bool EnvoyOrders::IsResourceLuxury(Id resource) const {
    static const auto luxury = initialization::MakeHash("RESOURCECLASS_LUXURY");
    return resource != none && ResourceClassHash(resource) == luxury;
}

void EnvoyOrders::CopyLuxuries(Id owner, Id other, bool start) {
    for (Id id : resources) {
        if (!IsResourceLuxury(id)) continue;
        const auto amount = deals->players.at(owner).resources.GetResourceAmount(id, ResourceOwnership::Owned, true);
        if (amount <= 0) continue;
        if (start) deals->players.at(other).BeginImportResource(id, amount);
        else deals->players.at(other).EndImportResource(id, amount);
    }
}

// Linux XP2 RVA 0x2b231c0
void EnvoyOrders::IncrementCopyLuxuriesCount(Id owner, Id other) {
    if (owner == none || !slot(other) || owner == other) return;
    auto& count = players.at(owner).copy_luxuries[other];
    const Id previous = count;
    count = add(count, 1);
    if (previous <= 0 && count > 0) CopyLuxuries(owner, other, true);
}

// Linux XP2 RVA 0x2b23330
void EnvoyOrders::DecrementCopyLuxuriesCount(Id owner, Id other) {
    if (owner == none || !slot(other) || owner == other) return;
    auto& count = players.at(owner).copy_luxuries[other];
    const Id previous = count;
    count = subtract(count, 1);
    if (previous > 0 && count <= 0) CopyLuxuries(owner, other, false);
}

// Linux XP2 RVA 0x2b23640
void EnvoyOrders::OnPlayerResourcesChanged(Id owner, Id changed, Id resource, ResourceOwnership kind, Id delta) {
    if (changed == none || owner != changed || kind != ResourceOwnership::Owned || !delta) return;
    if (!deals) throw std::logic_error("envoy resource changes need the deals context");
    const auto& source = players.at(owner);
    const auto stock = [&](Id id, Id amount) {
        auto& p = deals->players.at(id);
        p.resources.ChangeResourceAmount(resource, ResourceOwnership::Owned, amount, p.effects);
    };
    const auto change_import = [&](Id id) {
        auto& p = deals->players.at(id);
        if (delta > 0) p.BeginImportResource(resource, delta);
        else p.EndImportResource(resource, subtract(0, delta));
    };
    if (source.levy.HasSuzerain()) {
        const Id ally = GetSuzerain(owner);
        if (!deals->Accumulates(resource)) change_import(ally);
        else if (delta > 0) {
            stock(ally, delta);
            stock(owner, subtract(0, delta));
        }
    }
    if (IsResourceStrategic(resource)) {
        for (Id i = 0; i < 64; ++i)
            if (source.copy_strategics[i] > 0 && deals->Accumulates(resource) && i != owner && delta > 0)
                stock(i, delta);
    }
    if (IsResourceLuxury(resource)) {
        for (Id i = 0; i < 64; ++i)
            if (source.copy_luxuries[i] > 0 && i != owner) change_import(i);
    }
}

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
            relations.EditWarChangedTurn(id, recipient) = none;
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

// Linux XP2 RVA 0x2b238e0
void EnvoyOrders::OnPlayersMet(Id owner, Id first, Id second) {
    if ((owner != first && owner != second) || !players.contains(first) || !players.contains(second)) return;
    Id recipient = first, sender = second;
    if (!CanReceiveInfluence(Owner(first)) || !CanGiveInfluence(Owner(second))) {
        if (!CanGiveInfluence(Owner(first)) || !CanReceiveInfluence(Owner(second))) return;
        recipient = second;
        sender = first;
    }
    auto& from = players.at(sender);
    if (from.influence.GetTokensToGive() > 0) {
        from.influence.SetGivingTokensConsidered(false, from.observe);
        from.influence.CheckSendTokenNotification(from.observe);
    }
    const auto plot = players.at(recipient).capital_plot;
    if (plot != none && relations.effects.sight)
        relations.effects.sight->ChangeRadiusVisibilityCount(sender, plot, 1, 0);

    const bool known = std::ranges::any_of(ever_alive, [&](Id other) {
        return other != sender && players.contains(other) && CanGiveInfluence(Owner(other)) &&
               relations.player(other).HasMet(recipient, relations);
    });
    if (!known && GetTokensReceived(recipient, sender) == 0) {
        // The bonus belongs to this listener, which can be either participant.
        const auto count = add(free_first_meet, players.at(owner).influence.GetTokensOnFirstToMeet());
        if (count > 0) {
            for (Id i = 0; i < count; ++i)
                (void)from.influence.GiveFreeTokenToPlayer(Owner(sender), Target(recipient, sender), *this);
            if (signals.first_meet) signals.first_meet(0x651da64a, sender, recipient, count);
        }
    }
    const auto ally = GetSuzerain(recipient);
    if (ally != none && relations.IsAtWar(sender, ally))
        declare_war(recipient, sender, 0x5064ce64, false, false, false);
}

// Linux XP2 RVA 0x2b24160
void EnvoyOrders::OnTradeRouteStarted(Id owner, WorkerCityID from, WorkerCityID to) {
    if (!PowerCity::IsValidID(from) || !PowerCity::IsValidID(to) || from.owner != owner ||
        !players.contains(owner) || !players.contains(to.owner) || !CanGiveInfluence(Owner(owner)) ||
        !CanReceiveInfluenceFrom({Owner(to.owner), players.at(to.owner).blocked_from}, owner)) return;
    auto& p = players.at(owner).influence;
    if (p.GetTokensOnTradeRouteStarted() < 0) return;
    for (Id i = 0; i < p.GetTokensOnTradeRouteStarted(); ++i)
        (void)p.GiveFreeTokenToPlayer(Owner(owner), Target(to.owner, owner), *this);
}

bool EnvoyOrders::FollowsConflict(Id owner, Id first, Id second) const {
    return owner != first && owner != second && players.contains(first) && players.contains(second) &&
           players.at(first).kind != Kind::free_cities && players.at(second).kind != Kind::free_cities;
}

// Linux XP2 RVA 0x2b23d00
void EnvoyOrders::OnWarDeclared(Id owner, Id first, Id second, std::uint32_t) {
    if (!FollowsConflict(owner, first, second)) return;
    if (GetSuzerain(owner) == first) declare_war(owner, second, 0x5064ce64, false, false, false);
    if (GetSuzerain(owner) == second) declare_war(owner, first, 0x5064ce64, false, false, false);
}

// Linux XP2 RVA 0x2b23e20
void EnvoyOrders::OnPeaceDeclared(Id owner, Id first, Id second) {
    if (!FollowsConflict(owner, first, second)) return;
    if (GetSuzerain(owner) == first) make_peace(owner, second, false);
    if (GetSuzerain(owner) == second) make_peace(owner, first, false);
}

// Linux XP2 RVA 0x2b23fb0
void EnvoyOrders::ClearAllTokensReceived(Id owner) {
    for (Id sender : ever_alive)
        if (sender != owner) SetTokensReceived(owner, sender, 0);
}

// Linux XP2 RVA 0x2b23f30
void EnvoyOrders::OnPlayerDestroyed(Id owner, Id destroyed) {
    if (!players.contains(destroyed) || !game_present || uninitializing) return;
    if (owner == destroyed) ClearAllTokensReceived(owner);
    else SetTokensReceived(owner, destroyed, 0);
}

// Linux XP2 RVA 0x2b24030
void EnvoyOrders::OnCityLiberated(Id owner, Id liberator, const found_city::Record* city) {
    if (!city || city->key.owner != owner || !city_transfer::IsOriginalCapital(*city) ||
        city_transfer::GetOriginalOwner(*city) != owner) return;
    ClearAllTokensReceived(owner);
    if (!players.contains(liberator) || !CanGiveInfluence(Owner(liberator)) ||
        !CanReceiveInfluence(Owner(owner)) || !game_present || !liberated_envoys) return;
    if (const auto count = liberated_envoys()) {
        SetTokensReceived(owner, liberator, *count);
        make_peace(owner, liberator, false);
    }
}

// Linux XP2 RVA 0x2b24ed0
void EnvoyOrders::GrantPlayerSuzerainship(Id owner, Id sender) {
    if (!players.contains(sender)) return;
    make_peace(sender, owner, true);
    const Id best = GetMostTokensReceived(owner);
    const Id target = minimum > best ? minimum : add(best, 1);
    if (!CanReceiveInfluence(Owner(owner)) || !CanGiveInfluence(Owner(sender))) return;
    // The native gate asks whether any live recipient qualifies, including a different city-state.
    std::vector<Recipient> targets;
    for (Id id : alive)
        if (players.contains(id)) targets.push_back(Target(id, sender));
    if (CanGiveTokensToAnyPlayer(Owner(sender), targets)) SetTokensReceived(owner, sender, target);
}

// Linux XP2 RVA 0x2b24f90
void EnvoyOrders::RemoveNonSuzerainTokens(Id owner) {
    const Id keep = GetSuzerain(owner);
    for (Id sender : ever_alive)
        if (sender != keep && sender != owner) SetTokensReceived(owner, sender, 0);
}

// Linux XP2 RVA 0x2b22de0
bool EnvoyOrders::IsSuzerainUniqueBonusDisabled(Id owner) const {
    return players.at(owner).unique_bonus_disabled > 0;
}

// Linux XP2 RVA 0x2b22df0
void EnvoyOrders::ChangeSuzerainUniqueBonusDisabledCount(Id owner, Id delta) {
    if (delta == 0) return;
    auto& count = players.at(owner).unique_bonus_disabled;
    count = add(count, delta);
    if (game_present && signals.unique_bonus) signals.unique_bonus(owner, IsSuzerainUniqueBonusDisabled(owner));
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

// Linux XP2 RVA 0x242c830
void EnvoyPlayer::ChangeSendInfluenceTokenFavorByBonusType(Id bonus, Id amount) {
    auto& value = favor_by_bonus.at(bonus);
    value = add(value, amount);
}

// Linux XP2 RVA 0x2b25b30
Id EnvoyPlayer::GetSendInfluenceTokenFavorByBonusType(Id bonus) const {
    return favor_by_bonus.at(bonus);
}

void EnvoyOrders::BindGame(initialization::Initializer& world) {
    game = &world;
    game->GetSignals().envoys = this;
    for (auto& [id, row] : players) row.influence.parent = &world.players.at(id);
}

void EnvoyOrders::Dispatch(Id recipient, Id sender, Id delta, Id previous, bool levy) {
    if (game) game->GetSignals().gave_influence_token.Emit(sender, recipient, delta, previous, levy);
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
            if (type != none) {
                const auto* founded = religions->GetReligionCreatedByPlayer(sender);
                if (founded && p.capital) {
                    const Id pressure = product(founded->GetAwardsEnvoyReligiousPressure(), 256);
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

// Linux XP2 RVA 0x234db20
bool AdjustInfluencePointsPerTurn::Initialize(std::optional<Id> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x234dba0
bool AdjustInfluencePointsPerTurn::Apply(EnvoyPlayer& p) const {
    p.influence.ChangeBasePointsPerTurn(product(amount, 256), p.observe);
    return true;
}

// Linux XP2 RVA 0x234dbe0
bool AdjustInfluencePointsPerTurn::Remove(EnvoyPlayer& p) const {
    p.influence.ChangeBasePointsPerTurn(product(amount, -256), p.observe);
    return true;
}

// Linux XP2 RVA 0x23a4750
bool AdjustDisableInfluence::Initialize(std::optional<bool> value) {
    disable = value.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23a47b0
bool AdjustDisableInfluence::Apply(EnvoyPlayer& p) const {
    p.influence.SetNotEarningPoints(disable);
    return true;
}

// Linux XP2 RVA 0x23a47d0
bool AdjustDisableInfluence::Remove(EnvoyPlayer& p) const {
    p.influence.SetNotEarningPoints(!disable);
    return true;
}

// Linux XP2 RVA 0x23a4800
bool AdjustDisableInfluence::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x234f360
bool AdjustPlayerLevyDiscount::Initialize(Id percent_q8) {
    percent = percent_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x234f3e0
bool AdjustPlayerLevyDiscount::Apply(EnvoyPlayer& player) const {
    player.levy.AddLevyDiscountPercent(percent);
    return true;
}

// Linux XP2 RVA 0x234f400
bool AdjustPlayerLevyDiscount::Remove(EnvoyPlayer& player) const {
    player.levy.RemoveLevyDiscountPercent(percent);
    return true;
}

// Linux XP2 RVA 0x23aac10
bool AlliancePlayersShareSuzerain::Initialize(modifiers::Object source) {
    owner = std::move(source);
    return true;
}

// Linux XP2 RVA 0x23aac70
bool AlliancePlayersShareSuzerain::Apply(EnvoyOrders& orders,
        const modifiers::collections::DiplomaticRoster& groups) const {
    if (const auto pair = groups.alliance(owner))
        orders.relations.SetSharesSuzerain(pair->first, pair->second, true, orders.turn);
    return true;
}

// Linux XP2 RVA 0x23aacc0
bool AlliancePlayersShareSuzerain::Remove(EnvoyOrders& orders,
        const modifiers::collections::DiplomaticRoster& groups) const {
    if (const auto pair = groups.alliance(owner))
        orders.relations.SetSharesSuzerain(pair->first, pair->second, false, orders.turn);
    return true;
}

// Linux XP2 RVA 0x23d5130
bool AdjustPlayerSuzerainBonusDisabled::Initialize() { return true; }

// Linux XP2 RVA 0x23d5140
bool AdjustPlayerSuzerainBonusDisabled::Apply(EnvoyOrders& orders, Id owner) const {
    orders.ChangeSuzerainUniqueBonusDisabledCount(owner, 1);
    return true;
}

// Linux XP2 RVA 0x23d5160
bool AdjustPlayerSuzerainBonusDisabled::Remove(EnvoyOrders& orders, Id owner) const {
    orders.ChangeSuzerainUniqueBonusDisabledCount(owner, -1);
    return true;
}

// Linux XP2 RVA 0x23d5180
bool AdjustPlayerSuzerainBonusDisabled::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x234f600
bool AdjustPlayerOpenBordersFromInfluence::Initialize(std::optional<Id> player) {
    if (!player) return false;
    other = *player;
    return true;
}

// Linux XP2 RVA 0x234f630
bool AdjustPlayerOpenBordersFromInfluence::Apply(EnvoyOrders& orders, Id owner) const {
    orders.IncrementOpenBordersCount(owner, other);
    return true;
}

// Linux XP2 RVA 0x234f650
bool AdjustPlayerOpenBordersFromInfluence::Remove(EnvoyOrders& orders, Id owner) const {
    orders.DecrementOpenBordersCount(owner, other);
    return true;
}

// Linux XP2 RVA 0x234b220
bool AdjustDuplicateFirstInfluenceToken::Initialize(std::optional<Id> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x234b2a0
bool AdjustDuplicateFirstInfluenceToken::Apply(PlayerInfluence& p, const Player& player) const {
    if (!CanGiveInfluence(player)) return false;
    p.ChangeDuplicateFirstTokens(player, amount);
    return true;
}

// Linux XP2 RVA 0x234b2e0
bool AdjustDuplicateFirstInfluenceToken::Remove(PlayerInfluence& p, const Player& player) const {
    if (!CanGiveInfluence(player)) return false;
    p.ChangeDuplicateFirstTokens(player, subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x2350ad0
bool AdjustPlayerTokenOnFirstMeeting::Initialize(std::optional<Id> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2350b50
bool AdjustPlayerTokenOnFirstMeeting::Apply(PlayerInfluence& p, const Player& player) const {
    if (!CanGiveInfluence(player)) return false;
    p.ChangeTokensOnFirstToMeet(player, amount);
    return true;
}

// Linux XP2 RVA 0x2350b90
bool AdjustPlayerTokenOnFirstMeeting::Remove(PlayerInfluence& p, const Player& player) const {
    if (!CanGiveInfluence(player)) return false;
    p.ChangeTokensOnFirstToMeet(player, subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x2350bf0
bool AdjustPlayerTokenOnTradeRouteStarted::Initialize(std::optional<Id> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2350c70
bool AdjustPlayerTokenOnTradeRouteStarted::Apply(PlayerInfluence& p, const Player& player) const {
    if (!CanGiveInfluence(player)) return false;
    p.ChangeTokensOnTradeRouteStarted(player, amount);
    return true;
}

// Linux XP2 RVA 0x2350cb0
bool AdjustPlayerTokenOnTradeRouteStarted::Remove(PlayerInfluence& p, const Player& player) const {
    if (!CanGiveInfluence(player)) return false;
    p.ChangeTokensOnTradeRouteStarted(player, subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x234b340
bool AdjustDuplicateInfluenceTokenWhenRivalGovernment::Initialize(std::optional<Id> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x234b3c0
bool AdjustDuplicateInfluenceTokenWhenRivalGovernment::Apply(PlayerInfluence& p, const Player& player) const {
    p.ChangeDuplicateTokensWhenRivalGovernment(player, amount);
    return true;
}

// Linux XP2 RVA 0x234b3e0
bool AdjustDuplicateInfluenceTokenWhenRivalGovernment::Remove(PlayerInfluence& p, const Player& player) const {
    p.ChangeDuplicateTokensWhenRivalGovernment(player, subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x234b420
bool AdjustDuplicateInfluenceTokenWhenTradeRouteTo::Initialize(std::optional<Id> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x234b4a0
bool AdjustDuplicateInfluenceTokenWhenTradeRouteTo::Apply(PlayerInfluence& p, const Player& player) const {
    p.ChangeDuplicateTokensWhenTradeRouteTo(player, amount);
    return true;
}

// Linux XP2 RVA 0x234b4c0
bool AdjustDuplicateInfluenceTokenWhenTradeRouteTo::Remove(PlayerInfluence& p, const Player& player) const {
    p.ChangeDuplicateTokensWhenTradeRouteTo(player, subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x23a4f80
bool AdjustDuplicateInfluenceTokenWhenSameReligion::Initialize(std::optional<Id> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a5000
bool AdjustDuplicateInfluenceTokenWhenSameReligion::Apply(PlayerInfluence& p, const Player& player) const {
    p.ChangeDuplicateTokensWhenSameReligion(player, amount);
    return true;
}

// Linux XP2 RVA 0x23a5020
bool AdjustDuplicateInfluenceTokenWhenSameReligion::Remove(PlayerInfluence& p, const Player& player) const {
    p.ChangeDuplicateTokensWhenSameReligion(player, subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x2352810
bool AdjustPlayerYieldChangePerTributary::Initialize(std::optional<Id> definition,
                                                      std::optional<Id> amount_q8) {
    yield = definition.value_or(0);
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23528d0
bool AdjustPlayerYieldChangePerTributary::Apply(EnvoyPlayer& p) const {
    p.ChangeYieldPerTributary(yield, product(amount, 256));
    return true;
}

// Linux XP2 RVA 0x2352920
bool AdjustPlayerYieldChangePerTributary::Remove(EnvoyPlayer& p) const {
    p.ChangeYieldPerTributary(yield, product(amount, -256));
    return true;
}

// Linux XP2 RVA 0x2352990
bool AdjustPlayerYieldChangePerUsedInfluenceToken::Initialize(std::optional<Id> definition,
                                                               std::optional<Id> amount_q8) {
    yield = definition.value_or(0);
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2352a50
bool AdjustPlayerYieldChangePerUsedInfluenceToken::Apply(EnvoyPlayer& p) const {
    p.ChangeYieldPerGivenToken(yield, product(amount, 256));
    return true;
}

// Linux XP2 RVA 0x2352aa0
bool AdjustPlayerYieldChangePerUsedInfluenceToken::Remove(EnvoyPlayer& p) const {
    p.ChangeYieldPerGivenToken(yield, product(amount, -256));
    return true;
}

// Linux XP2 RVA 0x2352c90
bool AdjustPlayerYieldModifierPerTributary::Initialize(std::optional<Id> definition,
                                                        std::optional<Id> amount_q8) {
    yield = definition.value_or(0);
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2352d50
bool AdjustPlayerYieldModifierPerTributary::Apply(EnvoyPlayer& p) const {
    p.ChangeYieldModifierPerTributary(yield, product(amount, 256));
    return true;
}

// Linux XP2 RVA 0x2352da0
bool AdjustPlayerYieldModifierPerTributary::Remove(EnvoyPlayer& p) const {
    p.ChangeYieldModifierPerTributary(yield, product(amount, -256));
    return true;
}

} // namespace c6::influence

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDisableInfluence
// XP2 pending 0x2435d80
c6::influence::AdjustDisableInfluence::~AdjustDisableInfluence() {
    /* XP2 assembly
    0x2435d80: push   rbx
    0x2435d81: mov    rbx,rdi
    0x2435d84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435d89: mov    rdi,rbx
    0x2435d8c: pop    rbx
    0x2435d8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435d80";
}
// XP2 pending 0x2580e70
c6::influence::AdjustDisableInfluence::AdjustDisableInfluence() {
    /* XP2 assembly
    0x2580e70: push   rbx
    0x2580e71: mov    rbx,rdi
    0x2580e74: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2580e79: mov    rax,QWORD PTR [rip+0x1586210]        # 3b07090 <vtable for GameEffects::Effects::AdjustDisableInfluence+0xb59f8>
    0x2580e80: add    rax,0x10
    0x2580e84: mov    QWORD PTR [rbx],rax
    0x2580e87: pop    rbx
    0x2580e88: ret
    */
    throw "TODO: reconstruct 0x2580e70";
}
// XP2 pending 0x23a4730
const char * c6::influence::AdjustDisableInfluence::GetTypeName() {
    /* XP2 assembly
    0x23a4730: lea    rax,[rip+0xaf99ab]        # 2e9e0e2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x89b2>
    0x23a4737: ret
    */
    throw "TODO: reconstruct 0x23a4730";
}
// XP2 pending 0x23a4740
void c6::influence::AdjustDisableInfluence::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a4740: ret
    */
    throw "TODO: reconstruct 0x23a4740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDuplicateFirstInfluenceToken
// XP2 pending 0x2431a60
c6::influence::AdjustDuplicateFirstInfluenceToken::~AdjustDuplicateFirstInfluenceToken() {
    /* XP2 assembly
    0x2431a60: push   rbx
    0x2431a61: mov    rbx,rdi
    0x2431a64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431a69: mov    rdi,rbx
    0x2431a6c: pop    rbx
    0x2431a6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431a60";
}
// XP2 pending 0x2486450
c6::influence::AdjustDuplicateFirstInfluenceToken::AdjustDuplicateFirstInfluenceToken() {
    /* XP2 assembly
    0x2486450: push   rbx
    0x2486451: mov    rbx,rdi
    0x2486454: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2486459: mov    rax,QWORD PTR [rip+0x1685cc8]        # 3b0c128 <vtable for GameEffects::Effects::AdjustDuplicateFirstInfluenceToken+0xcf180>
    0x2486460: add    rax,0x10
    0x2486464: mov    QWORD PTR [rbx],rax
    0x2486467: pop    rbx
    0x2486468: ret
    */
    throw "TODO: reconstruct 0x2486450";
}
// XP2 pending 0x234b200
const char * c6::influence::AdjustDuplicateFirstInfluenceToken::GetTypeName() {
    /* XP2 assembly
    0x234b200: lea    rax,[rip+0xac729b]        # 2e124a2 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x9f2>
    0x234b207: ret
    */
    throw "TODO: reconstruct 0x234b200";
}
// XP2 pending 0x234b210
void c6::influence::AdjustDuplicateFirstInfluenceToken::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234b210: ret
    */
    throw "TODO: reconstruct 0x234b210";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment
// XP2 pending 0x2431a80
c6::influence::AdjustDuplicateInfluenceTokenWhenRivalGovernment::~AdjustDuplicateInfluenceTokenWhenRivalGovernment() {
    /* XP2 assembly
    0x2431a80: push   rbx
    0x2431a81: mov    rbx,rdi
    0x2431a84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431a89: mov    rdi,rbx
    0x2431a8c: pop    rbx
    0x2431a8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431a80";
}
// XP2 pending 0x24869b0
c6::influence::AdjustDuplicateInfluenceTokenWhenRivalGovernment::AdjustDuplicateInfluenceTokenWhenRivalGovernment() {
    /* XP2 assembly
    0x24869b0: push   rbx
    0x24869b1: mov    rbx,rdi
    0x24869b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24869b9: mov    rax,QWORD PTR [rip+0x169a158]        # 3b20b18 <vtable for GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment+0xe3ad0>
    0x24869c0: add    rax,0x10
    0x24869c4: mov    QWORD PTR [rbx],rax
    0x24869c7: pop    rbx
    0x24869c8: ret
    */
    throw "TODO: reconstruct 0x24869b0";
}
// XP2 pending 0x234b320
const char * c6::influence::AdjustDuplicateInfluenceTokenWhenRivalGovernment::GetTypeName() {
    /* XP2 assembly
    0x234b320: lea    rax,[rip+0xac71a9]        # 2e124d0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xa20>
    0x234b327: ret
    */
    throw "TODO: reconstruct 0x234b320";
}
// XP2 pending 0x234b330
void c6::influence::AdjustDuplicateInfluenceTokenWhenRivalGovernment::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234b330: ret
    */
    throw "TODO: reconstruct 0x234b330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion
// XP2 pending 0x2435e50
c6::influence::AdjustDuplicateInfluenceTokenWhenSameReligion::~AdjustDuplicateInfluenceTokenWhenSameReligion() {
    /* XP2 assembly
    0x2435e50: push   rbx
    0x2435e51: mov    rbx,rdi
    0x2435e54: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435e59: mov    rdi,rbx
    0x2435e5c: pop    rbx
    0x2435e5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435e50";
}
// XP2 pending 0x2582a10
c6::influence::AdjustDuplicateInfluenceTokenWhenSameReligion::AdjustDuplicateInfluenceTokenWhenSameReligion() {
    /* XP2 assembly
    0x2582a10: push   rbx
    0x2582a11: mov    rbx,rdi
    0x2582a14: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2582a19: mov    rax,QWORD PTR [rip+0x158fcb8]        # 3b126d8 <vtable for GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion+0xc0d20>
    0x2582a20: add    rax,0x10
    0x2582a24: mov    QWORD PTR [rbx],rax
    0x2582a27: pop    rbx
    0x2582a28: ret
    */
    throw "TODO: reconstruct 0x2582a10";
}
// XP2 pending 0x23a4f60
const char * c6::influence::AdjustDuplicateInfluenceTokenWhenSameReligion::GetTypeName() {
    /* XP2 assembly
    0x23a4f60: lea    rax,[rip+0xaf91e9]        # 2e9e150 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8a20>
    0x23a4f67: ret
    */
    throw "TODO: reconstruct 0x23a4f60";
}
// XP2 pending 0x23a4f70
void c6::influence::AdjustDuplicateInfluenceTokenWhenSameReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a4f70: ret
    */
    throw "TODO: reconstruct 0x23a4f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo
// XP2 pending 0x2431aa0
c6::influence::AdjustDuplicateInfluenceTokenWhenTradeRouteTo::~AdjustDuplicateInfluenceTokenWhenTradeRouteTo() {
    /* XP2 assembly
    0x2431aa0: push   rbx
    0x2431aa1: mov    rbx,rdi
    0x2431aa4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431aa9: mov    rdi,rbx
    0x2431aac: pop    rbx
    0x2431aad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431aa0";
}
// XP2 pending 0x2486f10
c6::influence::AdjustDuplicateInfluenceTokenWhenTradeRouteTo::AdjustDuplicateInfluenceTokenWhenTradeRouteTo() {
    /* XP2 assembly
    0x2486f10: push   rbx
    0x2486f11: mov    rbx,rdi
    0x2486f14: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2486f19: mov    rax,QWORD PTR [rip+0x169af88]        # 3b21ea8 <vtable for GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo+0xe4dc0>
    0x2486f20: add    rax,0x10
    0x2486f24: mov    QWORD PTR [rbx],rax
    0x2486f27: pop    rbx
    0x2486f28: ret
    */
    throw "TODO: reconstruct 0x2486f10";
}
// XP2 pending 0x234b400
const char * c6::influence::AdjustDuplicateInfluenceTokenWhenTradeRouteTo::GetTypeName() {
    /* XP2 assembly
    0x234b400: lea    rax,[rip+0xb4c66f]        # 2e97a76 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2346>
    0x234b407: ret
    */
    throw "TODO: reconstruct 0x234b400";
}
// XP2 pending 0x234b410
void c6::influence::AdjustDuplicateInfluenceTokenWhenTradeRouteTo::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234b410: ret
    */
    throw "TODO: reconstruct 0x234b410";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustInfluencePointsPerTurn
// XP2 pending 0x2431f00
c6::influence::AdjustInfluencePointsPerTurn::~AdjustInfluencePointsPerTurn() {
    /* XP2 assembly
    0x2431f00: push   rbx
    0x2431f01: mov    rbx,rdi
    0x2431f04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431f09: mov    rdi,rbx
    0x2431f0c: pop    rbx
    0x2431f0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431f00";
}
// XP2 pending 0x24910e0
c6::influence::AdjustInfluencePointsPerTurn::AdjustInfluencePointsPerTurn() {
    /* XP2 assembly
    0x24910e0: push   rbx
    0x24910e1: mov    rbx,rdi
    0x24910e4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24910e9: mov    rax,QWORD PTR [rip+0x168d258]        # 3b1e348 <vtable for GameEffects::Effects::AdjustInfluencePointsPerTurn+0xdffb0>
    0x24910f0: add    rax,0x10
    0x24910f4: mov    QWORD PTR [rbx],rax
    0x24910f7: pop    rbx
    0x24910f8: ret
    */
    throw "TODO: reconstruct 0x24910e0";
}
// XP2 pending 0x234db00
const char * c6::influence::AdjustInfluencePointsPerTurn::GetTypeName() {
    /* XP2 assembly
    0x234db00: lea    rax,[rip+0xac4c67]        # 2e1276e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xcbe>
    0x234db07: ret
    */
    throw "TODO: reconstruct 0x234db00";
}
// XP2 pending 0x234db10
void c6::influence::AdjustInfluencePointsPerTurn::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234db10: ret
    */
    throw "TODO: reconstruct 0x234db10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerLevyDiscount
// XP2 pending 0x24321d0
c6::influence::AdjustPlayerLevyDiscount::~AdjustPlayerLevyDiscount() {
    /* XP2 assembly
    0x24321d0: push   rbx
    0x24321d1: mov    rbx,rdi
    0x24321d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24321d9: mov    rdi,rbx
    0x24321dc: pop    rbx
    0x24321dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24321d0";
}
// XP2 pending 0x24982e0
c6::influence::AdjustPlayerLevyDiscount::AdjustPlayerLevyDiscount() {
    /* XP2 assembly
    0x24982e0: push   rbx
    0x24982e1: mov    rbx,rdi
    0x24982e4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24982e9: mov    rax,QWORD PTR [rip+0x1686360]        # 3b1e650 <vtable for GameEffects::Effects::AdjustPlayerLevyDiscount+0xdf598>
    0x24982f0: add    rax,0x10
    0x24982f4: mov    QWORD PTR [rbx],rax
    0x24982f7: pop    rbx
    0x24982f8: ret
    */
    throw "TODO: reconstruct 0x24982e0";
}
// XP2 pending 0x234f340
const char * c6::influence::AdjustPlayerLevyDiscount::GetTypeName() {
    /* XP2 assembly
    0x234f340: lea    rax,[rip+0xb48dd7]        # 2e9811e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x29ee>
    0x234f347: ret
    */
    throw "TODO: reconstruct 0x234f340";
}
// XP2 pending 0x234f350
void c6::influence::AdjustPlayerLevyDiscount::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234f350: ret
    */
    throw "TODO: reconstruct 0x234f350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence
// XP2 pending 0x2432230
c6::influence::AdjustPlayerOpenBordersFromInfluence::~AdjustPlayerOpenBordersFromInfluence() {
    /* XP2 assembly
    0x2432230: push   rbx
    0x2432231: mov    rbx,rdi
    0x2432234: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432239: mov    rdi,rbx
    0x243223c: pop    rbx
    0x243223d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432230";
}
// XP2 pending 0x2499300
c6::influence::AdjustPlayerOpenBordersFromInfluence::AdjustPlayerOpenBordersFromInfluence() {
    /* XP2 assembly
    0x2499300: push   rbx
    0x2499301: mov    rbx,rdi
    0x2499304: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2499309: mov    rax,QWORD PTR [rip+0x167ffc0]        # 3b192d0 <vtable for GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence+0xda038>
    0x2499310: add    rax,0x10
    0x2499314: mov    QWORD PTR [rbx],rax
    0x2499317: pop    rbx
    0x2499318: ret
    */
    throw "TODO: reconstruct 0x2499300";
}
// XP2 pending 0x234f5e0
const char * c6::influence::AdjustPlayerOpenBordersFromInfluence::GetTypeName() {
    /* XP2 assembly
    0x234f5e0: lea    rax,[rip+0xac34a3]        # 2e12a8a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xfda>
    0x234f5e7: ret
    */
    throw "TODO: reconstruct 0x234f5e0";
}
// XP2 pending 0x234f5f0
void c6::influence::AdjustPlayerOpenBordersFromInfluence::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234f5f0: ret
    */
    throw "TODO: reconstruct 0x234f5f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled
// XP2 pending 0x2438060
c6::influence::AdjustPlayerSuzerainBonusDisabled::~AdjustPlayerSuzerainBonusDisabled() {
    /* XP2 assembly
    0x2438060: push   rbx
    0x2438061: mov    rbx,rdi
    0x2438064: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438069: mov    rdi,rbx
    0x243806c: pop    rbx
    0x243806d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438060";
}
// XP2 pending 0x26056e0
c6::influence::AdjustPlayerSuzerainBonusDisabled::AdjustPlayerSuzerainBonusDisabled() {
    /* XP2 assembly
    0x26056e0: push   rbx
    0x26056e1: mov    rbx,rdi
    0x26056e4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x26056e9: mov    rax,QWORD PTR [rip+0x1517b10]        # 3b1d200 <vtable for GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled+0xc1578>
    0x26056f0: add    rax,0x10
    0x26056f4: mov    QWORD PTR [rbx],rax
    0x26056f7: pop    rbx
    0x26056f8: ret
    */
    throw "TODO: reconstruct 0x26056e0";
}
// XP2 pending 0x23d5110
const char * c6::influence::AdjustPlayerSuzerainBonusDisabled::GetTypeName() {
    /* XP2 assembly
    0x23d5110: lea    rax,[rip+0xace3e0]        # 2ea34f7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xddc7>
    0x23d5117: ret
    */
    throw "TODO: reconstruct 0x23d5110";
}
// XP2 pending 0x23d5120
void c6::influence::AdjustPlayerSuzerainBonusDisabled::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d5120: ret
    */
    throw "TODO: reconstruct 0x23d5120";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting
// XP2 pending 0x2432410
c6::influence::AdjustPlayerTokenOnFirstMeeting::~AdjustPlayerTokenOnFirstMeeting() {
    /* XP2 assembly
    0x2432410: push   rbx
    0x2432411: mov    rbx,rdi
    0x2432414: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432419: mov    rdi,rbx
    0x243241c: pop    rbx
    0x243241d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432410";
}
// XP2 pending 0x249dac0
c6::influence::AdjustPlayerTokenOnFirstMeeting::AdjustPlayerTokenOnFirstMeeting() {
    /* XP2 assembly
    0x249dac0: push   rbx
    0x249dac1: mov    rbx,rdi
    0x249dac4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249dac9: mov    rax,QWORD PTR [rip+0x1681be8]        # 3b1f6b8 <vtable for GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting+0xdfc10>
    0x249dad0: add    rax,0x10
    0x249dad4: mov    QWORD PTR [rbx],rax
    0x249dad7: pop    rbx
    0x249dad8: ret
    */
    throw "TODO: reconstruct 0x249dac0";
}
// XP2 pending 0x2350ab0
const char * c6::influence::AdjustPlayerTokenOnFirstMeeting::GetTypeName() {
    /* XP2 assembly
    0x2350ab0: lea    rax,[rip+0xb478dc]        # 2e98393 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2c63>
    0x2350ab7: ret
    */
    throw "TODO: reconstruct 0x2350ab0";
}
// XP2 pending 0x2350ac0
void c6::influence::AdjustPlayerTokenOnFirstMeeting::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2350ac0: ret
    */
    throw "TODO: reconstruct 0x2350ac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted
// XP2 pending 0x2432430
c6::influence::AdjustPlayerTokenOnTradeRouteStarted::~AdjustPlayerTokenOnTradeRouteStarted() {
    /* XP2 assembly
    0x2432430: push   rbx
    0x2432431: mov    rbx,rdi
    0x2432434: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432439: mov    rdi,rbx
    0x243243c: pop    rbx
    0x243243d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432430";
}
// XP2 pending 0x249e020
c6::influence::AdjustPlayerTokenOnTradeRouteStarted::AdjustPlayerTokenOnTradeRouteStarted() {
    /* XP2 assembly
    0x249e020: push   rbx
    0x249e021: mov    rbx,rdi
    0x249e024: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249e029: mov    rax,QWORD PTR [rip+0x167b708]        # 3b19738 <vtable for GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted+0xd9bf0>
    0x249e030: add    rax,0x10
    0x249e034: mov    QWORD PTR [rbx],rax
    0x249e037: pop    rbx
    0x249e038: ret
    */
    throw "TODO: reconstruct 0x249e020";
}
// XP2 pending 0x2350bd0
const char * c6::influence::AdjustPlayerTokenOnTradeRouteStarted::GetTypeName() {
    /* XP2 assembly
    0x2350bd0: lea    rax,[rip+0xac203a]        # 2e12c11 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1161>
    0x2350bd7: ret
    */
    throw "TODO: reconstruct 0x2350bd0";
}
// XP2 pending 0x2350be0
void c6::influence::AdjustPlayerTokenOnTradeRouteStarted::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2350be0: ret
    */
    throw "TODO: reconstruct 0x2350be0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerYieldChangePerTributary
// XP2 pending 0x2432700
c6::influence::AdjustPlayerYieldChangePerTributary::~AdjustPlayerYieldChangePerTributary() {
    /* XP2 assembly
    0x2432700: push   rbx
    0x2432701: mov    rbx,rdi
    0x2432704: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432709: mov    rdi,rbx
    0x243270c: pop    rbx
    0x243270d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432700";
}
// XP2 pending 0x24a5610
c6::influence::AdjustPlayerYieldChangePerTributary::AdjustPlayerYieldChangePerTributary() {
    /* XP2 assembly
    0x24a5610: push   rbx
    0x24a5611: mov    rbx,rdi
    0x24a5614: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a5619: mov    rax,QWORD PTR [rip+0x16746e8]        # 3b19d08 <vtable for GameEffects::Effects::AdjustPlayerYieldChangePerTributary+0xd94a0>
    0x24a5620: add    rax,0x10
    0x24a5624: mov    QWORD PTR [rbx],rax
    0x24a5627: pop    rbx
    0x24a5628: ret
    */
    throw "TODO: reconstruct 0x24a5610";
}
// XP2 pending 0x23527f0
const char * c6::influence::AdjustPlayerYieldChangePerTributary::GetTypeName() {
    /* XP2 assembly
    0x23527f0: lea    rax,[rip+0xac0581]        # 2e12d78 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x12c8>
    0x23527f7: ret
    */
    throw "TODO: reconstruct 0x23527f0";
}
// XP2 pending 0x2352800
void c6::influence::AdjustPlayerYieldChangePerTributary::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2352800: ret
    */
    throw "TODO: reconstruct 0x2352800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken
// XP2 pending 0x2432720
c6::influence::AdjustPlayerYieldChangePerUsedInfluenceToken::~AdjustPlayerYieldChangePerUsedInfluenceToken() {
    /* XP2 assembly
    0x2432720: push   rbx
    0x2432721: mov    rbx,rdi
    0x2432724: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432729: mov    rdi,rbx
    0x243272c: pop    rbx
    0x243272d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432720";
}
// XP2 pending 0x24a5b70
c6::influence::AdjustPlayerYieldChangePerUsedInfluenceToken::AdjustPlayerYieldChangePerUsedInfluenceToken() {
    /* XP2 assembly
    0x24a5b70: push   rbx
    0x24a5b71: mov    rbx,rdi
    0x24a5b74: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a5b79: mov    rax,QWORD PTR [rip+0x167a0b0]        # 3b1fc30 <vtable for GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken+0xdf328>
    0x24a5b80: add    rax,0x10
    0x24a5b84: mov    QWORD PTR [rbx],rax
    0x24a5b87: pop    rbx
    0x24a5b88: ret
    */
    throw "TODO: reconstruct 0x24a5b70";
}
// XP2 pending 0x2352970
const char * c6::influence::AdjustPlayerYieldChangePerUsedInfluenceToken::GetTypeName() {
    /* XP2 assembly
    0x2352970: lea    rax,[rip+0xac0431]        # 2e12da8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x12f8>
    0x2352977: ret
    */
    throw "TODO: reconstruct 0x2352970";
}
// XP2 pending 0x2352980
void c6::influence::AdjustPlayerYieldChangePerUsedInfluenceToken::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2352980: ret
    */
    throw "TODO: reconstruct 0x2352980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerYieldModifierPerTributary
// XP2 pending 0x2432760
c6::influence::AdjustPlayerYieldModifierPerTributary::~AdjustPlayerYieldModifierPerTributary() {
    /* XP2 assembly
    0x2432760: push   rbx
    0x2432761: mov    rbx,rdi
    0x2432764: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432769: mov    rdi,rbx
    0x243276c: pop    rbx
    0x243276d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432760";
}
// XP2 pending 0x24a6630
c6::influence::AdjustPlayerYieldModifierPerTributary::AdjustPlayerYieldModifierPerTributary() {
    /* XP2 assembly
    0x24a6630: push   rbx
    0x24a6631: mov    rbx,rdi
    0x24a6634: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a6639: mov    rax,QWORD PTR [rip+0x1671108]        # 3b17748 <vtable for GameEffects::Effects::AdjustPlayerYieldModifierPerTributary+0xd6d00>
    0x24a6640: add    rax,0x10
    0x24a6644: mov    QWORD PTR [rbx],rax
    0x24a6647: pop    rbx
    0x24a6648: ret
    */
    throw "TODO: reconstruct 0x24a6630";
}
// XP2 pending 0x2352c70
const char * c6::influence::AdjustPlayerYieldModifierPerTributary::GetTypeName() {
    /* XP2 assembly
    0x2352c70: lea    rax,[rip+0xac016c]        # 2e12de3 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1333>
    0x2352c77: ret
    */
    throw "TODO: reconstruct 0x2352c70";
}
// XP2 pending 0x2352c80
void c6::influence::AdjustPlayerYieldModifierPerTributary::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2352c80: ret
    */
    throw "TODO: reconstruct 0x2352c80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayersShareSuzerain
// XP2 pending 0x259a430
c6::influence::AlliancePlayersShareSuzerain::AlliancePlayersShareSuzerain() {
    /* XP2 assembly
    0x259a430: push   rbx
    0x259a431: mov    rbx,rdi
    0x259a434: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x259a439: mov    rax,QWORD PTR [rip+0x157c168]        # 3b165a8 <vtable for GameEffects::Effects::AlliancePlayersShareSuzerain+0xc1f70>
    0x259a440: add    rax,0x10
    0x259a444: mov    QWORD PTR [rbx],rax
    0x259a447: xorps  xmm0,xmm0
    0x259a44a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x259a44e: pop    rbx
    0x259a44f: ret
    */
    throw "TODO: reconstruct 0x259a430";
}
// XP2 pending 0x2436930
c6::influence::AlliancePlayersShareSuzerain::~AlliancePlayersShareSuzerain() {
    /* XP2 assembly
    0x2436930: push   rbx
    0x2436931: mov    rbx,rdi
    0x2436934: mov    rax,QWORD PTR [rip+0x16dfc6d]        # 3b165a8 <vtable for GameEffects::Effects::AlliancePlayersShareSuzerain+0xc1f70>
    0x243693b: add    rax,0x10
    0x243693f: mov    QWORD PTR [rbx],rax
    0x2436942: lea    rdi,[rbx+0x8]
    0x2436946: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x243694b: mov    rdi,rbx
    0x243694e: pop    rbx
    0x243694f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2436930";
}
// XP2 pending 0x2436960
c6::influence::AlliancePlayersShareSuzerain::~AlliancePlayersShareSuzerain() {
    /* XP2 assembly
    0x2436960: push   rbx
    0x2436961: mov    rbx,rdi
    0x2436964: call   1e3c5b0 <GameEffects::Effects::AlliancePlayersShareSuzerain::~AlliancePlayersShareSuzerain()@plt>
    0x2436969: mov    rdi,rbx
    0x243696c: pop    rbx
    0x243696d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436960";
}
// XP2 pending 0x23aabf0
const char * c6::influence::AlliancePlayersShareSuzerain::GetTypeName() {
    /* XP2 assembly
    0x23aabf0: lea    rax,[rip+0xaf444f]        # 2e9f046 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9916>
    0x23aabf7: ret
    */
    throw "TODO: reconstruct 0x23aabf0";
}
// XP2 pending 0x23aac00
void c6::influence::AlliancePlayersShareSuzerain::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23aac00: ret
    */
    throw "TODO: reconstruct 0x23aac00";
}
#endif // XP2 scaffold
