#include "GameCore/Player/Diplomacy/Actions.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/District/Pillage.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::Diplomacy {
namespace {
constexpr Id pledge = 0x9c55a0d8, espionage = 0xc298a89c;

template<class Records>
auto FindRecord(Records& records, Int other, Id type) -> decltype(&records.at(other).at(type)) {
    auto row = records.find(other);
    if (row == records.end()) return nullptr;
    auto found = row->second.find(type);
    return found == row->second.end() ? nullptr : &found->second;
}
} // namespace

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2ab4b70
PromiseData::PromiseData()
    : turn(0), refused(false), broken(false), reported(false), repeated(false), broken_turn(-1) {}

// Linux XP2 RVA 0x2ab80d0
IncursionData::IncursionData() : turn(0) {}

// Linux XP2 RVA 0x2aa88e0
bool Diplomacy::IsPromiseMade(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type, Simulation::Diplomacy::Int* turn, bool* broken, bool* refused) const {
    const auto* data = Simulation::Diplomacy::FindRecord(promises, other, type);
    if (!data) return false;
    if (turn) *turn = data->turn;
    if (broken) *broken = data->broken;
    if (refused) *refused = data->refused;
    return true;
}

// Linux XP2 RVA 0x2aa8aa0
bool Diplomacy::GetLastPromiseMade(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type, Simulation::Diplomacy::Int* turn, bool* broken) const {
    const auto* data = Simulation::Diplomacy::FindRecord(last_promises, other, type);
    if (!data || data->refused) return false;
    if (turn) *turn = data->turn;
    if (broken) *broken = data->broken;
    return true;
}

// Linux XP2 RVA 0x2aabf20
void Diplomacy::AddIncursionData(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type, Simulation::Diplomacy::Int turn) {
    incursions[other][type].emplace_back().turn = turn;
}

// Linux XP2 RVA 0x2aa89a0
Simulation::Diplomacy::Int Diplomacy::GetIncursionsSince(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type, Simulation::Diplomacy::Int turn, std::vector<IncursionData>* out) const {
    const auto* entries = Simulation::Diplomacy::FindRecord(incursions, other, type);
    if (!entries) return 0;
    Simulation::Diplomacy::Id count = 0;
    for (const auto& entry : *entries) {
        if (entry.turn <= turn) continue;
        ++count;
        if (out) out->push_back(entry);
    }
    return Simulation::Diplomacy::Int(count);
}

// Linux XP2 RVA 0x2aad9d0
void Diplomacy::ClearPromiseData(Simulation::Diplomacy::Int other) {
    if (promises.contains(other)) promises.at(other).clear();
}

// Linux XP2 RVA 0x2aaf080
void Diplomacy::ClearPromiseData(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type) {
    if (promises.contains(other)) promises.at(other).erase(type);
}

// Linux XP2 RVA 0x2aada50
void Diplomacy::ClearLastPromiseData(Simulation::Diplomacy::Int other) {
    if (last_promises.contains(other)) last_promises.at(other).clear();
}

// Linux XP2 RVA 0x2aadad0
void Diplomacy::ClearIncursionData(Simulation::Diplomacy::Int other) {
    if (incursions.contains(other)) incursions.at(other).clear();
}

// Linux XP2 RVA 0x2aaf140
void Diplomacy::ClearIncursionData(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type) {
    if (incursions.contains(other)) incursions.at(other).erase(type);
}

} // namespace GameCore::Player

namespace Simulation::Diplomacy {

// Linux XP2 RVA 0x2aaf200
Int GetNumberOfTurnsIncurionIsRemembered(Id type) {
    return type == 0x84c5abf2 ? -1 : 50;
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2aadd90
void Diplomacy::UpdateIncursionData(Simulation::Diplomacy::Int turn) {
    for (auto& [other, records] : incursions) {
        for (auto& [type, entries] : records) {
            const auto limit = Simulation::Diplomacy::GetNumberOfTurnsIncurionIsRemembered(type);
            if (limit < 0) continue;
            for (auto i = entries.size(); i > 0; --i)
                if (Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(turn) - Simulation::Diplomacy::Id(entries[i - 1].turn)) > limit)
                    entries.erase(entries.begin() + (i - 1));
        }
    }
}

} // namespace GameCore::Player

