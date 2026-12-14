#include "c6/diplomacy_actions.hpp"

#include "c6/city_transfer.hpp"
#include "c6/congress.hpp"
#include "c6/pillage.hpp"
#include "c6/starting_grants.hpp"
#include "c6/treaty_terms.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::diplomacy {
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

// Linux XP2 RVA 0x2ab4b70
PromiseData::PromiseData()
    : turn(0), refused(false), broken(false), reported(false), repeated(false), broken_turn(-1) {}

// Linux XP2 RVA 0x2ab80d0
IncursionData::IncursionData() : turn(0) {}

// Linux XP2 RVA 0x2aa88e0
bool PlayerDiplomacy::IsPromiseMade(Int other, Id type, Int* turn, bool* broken, bool* refused) const {
    const auto* data = FindRecord(promises, other, type);
    if (!data) return false;
    if (turn) *turn = data->turn;
    if (broken) *broken = data->broken;
    if (refused) *refused = data->refused;
    return true;
}

// Linux XP2 RVA 0x2aa8aa0
bool PlayerDiplomacy::GetLastPromiseMade(Int other, Id type, Int* turn, bool* broken) const {
    const auto* data = FindRecord(last_promises, other, type);
    if (!data || data->refused) return false;
    if (turn) *turn = data->turn;
    if (broken) *broken = data->broken;
    return true;
}

// Linux XP2 RVA 0x2aabf20
void PlayerDiplomacy::AddIncursionData(Int other, Id type, Int turn) {
    incursions[other][type].emplace_back().turn = turn;
}

// Linux XP2 RVA 0x2aa89a0
Int PlayerDiplomacy::GetIncursionsSince(Int other, Id type, Int turn, std::vector<IncursionData>* out) const {
    const auto* entries = FindRecord(incursions, other, type);
    if (!entries) return 0;
    Id count = 0;
    for (const auto& entry : *entries) {
        if (entry.turn <= turn) continue;
        ++count;
        if (out) out->push_back(entry);
    }
    return Int(count);
}

// Linux XP2 RVA 0x2aad9d0
void PlayerDiplomacy::ClearPromiseData(Int other) {
    if (promises.contains(other)) promises.at(other).clear();
}

// Linux XP2 RVA 0x2aaf080
void PlayerDiplomacy::ClearPromiseData(Int other, Id type) {
    if (promises.contains(other)) promises.at(other).erase(type);
}

// Linux XP2 RVA 0x2aada50
void PlayerDiplomacy::ClearLastPromiseData(Int other) {
    if (last_promises.contains(other)) last_promises.at(other).clear();
}

// Linux XP2 RVA 0x2aadad0
void PlayerDiplomacy::ClearIncursionData(Int other) {
    if (incursions.contains(other)) incursions.at(other).clear();
}

// Linux XP2 RVA 0x2aaf140
void PlayerDiplomacy::ClearIncursionData(Int other, Id type) {
    if (incursions.contains(other)) incursions.at(other).erase(type);
}

// Linux XP2 RVA 0x2aaf200
Int GetNumberOfTurnsIncurionIsRemembered(Id type) {
    return type == 0x84c5abf2 ? -1 : 50;
}

// Linux XP2 RVA 0x2aadd90
void PlayerDiplomacy::UpdateIncursionData(Int turn) {
    for (auto& [other, records] : incursions) {
        for (auto& [type, entries] : records) {
            const auto limit = GetNumberOfTurnsIncurionIsRemembered(type);
            if (limit < 0) continue;
            for (auto i = entries.size(); i > 0; --i)
                if (Int(Id(turn) - Id(entries[i - 1].turn)) > limit)
                    entries.erase(entries.begin() + (i - 1));
        }
    }
}

// Linux XP2 RVA 0x2aaf9a0
Int GetPromiseComplianceAllowanceTurns(Id type) { return type == pledge ? 5 : 0; }

// Linux XP2 RVA 0x2aaf9b0
Int GetPromiseCompletionTurns(Id type) {
    switch (type) {
    case pledge: case espionage: case 0xef5ea8c1: case 0xfadf5055: case 0x1347b09f: return 30;
    default: return 7;
    }
}

