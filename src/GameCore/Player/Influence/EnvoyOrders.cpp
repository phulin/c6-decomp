#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameEffects/Collections/Diplomatic.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"

#include "GameCore/Game/Religion.hpp"
#include <algorithm>
#include <stdexcept>
#include "GameEffects/Effects/EnvoyOrders.hpp"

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
    received.assign(64, 0);
    virtual_tokens.assign(64, 0);
    maximum.assign(64, 0);
    modifier.assign(64, 0);
    open_borders.assign(64, 0);
    levy.discounts.clear();
    copy_luxuries.assign(64, 0);
    copy_strategics.assign(64, 0);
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
    received.assign(64, 0);
    virtual_tokens.assign(64, 0);
    modifier.assign(64, 0);
    maximum.assign(64, 0);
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

// Linux XP2 RVA 0x2b21b70
Id EnvoyPlayer::GetYieldPerTributary(Id yield) const {
    return std::uint32_t(yield) < yield_per_tributary.size() ? yield_per_tributary[yield] : 0;
}

// Linux XP2 RVA 0x2b21bc0
void EnvoyPlayer::SetYieldPerTributary(Id yield, Id value_q8) {
    if (std::uint32_t(yield) < yield_per_tributary.size()) yield_per_tributary[yield] = value_q8;
}

// Linux XP2 RVA 0x2b21ca0
Id EnvoyPlayer::GetYieldModifierPerTributary(Id yield) const {
    return std::uint32_t(yield) < yield_modifier_per_tributary.size() ? yield_modifier_per_tributary[yield] : 0;
}