namespace Simulation::Diplomacy {

// Linux XP2 RVA 0x2aaf9a0
Int GetPromiseComplianceAllowanceTurns(Id type) { return type == pledge ? 5 : 0; }

// Linux XP2 RVA 0x2aaf9b0
Int GetPromiseCompletionTurns(Id type) {
    switch (type) {
    case pledge: case espionage: case 0xef5ea8c1: case 0xfadf5055: case 0x1347b09f: return 30;
    default: return 7;
    }
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2aae730
void Diplomacy::BreakPromise(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type, const Simulation::Diplomacy::ProposalEffects& effects) {
    auto* data = Simulation::Diplomacy::FindRecord(promises, other, type);
    if (!data) return;
    Simulation::Diplomacy::Int incursion = 0, refusal = 0;
    for (const auto& rule : effects.promise_rules) {
        if (rule.type != type) continue;
        incursion = rule.grievances_per_incursion;
        refusal = rule.grievances_for_refusal;
        break;
    }
    const auto& world = effects.world;
    if (data->refused) {
        if (incursion) {
            ApplyGrievancesFromPlayer(other, incursion, world.treaties().relations, world.game.turn,
                "LOC_DIPLO_GRIEVANCE_LOG_PROMISE_BEHAVIOR_CONTINUED");
            data->repeated = true;
        }
    } else {
        auto scale = [&](Simulation::Diplomacy::Int value) { return Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(value) * Simulation::Diplomacy::Id(effects.broken_promise_multiplier)) / 100; };
        const Simulation::Diplomacy::Int first = data->broken ? 0 : scale(refusal);
        const Simulation::Diplomacy::Int amount = Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(first) + Simulation::Diplomacy::Id(scale(incursion)));
        if (amount) ApplyGrievancesFromPlayer(other, amount, world.treaties().relations, world.game.turn,
            "LOC_DIPLO_GRIEVANCE_LOG_PROMISE_BROKEN");
    }
    if (!data->broken) data->broken_turn = world.game.turn;
    data->broken = true;
}

// Linux XP2 RVA 0x2aac130
void Diplomacy::UpdatePromise(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type, const Simulation::Diplomacy::ProposalEffects& effects) {
    Simulation::Diplomacy::Int turn = -1;
    if (IsPromiseMade(other, type, &turn) &&
        Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(effects.world.game.turn) - Simulation::Diplomacy::Id(turn)) > Simulation::Diplomacy::GetPromiseComplianceAllowanceTurns(type))
        BreakPromise(other, type, effects);
}

} // namespace GameCore::Player