// Linux XP2 RVA 0x2aae730
void PlayerDiplomacy::BreakPromise(Int other, Id type, const ProposalEffects& effects) {
    auto* data = FindRecord(promises, other, type);
    if (!data) return;
    Int incursion = 0, refusal = 0;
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
        auto scale = [&](Int value) { return Int(Id(value) * Id(effects.broken_promise_multiplier)) / 100; };
        const Int first = data->broken ? 0 : scale(refusal);
        const Int amount = Int(Id(first) + Id(scale(incursion)));
        if (amount) ApplyGrievancesFromPlayer(other, amount, world.treaties().relations, world.game.turn,
            "LOC_DIPLO_GRIEVANCE_LOG_PROMISE_BROKEN");
    }
    if (!data->broken) data->broken_turn = world.game.turn;
    data->broken = true;
}

// Linux XP2 RVA 0x2aac130
void PlayerDiplomacy::UpdatePromise(Int other, Id type, const ProposalEffects& effects) {
    Int turn = -1;
    if (IsPromiseMade(other, type, &turn) &&
        Int(Id(effects.world.game.turn) - Id(turn)) > GetPromiseComplianceAllowanceTurns(type))
        BreakPromise(other, type, effects);
}

namespace {
void NotifyPair(const WarContext& world, Int owner, Int other, Id type, Id first, Id second) {
    if (!world.promise_notice) return;
    world.promise_notice(first, other, owner, type);
    world.promise_notice(second, owner, other, type);
}
} // namespace

// Linux XP2 RVA 0x2aafd10
void PlayerDiplomacy::OnPromiseBroken(Int other, Id type, Int turn, WarContext& world) {
    auto& counts = EditBlackboard();
    if (type == pledge) {
        counts.ChangeBrokenPledgesOn(other, 1);
        NotifyPair(world, player, other, type, 0xea548bec, 0x1c2e5926);
        return;
    }
    counts.ChangeBrokenPromisesOn(other, 1, turn);
    NotifyPair(world, player, other, type, 0x333ddd8f, 0xd0f64cea);
    if (world.promise_broken) world.promise_broken(player, other, type);
    if (world.log_broken) world.log_broken(player, other, type, true);
}

// Linux XP2 RVA 0x2ab03b0
void PlayerDiplomacy::OnPromiseBehaviorRepeated(Int other, Id type, const WarContext& world) {
    NotifyPair(world, player, other, type, 0x333ddd8f, 0xd0f64cea);
    if (world.promise_broken) world.promise_broken(player, other, type);
    if (world.log_broken) world.log_broken(player, other, type, false);
}

// Linux XP2 RVA 0x2ab0800
void PlayerDiplomacy::OnPromiseKept(Int other, Id type, WarContext& world) {
    auto& counts = EditBlackboard();
    if (type == pledge) {
        NotifyPair(world, player, other, type, 0x56f0fe85, 0xaeef8a78);
        counts.ChangeKeptPledgesOn(other, 1);
        return;
    }
    NotifyPair(world, player, other, type, 0x8a2e01b6, 0x7786dc1b);
    counts.ChangeKeptPromisesOn(other, 1);
    if (world.promise_kept) world.promise_kept(player, other, type);
    if (world.log_kept) world.log_kept(player, other, type);
}

