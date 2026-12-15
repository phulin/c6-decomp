#include "GameCore/City/Founding.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameCore/Diplomacy/Deal/Item/Terms.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/District/Pillage.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "GameCore/Player/EventManager.hpp"

#include <algorithm>
#include <stdexcept>

namespace GameCore::Player {

// Linux XP2 RVA 0x2aa6f90
Simulation::Diplomacy::Int Diplomacy::GetAtWarChangeTurn(Simulation::Diplomacy::Int other, const GameCore::Game::DiplomaticRelations& relations) const {
    return relations.GetWarChangedTurn(player, other);
}

// Linux XP2 RVA 0x2aa6dd0
void Diplomacy::ResetOccupiedCities(Simulation::Diplomacy::Int other, Simulation::CityTransfer::World& transfers) const {
    auto& cities = transfers.cities;
    for (Simulation::Diplomacy::Int id : cities.grants.game.players.at(player).city_order) {
        auto& city = cities.players.at(player).cities.at(id);
        if (transfers.IsOccupied(city, true) && Simulation::CityTransfer::GetOwnerBeforeOccupation(city) == other)
            transfers.SetOccupied(city, false);
    }
}

} // namespace GameCore::Player

namespace Simulation::Deals {

bool Context::AtWar(Int first, Int second) const {
    return treaties && treaties->relations.IsAtWar(first, second);
}

namespace {
const GameCore::Game::Techs& Graph(const GameCore::Game::DiplomaticRelations& game) {
    if (!game.technologies) throw std::logic_error("missing treaty technologies");
    return *game.technologies;
}

GameCore::Player::Techs& Research(const GameCore::Game::DiplomaticRelations& game, Int player) {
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

Int Treaties::TechIndex(Id value) const { return Resolve(technologies, value); }

Id Treaties::TechHash(Id value) const {
    if (value < technologies.size()) return technologies[value];
    return IsHash(value) ? value : UINT32_MAX;
}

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
bool Treaties::IsDealItemValid(Int actor, const GameCore::Diplomacy::Deal::Item::Instance& item) const {
    const auto& context = item.context;
    if (item.GetType() != GameCore::Diplomacy::Deal::Item::Agreements::type || !context.Valid(item.to)) return false;
    const auto& agreement = dynamic_cast<const GameCore::Diplomacy::Deal::Item::Agreements&>(item);
    const Int other = item.to;
    const Id action = agreement.GetAgreementType();
    const Int value = Int(agreement.Value());
    if (action == GameCore::Diplomacy::Deal::Item::Agreements::alliance) {
        // This player-level check receives the raw alliance index, unlike IsValid.
        return !relations.IsAllied(actor, other) && GetPlayerWithAllianceType(actor, value) == -1 &&
               GetPlayerWithAllianceType(other, value) == -1;
    }
    if (action == GameCore::Diplomacy::Deal::Item::Agreements::research) {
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
    const bool joint = action == GameCore::Diplomacy::Deal::Item::Agreements::joint_war;
    if (!joint && action != GameCore::Diplomacy::Deal::Item::Agreements::third_party_war) return false;
    const Int target = value;
    if (!actions) throw std::logic_error("missing war context for deal validation");
    const auto allowed = [&](Id war) {
        const auto& owner = relations.player(actor);
        return joint ? owner.IsJointWarTypeAllowed(war, other, target, *actions)
                     : owner.IsThirdPartyWarTypeAllowed(war, other, target, *actions);
    };
    Id war = allowed(0xd75800ed) ? 0xd75800ed : 0x73b8c966;
    if (auto it = item.parameters.find(GameCore::Diplomacy::Deal::Item::Agreements::war_type_key); it != item.parameters.end())
        war = it->second.AsUnsigned();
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
    return relations.player(actor).CanDeclareWarOn(target, 0x1d3fe969, true, false, -1, *actions) &&
           (!joint || relations.player(other).CanDeclareWarOn(target, 0x1d3fe969, true, false, -1, *actions));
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
    if (actions && actions->contacts)
        actions->contacts->game.GetSignals().peace_declared.Emit(a, b);
    if (effects.signal) effects.signal(Diplomacy::RelationSignal::peace, a, b, 0);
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

}

namespace GameCore::Diplomacy::Deal {

// Linux XP2 RVA 0x2c68a70
const GameCore::Diplomacy::Deal::Item::Instance* Instance::FindItemByType(Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id type, Simulation::Deals::Id subtype) const {
    for (const auto& item : items) {
        if (item->GetType() != type) continue;
        if ((item->from != from || item->to != to) &&
            (!item->IsBidirectional() || item->GetOtherPlayer(from) != to)) continue;
        if (!subtype || item->subtype == subtype) return item.get();
    }
    return nullptr;
}

} // namespace GameCore::Diplomacy::Deal

namespace Simulation::Deals {

// Linux XP2 RVA 0x2c6da40
bool IsActionTypeAlliance(Id action) {
    switch (action) {
    case 0x8b40aa67:
    case 0x955d33b6:
    case 0x0c2ac2e9:
    case 0x19af6f33:
    case 0x55d1522d:
    case GameCore::Diplomacy::Deal::Item::Agreements::alliance: return true;
    default: return false;
    }
}

}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c6b0a0
Agreements::Agreements(Simulation::Deals::Context& context) : Instance(context) { subtype = UINT32_MAX; }

Agreements::Agreements(Simulation::Deals::Context& context, Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Int duration, Simulation::Deals::Id action)
    : Instance(context, from, to, duration, 0) { SetAgreementType(action); }

// Linux XP2 RVA 0x2c6bf60
std::unique_ptr<Agreements> Agreements::Create(Simulation::Deals::Context& context) {
    return std::make_unique<Agreements>(context);
}

// Linux XP2 RVA 0x2c6db20
Simulation::Deals::Id Agreements::GetType() const { return type; }

// Linux XP2 RVA 0x206f6f0
Simulation::Deals::Id Agreements::GetAgreementType() const { return subtype; }

// Linux XP2 RVA 0x2c6bf10
void Agreements::SetAgreementType(Simulation::Deals::Id action) { subtype = action; }

Simulation::Deals::Id Agreements::Value() const {
    const auto it = parameters.find(value_key);
    return it != parameters.end() ? it->second.AsUnsigned() : UINT32_MAX;
}

Simulation::Deals::Treaties& Agreements::State() const {
    if (!context.treaties) throw std::logic_error("missing treaty bindings");
    return *context.treaties;
}

// Linux XP2 RVA 0x2c6bc90
bool Agreements::IsBidirectional() const {
    return GetAgreementType() != open_borders && GetAgreementType() != third_party_war;
}

// Linux XP2 RVA 0x2c6bcc0
bool Agreements::IsEquivalent(const Instance& other) const {
    return Instance::IsEquivalent(other) ||
        (IsBidirectional() && GetType() == other.GetType() && subtype == other.subtype);
}

// Linux XP2 RVA 0x2c6bd30
bool Agreements::IsMutuallyExclusiveWith(const Instance& other) const {
    return IsBidirectional() && IsEquivalent(other) && other.subtype != peace;
}

} // namespace GameCore::Diplomacy::Deal::Item

namespace Simulation::Deals {

namespace {
bool OccupiedCity(const GameCore::Diplomacy::Deal::Item::Instance& term) {
    const auto* city = dynamic_cast<const GameCore::Diplomacy::Deal::Item::Cities*>(&term);
    if (!city) return false;
    const auto* record = city->GetCity();
    return record && term.context.city_trade->world.IsOccupied(*record, true);
}
} // namespace

}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c6d840
bool Agreements::IsAssociatedWith(const Instance& other) const {
    if (other.GetType() == type && other.IsBidirectional() &&
        other.to == from && other.from == to && other.subtype == GetAgreementType()) return true;
    return GetAgreementType() == peace && Simulation::Deals::OccupiedCity(other);
}

// Linux XP2 RVA 0x2c6d900
bool Agreements::ValidateAssociated(Instance& other) const {
    if (other.GetType() != type) return GetAgreementType() == peace && Simulation::Deals::OccupiedCity(other);
    auto& reverse = dynamic_cast<Agreements&>(other);
    reverse.from = to;
    reverse.to = from;
    reverse.parameters.Copy(parameters);
    reverse.SetAgreementType(GetAgreementType());
    if (!parameters.contains(value_key)) reverse.parameters[value_key] = {2, UINT32_MAX};
    reverse.duration = duration;
    reverse.locked = locked;
    return true;
}

// Linux XP2 RVA 0x2c6d460
void Agreements::MakeAssociated(std::vector<std::unique_ptr<Instance>>& out) const {
    if (IsBidirectional()) {
        if (auto reverse = GameCore::Diplomacy::Deal::Manager::CreateDealItem(context, GetType())) {
            reverse->from = to;
            reverse->to = from;
            ValidateAssociated(*reverse);
            out.push_back(std::move(reverse));
        }
    }
    if (GetAgreementType() != peace || !context.city_trade) return;
    auto& world = context.city_trade->world;
    const auto append = [&](Simulation::Deals::Int owner, Simulation::Deals::Int previous) {
        for (Simulation::Deals::Int id : world.cities.grants.game.players.at(owner).city_order) {
            const auto& city = world.cities.players.at(owner).cities.at(id);
            if (!world.IsOccupied(city, true) || Simulation::CityTransfer::GetOwnerBeforeOccupation(city) != previous)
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
Agreements& Agreements::Assign(const Instance& other) {
    if (this != &other && GetType() == other.GetType()) Instance::Assign(other);
    return *this;
}

// Linux XP2 RVA 0x2c6bfd0
const Agreements* Agreements::Find(const GameCore::Diplomacy::Deal::Manager& manager, Simulation::Deals::Int a, Simulation::Deals::Int b, Simulation::Deals::Id action) {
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
    Instance::ReadParameters(in);
    if (GetAgreementType() == research) parameters[value_key] = {2, Simulation::Deals::Id(State().TechIndex(Value()))};
}

// Linux XP2 RVA 0x2c6be80
void Agreements::WriteParameters(std::ostream& out) const {
    if (GetAgreementType() != research) return Instance::WriteParameters(out);
    Agreements copy{context};
    copy.parameters.Copy(parameters);
    copy.parameters[value_key] = {2, State().TechHash(Value())};
    copy.Instance::WriteParameters(out);
}

// Linux XP2 RVA 0x2c6bd80
void Agreements::Read(std::istream& in) {
    Instance::Read(in);
    Simulation::Deals::Int version;
    Simulation::MessageStream::Read(in, version);
    if (version == 1) Simulation::MessageStream::Read(in, subtype);
}

// Linux XP2 RVA 0x2c6bdc0
void Agreements::Write(std::ostream& out) const {
    Instance::Write(out);
    Simulation::MessageStream::Write(out, 2);
}

// Linux XP2 RVA 0x2c6b7c0
Simulation::Deals::Int Agreements::IsValid(const GameCore::Diplomacy::Deal::Instance* proposal, Data::TypedVariantMap* results) const {
    const Simulation::Deals::Int result = Instance::IsValid(proposal, results);
    if (result != 1) return result;
    const Simulation::Deals::Id action = GetAgreementType();
    if (action == research) return State().TechIndex(Value()) == -1 ? 2 : 1;
    if (Simulation::Deals::IsActionTypeAlliance(action)) {
        const Simulation::Deals::Int kind = State().AllianceIndex(Value());
        if (kind == -1) return 2;
        if (State().GetPlayerWithAllianceType(from, kind) != -1 ||
            State().GetPlayerWithAllianceType(to, kind) != -1) return 0;
        return State().relations.HasDeclaredFriendship(from, to);
    }
    if (action == joint_war || action == third_party_war) {
        const Simulation::Deals::Int target = Simulation::Deals::Int(Value());
        if (!context.Valid(target) || !context.Alive(target) || !context.players.at(target).major) return 2;
        if (context.AtWar(from, target) || context.AtWar(to, target) != (action == third_party_war))
            return 0;
        return State().IsDealItemValid(from, *this);
    }
    return result;
}

// Linux XP2 RVA 0x2c6bad0
bool Agreements::IsStillValid() const {
    const Simulation::Deals::Id action = GetAgreementType();
    if (action == research) {
        const auto& game = State().relations;
        const Simulation::Deals::Int tech = State().TechIndex(Value());
        for (Simulation::Deals::Int player : {from, to}) {
            const auto& techs = Simulation::Deals::Research(game, player);
            if (techs.HasBoostBeenTriggered(Simulation::Deals::Graph(game), tech) ||
                techs.HasTech(Simulation::Deals::Graph(game), tech)) return false;
        }
    } else if (action == joint_war || action == third_party_war) {
        const Simulation::Deals::Int target = Simulation::Deals::Int(Value());
        return context.Valid(target) && context.Alive(target) &&
               context.AtWar(from, target) && context.AtWar(to, target);
    }
    return true;
}

// Linux XP2 RVA 0x2c6b380
void Agreements::Enact(Simulation::Deals::Id deal_id) {
    const Simulation::Deals::Id action = GetAgreementType();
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
        const Simulation::Deals::Int tech = State().TechIndex(Value());
        State().relations.SetResearchAgreementTech(from, to, tech, context.turn);
        duration = State().ComputeResearchAgreementTurns(from, to, tech);
        break;
    }
    case joint_war:
    case third_party_war: {
        const Simulation::Deals::Int target = Simulation::Deals::Int(Value());
        if (action == joint_war) {
            State().relations.SetJointWarTarget(from, to, target, context.turn);
            State().relations.SetJointWarTarget(to, from, target, context.turn);
        }
        const auto it = parameters.find(war_type_key);
        const Simulation::Deals::Id war = it != parameters.end() ? it->second.AsUnsigned() :
                       action == joint_war ? 0x1d3fe969 : 0x4396d725;
        State().send_war_action(from, target, war, true);
        if (action == joint_war) State().send_war_action(to, target, war, true);
        break;
    }
    }
    Instance::Enact(deal_id);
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
        State().relations.SetJointWarTarget(from, -1, Simulation::Deals::Int(Value()), context.turn);
        [[fallthrough]];
    case joint_war:
        State().relations.SetJointWarTarget(to, -1, Simulation::Deals::Int(Value()), context.turn);
        break;
    }
}

// Linux XP2 RVA 0x2c6b280
void Agreements::DoTurn(Simulation::Deals::Id) {
    if (IsStillValid()) {
        if (!IsExpired()) return;
        if (GetAgreementType() == research) {
            const auto& game = State().relations;
            const Simulation::Deals::Int tech = State().TechIndex(Value());
            for (Simulation::Deals::Int player : {from, to}) {
                auto& techs = Simulation::Deals::Research(game, player);
                if (!techs.HasBoostBeenTriggered(Simulation::Deals::Graph(game), tech))
                    techs.TriggerBoost(Simulation::Deals::Graph(game), tech, 5, game.sources.at(player).research_effects);
            }
        }
    }
    Revoke();
}

// Linux XP2 RVA 0x2c6b0c0
Agreements::~Agreements() { Revoke(); }

// Linux XP2 RVA 0x2c6c0f0
void Agreements::CreatePossible(const GameCore::Diplomacy::Deal::Manager& manager, const GameCore::Diplomacy::Deal::Instance*, Simulation::Deals::Int from, Simulation::Deals::Int to,
                                 Simulation::Deals::Id subtype, Simulation::Deals::Items& out) {
    auto& c = manager.GetContext();
    if (!c.Alive(from) || !c.Alive(to)) return;
    if (subtype && subtype != research && subtype != alliance &&
        subtype != joint_war && subtype != third_party_war) return;
    if (!c.treaties || !c.treaties->actions) throw std::logic_error("missing agreement actions");
    auto& treaties = *c.treaties;
    const auto& actions = *treaties.actions;
    auto& actor = treaties.relations.player(from);
    const auto candidate = [&](Simulation::Deals::Id kind) {
        auto item = Create(c);
        item->SetPlayers(from, to);
        item->duration = treaties.relations.speed.AdjustForGameSpeed(actions.rules.at(kind).duration,
                                                                    0xafc894aa);
        item->SetAgreementType(kind);
        return item;
    };
    const auto eligible = [&](Agreements& trial, Simulation::Deals::Id value) {
        trial.SetValueType({3, value});
        return treaties.IsDealItemValid(from, trial);
    };

    if (!subtype) {
        for (Simulation::Deals::Id kind : treaties.agreement_actions) {
            if (manager.FindDealItemByType(from, to, type, kind)) continue;
            const auto& rule = actions.rules.at(kind);
            const bool human = actor.manager && !actor.manager->IsAI(from);
            if (!actions.action_valid(from, rule.index, to, human, false, false, nullptr, true)) continue;
            if (kind == alliance) continue;
            if (kind == research || kind == joint_war || kind == third_party_war) {
                Agreements trial{c, from, to, 0, kind};
                bool found = false;
                if (kind == research) {
                    for (Simulation::Deals::Id index = 0; index < treaties.technologies.size(); ++index) {
                        if (eligible(trial, index)) { found = true; break; }
                    }
                } else {
                    for (Simulation::Deals::Int target : actor.alive_majors) {
                        if (target != from && target != to && eligible(trial, Simulation::Deals::Id(target))) {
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
        for (Simulation::Deals::Id index = 0; index < hashes.size(); ++index) {
            if (!eligible(trial, index)) continue;
            auto item = candidate(subtype);
            item->SetValueType({3, hashes[index]});
            out.push_back(std::move(item));
        }
        return;
    }
    for (Simulation::Deals::Int target : actor.alive_majors) {
        if (target == from || target == to) continue;
        trial.SetValueType({3, Simulation::Deals::Id(target)});
        for (Simulation::Deals::Id war : treaties.wars) {
            trial.EditParameters()[war_type_key] = {3, war};
            if (!treaties.IsDealItemValid(from, trial)) continue;
            auto item = candidate(subtype);
            item->SetValueType({3, Simulation::Deals::Id(target)});
            item->EditParameters()[war_type_key] = {3, war};
            out.push_back(std::move(item));
        }
    }
}

// Linux XP2 RVA 0x2c6cf40
void Agreements::SetPossibleTableItems(Simulation::Deals::PossibleTable& row, Simulation::Deals::Int viewer) const {
    Instance::SetPossibleTableItems(row, viewer);
    row.subtype_name = row.action_name(GetSubType());
    row.WriteText("SubTypeName", row.subtype_name);
    const auto value = GetValueType();
    row.SetForType(Simulation::Deals::Id(value.AsInt()));

    char buffer[512]{};
    const auto read = [&](const auto& resolve) -> Simulation::Deals::PossibleTable::Text {
        const char* text = resolve(*this, buffer);
        if (!text || !*text) return std::nullopt;
        return std::string(text);
    };
    row.for_type_name = read(row.value_id);
    row.WriteText("ForTypeName", row.for_type_name);
    row.display_name = read(row.value_name_id);
    row.WriteText("ForTypeDisplayName", row.display_name);
    const auto& values = GetParameters();
    row.parameters.Copy(values);
    row.Write("Parameters", Simulation::Deals::PossibleTable::ParameterTable{values, true});
}

// XP2 pending 0x2c6b260
void Agreements::Destruct() {
    /* XP2 assembly
    0x2c6b260: push   rbx
    0x2c6b261: mov    rbx,rdi
    0x2c6b264: call   1e593f0 <GameCore::Diplomacy::Deal::Item::Agreements::~Agreements()@plt>
    0x2c6b269: mov    rdi,rbx
    0x2c6b26c: pop    rbx
    0x2c6b26d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2c6b260);
}

// XP2 pending 0x2c6b6e0
const char * Agreements::ItemDescription(char * pszBuffer, size_t uiBufferSize) const {
    /* XP2 assembly
    0x2c6b6e0: push   r15
    0x2c6b6e2: push   r14
    0x2c6b6e4: push   rbx
    0x2c6b6e5: mov    r14,rdx
    0x2c6b6e8: mov    r15,rsi
    0x2c6b6eb: mov    rbx,rdi
    0x2c6b6ee: test   r15,r15
    0x2c6b6f1: je     2c6b7ad
    0x2c6b6f7: mov    BYTE PTR [r15],0x0
    0x2c6b6fb: mov    rdi,rbx
    0x2c6b6fe: call   1eecb90 <GameCore::Diplomacy::Deal::Item::Agreements::GetAgreementType() const@plt>
    0x2c6b703: cmp    eax,0x236dda89
    0x2c6b708: jle    2c6b728
    0x2c6b70a: cmp    eax,0x607fb414
    0x2c6b70f: jg     2c6b746
    0x2c6b711: cmp    eax,0x236dda8a
    0x2c6b716: je     2c6b777
    0x2c6b718: cmp    eax,0x580f9d64
    0x2c6b71d: jne    2c6b79b
    0x2c6b71f: lea    rdx,[rip+0x2cc7cc]        # 2f37ef2 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x352>
    0x2c6b726: jmp    2c6b7a2
    0x2c6b728: cmp    eax,0xb4f62da2
    0x2c6b72d: je     2c6b780
    0x2c6b72f: cmp    eax,0xf18dfd9a
    0x2c6b734: je     2c6b789
    0x2c6b736: cmp    eax,0x209afa81
    0x2c6b73b: jne    2c6b79b
    0x2c6b73d: lea    rdx,[rip+0x2eeb49]        # 2f5a28d <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x7fd>
    0x2c6b744: jmp    2c6b7a2
    0x2c6b746: cmp    eax,0x607fb415
    0x2c6b74b: je     2c6b792
    0x2c6b74d: cmp    eax,0x6932036b
    0x2c6b752: jne    2c6b79b
    0x2c6b754: mov    rax,QWORD PTR [rbx]
    0x2c6b757: mov    rdi,rbx
    0x2c6b75a: call   QWORD PTR [rax+0x58]
    0x2c6b75d: mov    rdi,rax
    0x2c6b760: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2c6b765: mov    edi,eax
    0x2c6b767: call   1f6cb00 <GameCore::Types::GetDisplayName(GameCore::AllianceTypes)@plt>
    0x2c6b76c: mov    rdi,r15
    0x2c6b76f: mov    rsi,r14
    0x2c6b772: mov    rdx,rax
    0x2c6b775: jmp    2c6b7a8
    0x2c6b777: lea    rdx,[rip+0x2cccda]        # 2f38458 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x8b8>
    0x2c6b77e: jmp    2c6b7a2
    0x2c6b780: lea    rdx,[rip+0x309e19]        # 2f755a0 <Serialization::CurrentVersion+0xd8>
    0x2c6b787: jmp    2c6b7a2
    0x2c6b789: lea    rdx,[rip+0x309e03]        # 2f75593 <Serialization::CurrentVersion+0xcb>
    0x2c6b790: jmp    2c6b7a2
    0x2c6b792: lea    rdx,[rip+0x2cc77c]        # 2f37f15 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x375>
    0x2c6b799: jmp    2c6b7a2
    0x2c6b79b: lea    rdx,[rip+0x309e0e]        # 2f755b0 <Serialization::CurrentVersion+0xe8>
    0x2c6b7a2: mov    rdi,r15
    0x2c6b7a5: mov    rsi,r14
    0x2c6b7a8: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c6b7ad: mov    rax,r15
    0x2c6b7b0: pop    rbx
    0x2c6b7b1: pop    r14
    0x2c6b7b3: pop    r15
    0x2c6b7b5: ret
    */
    ::xp2::unimplemented(0x2c6b6e0);
}

// XP2 pending 0x2c6d1b0
const char * Agreements::GetSubTypeID(char * pszBuffer, size_t uiBufferSize) const {
    /* XP2 assembly
    0x2c6d1b0: push   r14
    0x2c6d1b2: push   rbx
    0x2c6d1b3: push   rax
    0x2c6d1b4: mov    r14,rdx
    0x2c6d1b7: mov    rbx,rsi
    0x2c6d1ba: test   rbx,rbx
    0x2c6d1bd: je     2c6d1e1
    0x2c6d1bf: mov    BYTE PTR [rbx],0x0
    0x2c6d1c2: call   1eecb90 <GameCore::Diplomacy::Deal::Item::Agreements::GetAgreementType() const@plt>
    0x2c6d1c7: mov    edi,eax
    0x2c6d1c9: call   1f4c7e0 <GameCore::Types::GetName(GameCore::AI::DiplomaticActions)@plt>
    0x2c6d1ce: test   rax,rax
    0x2c6d1d1: je     2c6d1e1
    0x2c6d1d3: mov    rdi,rbx
    0x2c6d1d6: mov    rsi,r14
    0x2c6d1d9: mov    rdx,rax
    0x2c6d1dc: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c6d1e1: mov    rax,rbx
    0x2c6d1e4: add    rsp,0x8
    0x2c6d1e8: pop    rbx
    0x2c6d1e9: pop    r14
    0x2c6d1eb: ret
    */
    ::xp2::unimplemented(0x2c6d1b0);
}

// XP2 pending 0x2c6d1f0
const char * Agreements::GetSubTypeNameID(char * pszBuffer, size_t uiBufferSize) const {
    /* XP2 assembly
    0x2c6d1f0: push   r14
    0x2c6d1f2: push   rbx
    0x2c6d1f3: push   rax
    0x2c6d1f4: mov    r14,rdx
    0x2c6d1f7: mov    rbx,rsi
    0x2c6d1fa: test   rbx,rbx
    0x2c6d1fd: je     2c6d221
    0x2c6d1ff: mov    BYTE PTR [rbx],0x0
    0x2c6d202: call   1eecb90 <GameCore::Diplomacy::Deal::Item::Agreements::GetAgreementType() const@plt>
    0x2c6d207: mov    edi,eax
    0x2c6d209: call   1f91f90 <GameCore::Types::GetDisplayName(GameCore::AI::DiplomaticActions)@plt>
    0x2c6d20e: test   rax,rax
    0x2c6d211: je     2c6d221
    0x2c6d213: mov    rdi,rbx
    0x2c6d216: mov    rsi,r14
    0x2c6d219: mov    rdx,rax
    0x2c6d21c: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c6d221: mov    rax,rbx
    0x2c6d224: add    rsp,0x8
    0x2c6d228: pop    rbx
    0x2c6d229: pop    r14
    0x2c6d22b: ret
    */
    ::xp2::unimplemented(0x2c6d1f0);
}

// XP2 pending 0x2c6d230
const char * Agreements::GetValueTypeID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c6d230: push   r15
    0x2c6d232: push   r14
    0x2c6d234: push   rbx
    0x2c6d235: mov    r14,rdx
    0x2c6d238: mov    r15,rsi
    0x2c6d23b: mov    rbx,rdi
    0x2c6d23e: test   r15,r15
    0x2c6d241: je     2c6d2bb
    0x2c6d243: mov    BYTE PTR [r15],0x0
    0x2c6d247: mov    rdi,rbx
    0x2c6d24a: call   1eecb90 <GameCore::Diplomacy::Deal::Item::Agreements::GetAgreementType() const@plt>
    0x2c6d24f: cmp    eax,0x607fb415
    0x2c6d254: jne    2c6d281
    0x2c6d256: mov    rax,QWORD PTR [rbx]
    0x2c6d259: mov    rdi,rbx
    0x2c6d25c: call   QWORD PTR [rax+0x58]
    0x2c6d25f: mov    rdi,rax
    0x2c6d262: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2c6d267: mov    edi,eax
    0x2c6d269: call   1e08c50 <GameCore::Types::GetName(GameCore::TechTypes)@plt>
    0x2c6d26e: test   rax,rax
    0x2c6d271: je     2c6d281
    0x2c6d273: mov    rdi,r15
    0x2c6d276: mov    rsi,r14
    0x2c6d279: mov    rdx,rax
    0x2c6d27c: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c6d281: mov    rdi,rbx
    0x2c6d284: call   1eecb90 <GameCore::Diplomacy::Deal::Item::Agreements::GetAgreementType() const@plt>
    0x2c6d289: cmp    eax,0x6932036b
    0x2c6d28e: jne    2c6d2bb
    0x2c6d290: mov    rax,QWORD PTR [rbx]
    0x2c6d293: mov    rdi,rbx
    0x2c6d296: call   QWORD PTR [rax+0x58]
    0x2c6d299: mov    rdi,rax
    0x2c6d29c: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2c6d2a1: mov    edi,eax
    0x2c6d2a3: call   1f5e420 <GameCore::Types::GetName(GameCore::AllianceTypes)@plt>
    0x2c6d2a8: test   rax,rax
    0x2c6d2ab: je     2c6d2bb
    0x2c6d2ad: mov    rdi,r15
    0x2c6d2b0: mov    rsi,r14
    0x2c6d2b3: mov    rdx,rax
    0x2c6d2b6: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c6d2bb: mov    rax,r15
    0x2c6d2be: pop    rbx
    0x2c6d2bf: pop    r14
    0x2c6d2c1: pop    r15
    0x2c6d2c3: ret
    */
    ::xp2::unimplemented(0x2c6d230);
}

// XP2 pending 0x2c6d2d0
const char * Agreements::GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c6d2d0: push   r15
    0x2c6d2d2: push   r14
    0x2c6d2d4: push   rbx
    0x2c6d2d5: mov    r14,rdx
    0x2c6d2d8: mov    r15,rsi
    0x2c6d2db: mov    rbx,rdi
    0x2c6d2de: test   r15,r15
    0x2c6d2e1: je     2c6d3e3
    0x2c6d2e7: mov    BYTE PTR [r15],0x0
    0x2c6d2eb: mov    rdi,rbx
    0x2c6d2ee: call   1eecb90 <GameCore::Diplomacy::Deal::Item::Agreements::GetAgreementType() const@plt>
    0x2c6d2f3: cmp    eax,0x607fb415
    0x2c6d2f8: jne    2c6d320
    0x2c6d2fa: mov    rax,QWORD PTR [rbx]
    0x2c6d2fd: mov    rdi,rbx
    0x2c6d300: call   QWORD PTR [rax+0x58]
    0x2c6d303: mov    rdi,rax
    0x2c6d306: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2c6d30b: mov    edi,eax
    0x2c6d30d: call   1ecfdd0 <GameCore::Types::GetDisplayName(GameCore::TechTypes)@plt>
    0x2c6d312: test   rax,rax
    0x2c6d315: jne    2c6d3d5
    0x2c6d31b: jmp    2c6d3e3
    0x2c6d320: mov    rdi,rbx
    0x2c6d323: call   1eecb90 <GameCore::Diplomacy::Deal::Item::Agreements::GetAgreementType() const@plt>
    0x2c6d328: cmp    eax,0x236dda8a
    0x2c6d32d: je     2c6d33e
    0x2c6d32f: mov    rdi,rbx
    0x2c6d332: call   1eecb90 <GameCore::Diplomacy::Deal::Item::Agreements::GetAgreementType() const@plt>
    0x2c6d337: cmp    eax,0xb4f62da2
    0x2c6d33c: jne    2c6d3a9
    0x2c6d33e: mov    rax,QWORD PTR [rbx]
    0x2c6d341: mov    rdi,rbx
    0x2c6d344: call   QWORD PTR [rax+0x58]
    0x2c6d347: mov    rdi,rax
    0x2c6d34a: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2c6d34f: mov    ebx,eax
    0x2c6d351: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2c6d356: mov    rdi,rax
    0x2c6d359: mov    esi,ebx
    0x2c6d35b: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2c6d360: test   al,al
    0x2c6d362: je     2c6d3e3
    0x2c6d364: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2c6d369: mov    rdi,rax
    0x2c6d36c: mov    esi,ebx
    0x2c6d36e: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2c6d373: mov    rbx,rax
    0x2c6d376: mov    rdi,rbx
    0x2c6d379: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x2c6d37e: mov    rdi,rax
    0x2c6d381: call   1fb9510 <GameCore::Configuration::Player::Instance::GetPlayerName() const@plt>
    0x2c6d386: test   rax,rax
    0x2c6d389: jne    2c6d3d5
    0x2c6d38b: mov    rdi,rbx
    0x2c6d38e: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x2c6d393: mov    rdi,rax
    0x2c6d396: call   1fb8a60 <GameCore::Configuration::Player::Instance::GetLeaderTypeID() const@plt>
    0x2c6d39b: mov    edi,eax
    0x2c6d39d: call   1f6e1b0 <GameCore::Types::GetName(GameCore::LeaderTypes)@plt>
    0x2c6d3a2: test   rax,rax
    0x2c6d3a5: jne    2c6d3d5
    0x2c6d3a7: jmp    2c6d3e3
    0x2c6d3a9: mov    rdi,rbx
    0x2c6d3ac: call   1eecb90 <GameCore::Diplomacy::Deal::Item::Agreements::GetAgreementType() const@plt>
    0x2c6d3b1: cmp    eax,0x6932036b
    0x2c6d3b6: jne    2c6d3e3
    0x2c6d3b8: mov    rax,QWORD PTR [rbx]
    0x2c6d3bb: mov    rdi,rbx
    0x2c6d3be: call   QWORD PTR [rax+0x58]
    0x2c6d3c1: mov    rdi,rax
    0x2c6d3c4: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2c6d3c9: mov    edi,eax
    0x2c6d3cb: call   1f6cb00 <GameCore::Types::GetDisplayName(GameCore::AllianceTypes)@plt>
    0x2c6d3d0: test   rax,rax
    0x2c6d3d3: je     2c6d3e3
    0x2c6d3d5: mov    rdi,r15
    0x2c6d3d8: mov    rsi,r14
    0x2c6d3db: mov    rdx,rax
    0x2c6d3de: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c6d3e3: mov    rax,r15
    0x2c6d3e6: pop    rbx
    0x2c6d3e7: pop    r14
    0x2c6d3e9: pop    r15
    0x2c6d3eb: ret
    */
    ::xp2::unimplemented(0x2c6d2d0);
}

} // namespace GameCore::Diplomacy::Deal::Item