namespace Simulation::Diplomacy {

namespace {
void NotifyPair(const WarContext& world, Int owner, Int other, Id type, Id first, Id second) {
    if (!world.promise_notice) return;
    world.promise_notice(first, other, owner, type);
    world.promise_notice(second, owner, other, type);
}
} // namespace

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2aafd10
void Diplomacy::OnPromiseBroken(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type, Simulation::Diplomacy::Int turn, Simulation::Diplomacy::WarContext& world) {
    auto& counts = EditBlackboard();
    if (type == Simulation::Diplomacy::pledge) {
        counts.ChangeBrokenPledgesOn(other, 1);
        Simulation::Diplomacy::NotifyPair(world, player, other, type, 0xea548bec, 0x1c2e5926);
        return;
    }
    counts.ChangeBrokenPromisesOn(other, 1, turn);
    Simulation::Diplomacy::NotifyPair(world, player, other, type, 0x333ddd8f, 0xd0f64cea);
    if (world.promise_broken) world.promise_broken(player, other, type);
    if (world.log_broken) world.log_broken(player, other, type, true);
}

// Linux XP2 RVA 0x2ab03b0
void Diplomacy::OnPromiseBehaviorRepeated(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type, const Simulation::Diplomacy::WarContext& world) {
    Simulation::Diplomacy::NotifyPair(world, player, other, type, 0x333ddd8f, 0xd0f64cea);
    if (world.promise_broken) world.promise_broken(player, other, type);
    if (world.log_broken) world.log_broken(player, other, type, false);
}

// Linux XP2 RVA 0x2ab0800
void Diplomacy::OnPromiseKept(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type, Simulation::Diplomacy::WarContext& world) {
    auto& counts = EditBlackboard();
    if (type == Simulation::Diplomacy::pledge) {
        Simulation::Diplomacy::NotifyPair(world, player, other, type, 0x56f0fe85, 0xaeef8a78);
        counts.ChangeKeptPledgesOn(other, 1);
        return;
    }
    Simulation::Diplomacy::NotifyPair(world, player, other, type, 0x8a2e01b6, 0x7786dc1b);
    counts.ChangeKeptPromisesOn(other, 1);
    if (world.promise_kept) world.promise_kept(player, other, type);
    if (world.log_kept) world.log_kept(player, other, type);
}

// Linux XP2 RVA 0x2aadb50
void Diplomacy::ProcessPromises(Simulation::Diplomacy::Int turn, Simulation::Diplomacy::WarContext& world) {
    for (auto& [other, records] : promises) {
        std::vector<Simulation::Diplomacy::Id> expired;
        for (auto& [type, data] : records) {
            auto complete = [&] { return Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(turn) - Simulation::Diplomacy::Id(data.turn)) >= Simulation::Diplomacy::GetPromiseCompletionTurns(type); };
            if (data.broken) {
                if (!data.refused && !data.reported) {
                    data.reported = true;
                    OnPromiseBroken(other, type, turn, world);
                } else if (data.repeated) {
                    OnPromiseBehaviorRepeated(other, type, world);
                    data.repeated = false;
                }
            } else if (!data.refused && complete()) {
                OnPromiseKept(other, type, world);
            }
            if (complete()) expired.push_back(type);
        }
        for (Simulation::Diplomacy::Id type : expired) ClearPromiseData(other, type);
    }
}

// Linux XP2 RVA 0x2aa1db0
void Diplomacy::OnPlayerTurnStart(Simulation::Diplomacy::Int actor, Simulation::Diplomacy::Int turn, Simulation::Diplomacy::WarContext& world) {
    if (actor != player) return;
    ProcessPromises(turn, world);
    UpdateIncursionData(turn);
}

// Linux XP2 RVA 0x2aaf7c0
void Diplomacy::AddDiploActionPrereqOverride(Simulation::Diplomacy::Int action, Simulation::Diplomacy::Int civic, Simulation::Diplomacy::Int tech) {
    action_overrides.push_back({action, civic, tech});
}

// Linux XP2 RVA 0x2aa8680
bool Diplomacy::GetDiploActionPrereqOverride(Simulation::Diplomacy::Int action, Simulation::Diplomacy::Int& civic, Simulation::Diplomacy::Int& tech) const {
    for (const auto& entry : action_overrides) {
        if (entry.action != action) continue;
        civic = entry.civic;
        tech = entry.tech;
        return true;
    }
    return false;
}

} // namespace GameCore::Player

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a0a10
bool AddDiploActionOverride::Initialize(Simulation::Diplomacy::Int action_index, Simulation::Diplomacy::Int civic_index, Simulation::Diplomacy::Int tech_index) {
    action = action_index;
    civic = civic_index;
    tech = tech_index;
    return true;
}

// Linux XP2 RVA 0x23a0af0
bool AddDiploActionOverride::Apply(GameCore::Player::Diplomacy& owner) const {
    owner.AddDiploActionPrereqOverride(action, civic, tech);
    return true;
}

// Linux XP2 RVA 0x23a0b20
bool AddDiploActionOverride::Remove(GameCore::Player::Diplomacy&) const { return false; }

// Linux XP2 RVA 0x23a0b30
bool AddDiploActionOverride::SupportsRemove() const { return false; }

} // namespace GameEffects::Effects