// Linux XP2 RVA 0x2aadb50
void PlayerDiplomacy::ProcessPromises(Int turn, WarContext& world) {
    for (auto& [other, records] : promises) {
        std::vector<Id> expired;
        for (auto& [type, data] : records) {
            auto complete = [&] { return Int(Id(turn) - Id(data.turn)) >= GetPromiseCompletionTurns(type); };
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
        for (Id type : expired) ClearPromiseData(other, type);
    }
}

// Linux XP2 RVA 0x2aa1db0
void PlayerDiplomacy::OnPlayerTurnStart(Int actor, Int turn, WarContext& world) {
    if (actor != player) return;
    ProcessPromises(turn, world);
    UpdateIncursionData(turn);
}

// Linux XP2 RVA 0x2aaf7c0
void PlayerDiplomacy::AddDiploActionPrereqOverride(Int action, Int civic, Int tech) {
    action_overrides.push_back({action, civic, tech});
}

// Linux XP2 RVA 0x2aa8680
bool PlayerDiplomacy::GetDiploActionPrereqOverride(Int action, Int& civic, Int& tech) const {
    for (const auto& entry : action_overrides) {
        if (entry.action != action) continue;
        civic = entry.civic;
        tech = entry.tech;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a0a10
bool AddDiploActionOverride::Initialize(Int action_index, Int civic_index, Int tech_index) {
    action = action_index;
    civic = civic_index;
    tech = tech_index;
    return true;
}

// Linux XP2 RVA 0x23a0af0
bool AddDiploActionOverride::Apply(PlayerDiplomacy& owner) const {
    owner.AddDiploActionPrereqOverride(action, civic, tech);
    return true;
}

// Linux XP2 RVA 0x23a0b20
bool AddDiploActionOverride::Remove(PlayerDiplomacy&) const { return false; }

// Linux XP2 RVA 0x23a0b30
bool AddDiploActionOverride::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x242b0a0
void WarPlayer::ChangeBannedDiploActions(Int action, Int delta) {
    auto& count = banned.at(Id(action));
    count = Int(Id(count) + Id(delta));
}

// Linux XP2 RVA 0x23cde50
bool AdjustBannedDiplomaticActions::Initialize(Int action_index, bool value) {
    action = action_index;
    banned = value;
    return true;
}

// Linux XP2 RVA 0x23cdef0
bool AdjustBannedDiplomaticActions::Apply(WarPlayer& owner) const {
    owner.ChangeBannedDiploActions(action, banned ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23cdf30
bool AdjustBannedDiplomaticActions::Remove(WarPlayer& owner) const {
    owner.ChangeBannedDiploActions(action, banned ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x2aaf7f0
void WarPlayer::AddBannedDiploActionsSpecificCivilizations(Int action, Int civilization) {
    banned_for.emplace_back(action, civilization);
}

// Linux XP2 RVA 0x2aaf820
void WarPlayer::RemoveBannedDiploActionsSpecificCivilizations(Int action, Int civilization) {
    std::erase(banned_for, std::pair{action, civilization});
}

// Linux XP2 RVA 0x23cdf90
bool AdjustBannedDiplomaticActionsSpecificCivilization::Initialize(Int action_index, Int civilization_index) {
    action = action_index;
    civilization = civilization_index;
    return true;
}

// Linux XP2 RVA 0x23ce040
bool AdjustBannedDiplomaticActionsSpecificCivilization::Apply(WarPlayer& owner) const {
    owner.AddBannedDiploActionsSpecificCivilizations(action, civilization);
    return true;
}

// Linux XP2 RVA 0x23ce060
bool AdjustBannedDiplomaticActionsSpecificCivilization::Remove(WarPlayer& owner) const {
    owner.RemoveBannedDiploActionsSpecificCivilizations(action, civilization);
    return true;
}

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
        owner->update_casus_belli = [this, owner] { owner->UpdateAvailableCasusBelli(proposals.world); };
    }
}

// Linux XP2 RVA 0x2952730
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

// Linux XP2 RVA 0x2aa7970
bool PlayerDiplomacy::IsDiplomaticActionValid(Id action, Int target, bool, bool skip_denouncement,
        bool skip_state, Fields* reasons, bool notifications, const DiplomaticActions& actions) const {
    const auto& world = actions.proposals.world;
    const auto& sessions = actions.sessions;
    const Int index = actions.GetIndex(action);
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

    auto has_civic = [&](Int actor, Int civic) {
        auto* culture = actions.culture.at(actor);
        if (!culture || !actions.civics) throw std::logic_error("missing diplomatic action culture");
        return culture->HasCivic(*actions.civics, civic);
    };
    auto has_tech = [&](Int actor, Int tech) {
        auto* techs = relations.sources.at(actor).techs;
        if (!techs || !relations.technologies) throw std::logic_error("missing diplomatic action research");
        return techs->HasTech(*relations.technologies, tech);
    };
    if (rule.initiator_civic != -1 && !has_civic(player, rule.initiator_civic)) {
        Int civic = -1, tech = -1;
        if (!GetDiploActionPrereqOverride(index, civic, tech) || civic == -1 || !has_civic(player, civic))
            return false;
    }
    if (rule.target_civic != -1 && !has_civic(target, rule.target_civic)) return false;
    if (rule.obsolete_civic != -1 && has_civic(player, rule.obsolete_civic)) return false;
    if (rule.initiator_tech != -1 && !has_tech(player, rule.initiator_tech)) {
        Int civic = -1, tech = -1;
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
            const Id key = 0xbd03bdd8, value = initialization::MakeHash(name);
            for (auto& [id, field] : *reasons) {
                if (id != key) continue;
                field = value;
                return false;
            }
            reasons->emplace_back(key, value);
        }
        return false;
    };
    const Int cost = actions.GetDiplomaticActionCost(hash);
    if ((owner.treasury.GetGoldBalance() >> 8) < cost)
        return reject("LOC_DIPLOMACY_ACTION_FAILURE_REASON_INSUFFICIENT_GOLD");
    const Id declaration = DeclarationForAction(hash);
    if (declaration != war::peace) {
        using Reason = WarFailure::Reason;
        WarFailure failure{Reason::earliest, UINT32_MAX};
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

    const Int state = actions.state(player, target);
    if (state < 0) return false;
    if (hash != 0xd6c8e272 && hash != 0x4802dde8) {
        const auto row = actions.valid_actions.find(state);
        const bool valid = row != actions.valid_actions.end() &&
            std::ranges::any_of(row->second, [&](const StateAction& entry) {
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

    const Id type = IncursionPromise(hash);
    if (type != UINT32_MAX) {
        Int turn = -1;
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
            Int turn = 0;
            bool broken = false, refused = false;
            if (!IsPromiseMade(target, *rule.required_promise, &turn, &broken, &refused) && (broken || refused))
                return false;
        }
    }
    if (!sessions.IsActionAllowed(ConvertAIDiplomaticActionID(hash), 0)) return false;
    return !notifications || !sessions.HasPendingNotificationForAction(hash, player, target);
}

} // namespace c6::diplomacy

#if 0 // XP2 scaffold
// GameEffects::Effects::AddDiploActionOverride
// XP2 pending 0x2435750
c6::diplomacy::AddDiploActionOverride::~AddDiploActionOverride() {
    /* XP2 assembly
    0x2435750: push   rbx
    0x2435751: mov    rbx,rdi
    0x2435754: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435759: mov    rdi,rbx
    0x243575c: pop    rbx
    0x243575d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435750";
}
// XP2 pending 0x2571c00
c6::diplomacy::AddDiploActionOverride::AddDiploActionOverride() {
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
    throw "TODO: reconstruct 0x2571c00";
}
// XP2 pending 0x23a09f0
const char * c6::diplomacy::AddDiploActionOverride::GetTypeName() {
    /* XP2 assembly
    0x23a09f0: lea    rax,[rip+0xafd0c8]        # 2e9dabf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x838f>
    0x23a09f7: ret
    */
    throw "TODO: reconstruct 0x23a09f0";
}
// XP2 pending 0x23a0a00
void c6::diplomacy::AddDiploActionOverride::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a0a00: ret
    */
    throw "TODO: reconstruct 0x23a0a00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBannedDiplomaticActions
// XP2 pending 0x24374b0
c6::diplomacy::AdjustBannedDiplomaticActions::~AdjustBannedDiplomaticActions() {
    /* XP2 assembly
    0x24374b0: push   rbx
    0x24374b1: mov    rbx,rdi
    0x24374b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24374b9: mov    rdi,rbx
    0x24374bc: pop    rbx
    0x24374bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24374b0";
}
// XP2 pending 0x25e69b0
c6::diplomacy::AdjustBannedDiplomaticActions::AdjustBannedDiplomaticActions() {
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
    throw "TODO: reconstruct 0x25e69b0";
}
// XP2 pending 0x23cde30
const char * c6::diplomacy::AdjustBannedDiplomaticActions::GetTypeName() {
    /* XP2 assembly
    0x23cde30: lea    rax,[rip+0xad430a]        # 2ea2141 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xca11>
    0x23cde37: ret
    */
    throw "TODO: reconstruct 0x23cde30";
}
// XP2 pending 0x23cde40
void c6::diplomacy::AdjustBannedDiplomaticActions::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cde40: ret
    */
    throw "TODO: reconstruct 0x23cde40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization
// XP2 pending 0x24374d0
c6::diplomacy::AdjustBannedDiplomaticActionsSpecificCivilization::~AdjustBannedDiplomaticActionsSpecificCivilization() {
    /* XP2 assembly
    0x24374d0: push   rbx
    0x24374d1: mov    rbx,rdi
    0x24374d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24374d9: mov    rdi,rbx
    0x24374dc: pop    rbx
    0x24374dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24374d0";
}
// XP2 pending 0x25e6f10
c6::diplomacy::AdjustBannedDiplomaticActionsSpecificCivilization::AdjustBannedDiplomaticActionsSpecificCivilization() {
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
    throw "TODO: reconstruct 0x25e6f10";
}
// XP2 pending 0x23cdf70
const char * c6::diplomacy::AdjustBannedDiplomaticActionsSpecificCivilization::GetTypeName() {
    /* XP2 assembly
    0x23cdf70: lea    rax,[rip+0xad41f2]        # 2ea2169 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xca39>
    0x23cdf77: ret
    */
    throw "TODO: reconstruct 0x23cdf70";
}
// XP2 pending 0x23cdf80
void c6::diplomacy::AdjustBannedDiplomaticActionsSpecificCivilization::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cdf80: ret
    */
    throw "TODO: reconstruct 0x23cdf80";
}
#endif // XP2 scaffold
