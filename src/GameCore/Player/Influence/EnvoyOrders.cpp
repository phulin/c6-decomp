#include "GameCore/Player/Influence/EnvoyOrders.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameEffects/Collections/Diplomatic.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::Influence {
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
    return GameCore::Utilities::MakeHash(deals->definitions->resources.at(resource).class_name.c_str());
}

// Linux XP2 RVA 0x21f1880
bool EnvoyOrders::IsResourceStrategic(Id resource) const {
    static const auto strategic = GameCore::Utilities::MakeHash("RESOURCECLASS_STRATEGIC");
    return resource != none && ResourceClassHash(resource) == strategic;
}

// Linux XP2 RVA 0x21f17f0
bool EnvoyOrders::IsResourceLuxury(Id resource) const {
    static const auto luxury = GameCore::Utilities::MakeHash("RESOURCECLASS_LUXURY");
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

bool open(const GameCore::Game::DiplomaticRelations& game, Id other, Id recipient) {
    return game.player(other).open_borders_from.at(recipient) != 0 ||
           game.IsAllied(other, recipient) || game.IsPermanentlyAllied(other, recipient);
}

void change_visibility(Diplomacy::RelationEffects& effects, Id recipient, Id player, bool grant) {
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
void EnvoyOrders::OnCityLiberated(Id owner, Id liberator, const GameCore::City::Instance* city) {
    if (!city || city->key.owner != owner || !CityTransfer::IsOriginalCapital(*city) ||
        CityTransfer::GetOriginalOwner(*city) != owner) return;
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
void EnvoyOrders::OnCityToken(GameCore::City::Placement& world, GameCore::City::Instance& city,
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

void EnvoyOrders::BindGame(Initialization::Initializer& world) {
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
    return trade && (Diplomacy::CountOutgoingRoutesTo(*trade, sender, recipient) > 0 ||
                     Diplomacy::CountOutgoingRoutesTo(*trade, recipient, sender) > 0);
}

Id EnvoyOrders::GetReligionInMajorityOfCities(Id player) const {
    const auto* faith = players.at(player).faith;
    return religions && faith ? faith->GetReligionInMajorityOfCities(*religions) : none;
}

void EnvoyOrders::LogTokenGiven(Id sender, Id recipient, bool was_suzerain) {
    if (signals.log) signals.log(sender, recipient, was_suzerain);
}

void EnvoyOrders::Bind(PlayerOperations::Manager& manager) {
    if (!manager.calls.valid_player) {
        manager.calls.valid_player = [this](Id id) { return slot(id) && players.contains(id); };
    }
    manager.calls.give_token = [this, sender = manager.player](Id recipient) {
        auto& from = players.at(sender);
        (void)from.influence.GiveTokenToPlayer(Owner(sender), Target(recipient, sender), *this, from.observe);
    };
}

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234db20
bool AdjustInfluencePointsPerTurn::Initialize(std::optional<Simulation::Influence::Id> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x234dba0
bool AdjustInfluencePointsPerTurn::Apply(Simulation::Influence::EnvoyPlayer& p) const {
    p.influence.ChangeBasePointsPerTurn(Simulation::Influence::product(amount, 256), p.observe);
    return true;
}

// Linux XP2 RVA 0x234dbe0
bool AdjustInfluencePointsPerTurn::Remove(Simulation::Influence::EnvoyPlayer& p) const {
    p.influence.ChangeBasePointsPerTurn(Simulation::Influence::product(amount, -256), p.observe);
    return true;
}

// Linux XP2 RVA 0x23a4750
bool AdjustDisableInfluence::Initialize(std::optional<bool> value) {
    disable = value.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23a47b0
bool AdjustDisableInfluence::Apply(Simulation::Influence::EnvoyPlayer& p) const {
    p.influence.SetNotEarningPoints(disable);
    return true;
}

// Linux XP2 RVA 0x23a47d0
bool AdjustDisableInfluence::Remove(Simulation::Influence::EnvoyPlayer& p) const {
    p.influence.SetNotEarningPoints(!disable);
    return true;
}

// Linux XP2 RVA 0x23a4800
bool AdjustDisableInfluence::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x234f360
bool AdjustPlayerLevyDiscount::Initialize(Simulation::Influence::Id percent_q8) {
    percent = percent_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x234f3e0
bool AdjustPlayerLevyDiscount::Apply(Simulation::Influence::EnvoyPlayer& player) const {
    player.levy.AddLevyDiscountPercent(percent);
    return true;
}

// Linux XP2 RVA 0x234f400
bool AdjustPlayerLevyDiscount::Remove(Simulation::Influence::EnvoyPlayer& player) const {
    player.levy.RemoveLevyDiscountPercent(percent);
    return true;
}

// Linux XP2 RVA 0x23aac10
bool AlliancePlayersShareSuzerain::Initialize(Simulation::Modifiers::Object source) {
    owner = std::move(source);
    return true;
}

// Linux XP2 RVA 0x23aac70
bool AlliancePlayersShareSuzerain::Apply(Simulation::Influence::EnvoyOrders& orders,
        const Simulation::Modifiers::Collections::DiplomaticRoster& groups) const {
    if (const auto pair = groups.AllianceFor(owner))
        orders.relations.SetSharesSuzerain(pair->first, pair->second, true, orders.turn);
    return true;
}

// Linux XP2 RVA 0x23aacc0
bool AlliancePlayersShareSuzerain::Remove(Simulation::Influence::EnvoyOrders& orders,
        const Simulation::Modifiers::Collections::DiplomaticRoster& groups) const {
    if (const auto pair = groups.AllianceFor(owner))
        orders.relations.SetSharesSuzerain(pair->first, pair->second, false, orders.turn);
    return true;
}

// Linux XP2 RVA 0x23d5130
bool AdjustPlayerSuzerainBonusDisabled::Initialize() { return true; }

// Linux XP2 RVA 0x23d5140
bool AdjustPlayerSuzerainBonusDisabled::Apply(Simulation::Influence::EnvoyOrders& orders, Simulation::Influence::Id owner) const {
    orders.ChangeSuzerainUniqueBonusDisabledCount(owner, 1);
    return true;
}

// Linux XP2 RVA 0x23d5160
bool AdjustPlayerSuzerainBonusDisabled::Remove(Simulation::Influence::EnvoyOrders& orders, Simulation::Influence::Id owner) const {
    orders.ChangeSuzerainUniqueBonusDisabledCount(owner, -1);
    return true;
}

// Linux XP2 RVA 0x23d5180
bool AdjustPlayerSuzerainBonusDisabled::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x234f600
bool AdjustPlayerOpenBordersFromInfluence::Initialize(std::optional<Simulation::Influence::Id> player) {
    if (!player) return false;
    other = *player;
    return true;
}

// Linux XP2 RVA 0x234f630
bool AdjustPlayerOpenBordersFromInfluence::Apply(Simulation::Influence::EnvoyOrders& orders, Simulation::Influence::Id owner) const {
    orders.IncrementOpenBordersCount(owner, other);
    return true;
}

// Linux XP2 RVA 0x234f650
bool AdjustPlayerOpenBordersFromInfluence::Remove(Simulation::Influence::EnvoyOrders& orders, Simulation::Influence::Id owner) const {
    orders.DecrementOpenBordersCount(owner, other);
    return true;
}

// Linux XP2 RVA 0x234b220
bool AdjustDuplicateFirstInfluenceToken::Initialize(std::optional<Simulation::Influence::Id> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x234b2a0
bool AdjustDuplicateFirstInfluenceToken::Apply(GameCore::Player::Influence& p, const Simulation::Influence::Player& player) const {
    if (!Simulation::Influence::CanGiveInfluence(player)) return false;
    p.ChangeDuplicateFirstTokens(player, amount);
    return true;
}

// Linux XP2 RVA 0x234b2e0
bool AdjustDuplicateFirstInfluenceToken::Remove(GameCore::Player::Influence& p, const Simulation::Influence::Player& player) const {
    if (!Simulation::Influence::CanGiveInfluence(player)) return false;
    p.ChangeDuplicateFirstTokens(player, Simulation::Influence::subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x2350ad0
bool AdjustPlayerTokenOnFirstMeeting::Initialize(std::optional<Simulation::Influence::Id> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2350b50
bool AdjustPlayerTokenOnFirstMeeting::Apply(GameCore::Player::Influence& p, const Simulation::Influence::Player& player) const {
    if (!Simulation::Influence::CanGiveInfluence(player)) return false;
    p.ChangeTokensOnFirstToMeet(player, amount);
    return true;
}

// Linux XP2 RVA 0x2350b90
bool AdjustPlayerTokenOnFirstMeeting::Remove(GameCore::Player::Influence& p, const Simulation::Influence::Player& player) const {
    if (!Simulation::Influence::CanGiveInfluence(player)) return false;
    p.ChangeTokensOnFirstToMeet(player, Simulation::Influence::subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x2350bf0
bool AdjustPlayerTokenOnTradeRouteStarted::Initialize(std::optional<Simulation::Influence::Id> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2350c70
bool AdjustPlayerTokenOnTradeRouteStarted::Apply(GameCore::Player::Influence& p, const Simulation::Influence::Player& player) const {
    if (!Simulation::Influence::CanGiveInfluence(player)) return false;
    p.ChangeTokensOnTradeRouteStarted(player, amount);
    return true;
}

// Linux XP2 RVA 0x2350cb0
bool AdjustPlayerTokenOnTradeRouteStarted::Remove(GameCore::Player::Influence& p, const Simulation::Influence::Player& player) const {
    if (!Simulation::Influence::CanGiveInfluence(player)) return false;
    p.ChangeTokensOnTradeRouteStarted(player, Simulation::Influence::subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x234b340
bool AdjustDuplicateInfluenceTokenWhenRivalGovernment::Initialize(std::optional<Simulation::Influence::Id> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x234b3c0
bool AdjustDuplicateInfluenceTokenWhenRivalGovernment::Apply(GameCore::Player::Influence& p, const Simulation::Influence::Player& player) const {
    p.ChangeDuplicateTokensWhenRivalGovernment(player, amount);
    return true;
}

// Linux XP2 RVA 0x234b3e0
bool AdjustDuplicateInfluenceTokenWhenRivalGovernment::Remove(GameCore::Player::Influence& p, const Simulation::Influence::Player& player) const {
    p.ChangeDuplicateTokensWhenRivalGovernment(player, Simulation::Influence::subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x234b420
bool AdjustDuplicateInfluenceTokenWhenTradeRouteTo::Initialize(std::optional<Simulation::Influence::Id> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x234b4a0
bool AdjustDuplicateInfluenceTokenWhenTradeRouteTo::Apply(GameCore::Player::Influence& p, const Simulation::Influence::Player& player) const {
    p.ChangeDuplicateTokensWhenTradeRouteTo(player, amount);
    return true;
}

// Linux XP2 RVA 0x234b4c0
bool AdjustDuplicateInfluenceTokenWhenTradeRouteTo::Remove(GameCore::Player::Influence& p, const Simulation::Influence::Player& player) const {
    p.ChangeDuplicateTokensWhenTradeRouteTo(player, Simulation::Influence::subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x23a4f80
bool AdjustDuplicateInfluenceTokenWhenSameReligion::Initialize(std::optional<Simulation::Influence::Id> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a5000
bool AdjustDuplicateInfluenceTokenWhenSameReligion::Apply(GameCore::Player::Influence& p, const Simulation::Influence::Player& player) const {
    p.ChangeDuplicateTokensWhenSameReligion(player, amount);
    return true;
}

// Linux XP2 RVA 0x23a5020
bool AdjustDuplicateInfluenceTokenWhenSameReligion::Remove(GameCore::Player::Influence& p, const Simulation::Influence::Player& player) const {
    p.ChangeDuplicateTokensWhenSameReligion(player, Simulation::Influence::subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x2352810
bool AdjustPlayerYieldChangePerTributary::Initialize(std::optional<Simulation::Influence::Id> definition,
                                                      std::optional<Simulation::Influence::Id> amount_q8) {
    yield = definition.value_or(0);
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23528d0
bool AdjustPlayerYieldChangePerTributary::Apply(Simulation::Influence::EnvoyPlayer& p) const {
    p.ChangeYieldPerTributary(yield, Simulation::Influence::product(amount, 256));
    return true;
}

// Linux XP2 RVA 0x2352920
bool AdjustPlayerYieldChangePerTributary::Remove(Simulation::Influence::EnvoyPlayer& p) const {
    p.ChangeYieldPerTributary(yield, Simulation::Influence::product(amount, -256));
    return true;
}

// Linux XP2 RVA 0x2352990
bool AdjustPlayerYieldChangePerUsedInfluenceToken::Initialize(std::optional<Simulation::Influence::Id> definition,
                                                               std::optional<Simulation::Influence::Id> amount_q8) {
    yield = definition.value_or(0);
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2352a50
bool AdjustPlayerYieldChangePerUsedInfluenceToken::Apply(Simulation::Influence::EnvoyPlayer& p) const {
    p.ChangeYieldPerGivenToken(yield, Simulation::Influence::product(amount, 256));
    return true;
}

// Linux XP2 RVA 0x2352aa0
bool AdjustPlayerYieldChangePerUsedInfluenceToken::Remove(Simulation::Influence::EnvoyPlayer& p) const {
    p.ChangeYieldPerGivenToken(yield, Simulation::Influence::product(amount, -256));
    return true;
}

// Linux XP2 RVA 0x2352c90
bool AdjustPlayerYieldModifierPerTributary::Initialize(std::optional<Simulation::Influence::Id> definition,
                                                        std::optional<Simulation::Influence::Id> amount_q8) {
    yield = definition.value_or(0);
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2352d50
bool AdjustPlayerYieldModifierPerTributary::Apply(Simulation::Influence::EnvoyPlayer& p) const {
    p.ChangeYieldModifierPerTributary(yield, Simulation::Influence::product(amount, 256));
    return true;
}

// Linux XP2 RVA 0x2352da0
bool AdjustPlayerYieldModifierPerTributary::Remove(Simulation::Influence::EnvoyPlayer& p) const {
    p.ChangeYieldModifierPerTributary(yield, Simulation::Influence::product(amount, -256));
    return true;
}

// Linux XP2 RVA 0x23a4730
const char* AdjustDisableInfluence::GetTypeName() { return "EFFECT_ADJUST_DISABLE_INFLUENCE"; }

// Linux XP2 RVA 0x23a4740
void AdjustDisableInfluence::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2580e70
void AdjustDisableInfluence::Construct() {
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
    ::xp2::unimplemented(0x2580e70);
}

// Linux XP2 RVA 0x234b200
const char* AdjustDuplicateFirstInfluenceToken::GetTypeName() { return "EFFECT_ADJUST_DUPLICATE_FIRST_INFLUENCE_TOKEN"; }

// Linux XP2 RVA 0x234b210
void AdjustDuplicateFirstInfluenceToken::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2486450
void AdjustDuplicateFirstInfluenceToken::Construct() {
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
    ::xp2::unimplemented(0x2486450);
}

// Linux XP2 RVA 0x234b320
const char* AdjustDuplicateInfluenceTokenWhenRivalGovernment::GetTypeName() { return "EFFECT_ADJUST_DUPLICATE_INFLUENCE_TOKEN_WHEN_RIVAL_GOVERNMENT"; }

// Linux XP2 RVA 0x234b330
void AdjustDuplicateInfluenceTokenWhenRivalGovernment::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24869b0
void AdjustDuplicateInfluenceTokenWhenRivalGovernment::Construct() {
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
    ::xp2::unimplemented(0x24869b0);
}

// Linux XP2 RVA 0x23a4f60
const char* AdjustDuplicateInfluenceTokenWhenSameReligion::GetTypeName() { return "EFFECT_ADJUST_DUPLICATE_INFLUENCE_TOKEN_WHEN_SAME_RELIGION"; }

// Linux XP2 RVA 0x23a4f70
void AdjustDuplicateInfluenceTokenWhenSameReligion::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2582a10
void AdjustDuplicateInfluenceTokenWhenSameReligion::Construct() {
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
    ::xp2::unimplemented(0x2582a10);
}

// Linux XP2 RVA 0x234b400
const char* AdjustDuplicateInfluenceTokenWhenTradeRouteTo::GetTypeName() { return "EFFECT_ADJUST_DUPLICATE_INFLUENCE_TOKEN_WHEN_TRADE_ROUTE_TO"; }

// Linux XP2 RVA 0x234b410
void AdjustDuplicateInfluenceTokenWhenTradeRouteTo::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2486f10
void AdjustDuplicateInfluenceTokenWhenTradeRouteTo::Construct() {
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
    ::xp2::unimplemented(0x2486f10);
}

// Linux XP2 RVA 0x234db00
const char* AdjustInfluencePointsPerTurn::GetTypeName() { return "EFFECT_ADJUST_INFLUENCE_POINTS_PER_TURN"; }

// Linux XP2 RVA 0x234db10
void AdjustInfluencePointsPerTurn::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24910e0
void AdjustInfluencePointsPerTurn::Construct() {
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
    ::xp2::unimplemented(0x24910e0);
}

// Linux XP2 RVA 0x234f340
const char* AdjustPlayerLevyDiscount::GetTypeName() { return "EFFECT_ADJUST_PLAYER_LEVY_DISCOUNT_PERCENT"; }

// Linux XP2 RVA 0x234f350
void AdjustPlayerLevyDiscount::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24982e0
void AdjustPlayerLevyDiscount::Construct() {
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
    ::xp2::unimplemented(0x24982e0);
}

// Linux XP2 RVA 0x234f5e0
const char* AdjustPlayerOpenBordersFromInfluence::GetTypeName() { return "EFFECT_ADJUST_PLAYER_OPEN_BORDERS_FROM_INFLUENCE"; }

// Linux XP2 RVA 0x234f5f0
void AdjustPlayerOpenBordersFromInfluence::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2499300
void AdjustPlayerOpenBordersFromInfluence::Construct() {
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
    ::xp2::unimplemented(0x2499300);
}

// Linux XP2 RVA 0x23d5110
const char* AdjustPlayerSuzerainBonusDisabled::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SUZERAIN_BONUS_DISABLED"; }

// Linux XP2 RVA 0x23d5120
void AdjustPlayerSuzerainBonusDisabled::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x26056e0
void AdjustPlayerSuzerainBonusDisabled::Construct() {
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
    ::xp2::unimplemented(0x26056e0);
}

// Linux XP2 RVA 0x2350ab0
const char* AdjustPlayerTokenOnFirstMeeting::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TOKEN_ON_FIRST_MEETING"; }

// Linux XP2 RVA 0x2350ac0
void AdjustPlayerTokenOnFirstMeeting::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x249dac0
void AdjustPlayerTokenOnFirstMeeting::Construct() {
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
    ::xp2::unimplemented(0x249dac0);
}

// Linux XP2 RVA 0x2350bd0
const char* AdjustPlayerTokenOnTradeRouteStarted::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TOKEN_ON_TRADE_ROUTE_STARTED"; }

// Linux XP2 RVA 0x2350be0
void AdjustPlayerTokenOnTradeRouteStarted::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x249e020
void AdjustPlayerTokenOnTradeRouteStarted::Construct() {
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
    ::xp2::unimplemented(0x249e020);
}

// Linux XP2 RVA 0x23527f0
const char* AdjustPlayerYieldChangePerTributary::GetTypeName() { return "EFFECT_ADJUST_PLAYER_YIELD_CHANGE_PER_TRIBUTARY"; }

// Linux XP2 RVA 0x2352800
void AdjustPlayerYieldChangePerTributary::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24a5610
void AdjustPlayerYieldChangePerTributary::Construct() {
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
    ::xp2::unimplemented(0x24a5610);
}

// Linux XP2 RVA 0x2352970
const char* AdjustPlayerYieldChangePerUsedInfluenceToken::GetTypeName() { return "EFFECT_ADJUST_PLAYER_YIELD_CHANGE_PER_USED_INFLUENCE_TOKEN"; }

// Linux XP2 RVA 0x2352980
void AdjustPlayerYieldChangePerUsedInfluenceToken::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24a5b70
void AdjustPlayerYieldChangePerUsedInfluenceToken::Construct() {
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
    ::xp2::unimplemented(0x24a5b70);
}

// Linux XP2 RVA 0x2352c70
const char* AdjustPlayerYieldModifierPerTributary::GetTypeName() { return "EFFECT_ADJUST_PLAYER_YIELD_MODIFIER_PER_TRIBUTARY"; }

// Linux XP2 RVA 0x2352c80
void AdjustPlayerYieldModifierPerTributary::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24a6630
void AdjustPlayerYieldModifierPerTributary::Construct() {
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
    ::xp2::unimplemented(0x24a6630);
}

// Linux XP2 RVA 0x23aabf0
const char* AlliancePlayersShareSuzerain::GetTypeName() { return "EFFECT_ALLIANCE_SHARE_SUZERAIN"; }

// Linux XP2 RVA 0x23aac00
void AlliancePlayersShareSuzerain::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x259a430
void AlliancePlayersShareSuzerain::Construct() {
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
    ::xp2::unimplemented(0x259a430);
}

} // namespace GameEffects::Effects