namespace Simulation::Diplomacy {

// Linux XP2 RVA 0x242b0a0
void WarPlayer::ChangeBannedDiploActions(Int action, Int delta) {
    auto& count = banned.at(Id(action));
    count = Int(Id(count) + Id(delta));
}

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cde50
bool AdjustBannedDiplomaticActions::Initialize(Simulation::Diplomacy::Int action_index, bool value) {
    action = action_index;
    banned = value;
    return true;
}

// Linux XP2 RVA 0x23cdef0
bool AdjustBannedDiplomaticActions::Apply(Simulation::Diplomacy::WarPlayer& owner) const {
    owner.ChangeBannedDiploActions(action, banned ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23cdf30
bool AdjustBannedDiplomaticActions::Remove(Simulation::Diplomacy::WarPlayer& owner) const {
    owner.ChangeBannedDiploActions(action, banned ? -1 : 1);
    return true;
}

} // namespace GameEffects::Effects

namespace Simulation::Diplomacy {

// Linux XP2 RVA 0x2aaf7f0
void WarPlayer::AddBannedDiploActionsSpecificCivilizations(Int action, Int civilization) {
    banned_for.emplace_back(action, civilization);
}

// Linux XP2 RVA 0x2aaf820
void WarPlayer::RemoveBannedDiploActionsSpecificCivilizations(Int action, Int civilization) {
    std::erase(banned_for, std::pair{action, civilization});
}

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cdf90
bool AdjustBannedDiplomaticActionsSpecificCivilization::Initialize(Simulation::Diplomacy::Int action_index, Simulation::Diplomacy::Int civilization_index) {
    action = action_index;
    civilization = civilization_index;
    return true;
}

// Linux XP2 RVA 0x23ce040
bool AdjustBannedDiplomaticActionsSpecificCivilization::Apply(Simulation::Diplomacy::WarPlayer& owner) const {
    owner.AddBannedDiploActionsSpecificCivilizations(action, civilization);
    return true;
}

// Linux XP2 RVA 0x23ce060
bool AdjustBannedDiplomaticActionsSpecificCivilization::Remove(Simulation::Diplomacy::WarPlayer& owner) const {
    owner.RemoveBannedDiploActionsSpecificCivilizations(action, civilization);
    return true;
}

} // namespace GameEffects::Effects

namespace Simulation::Diplomacy {

void DiplomaticActions::Bind() {
    auto& world = proposals.world;
    world.Bind(sessions);
    sessions.proposals = &proposals;
    world.action_valid = [this](Int actor, Int action, Int other, bool first, bool skip_denouncement,
                                bool skip_state, Fields* reasons, bool notifications) {
        auto& owner = proposals.world.treaties().relations.player(actor);
        return owner.IsDiplomaticActionValid(Id(action), other, first, skip_denouncement, skip_state,
                                              reasons, notifications, *this);
    };
    proposals.valid_action = [this](Int actor, Id action, Int other) {
        return proposals.world.action_valid(actor, Int(action), other, false, false, false, nullptr, true);
    };
    auto price = [&](Id action, std::optional<Int>& out) {
        if (world.rules.contains(action)) out = GetDiplomaticActionCost(action);
    };
    price(0x1ec6b6b0, proposals.delegation_cost);
    price(0xd836ccfc, proposals.embassy_cost);
    price(0xf18dfd9a, proposals.open_borders_cost);
    for (auto* owner : world.treaties().relations.players) {
        if (!owner) continue;
        owner->manager = &sessions;
    }
}

Int DiplomaticActions::GetIndex(Id action) const {
    const auto& rules = proposals.world.rules;
    if (action == UINT32_MAX) return -1;
    for (const auto& entry : rules)
        if (entry.second.index >= 0 && Id(entry.second.index) == action) return entry.second.index;
    auto found = rules.find(action);
    return IsHash(action) && found != rules.end() ? found->second.index : -1;
}

// Linux XP2 RVA 0x2be38f0
Int DiplomaticActions::GetDiplomaticActionCost(Id hash) const {
    if (purchase_divisor <= 0) throw std::invalid_argument("invalid purchase divisor");
    const auto& world = proposals.world;
    const auto cost = world.rules.at(hash).cost;
    const Economic economy{world.treaties().relations.speed.cost_percent.value_or(100)};
    const Int adjusted = economy.AdjustForGameSpeed(Int(Id(cost) << 8)) >> 8;
    return adjusted - adjusted % purchase_divisor;
}

namespace {
Id IncursionPromise(Id hash) {
    switch (hash) {
    case 0x85e6ef32: return 0x1347b09f;
    case 0x9cc51404: return espionage;
    case 0xe05bb2e3: return 0xef5ea8c1;
    case 0x7a8b5428: return 0xfadf5055;
    default: return UINT32_MAX;
    }
}
} // namespace

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2aa7970
bool Diplomacy::IsDiplomaticActionValid(Simulation::Diplomacy::Id action, Simulation::Diplomacy::Int target, bool, bool skip_denouncement,
        bool skip_state, Simulation::Diplomacy::Fields* reasons, bool notifications, const Simulation::Diplomacy::DiplomaticActions& actions) const {
    const auto& world = actions.proposals.world;
    const auto& sessions = actions.sessions;
    const Simulation::Diplomacy::Int index = actions.GetIndex(action);
    if (!sessions.IsAI(player) && actions.paused && notifications) return false;
    if (index < 0) return false;
    const auto found = std::ranges::find_if(world.rules, [=](const auto& row) { return row.second.index == index; });
    if (found == world.rules.end()) return false;
    const auto& [hash, rule] = *found;
    const auto& terms = world.treaties();
    const auto& relations = terms.relations;
    const auto& game = world.game;
    const auto& owner = game.players.at(player);
    const auto& other = game.players.at(target);

    auto has_civic = [&](Simulation::Diplomacy::Int actor, Simulation::Diplomacy::Int civic) {
        auto* culture = actions.culture.at(actor);
        if (!culture || !actions.civics) throw std::logic_error("missing diplomatic action culture");
        return culture->HasCivic(*actions.civics, civic);
    };
    auto has_tech = [&](Simulation::Diplomacy::Int actor, Simulation::Diplomacy::Int tech) {
        auto* techs = relations.sources.at(actor).techs;
        if (!techs || !relations.technologies) throw std::logic_error("missing diplomatic action research");
        return techs->HasTech(*relations.technologies, tech);
    };
    if (rule.initiator_civic != -1 && !has_civic(player, rule.initiator_civic)) {
        Simulation::Diplomacy::Int civic = -1, tech = -1;
        if (!GetDiploActionPrereqOverride(index, civic, tech) || civic == -1 || !has_civic(player, civic))
            return false;
    }
    if (rule.target_civic != -1 && !has_civic(target, rule.target_civic)) return false;
    if (rule.obsolete_civic != -1 && has_civic(player, rule.obsolete_civic)) return false;
    if (rule.initiator_tech != -1 && !has_tech(player, rule.initiator_tech)) {
        Simulation::Diplomacy::Int civic = -1, tech = -1;
        if (!GetDiploActionPrereqOverride(index, civic, tech) || tech == -1 || !has_tech(player, tech))
            return false;
    }
    if (rule.target_tech != -1 && !has_tech(target, rule.target_tech)) return false;
    if (rule.no_delegation && HasDelegationAt(target)) return false;
    if (rule.no_embassy && HasEmbassyAt(target)) return false;
    if (rule.no_open_borders) {
        const auto& receiver = relations.player(target);
        if (receiver.open_borders_from.at(player) || receiver.HasAllied(player, relations) ||
            receiver.HasPermanentAlliance(player, relations)) return false;
    }
    if (rule.no_denunciation && HasDenounced(target)) return false;
    if (rule.no_friendship && HasDeclaredFriendship(target, relations)) return false;
    if (rule.no_research && GetResearchAgreementTech(target, relations) != -1) return false;
    if (rule.no_pact && (HasDefensivePact(target, relations) || owner.team == other.team)) return false;
    if (rule.requires_alliance && !HasAllied(target, relations)) return false;
    if (rule.alliance_ending && GetAllianceTurnsUntilEnd(target, relations, game.turn) > 5) return false;
    if (HasAllied(target, relations) && rule.alliance_type != -1) return false;
    if (rule.same_team && owner.team != other.team) return false;

    // Preserve the failure field and identify its template without rendering localized text.
    auto reject = [&](const char* name) {
        if (reasons) {
            const Simulation::Diplomacy::Id key = 0xbd03bdd8, value = GameCore::Utilities::MakeHash(name);
            for (auto& [id, field] : *reasons) {
                if (id != key) continue;
                field = value;
                return false;
            }
            reasons->emplace_back(key, value);
        }
        return false;
    };
    const Simulation::Diplomacy::Int cost = actions.GetDiplomaticActionCost(hash);
    if ((owner.treasury.GetGoldBalance() >> 8) < cost)
        return reject("LOC_DIPLOMACY_ACTION_FAILURE_REASON_INSUFFICIENT_GOLD");
    const Simulation::Diplomacy::Id declaration = Simulation::Diplomacy::DeclarationForAction(hash);
    if (declaration != Simulation::Diplomacy::War::peace) {
        using Reason = Simulation::Diplomacy::WarFailure::Reason;
        Simulation::Diplomacy::WarFailure failure{Reason::earliest, UINT32_MAX};
        if (!CanDeclareWarOn(target, declaration, skip_denouncement, false, rule.denouncement_turns,
                             world, reasons ? &failure : nullptr)) {
            if (failure.action == UINT32_MAX) return false;
            switch (failure.reason) {
            case Reason::earliest: return reject("LOC_DIPLOMACY_ACTION_FAILURE_REASON_WAR_TOO_EARLY");
            case Reason::friendly: return reject("LOC_DIPLOMACY_ACTION_FAILURE_REASON_FRIENDLY_TEAM_MEMBERS");
            case Reason::denounce: return reject("LOC_DIPLOMACY_ACTION_FAILURE_REASON_NO_DENOUNCEMENT");
            case Reason::delay: return reject("LOC_DIPLOMACY_ACTION_FAILURE_REASON_DENOUNCEMENT_TOO_RECENT");
            case Reason::pact: return reject("LOC_DIPLOMACY_ACTION_FAILURE_REASON_DEFENSIVE_PACT");
            case Reason::cause: return reject("LOC_DIPLOMACY_ACTION_FAILURE_REASON_CASUS_BELLI_NOT_MET");
            case Reason::peace: return reject("LOC_DIPLOMACY_ACTION_FAILURE_REASON_PEACE_TOO_RECENT");
            }
        }
    }

    const Simulation::Diplomacy::Int state = actions.state(player, target);
    if (state < 0) return false;
    if (hash != 0xd6c8e272 && hash != 0x4802dde8) {
        const auto row = actions.valid_actions.find(state);
        const bool valid = row != actions.valid_actions.end() &&
            std::ranges::any_of(row->second, [&](const Simulation::Diplomacy::StateAction& entry) {
                return entry.index == index && (!entry.team_only || HasPermanentAlliance(target, relations));
            });
        if (!valid && !skip_state && owner.major == other.major) return false;
    }
    if (rule.alliance_type != -1) {
        if (terms.GetPlayerWithAllianceType(player, rule.alliance_type) != -1)
            return reject("LOC_DIPLOACTION_INVALID_REASON_YOU_HAVE_THIS_ALLIANCE");
        if (terms.GetPlayerWithAllianceType(target, rule.alliance_type) != -1)
            return reject("LOC_DIPLOACTION_INVALID_REASON_THEY_HAVE_THIS_ALLIANCE");
    }
    if (hash == 0x209afa81 || hash == 0x72f8ded3) {
        const char* failure = nullptr;
        if (terms.CanMakePeaceWith(game, player, target, false, reasons ? &failure : nullptr)) return true;
        return failure ? reject(failure) : false;
    }
    const auto& actor = world.players.at(player);
    const auto& opponent = world.players.at(target);
    if (rule.converted_city && !actor.HasCityConvertedBy(target)) return false;
    if (rule.occupied_city) {
        const auto* occupation = relations.sources.at(target).occupation;
        if (!occupation || !occupation->IsOccupyingOriginalCity(player)) return false;
    }
    if (rule.occupied_friendly_city && !world.IsOccupyingOriginalFriendCity(target, player)) return false;
    if (rule.war_on_allied_city_state && !IsWarOnAlliedCityState(target, world)) return false;
    if (rule.lead > 0 && actor.GetEraLeadOver(opponent) < rule.lead) return false;
    if (rule.adjacent_empires && !world.AreAdjacentEmpires(player, target)) return false;
    if (rule.golden_commemoration != -1 &&
        !world.HasGoldenAgeWithCommemorationType(player, rule.golden_commemoration)) return false;
    if (actor.GetBannedDiploActions(hash, world) ||
        actor.GetBannedDiploActionsSpecificCivilizations(hash, opponent.civilization, world)) return false;

    const Simulation::Diplomacy::Id type = Simulation::Diplomacy::IncursionPromise(hash);
    if (type != UINT32_MAX) {
        Simulation::Diplomacy::Int turn = -1;
        bool broken = false;
        if (!IsPromiseMade(target, type, &turn, &broken)) (void)GetLastPromiseMade(target, type, &turn);
        if (GetIncursionsSince(target, type, turn) <= 0) return false;
    }
    if (rule.favor_cost) {
        auto* congress = owner.congress;
        if (!congress) congress = actions.proposals.congress.at(player);
        if (*rule.favor_cost > congress->favor)
            return reject("LOC_DIPLOMACY_ACTION_FAILURE_REASON_INSUFFICIENT_FAVOR");
        if (rule.required_promise) {
            // XP2 tests the two initialized flags only on a lookup miss.
            Simulation::Diplomacy::Int turn = 0;
            bool broken = false, refused = false;
            if (!IsPromiseMade(target, *rule.required_promise, &turn, &broken, &refused) && (broken || refused))
                return false;
        }
    }
    if (!sessions.IsActionAllowed(Simulation::Diplomacy::ConvertAIDiplomaticActionID(hash), 0)) return false;
    return !notifications || !sessions.HasPendingNotificationForAction(hash, player, target);
}

} // namespace GameCore::Player

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a09f0
const char* AddDiploActionOverride::GetTypeName() { return "EFFECT_ADD_DIPLOMATIC_ACTION_OVERRIDE"; }

// Linux XP2 RVA 0x23a0a00
void AddDiploActionOverride::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2571c00
void AddDiploActionOverride::Construct() {
    /* XP2 assembly
    0x2571c00: push   rbx
    0x2571c01: mov    rbx,rdi
    0x2571c04: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2571c09: mov    rax,QWORD PTR [rip+0x15a0328]        # 3b11f38 <vtable for GameEffects::Effects::AddDiploActionOverride+0xc2480>
    0x2571c10: add    rax,0x10
    0x2571c14: mov    QWORD PTR [rbx],rax
    0x2571c17: pop    rbx
    0x2571c18: ret
    */
    ::xp2::unimplemented(0x2571c00);
}

// Linux XP2 RVA 0x23cde30
const char* AdjustBannedDiplomaticActions::GetTypeName() { return "EFFECT_ADJUST_BANNED_DIPLOMATIC_ACTIONS"; }

// Linux XP2 RVA 0x23cde40
void AdjustBannedDiplomaticActions::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25e69b0
void AdjustBannedDiplomaticActions::Construct() {
    /* XP2 assembly
    0x25e69b0: push   rbx
    0x25e69b1: mov    rbx,rdi
    0x25e69b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25e69b9: mov    rax,QWORD PTR [rip+0x151fe28]        # 3b067e8 <vtable for GameEffects::Effects::AdjustBannedDiplomaticActions+0xae440>
    0x25e69c0: add    rax,0x10
    0x25e69c4: mov    QWORD PTR [rbx],rax
    0x25e69c7: pop    rbx
    0x25e69c8: ret
    */
    ::xp2::unimplemented(0x25e69b0);
}

// Linux XP2 RVA 0x23cdf70
const char* AdjustBannedDiplomaticActionsSpecificCivilization::GetTypeName() { return "EFFECT_ADJUST_BANNED_DIPLOMATIC_ACTIONS_SPECIFIC_CIVILIZATION"; }

// Linux XP2 RVA 0x23cdf80
void AdjustBannedDiplomaticActionsSpecificCivilization::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25e6f10
void AdjustBannedDiplomaticActionsSpecificCivilization::Construct() {
    /* XP2 assembly
    0x25e6f10: push   rbx
    0x25e6f11: mov    rbx,rdi
    0x25e6f14: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25e6f19: mov    rax,QWORD PTR [rip+0x1524288]        # 3b0b1a8 <vtable for GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization+0xb2d60>
    0x25e6f20: add    rax,0x10
    0x25e6f24: mov    QWORD PTR [rbx],rax
    0x25e6f27: pop    rbx
    0x25e6f28: ret
    */
    ::xp2::unimplemented(0x25e6f10);
}

} // namespace GameEffects::Effects
