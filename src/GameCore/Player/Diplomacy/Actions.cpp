#include "GameCore/Player/Diplomacy/Actions.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "Simulation/Diplomacy/Deal.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/District/Pillage.hpp"
#include "GameCore/Game/Initialization.hpp"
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
    m_aDiploActionOverrides.edit().push_back({AI::DiplomaticActions(action), CivicTypes(civic), TechTypes(tech)});
}

// Linux XP2 RVA 0x2aa8680
bool Diplomacy::GetDiploActionPrereqOverride(Simulation::Diplomacy::Int action, Simulation::Diplomacy::Int& civic, Simulation::Diplomacy::Int& tech) const {
    for (const auto& entry : m_aDiploActionOverrides.m_value) {
        if (int(entry.m_eDiploAction) != action) continue;
        civic = int(entry.m_eCivicType);
        tech = int(entry.m_eTechType);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x242b0a0
void Diplomacy::ChangeBannedDiploActions(int action, int delta) {
    auto& count = m_aiBannedDiploActions.edit().at(unsigned(action));
    count = int(unsigned(count) + unsigned(delta));
}

// Linux XP2 RVA 0x2aaf7f0
void Diplomacy::AddBannedDiploActionsSpecificCivilizations(int action, int civilization) {
    m_aBannedDiploActionsSpecificCivilizations.edit().emplace_back(action, civilization);
}

// Linux XP2 RVA 0x2aaf820
void Diplomacy::RemoveBannedDiploActionsSpecificCivilizations(int action, int civilization) {
    const auto original = CivilizationBans();
    auto& rows = m_aBannedDiploActionsSpecificCivilizations.edit();
    rows.clear();
    const BannedDiploActionsSpecificCivilizations match{action, civilization};
    for (const auto& row : original)
        if (row != match) rows.push_back(row);
}

}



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
    if (rule.converted_city && !HasCityConvertedBy(target)) return false;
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
    if (GetBannedDiploActions(hash, world) ||
        GetBannedDiploActionsSpecificCivilizations(hash, opponent.civilization, world)) return false;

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