// Linux XP2 RVA 0x2b21cf0
void EnvoyPlayer::SetYieldModifierPerTributary(Id yield, Id value_q8) {
    if (std::uint32_t(yield) < yield_modifier_per_tributary.size()) yield_modifier_per_tributary[yield] = value_q8;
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

const GameCore::Definition::Resource& EnvoyOrders::ResourceRow(Id resource) const {
    if (!deals || !deals->definitions) throw std::logic_error("envoy resource copies need definitions");
    return deals->definitions->resources.at(resource);
}

bool EnvoyOrders::IsResourceStrategic(Id resource) const {
    return resource != none && GameCore::Definition::Utility::IsResourceStrategic(ResourceRow(resource));
}

bool EnvoyOrders::IsResourceLuxury(Id resource) const {
    return resource != none && GameCore::Definition::Utility::IsResourceLuxury(ResourceRow(resource));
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

void EnvoyOrders::IncrementOpenBordersCount(Id recipient, Id other) {
    if (recipient == none || !slot(other)) return;
    auto& count = players.at(recipient).open_borders[other];
    count = add(count, 1);
    if (CanReceiveInfluence(Owner(recipient)) && count > 0 && !open(relations, other, recipient))
        relations.player(other).SetHasOpenBordersFrom(recipient, true, relations, turn);
}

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

void EnvoyOrders::ChangeSuzerainUniqueBonusDisabledCount(Id owner, Id delta) {
    if (delta == 0) return;
    auto& count = players.at(owner).unique_bonus_disabled;
    count = add(count, delta);
    if (!game_present) return;
    const bool disabled = IsSuzerainUniqueBonusDisabled(owner);
    if (game) game->GetSignals().player_suzerain_unique_bonus_disable_changed.Emit(game->GetPlayer(owner), disabled);
    if (signals.unique_bonus) signals.unique_bonus(owner, disabled);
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

void EnvoyOrders::BindGame(Initialization::Initializer& world) {
    game = &world;
    game->GetSignals().envoys = this;
    for (auto& [id, row] : players) row.influence.parent = &world.players.at(id);
}

void EnvoyOrders::Dispatch(Id recipient, Id sender, Id delta, Id previous, bool levy) {
    if (game) game->GetSignals().gave_influence_token.Emit(sender, recipient, delta, previous, levy);
    if (signals.game) signals.game(sender, recipient, delta, previous, levy);
    // 0x2b22952..0x2b229ab. Both players receive the signed, adjusted delta.
    if (game && game->players.at(sender).player_signals)
        game->players.at(sender).GetSignals().influence_given_to.Emit(recipient, delta);
    if (signals.sent) signals.sent(sender, recipient, delta);
    if (game && game->players.at(recipient).player_signals)
        game->players.at(recipient).GetSignals().influence_received_from.Emit(sender, delta);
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
            auto* manager = game && game->components ? game->components->ActiveManager() : nullptr;
            auto* congress = manager ? GameCore::Player::Congress::Edit(*manager, sender) : nullptr;
            if (!congress) congress = from.congress;
            if (!congress) throw std::logic_error("missing envoy sender's Congress state");
            const Id favor = congress->GetSendInfluenceTokenFavorByBonusType(GameCore::MinorCivBonusTypes(p.minor_bonus));
            congress->ChangeDiplomaticFavor(product(delta, favor), 1);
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

namespace Simulation::Influence {

EnvoyOrders::EnvoyOrders(GameCore::Game::DiplomaticRelations& game) : relations(game) {}

} // namespace Simulation::Influence

namespace GameCore::Player {
namespace {

Simulation::Influence::EnvoyOrders& Orders(Instance& player) {
    return *player.game->GetSignals().envoys;
}

Simulation::Influence::EnvoyPlayer& Envoys(Instance& player) {
    return Orders(player).players.at(player.GetID());
}

Simulation::DismissalCommands::Player& Levy(Instance& player) {
    if (auto* upkeep = player.active_upkeep(); upkeep && upkeep->levies)
        return upkeep->levies->players.at(player.GetID());
    return Envoys(player).levy;
}

} // namespace

// Linux XP2 RVA 0x2422030
void Influence::ChangeYieldPerGivenToken(YieldTypes yield, FixedPoint change) {
    auto& row = Envoys(EditPlayer());
    const auto rate = FixedPoint::FromRaw(row.GetYieldPerGivenToken(int(yield)));
    row.SetYieldPerGivenToken(int(yield), (rate + change).GetRaw());
}

// Linux XP2 RVA 0x2421fc0
void Influence::ChangeYieldPerTributary(YieldTypes yield, FixedPoint change) {
    auto& row = Envoys(EditPlayer());
    const auto rate = FixedPoint::FromRaw(row.GetYieldPerTributary(int(yield)));
    row.SetYieldPerTributary(int(yield), (rate + change).GetRaw());
}

// Linux XP2 RVA 0x2422110
void Influence::ChangeYieldModifierPerTributary(YieldTypes yield, FixedPoint change) {
    auto& row = Envoys(EditPlayer());
    const auto rate = FixedPoint::FromRaw(row.GetYieldModifierPerTributary(int(yield)));
    row.SetYieldModifierPerTributary(int(yield), (rate + change).GetRaw());
}

// Linux XP2 RVA 0x2b24290
void Influence::AddLevyDiscountPercent(int percent) {
    Levy(EditPlayer()).discounts.push_back(percent);
}

// Linux XP2 RVA 0x2b242b0
void Influence::RemoveLevyDiscountPercent(int percent) {
    auto& discounts = Levy(EditPlayer()).discounts;
    const auto it = std::ranges::find(discounts, percent);
    if (it != discounts.end()) discounts.erase(it);
}

// Linux XP2 RVA 0x2b22ea0
void Influence::IncrementOpenBordersCount(PlayerTypes other) {
    auto& player = EditPlayer();
    Orders(player).IncrementOpenBordersCount(player.GetID(), int(other));
}

// Linux XP2 RVA 0x2b22fa0
void Influence::DecrementOpenBordersCount(PlayerTypes other) {
    auto& player = EditPlayer();
    Orders(player).DecrementOpenBordersCount(player.GetID(), int(other));
}

// Linux XP2 RVA 0x2b22df0
void Influence::ChangeSuzerainUniqueBonusDisabledCount(int delta) {
    auto& player = EditPlayer();
    Orders(player).ChangeSuzerainUniqueBonusDisabledCount(player.GetID(), delta);
}

} // namespace GameCore::Player
