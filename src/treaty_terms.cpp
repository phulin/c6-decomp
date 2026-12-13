#include "c6/treaty_terms.hpp"

#include "c6/city_transfer.hpp"
#include "c6/deal_terms.hpp"
#include "c6/message_stream.hpp"
#include "c6/pillage.hpp"
#include "c6/plot_yield.hpp"
#include "c6/visibility.hpp"
#include "c6/war_declaration.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::diplomacy {

// Linux XP2 RVA 0x2aa6f90
Int PlayerDiplomacy::GetAtWarChangeTurn(Int other, const DiplomaticRelations& relations) const {
    return relations.GetWarChangedTurn(player, other);
}

// Linux XP2 RVA 0x2aa6dd0
void PlayerDiplomacy::ResetOccupiedCities(Int other, city_transfer::World& transfers) const {
    auto& cities = transfers.cities;
    for (Int id : cities.grants.game.players.at(player).city_order) {
        auto& city = cities.players.at(player).cities.at(id);
        if (transfers.IsOccupied(city, true) && city_transfer::GetOwnerBeforeOccupation(city) == other)
            transfers.SetOccupied(city, false);
    }
}

} // namespace c6::diplomacy

namespace c6::deals {

bool Context::AtWar(Int first, Int second) const {
    if (at_war) return at_war(first, second);
    return treaties && treaties->relations.IsAtWar(first, second);
}

namespace {
const research::GameTechs& Graph(const diplomacy::DiplomaticRelations& game) {
    if (!game.technologies) throw std::logic_error("missing treaty technologies");
    return *game.technologies;
}

research::PlayerTechs& Research(const diplomacy::DiplomaticRelations& game, Int player) {
    auto* techs = game.sources.at(player).techs;
    if (!techs) throw std::logic_error("missing treaty player research");
    return *techs;
}

Int Resolve(std::span<const Id> hashes, Id value) {
    if (value < hashes.size()) return Int(value);
    if (!IsHash(value) || value == UINT32_MAX) return -1;
    const auto found = std::ranges::find(hashes, value);
    return found == hashes.end() ? -1 : Int(found - hashes.begin());
}
} // namespace

// Linux XP2 RVA 0x2952230
Int Treaties::TechIndex(Id value) const { return Resolve(technologies, value); }

// Linux XP2 RVA 0x2952210
Id Treaties::TechHash(Id value) const {
    if (value < technologies.size()) return technologies[value];
    return IsHash(value) ? value : UINT32_MAX;
}

// Linux XP2 RVA 0x29523b0
Int Treaties::AllianceIndex(Id value) const { return Resolve(alliances, value); }

// Linux XP2 RVA 0x2aa8840
Int Treaties::GetPlayerWithAllianceType(Int player, Int type) const {
    for (Int other : relations.player(player).alive_majors)
        if (other != player && relations.GetAllianceType(player, other) == type) return other;
    return -1;
}

// Linux XP2 RVA 0x2aabc10
Int Treaties::ComputeResearchAgreementTurns(Int a, Int b, Int tech) const {
    const Int first = science_q8(a);
    const Int second = science_q8(b);
    const auto& game = Graph(relations);
    Id total = 0;
    for (const auto& boost : game.boosts)
        if (boost.technology == tech) total += Id(game.GetBoostValue(boost));
    const Int combined = Int(Id(first) + Id(second));
    if (combined <= 0) return 100;
    const Int rate = Int(Id(beaker_percentage) * Id(combined));
    if (!rate) throw std::domain_error("zero research agreement rate");
    const Int cost = Int(100u * total * 256u);
    return Int(std::int64_t{cost} * 256 / rate) >> 8;
}

// Linux XP2 RVA 0x2aa9390
bool Treaties::IsDealItemValid(Int actor, const Item& item) const {
    const auto& context = item.context;
    if (item.GetType() != Agreements::type || !context.Valid(item.to)) return false;
    const auto& agreement = dynamic_cast<const Agreements&>(item);
    const Int other = item.to;
    const Id action = agreement.GetAgreementType();
    const Int value = Int(agreement.Value());
    if (action == Agreements::alliance) {
        // This player-level check receives the raw alliance index, unlike IsValid.
        return !relations.IsAllied(actor, other) && GetPlayerWithAllianceType(actor, value) == -1 &&
               GetPlayerWithAllianceType(other, value) == -1;
    }
    if (action == Agreements::research) {
        const Int tech = TechIndex(value);
        const auto& graph = Graph(relations);
        const auto& receiver = Research(relations, other);
        const auto& sender = Research(relations, actor);
        if (receiver.HasBoostBeenTriggered(graph, tech) || sender.HasBoostBeenTriggered(graph, tech) ||
            receiver.HasTech(graph, tech) || sender.HasTech(graph, tech) ||
            !(receiver.CanResearch(graph, tech) || sender.CanResearch(graph, tech))) return false;
        for (Int player : relations.player(actor).alive_majors)
            if (relations.GetResearchAgreementTech(actor, player) == tech) return false;
        return true;
    }
    const bool joint = action == Agreements::joint_war;
    if (!joint && action != Agreements::third_party_war) return false;
    const Int target = value;
    const auto allowed = [&](Id war) {
        return war_type_allowed(actor, joint, war, other, target);
    };
    Id war = allowed(0xd75800ed) ? 0xd75800ed : 0x73b8c966;
    if (auto it = item.parameters.find(Agreements::war_type_key); it != item.parameters.end())
        war = it->second.bits;
    if (!context.Valid(target) || !context.Alive(target) || !context.players.at(target).major)
        return false;
    if (!joint && !context.AtWar(other, target)) return false;
    const auto same_team = [&](Int player) {
        const Int team = context.players.at(player).team;
        return player == target || (team != -1 && team == context.players.at(target).team);
    };
    if (same_team(actor) || (joint && same_team(other)) ||
        relations.IsAllied(actor, target) || (joint && relations.IsAllied(other, target)) ||
        relations.HasDeclaredFriendship(actor, target) ||
        (joint && relations.HasDeclaredFriendship(other, target)) ||
        context.AtWar(actor, target) || (joint && context.AtWar(other, target)) ||
        !relations.player(actor).HasMet(target, relations) ||
        !relations.player(other).HasMet(target, relations) || !allowed(war)) return false;
    return can_declare(actor, target, 0x1d3fe969, true, false, -1) &&
           (!joint || can_declare(other, target, 0x1d3fe969, true, false, -1));
}

// Linux XP2 RVA 0x2984860
void Treaties::SetAtWar(Context& context, Int a, Int b, Int war_type) {
    const bool war = war_type != -1;
    if (!relations.HasMet(a, b) && war) {
        if (meet) meet(a, b);
        else relations.SetHasMet(a, b, context.turn);
    }
    const auto slot = relations.index(a, b);
    auto& pair = relations.pairs.at(slot);
    relations.war_types.at(slot) = war_type;
    pair.war_turn = context.turn;
    pair.aggressor_turn = context.turn;
    pair.aggressor = war ? a : -1;
    // The player-side weariness adapter also reads this symmetric value.
    auto& first = relations.player(a);
    auto& second = relations.player(b);
    first.at_war.at(b) = second.at_war.at(a) = war;
    if (war) {
        first.ResetDenouncement(b);
        second.ResetDenouncement(a);
    }
    if (!context.Alive(a) || !context.Alive(b)) return;
    if (expel) {
        expel(a, b, war ? 3 : 4);
        expel(b, a, war ? 3 : 4);
    }
    const auto block = [&](Int source, Int recipient) {
        if (auto* sight = relations.effects.sight) {
            if (war) sight->AddOutgoingVisibilityBlocker(source, recipient);
            else sight->RemoveOutgoingVisibilityBlocker(source, recipient);
        } else if (visibility_blocker) visibility_blocker(source, recipient, war);
    };
    block(b, a);
    block(b, a);
    block(a, b);
}

// Linux XP2 RVA 0x2aa6ba0
bool Treaties::CanMakePeaceWith(const Context& context, Int a, Int b, bool ignore_duration,
                                 const char** failure) const {
    if (permanent_war) {
        if (failure) *failure = "LOC_DIPLOMACY_ACTION_FAILURE_REASON_WAR_WITHOUT_END";
        return false;
    }
    const Int scaled = relations.speed.AdjustForGameSpeed(min_war_turns, 0xafc894aa);
    const Int limit = ignore_duration ? 0 : scaled;
    const auto& target = context.players.at(b);
    if (!target.major && target.suzerain != -1 && context.AtWar(a, target.suzerain)) return false;
    const Int changed = relations.player(a).GetAtWarChangeTurn(b, relations);
    if (changed == -1 || relations.GetWarType(a, b) == 0x5064ce64) return true;
    if (Int(Id(changed) + Id(limit)) <= context.turn) return true;
    if (failure) *failure = "LOC_DIPLOMACY_ACTION_FAILURE_REASON_WAR_TOO_RECENT";
    return false;
}

// Linux XP2 RVA 0x2aa67b0
void Treaties::IndividualMakePeaceWith(Context& context, Int a, Int b, bool ignore_duration) {
    if (!CanMakePeaceWith(context, a, b, ignore_duration || context.players.at(a).suzerain != -1))
        return;
    SetAtWar(context, a, b, -1);
    if (can_receive_influence && can_receive_influence(b) && unblock_influence)
        unblock_influence(b, a);
    if (transfers) {
        relations.player(a).ResetOccupiedCities(b, *transfers);
        relations.player(b).ResetOccupiedCities(a, *transfers);
    } else if (reset_occupied) {
        reset_occupied(a, b);
        reset_occupied(b, a);
    }
    relations.player(a).ChangeWarWearinessFrom(b, Int(0u - Id(peace_decay)));
    relations.player(b).ChangeWarWearinessFrom(a, Int(0u - Id(peace_decay)));
    const auto& effects = relations.effects;
    if (effects.signal) effects.signal(diplomacy::RelationSignal::peace, a, b, 0);
    for (Int recipient : alive) {
        if (recipient != a && recipient != b &&
            (!relations.HasMet(recipient, a) || !relations.HasMet(recipient, b))) continue;
        const Id type = context.players.at(b).major && context.players.at(a).major
            ? 0x492b0432 : 0xab7dbb2e;
        if (notify_peace) notify_peace(type, recipient, a, b);
    }
    if (effects.report) effects.report(0x41d2c9c0, a, b, 0);
}

// Linux XP2 RVA 0x2aa6610
void Treaties::MakePeaceWith(Context& context, Int a, Int b, bool ignore_duration) {
    const Int left = context.players.at(a).team;
    const Int right = context.players.at(b).team;
    if (left == -1 || right == -1)
        return IndividualMakePeaceWith(context, a, b, ignore_duration);
    if (!ignore_duration && !CanMakePeaceWith(context, a, b, false)) return;
    for (Int first : alive) {
        if (context.players.at(first).team != left) continue;
        for (Int second : alive)
            if (first != second && context.players.at(second).team == right)
                IndividualMakePeaceWith(context, first, second, true);
    }
}

// Linux XP2 RVA 0x2c68a70
const Item* Instance::FindItemByType(Int from, Int to, Id type, Id subtype) const {
    for (const auto& item : items) {
        if (item->GetType() != type) continue;
        if ((item->from != from || item->to != to) &&
            (!item->IsBidirectional() || item->GetOtherPlayer(from) != to)) continue;
        if (!subtype || item->subtype == subtype) return item.get();
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c6da40
bool IsActionTypeAlliance(Id action) {
    switch (action) {
    case 0x8b40aa67:
    case 0x955d33b6:
    case 0x0c2ac2e9:
    case 0x19af6f33:
    case 0x55d1522d:
    case Agreements::alliance: return true;
    default: return false;
    }
}

// Linux XP2 RVA 0x2c6b0a0
Agreements::Agreements(Context& context) : Item(context) { subtype = UINT32_MAX; }

Agreements::Agreements(Context& context, Int from, Int to, Int duration, Id action)
    : Item(context, from, to, duration, 0) { SetAgreementType(action); }

// Linux XP2 RVA 0x2c6bf60
std::unique_ptr<Agreements> Agreements::Create(Context& context) {
    return std::make_unique<Agreements>(context);
}

// Linux XP2 RVA 0x2c6db20
Id Agreements::GetType() const { return type; }

// Linux XP2 RVA 0x206f6f0
Id Agreements::GetAgreementType() const { return subtype; }

// Linux XP2 RVA 0x2c6bf10
void Agreements::SetAgreementType(Id action) { subtype = action; }

Id Agreements::Value() const {
    const auto it = parameters.find(value_key);
    return it != parameters.end() ? it->second.bits : UINT32_MAX;
}

Treaties& Agreements::State() const {
    if (!context.treaties) throw std::logic_error("missing treaty bindings");
    return *context.treaties;
}

// Linux XP2 RVA 0x2c6bc90
bool Agreements::IsBidirectional() const {
    return GetAgreementType() != open_borders && GetAgreementType() != third_party_war;
}

// Linux XP2 RVA 0x2c6bcc0
bool Agreements::IsEquivalent(const Item& other) const {
    return Item::IsEquivalent(other) ||
        (IsBidirectional() && GetType() == other.GetType() && subtype == other.subtype);
}

// Linux XP2 RVA 0x2c6bd30
bool Agreements::IsMutuallyExclusiveWith(const Item& other) const {
    return IsBidirectional() && IsEquivalent(other) && other.subtype != peace;
}

namespace {
bool OccupiedCity(const Item& term) {
    const auto* city = dynamic_cast<const Cities*>(&term);
    if (!city) return false;
    const auto* record = city->GetCity();
    return record && term.context.city_trade->world.IsOccupied(*record, true);
}
} // namespace

// Linux XP2 RVA 0x2c6d840
bool Agreements::IsAssociatedWith(const Item& other) const {
    if (other.GetType() == type && other.IsBidirectional() &&
        other.to == from && other.from == to && other.subtype == GetAgreementType()) return true;
    return GetAgreementType() == peace && OccupiedCity(other);
}

// Linux XP2 RVA 0x2c6d900
bool Agreements::ValidateAssociated(Item& other) const {
    if (other.GetType() != type) return GetAgreementType() == peace && OccupiedCity(other);
    auto& reverse = dynamic_cast<Agreements&>(other);
    reverse.from = to;
    reverse.to = from;
    reverse.parameters = parameters;
    reverse.SetAgreementType(GetAgreementType());
    if (!parameters.contains(value_key)) reverse.parameters[value_key] = {UINT32_MAX};
    reverse.duration = duration;
    reverse.locked = locked;
    return true;
}

// Linux XP2 RVA 0x2c6d460
void Agreements::MakeAssociated(std::vector<std::unique_ptr<Item>>& out) const {
    if (IsBidirectional()) {
        if (auto reverse = Manager::CreateDealItem(context, GetType())) {
            reverse->from = to;
            reverse->to = from;
            ValidateAssociated(*reverse);
            out.push_back(std::move(reverse));
        }
    }
    if (GetAgreementType() != peace || !context.city_trade) return;
    auto& world = context.city_trade->world;
    const auto append = [&](Int owner, Int previous) {
        for (Int id : world.cities.grants.game.players.at(owner).city_order) {
            const auto& city = world.cities.players.at(owner).cities.at(id);
            if (!world.IsOccupied(city, true) || city_transfer::GetOwnerBeforeOccupation(city) != previous)
                continue;
            auto cession = Cities::Create(context);
            cession->from = previous;
            cession->to = owner;
            cession->SetCityID(city.key.id);
            cession->subtype = Cities::cede;
            out.push_back(std::move(cession));
        }
    };
    append(from, to);
    append(to, from);
}

// Linux XP2 RVA 0x2c6bf20
Agreements& Agreements::Assign(const Item& other) {
    if (this != &other && GetType() == other.GetType()) Item::Assign(other);
    return *this;
}

// Linux XP2 RVA 0x2c6bfd0
const Agreements* Agreements::Find(const Manager& manager, Int a, Int b, Id action) {
    for (const auto* deal : manager.GetPlayerDeals(a)) {
        for (const auto& term : deal->items) {
            if (term->GetType() != type || !term->IsEnacted() || term->IsExpired()) continue;
            const auto& agreement = dynamic_cast<const Agreements&>(*term);
            if (agreement.GetOtherPlayer(a) == b && agreement.GetAgreementType() == action)
                return &agreement;
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c6bde0
void Agreements::ReadParameters(std::istream& in) {
    Item::ReadParameters(in);
    if (GetAgreementType() == research) parameters[value_key] = {Id(State().TechIndex(Value()))};
}

// Linux XP2 RVA 0x2c6be80
void Agreements::WriteParameters(std::ostream& out) const {
    if (GetAgreementType() != research) return Item::WriteParameters(out);
    Agreements copy{context};
    copy.parameters = parameters;
    copy.parameters[value_key] = {State().TechHash(Value())};
    copy.Item::WriteParameters(out);
}

// Linux XP2 RVA 0x2c6bd80
void Agreements::Read(std::istream& in) {
    Item::Read(in);
    Int version;
    message_stream::Read(in, version);
    if (version == 1) message_stream::Read(in, subtype);
}

// Linux XP2 RVA 0x2c6bdc0
void Agreements::Write(std::ostream& out) const {
    Item::Write(out);
    message_stream::Write(out, 2);
}

// Linux XP2 RVA 0x2c6b7c0
Int Agreements::IsValid(const Instance* proposal) const {
    const Int result = Item::IsValid(proposal);
    if (result != 1) return result;
    const Id action = GetAgreementType();
    if (action == research) return State().TechIndex(Value()) == -1 ? 2 : 1;
    if (IsActionTypeAlliance(action)) {
        const Int kind = State().AllianceIndex(Value());
        if (kind == -1) return 2;
        if (State().GetPlayerWithAllianceType(from, kind) != -1 ||
            State().GetPlayerWithAllianceType(to, kind) != -1) return 0;
        return State().relations.HasDeclaredFriendship(from, to);
    }
    if (action == joint_war || action == third_party_war) {
        const Int target = Int(Value());
        if (!context.Valid(target) || !context.Alive(target) || !context.players.at(target).major) return 2;
        if (context.AtWar(from, target) || context.AtWar(to, target) != (action == third_party_war))
            return 0;
        return State().IsDealItemValid(from, *this);
    }
    return result;
}

// Linux XP2 RVA 0x2c6bad0
bool Agreements::IsStillValid() const {
    const Id action = GetAgreementType();
    if (action == research) {
        const auto& game = State().relations;
        const Int tech = State().TechIndex(Value());
        for (Int player : {from, to}) {
            const auto& techs = Research(game, player);
            if (techs.HasBoostBeenTriggered(Graph(game), tech) ||
                techs.HasTech(Graph(game), tech)) return false;
        }
    } else if (action == joint_war || action == third_party_war) {
        const Int target = Int(Value());
        return context.Valid(target) && context.Alive(target) &&
               context.AtWar(from, target) && context.AtWar(to, target);
    }
    return true;
}

// Linux XP2 RVA 0x2c6b380
void Agreements::Enact(Id deal_id) {
    const Id action = GetAgreementType();
    switch (action) {
    case open_borders: {
        auto& game = State().relations;
        game.player(to).SetHasOpenBordersFrom(from, true, game, context.turn);
        break;
    }
    case defensive_pact:
        State().relations.SetIsInDefensivePact(to, from, true, context.turn);
        break;
    case peace:
        if (context.Alive(to) && context.AtWar(from, to))
            State().MakePeaceWith(context, from, to, false);
        break;
    case alliance: {
        auto& game = State().relations;
        game.player(to).SetHasAllied(from, State().AllianceIndex(Value()), game, context.turn);
        break;
    }
    case research: {
        const Int tech = State().TechIndex(Value());
        State().relations.SetResearchAgreementTech(from, to, tech, context.turn);
        duration = State().ComputeResearchAgreementTurns(from, to, tech);
        break;
    }
    case joint_war:
    case third_party_war: {
        const Int target = Int(Value());
        if (action == joint_war) {
            State().relations.SetJointWarTarget(from, to, target, context.turn);
            State().relations.SetJointWarTarget(to, from, target, context.turn);
        }
        const auto it = parameters.find(war_type_key);
        const Id war = it != parameters.end() ? it->second.bits :
                       action == joint_war ? 0x1d3fe969 : 0x4396d725;
        State().send_war_action(from, target, war, true);
        if (action == joint_war) State().send_war_action(to, target, war, true);
        break;
    }
    }
    Item::Enact(deal_id);
}

// Linux XP2 RVA 0x2c6b100
void Agreements::Revoke() {
    if (!context.initialized || !IsEnacted()) return;
    enacted_turn = -1;
    switch (GetAgreementType()) {
    case open_borders: {
        auto& game = State().relations;
        game.player(to).SetHasOpenBordersFrom(from, false, game, context.turn);
        break;
    }
    case defensive_pact:
        State().relations.SetIsInDefensivePact(to, from, false, context.turn);
        break;
    case research:
        State().relations.SetResearchAgreementTech(to, from, -1, context.turn);
        break;
    case third_party_war:
        State().relations.SetJointWarTarget(from, -1, Int(Value()), context.turn);
        [[fallthrough]];
    case joint_war:
        State().relations.SetJointWarTarget(to, -1, Int(Value()), context.turn);
        break;
    }
}

// Linux XP2 RVA 0x2c6b280
void Agreements::DoTurn(Id) {
    if (IsStillValid()) {
        if (!IsExpired()) return;
        if (GetAgreementType() == research) {
            const auto& game = State().relations;
            const Int tech = State().TechIndex(Value());
            for (Int player : {from, to}) {
                auto& techs = Research(game, player);
                if (!techs.HasBoostBeenTriggered(Graph(game), tech))
                    techs.TriggerBoost(Graph(game), tech, 5, game.sources.at(player).research_effects);
            }
        }
    }
    Revoke();
}

// Linux XP2 RVA 0x2c6b0c0
Agreements::~Agreements() { Revoke(); }

// Linux XP2 RVA 0x2c6c0f0
void Agreements::CreatePossible(const Manager& manager, const Instance*, Int from, Int to,
                                 Id subtype, Items& out) {
    auto& c = manager.GetContext();
    if (!c.Alive(from) || !c.Alive(to)) return;
    if (subtype && subtype != research && subtype != alliance &&
        subtype != joint_war && subtype != third_party_war) return;
    if (!c.treaties || !c.treaties->actions) throw std::logic_error("missing agreement actions");
    auto& treaties = *c.treaties;
    const auto& actions = *treaties.actions;
    auto& actor = treaties.relations.player(from);
    const auto candidate = [&](Id kind) {
        auto item = Create(c);
        item->SetPlayers(from, to);
        item->duration = treaties.relations.speed.AdjustForGameSpeed(actions.rules.at(kind).duration,
                                                                    0xafc894aa);
        item->SetAgreementType(kind);
        return item;
    };
    const auto eligible = [&](Agreements& trial, Id value) {
        trial.SetValueType({value, 3});
        return treaties.IsDealItemValid(from, trial);
    };

    if (!subtype) {
        for (Id kind : treaties.agreement_actions) {
            if (manager.FindDealItemByType(from, to, type, kind)) continue;
            const auto& rule = actions.rules.at(kind);
            const bool human = actor.manager && !actor.manager->IsAI(from);
            if (!actions.action_valid(from, rule.index, to, human, false, false, nullptr, true)) continue;
            if (kind == alliance) continue;
            if (kind == research || kind == joint_war || kind == third_party_war) {
                Agreements trial{c, from, to, 0, kind};
                bool found = false;
                if (kind == research) {
                    for (Id index = 0; index < treaties.technologies.size(); ++index) {
                        if (eligible(trial, index)) { found = true; break; }
                    }
                } else {
                    for (Int target : actor.alive_majors) {
                        if (target != from && target != to && eligible(trial, Id(target))) {
                            found = true;
                            break;
                        }
                    }
                }
                if (!found) continue;
            }
            out.push_back(candidate(kind));
        }
        return;
    }

    Agreements trial{c, from, to, 0, subtype};
    if (subtype == alliance || subtype == research) {
        const auto hashes = subtype == alliance ? treaties.alliances : treaties.technologies;
        for (Id index = 0; index < hashes.size(); ++index) {
            if (!eligible(trial, index)) continue;
            auto item = candidate(subtype);
            item->SetValueType({hashes[index], 3});
            out.push_back(std::move(item));
        }
        return;
    }
    for (Int target : actor.alive_majors) {
        if (target == from || target == to) continue;
        trial.SetValueType({Id(target), 3});
        for (Id war : treaties.wars) {
            trial.EditParameters()[war_type_key] = {war, 3};
            if (!treaties.IsDealItemValid(from, trial)) continue;
            auto item = candidate(subtype);
            item->SetValueType({Id(target), 3});
            item->EditParameters()[war_type_key] = {war, 3};
            out.push_back(std::move(item));
        }
    }
}

// Linux XP2 RVA 0x2c6cf40
void Agreements::SetPossibleTableItems(PossibleTable& row, Int viewer) const {
    Item::SetPossibleTableItems(row, viewer);
    row.subtype_name = row.action_name(GetSubType());
    row.WriteText("SubTypeName", row.subtype_name);
    const auto value = GetValueType();
    row.SetForType(Id(plot_yield::Property{value.tag, value.bits}.AsInt()));

    char buffer[512]{};
    const auto read = [&](const auto& resolve) -> PossibleTable::Text {
        const char* text = resolve(*this, buffer);
        if (!text || !*text) return std::nullopt;
        return std::string(text);
    };
    row.for_type_name = read(row.value_id);
    row.WriteText("ForTypeName", row.for_type_name);
    row.display_name = read(row.value_name_id);
    row.WriteText("ForTypeDisplayName", row.display_name);
    const auto& values = GetParameters();
    row.parameters = values;
    row.Write("Parameters", PossibleTable::ParameterTable{values, true});
}

} // namespace c6::deals

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Deal::Item::Agreements
// XP2 pending 0x2c6b260
c6::deals::Agreements::~Agreements() {
    throw "TODO: reconstruct 0x2c6b260";
}
// XP2 pending 0x2c6d1b0
const char * c6::deals::Agreements::GetSubTypeID(char * pszBuffer, size_t uiBufferSize) const {
    throw "TODO: reconstruct 0x2c6d1b0";
}
// XP2 pending 0x2c6d1f0
const char * c6::deals::Agreements::GetSubTypeNameID(char * pszBuffer, size_t uiBufferSize) const {
    throw "TODO: reconstruct 0x2c6d1f0";
}
// XP2 pending 0x2c6b6e0
const char * c6::deals::Agreements::ItemDescription(char * pszBuffer, size_t uiBufferSize) const {
    throw "TODO: reconstruct 0x2c6b6e0";
}
// XP2 pending 0x2c6d230
const char * c6::deals::Agreements::GetValueTypeID(char * pszBuffer, size_t uiBufferSize) {
    throw "TODO: reconstruct 0x2c6d230";
}
// XP2 pending 0x2c6d2d0
const char * c6::deals::Agreements::GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize) {
    throw "TODO: reconstruct 0x2c6d2d0";
}
#endif // XP2 scaffold
