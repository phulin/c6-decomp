#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"

#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::Diplomacy {
namespace {

struct Declaration {
    Id war, action, statement, joint_statement;
};

// Only the ordinary statement column selects a cause in DeclareWar::Process.
// Joint notices take that function's default surprise-war branch.
constexpr Declaration declarations[] = {
    {War::surprise,     0x1b4d9d8f, 0xeabd49ad, 0xeabd49ad},
    {War::formal,       0x1379da9e, 0x91baad6d, 0x42922e43},
    {War::holy,         0x254de4ea, 0xc7cc3e5a, 0x64022fc2},
    {War::reconquest,   0xb79338fa, 0x919f99e7, 0x7086c9f7},
    {War::liberation,   0x3d16f838, 0x1b1a5925, 0xfa030935},
    {War::protectorate, 0x49ec28f1, 0x1751f19f, 0x36f85323},
    {War::colonial,     0x79083542, 0x88f8e160, 0xf74ee9fe},
    {War::territorial,  0x8ae1da02, 0xe9c1ba7a, 0xf497b34e},
    {War::golden,       0x15b9a4db, 0x33b505c6, 0xd2ac55d6},
    {War::emergency,    UINT32_MAX, 0xe23efec9, 0xe23efec9},
    {War::retribution,  0x01d50f1c, 0x05a47df8, 0x750c7f21},
    {War::ideological,  0x64219cd1, 0x0701fca9, 0x1a57f59d},
};

Id diplomatic_action(Id type) {
    if (type == War::joint) type = War::formal;
    for (const auto& entry : declarations)
        if (entry.war == type) return entry.action;
    return UINT32_MAX;
}

const WarRule* definition(Id action, const WarContext& world) {
    if (action == UINT32_MAX) return nullptr;
    const auto it = world.rules.find(action);
    return it != world.rules.end() ? &it->second : nullptr;
}

Int suzerain(const WarContext& world, Int id) {
    return world.envoys ? world.envoys->GetSuzerain(id) : world.game.players.at(id).suzerain;
}

void expel_governors(GameCore::Player::Governors* manager, Int owner, Int target) {
    if (!manager) return;
    for (const auto& site : manager->cities) {
        if (site.identity.owner != target) continue;
        auto it = std::ranges::find_if(manager->instances, [&](const auto& entry) {
            return entry.second.assigned == site.key();
        });
        if (it != manager->instances.end() && it->second.owner == owner)
            manager->UnassignGovernor(it->second, false, true);
    }
}

} // namespace

Id DeclarationForAction(Id action) {
    if (action == 0x82c56017) return War::surprise;
    for (const auto& entry : declarations)
        if (entry.action == action && action != UINT32_MAX) return entry.war;
    return War::peace;
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2aa3bf0
void Diplomacy::UpdateAvailableCasusBelli(const Simulation::Diplomacy::WarContext& world) {
    // Notification order differs from the nine bytes in the per-player cache.
    struct Cause { Simulation::Diplomacy::Id type; unsigned slot; };
    constexpr Cause causes[] = {
        {Simulation::Diplomacy::War::colonial, 4}, {Simulation::Diplomacy::War::holy, 0}, {Simulation::Diplomacy::War::liberation, 2}, {Simulation::Diplomacy::War::protectorate, 3},
        {Simulation::Diplomacy::War::reconquest, 1}, {Simulation::Diplomacy::War::territorial, 5}, {Simulation::Diplomacy::War::golden, 6},
        {Simulation::Diplomacy::War::retribution, 7}, {Simulation::Diplomacy::War::ideological, 8}
    };
    for (Simulation::Diplomacy::Int other : alive_majors) {
        if (!HasMet(other, world.treaties().relations)) continue;
        for (const auto& [type, slot] : causes) {
            const auto* rule = Simulation::Diplomacy::definition(Simulation::Diplomacy::diplomatic_action(type), world);
            const bool valid = world.action_valid(player, rule ? rule->index : -1, other,
                                                  false, false, false, nullptr, true);
            auto& previous = available_casus_belli.at(other)[slot];
            if (valid && (type == Simulation::Diplomacy::War::reconquest || !world.game.AtWar(player, other)) &&
                !previous && world.casus_notice)
                world.casus_notice(0xa31e220b, player, other, type);
            previous = valid;
        }
    }
}

} // namespace GameCore::Player

namespace Simulation::Diplomacy {

Deals::Treaties& WarContext::treaties() const {
    if (!game.treaties) throw std::logic_error("missing treaties for war declaration");
    return *game.treaties;
}

void WarContext::Bind(GameCore::Diplomacy::Manager& sessions) {
    auto& terms = treaties();
    sessions.wars = this;
    terms.actions = this;
    terms.send_war_action = [&sessions](Int from, Int to, Id type, bool joint) {
        sessions.SendAction(GameCore::Diplomacy::Action::SetWarState::Create(from, to, type, joint));
    };
    if (envoys) {
        envoys->deals = &game;
        envoys->make_peace = [this](Int from, Int to, bool ignore_duration) {
            treaties().MakePeaceWith(game, from, to, ignore_duration);
        };
        envoys->declare_war = [this](Int from, Int to, Id type, bool force, bool skip, bool joint) {
            treaties().relations.player(from).DeclareWarOn(to, type, force, skip, joint, *this);
        };
        terms.can_receive_influence = [this](Int target) {
            return Influence::CanReceiveInfluence(envoys->Target(target, target).player);
        };
        terms.unblock_influence = [this](Int target, Int sender) {
            envoys->UnblockInfluenceFrom(target, sender);
        };
    }
    if (contacts) terms.meet = [this](Int a, Int b) { contacts->Meet(a, b, nullptr, {}); };
}

}

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x2919090
Instance DeclareWar::Create(Simulation::Diplomacy::Id type) {
    return {-1, -1, type, UINT32_MAX};
}

// Linux XP2 RVA 0x2919100
Instance DeclareWar::Create(Simulation::Diplomacy::Id type, Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to) {
    auto statement = Create(type);
    statement.SetFromPlayer(from);
    statement.SetToPlayer(to);
    return statement;
}

// Linux XP2 RVA 0x2919130
void DeclareWar::Register(Simulation::Diplomacy::StatementRegistry& registry) {
    for (const auto& row : Simulation::Diplomacy::declarations) Simulation::Diplomacy::RegisterStatement(registry, row.statement, &Create);
    for (const auto& row : Simulation::Diplomacy::declarations)
        if (row.statement != row.joint_statement) Simulation::Diplomacy::RegisterStatement(registry, row.joint_statement, &Create);
}

bool DeclareWar::Registered(Simulation::Diplomacy::Id type) {
    return std::ranges::any_of(Simulation::Diplomacy::declarations, [type](const auto& row) {
        return row.statement == type || row.joint_statement == type;
    });
}

// Linux XP2 RVA 0x2919060
Simulation::Diplomacy::Id DeclareWar::GetActionType() { return GameCore::Diplomacy::Action::SetWarState::type; }

// Linux XP2 RVA 0x2919070
bool DeclareWar::ActionRequiresResponse() { return false; }

// Linux XP2 RVA 0x2919080
bool DeclareWar::IsValid() { return true; }

// Linux XP2 RVA 0x2918ea0
void DeclareWar::Process(const Instance& s, const GameCore::Diplomacy::Session::Instance* owner, GameCore::Diplomacy::Manager& sessions, const Simulation::Diplomacy::WarContext& world) {
    if (s.GetResponseType() == Simulation::Diplomacy::initial) {
        Simulation::Diplomacy::Id type = Simulation::Diplomacy::War::surprise;
        for (const auto& row : Simulation::Diplomacy::declarations)
            if (row.statement == s.type) type = row.war;
        if (s.GetInitiator() == sessions.local_player)
            sessions.SendAction(GameCore::Diplomacy::Action::SetWarState::Create(s.from, s.to, type, false), 1);
        if (sessions.IsAI(s.to)) {
            sessions.AddStatement(s.session, s.MakeResponse(0, 0xb6fa1284));
            return;
        }
    }
    Simulation::Diplomacy::ProcessBase(s, owner, sessions, world.report_statement);
}

// Linux XP2 RVA 0x291b900
ProposeAction::ProposeAction(Simulation::Diplomacy::Id id) : Instance{-1, -1, id, UINT32_MAX} {}

// Linux XP2 RVA 0x291b930
ProposeAction::ProposeAction(Simulation::Diplomacy::Id id, Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient) : Instance{-1, -1, id, UINT32_MAX} {
    SetFromPlayer(sender);
    SetToPlayer(recipient);
    SetInitiator(sender);
}

// Linux XP2 RVA 0x291bc20
Simulation::Diplomacy::Id ProposeAction::GetActionType(const Instance& s) {
    return s.proposed_action ? s.proposed_action->type : UINT32_MAX;
}

// Linux XP2 RVA 0x291bc40
bool ProposeAction::ActionRequiresResponse(const Instance& s) {
    return s.GetResponseType() == Simulation::Diplomacy::initial;
}

// Linux XP2 RVA 0x291bc50
bool ProposeAction::IsValid(const Instance& s, const GameCore::Diplomacy::Manager& game) {
    if (!s.proposed_action) return true;
    if (s.proposed_action->type == GameCore::Diplomacy::Action::SetWarState::type) return GameCore::Diplomacy::Action::SetWarState::IsValid();
    if (game.proposals) {
        auto& p = *game.proposals;
        const auto& action = *s.proposed_action;
        switch (action.type) {
        case GameCore::Diplomacy::Action::SetFriend::action_type: return p.ValidFriend(action);
        case GameCore::Diplomacy::Action::SetDelegation::action_type: return p.ValidDelegation(action);
        case GameCore::Diplomacy::Action::SetEmbassy::action_type: return p.ValidEmbassy();
        case GameCore::Diplomacy::Action::SetAllied::action_type: return p.ValidAllied();
        case GameCore::Diplomacy::Action::SetOpenBorders::action_type: return p.ValidOpenBorders(action);
        case GameCore::Diplomacy::Action::RenewAlliance::action_type: return p.ValidRenewal(action);
        }
    }
    return !game.valid || game.valid(s);
}

// Linux XP2 RVA 0x291b9d0
void ProposeAction::Process(Instance& s, const GameCore::Diplomacy::Session::Instance* owner, GameCore::Diplomacy::Manager& game, const Simulation::Diplomacy::WarContext& world) {
    constexpr Simulation::Diplomacy::Id negative = 0x164480cd, alternate_negative = 0x8fb405fd;
    const Simulation::Diplomacy::Id reply = s.GetResponseType();
    if (reply == Simulation::Diplomacy::initial) {
        if (!game.IsAI(s.to)) return Simulation::Diplomacy::ProcessBase(s, owner, game, world.report_statement);
        const auto& decide = s.type != MakePeace::statement_type && game.proposals
                           ? game.proposals->response : world.peace_response;
        if (!decide) throw std::logic_error("missing external proposal response");
        const Simulation::Diplomacy::Int result = decide(s.proposed_action.value(), s.from);
        if (result == 1) {
            game.SendAction(s.proposed_action, 1);
            s.proposed_action.reset();
            game.AddStatement(s.session, s.MakeResponse(Simulation::Diplomacy::positive, 0x988a4fb4));
        } else {
            game.AddStatement(s.session, s.MakeResponse(negative, 0x6dce22fe));
        }
        return;
    }
    if (game.IsAI(s.from)) return Simulation::Diplomacy::ProcessBase(s, owner, game, world.report_statement);
    if (s.from == s.GetInitiator()) {
        game.CloseSession(s.session);
        return;
    }
    const auto send = [&] {
        game.SendActionFrom(s.from, s.proposed_action.value(), 1);
        s.proposed_action.reset();
    };
    if (reply == Simulation::Diplomacy::positive) {
        if (s.from == game.local_player) send();
        if (s.GetInitiatorType(game) == 0x58446a70)
            game.AddStatement(s.session, s.MakeResponse(Simulation::Diplomacy::positive, 0xc20ef7ff));
        else game.CloseSession(s.session);
    } else if (reply == negative || reply == alternate_negative) {
        if (s.GetInitiatorType(game) == 0x58446a70) {
            // XP2 sends the primary action even here, after the acknowledgement.
            game.AddStatement(s.session, s.MakeResponse(reply, 0x374a9ab5));
            send();
        } else game.CloseSession(s.session);
    } else Simulation::Diplomacy::ProcessBase(s, owner, game, world.report_statement);
}

} // namespace GameCore::Diplomacy::Statement

namespace Simulation::Diplomacy {

namespace {
GameCore::Diplomacy::Action::Instance peace_action(const GameCore::Diplomacy::Statement::Instance& s) {
    const Int sender = s.GetInitiator();
    return GameCore::Diplomacy::Action::SetWarState::Create(sender, s.GetOtherPlayer(sender), War::peace, false);
}
} // namespace

}

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291b480
MakePeace::MakePeace(Simulation::Diplomacy::Id id) : ProposeAction(id) {}

// Linux XP2 RVA 0x291b4a0
MakePeace::MakePeace(Simulation::Diplomacy::Id id, Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient) : ProposeAction(id, sender, recipient) {
    proposed_action = Simulation::Diplomacy::peace_action(*this);
}

// Linux XP2 RVA 0x291b530
void MakePeace::FromVariants(Instance& s, const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id> wars) {
    ProposeAction::FromVariants(s, fields, wars);
    if (!s.proposed_action) s.proposed_action = Simulation::Diplomacy::peace_action(s);
}

// Linux XP2 RVA 0x291b580
Instance MakePeace::Create(Simulation::Diplomacy::Id id) { return MakePeace{id}; }

// Linux XP2 RVA 0x291b5f0
Instance MakePeace::Create(Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient) {
    return MakePeace{statement_type, sender, recipient};
}

// Linux XP2 RVA 0x291b680
MakePeace::Registration MakePeace::Register() {
    return {statement_type, static_cast<Instance (*)(Simulation::Diplomacy::Id)>(&MakePeace::Create)};
}

} // namespace GameCore::Diplomacy::Statement

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x2910aa0
Instance SetWarState::Create(Simulation::Diplomacy::Id type) { return {-1, -1, type}; }

// Linux XP2 RVA 0x2910b10
Instance SetWarState::Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, Simulation::Diplomacy::Id war, bool joint) {
    Instance action{from, to, type};
    action.parameter = Simulation::Diplomacy::Int(war);
    action.alternate = joint;
    return action;
}

// Linux XP2 RVA 0x29109f0
bool SetWarState::IsValid() { return true; }

// Linux XP2 RVA 0x290e8b0
bool SetWarState::ShowUI(const Instance& action) { return !(action.flags & 1); }

// Linux XP2 RVA 0x2910a00
bool SetWarState::TestProcess(const Instance& action, std::vector<Simulation::Diplomacy::Id>* report_keys) {
    if (!report_keys) return false;
    if (action.parameter != -1) {
        report_keys->push_back(0x9e3cae9f);
        report_keys->push_back(0x90d3d457);
    }
    return true;
}

// Linux XP2 RVA 0x2910680
void SetWarState::Process(const Instance& a, GameCore::Diplomacy::Manager& sessions, Simulation::Diplomacy::WarContext& world) {
    if (a.from == a.to) return;
    auto& terms = world.treaties();
    auto& actor = terms.relations.player(a.from);
    if (a.parameter != -1) {
        const Simulation::Diplomacy::Id type = Simulation::Diplomacy::Id(a.parameter);
        if (!actor.CanDeclareWarOn(a.to, type, a.alternate, a.alternate, -1, world)) return;
        actor.DeclareWarOn(a.to, type, a.alternate, false, a.alternate, world);
        if (!sessions.players.at(a.to).ai && ShowUI(a)) {
            Simulation::Diplomacy::Id statement = 0x91baad6d;
            for (const auto& row : Simulation::Diplomacy::declarations)
                if (row.war == type) statement = a.alternate ? row.joint_statement : row.statement;
            sessions.RequestSession(GameCore::Diplomacy::Statement::DeclareWar::Create(statement, a.from, a.to));
        }
        return;
    }
    const bool human = !sessions.players.at(a.to).ai;
    if (human && ShowUI(a)) {
        sessions.RequestSession(GameCore::Diplomacy::Statement::MakePeace::Create(a.from, a.to));
        return;
    }
    Simulation::Diplomacy::Int result = 1;
    if (!human) {
        if (!world.peace_response) throw std::logic_error("missing external peace response");
        result = world.peace_response(a, a.from);
    }
    if (result == 1 && terms.CanMakePeaceWith(world.game, a.from, a.to, false))
        terms.MakePeaceWith(world.game, a.from, a.to, false);
    if (sessions.IsAI(a.from) && world.peace_result) world.peace_result(a, a.to, result);
}

} // namespace GameCore::Diplomacy::Action

namespace Simulation::Diplomacy {

void WarContext::BindCombat(CityRangeAttack::Manager& combat) const {
    combat.weariness = [this](Int actor, Int other) {
        auto& relations = treaties().relations;
        auto& owner = relations.player(actor);
        const Id type = relations.GetWarType(actor, other);
        return CityRangeAttack::Weariness{owner, owner.ComputeDOWWarmongerPoints(other, type, *this),
            owner.GetOverallWarWearinessMultiplier(), owner.GetEnemyWarWearinessMultiplier(),
            owner.GetDomesticWarWearinessMultiplier()};
    };
    combat.joint_war = [this](Int actor) {
        const auto& owner = treaties().relations.player(actor);
        return CityRangeAttack::JointWar{owner.GetJointWarPlunderMultiplier(), owner.GetJointWarExperienceRange()};
    };
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2aad2d0
std::vector<Simulation::Diplomacy::Int> Diplomacy::GetJointWarPlunderPartners(Simulation::Diplomacy::Int enemy, Simulation::Diplomacy::Int& plunder,
                                                            const Simulation::CityRangeAttack::Manager& combat) const {
    Simulation::Diplomacy::Int range = 0;
    return combat.GetJointWarPartners(enemy, plunder, range);
}

// Linux XP2 RVA 0x2aac690
Simulation::Diplomacy::Int Diplomacy::ComputeDOWWarmongerPoints(Simulation::Diplomacy::Int, Simulation::Diplomacy::Id type, const Simulation::Diplomacy::WarContext& world) const {
    const Simulation::Diplomacy::Id action = type == Simulation::Diplomacy::War::joint ? GameCore::Diplomacy::Deal::Item::Agreements::joint_war : Simulation::Diplomacy::diplomatic_action(type);
    const auto* rule = Simulation::Diplomacy::definition(action, world);
    return std::min(rule ? rule->warmonger_percent : 0, GetMaxWarmongerPercent());
}

// Linux XP2 RVA 0x2aae920
Simulation::Diplomacy::Int Diplomacy::AdjustAnyWarmongerByFriendship(Simulation::Diplomacy::Int amount, Simulation::Diplomacy::Int other, const Simulation::Diplomacy::WarContext& world) const {
    const auto& relations = world.treaties().relations;
    Simulation::Diplomacy::Int reduction = 0;
    if (world.game.Valid(other) && world.game.Alive(other) && relations.IsAtWar(player, other))
        reduction = world.reduction_at_war;
    else if (HasDenounced(other) || HasBeenDenouncedBy(other, relations))
        reduction = world.reduction_denounced;
    const Simulation::Diplomacy::Int product = Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(amount) * Simulation::Diplomacy::Id(reduction));
    return Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(amount) - Simulation::Diplomacy::Id(product / 100));
}

// Linux XP2 RVA 0x2aa7950
bool Diplomacy::IsDiplomaticActionValidIgnoringNotifications(Simulation::Diplomacy::Int action, Simulation::Diplomacy::Int target, bool,
        bool second, bool third, Simulation::Diplomacy::Fields* reasons, const Simulation::Diplomacy::WarContext& world) const {
    return world.action_valid(player, action, target, false, second, third, reasons, false);
}

} // namespace GameCore::Player

namespace Simulation::Diplomacy {

namespace {
bool living_major(const Deals::Context& game, Int id) {
    return game.Valid(id) && game.players.at(id).major && game.Alive(id);
}

std::optional<Int> war_action_index(Id type, const WarContext& world) {
    if (type == War::surprise || type == War::joint) return {};
    const Id action = diplomatic_action(type);
    if (action == UINT32_MAX) return {};
    const auto* rule = definition(action, world);
    return rule ? rule->index : -1;
}
} // namespace

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2aa99f0
bool Diplomacy::IsJointWarTypeAllowed(Simulation::Diplomacy::Id type, Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int target, const Simulation::Diplomacy::WarContext& world) const {
    if (!Simulation::Diplomacy::living_major(world.game, other) || !Simulation::Diplomacy::living_major(world.game, target)) return false;
    const auto action = Simulation::Diplomacy::war_action_index(type, world);
    if (!action) return false;
    if (IsDiplomaticActionValidIgnoringNotifications(*action, target, false, false, false, nullptr, world))
        return true;
    const auto& partner = world.treaties().relations.player(other);
    return partner.IsDiplomaticActionValidIgnoringNotifications(*action, target, false, false, false, nullptr, world);
}

// Linux XP2 RVA 0x2aa9bb0
bool Diplomacy::IsThirdPartyWarTypeAllowed(Simulation::Diplomacy::Id type, Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int target, const Simulation::Diplomacy::WarContext& world) const {
    if (!Simulation::Diplomacy::living_major(world.game, other) || !Simulation::Diplomacy::living_major(world.game, target) || type == Simulation::Diplomacy::War::surprise)
        return false;
    if (Simulation::Diplomacy::Id(world.treaties().relations.GetWarType(other, target)) == type) return true;
    const auto action = Simulation::Diplomacy::war_action_index(type, world);
    if (!action) return false;
    const bool formal = type == Simulation::Diplomacy::War::formal;
    return world.action_valid(player, *action, target, false, formal, formal, nullptr, false);
}

// Linux XP2 RVA 0x2aa6fd0
bool Diplomacy::AreTeamsFriendly(Simulation::Diplomacy::Int other, const Simulation::Diplomacy::WarContext& world) const {
    const auto& game = world.game;
    if (!game.Valid(other)) return false;
    const auto& terms = world.treaties();
    const auto& r = terms.relations;
    const auto friendly = [&](Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b) {
        return r.HasDeclaredFriendship(a, b) || r.IsAllied(a, b) || r.IsPermanentlyAllied(a, b);
    };
    const Simulation::Diplomacy::Int first = game.players.at(player).team, second = game.players.at(other).team;
    if (first == -1 || second == -1) return friendly(player, other);
    for (Simulation::Diplomacy::Int a : terms.alive) {
        if (game.players.at(a).team != first) continue;
        for (Simulation::Diplomacy::Int b : terms.alive)
            if (a != b && game.players.at(b).team == second && friendly(a, b)) return true;
    }
    return false;
}

} // namespace GameCore::Player

namespace Simulation::Diplomacy {

// Linux XP2 RVA 0x2aa7200
bool WarTypeNeedsDenouncement(Id type) {
    switch (type) {
    case War::pact: case War::peace: case War::emergency: case War::joint:
    case War::surprise: case War::suzerain: return false;
    default: return true;
    }
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2aa7240
bool Diplomacy::HasBeenDenouncedBy(Simulation::Diplomacy::Int other, const GameCore::Game::DiplomaticRelations& r) const {
    return r.player(other).HasDenounced(player);
}

// Linux XP2 RVA 0x2aa72b0
bool Diplomacy::HasDefensivePact(Simulation::Diplomacy::Int other, const GameCore::Game::DiplomaticRelations& r) const {
    return r.IsInDefensivePact(player, other);
}

} // namespace GameCore::Player

namespace Simulation::Diplomacy {

// Linux XP2 RVA 0x2aa72f0
bool WarPlayer::GetBannedDiploActions(Id action, const WarContext& world) const {
    const auto* rule = definition(action, world);
    return rule && Id(rule->index) < banned.size() && banned[rule->index] > 0;
}

// Linux XP2 RVA 0x2aa7340
bool WarPlayer::GetBannedDiploActionsSpecificCivilizations(Id action, Int civilization,
                                                           const WarContext& world) const {
    const auto* rule = definition(action, world);
    return rule && civilization != -1 &&
           std::ranges::find(banned_for, std::pair{rule->index, civilization}) != banned_for.end();
}

// Linux XP2 RVA 0x2aa73f0
bool WarPlayer::HasCityConvertedBy(Int other) const { return converted_by.at(other); }

// Linux XP2 RVA 0x2aa7440
bool WarContext::IsOccupyingOriginalFriendCity(Int occupier, Int actor) const {
    const auto& r = treaties().relations;
    const auto* occupation = r.sources.at(occupier).occupation;
    for (Int major : r.player(actor).alive_majors) {
        if (!r.HasDeclaredFriendship(actor, major) && !r.IsAllied(actor, major)) continue;
        if (occupation && occupation->IsOccupyingOriginalCity(major)) return true;
    }
    return false;
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2aa7510
bool Diplomacy::IsWarOnAlliedCityState(Simulation::Diplomacy::Int other, const Simulation::Diplomacy::WarContext& world) const {
    for (Simulation::Diplomacy::Int minor : world.alive_minors)
        if (Simulation::Diplomacy::suzerain(world, minor) == player && world.game.AtWar(other, minor)) return true;
    return false;
}

} // namespace GameCore::Player

namespace Simulation::Diplomacy {

// Linux XP2 RVA 0x2aa75c0
Int WarPlayer::GetEraLeadOver(const WarPlayer& other) const {
    return Int(Id(chronology) - Id(other.chronology));
}

// Linux XP2 RVA 0x2aa7640
bool WarContext::AreAdjacentEmpires(Int actor, Int other) const {
    const auto& sources = treaties().relations.sources;
    const auto* first = sources.at(actor).cities;
    const auto* second = sources.at(other).cities;
    Int count = 0;
    if (first && second) {
        for (const auto& [id, city] : first->cities) {
            Int near = 0;
            for (const auto& [other_id, target] : second->cities) {
                if (!map) throw std::logic_error("missing map for territorial war");
                const Int a = map->GetPlotIndex(city.identity.location);
                const Int b = map->GetPlotIndex(target.identity.location);
                if (map->GetPlotDistance(a, b) <= adjacent_range) ++near;
            }
            if (near) ++count;
        }
    }
    return count >= adjacent_cities;
}

// Linux XP2 RVA 0x2aa77e0
bool WarContext::HasGoldenAgeWithCommemorationType(Int player, Int choice) const {
    return eras && eras->HasGoldenAge(player) && eras->HasActiveCommemoration(player, choice);
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2aa5010
bool Diplomacy::CanDeclareWarOn(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type, bool skip_denouncement, bool skip_cause,
                                      Simulation::Diplomacy::Int delay, const Simulation::Diplomacy::WarContext& world, Simulation::Diplomacy::WarFailure* failure) const {
    const auto& game = world.game;
    if (!game.Valid(other)) return false;
    const auto& target = world.players.at(other);
    if (type == Simulation::Diplomacy::War::suzerain ? target.free_cities : game.Alive(other) && game.AtWar(player, other))
        return false;
    const Simulation::Diplomacy::Int team = game.players.at(player).team;
    const auto& opponent = game.players.at(other);
    if (player == other || (team != -1 && team == opponent.team)) return false;

    const Simulation::Diplomacy::Id action = Simulation::Diplomacy::diplomatic_action(type);
    const auto* rule = Simulation::Diplomacy::definition(action, world);
    if (rule && delay < 0) delay = rule->denouncement_turns;
    using Reason = Simulation::Diplomacy::WarFailure::Reason;
    const auto reject = [&](Reason reason, Simulation::Diplomacy::Int turns = 0, Simulation::Diplomacy::Int remaining = 0) {
        if (failure) *failure = {reason, action, turns, remaining};
        return false;
    };
    if (game.turn < world.earliest_major_turn && opponent.major)
        return reject(Reason::earliest, world.earliest_major_turn);
    if (AreTeamsFriendly(other, world)) return reject(Reason::friendly);

    const auto& r = world.treaties().relations;
    const auto scaled = [&](Simulation::Diplomacy::Int turns) { return r.speed.AdjustForGameSpeed(turns, 0xafc894aa); };
    const Simulation::Diplomacy::Int default_delay = scaled(world.denounce_delay);
    const Simulation::Diplomacy::Int cutoff = Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(game.turn) - Simulation::Diplomacy::Id(delay < 0 ? default_delay : delay));
    if (!skip_denouncement && Simulation::Diplomacy::WarTypeNeedsDenouncement(type) && !HasBeenDenouncedBy(other, r)) {
        if (!HasDenounced(other)) return reject(Reason::denounce);
        if (GetDenouncedTurn(other) > cutoff)
            return reject(Reason::delay, delay, Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(GetDenouncedTurn(other)) - Simulation::Diplomacy::Id(cutoff)));
    }
    if (HasDefensivePact(other, r)) return reject(Reason::pact);
    if (world.minor_action_index < 0 && !opponent.major) return false;
    const auto& actor = world.players.at(player);
    if (actor.GetBannedDiploActions(action, world) ||
        actor.GetBannedDiploActionsSpecificCivilizations(action, target.civilization, world)) return false;

    Simulation::Diplomacy::Int minimum = scaled(world.peace_minimum);
    if (!skip_cause) {
        bool allowed = false;
        switch (type) {
        case Simulation::Diplomacy::War::peace: case Simulation::Diplomacy::War::surprise: case Simulation::Diplomacy::War::formal: case Simulation::Diplomacy::War::joint:
        case Simulation::Diplomacy::War::pact: case Simulation::Diplomacy::War::emergency: allowed = true; break;
        case Simulation::Diplomacy::War::suzerain: {
            const Simulation::Diplomacy::Int leader = Simulation::Diplomacy::suzerain(world, player);
            allowed = leader != -1 && game.Alive(other) && game.AtWar(leader, other);
            minimum = 0;
            break;
        }
        case Simulation::Diplomacy::War::holy: allowed = actor.HasCityConvertedBy(other); break;
        case Simulation::Diplomacy::War::reconquest: {
            const auto* occupation = r.sources.at(other).occupation;
            allowed = occupation && occupation->IsOccupyingOriginalCity(player);
            break;
        }
        case Simulation::Diplomacy::War::liberation: allowed = world.IsOccupyingOriginalFriendCity(other, player); break;
        case Simulation::Diplomacy::War::protectorate: allowed = IsWarOnAlliedCityState(other, world); break;
        case Simulation::Diplomacy::War::colonial: allowed = rule && actor.GetEraLeadOver(target) >= rule->lead; break;
        case Simulation::Diplomacy::War::territorial: allowed = world.AreAdjacentEmpires(player, other); break;
        case Simulation::Diplomacy::War::golden:
            allowed = world.golden_commemoration &&
                      world.HasGoldenAgeWithCommemorationType(player, *world.golden_commemoration);
            break;
        case Simulation::Diplomacy::War::retribution: {
            const Simulation::Diplomacy::Int broken = GetBlackboard().GetBrokenPromiseTurn(other);
            allowed = rule && broken >= 0 && Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(game.turn) - Simulation::Diplomacy::Id(broken)) < scaled(rule->duration);
            break;
        }
        case Simulation::Diplomacy::War::ideological:
            allowed = actor.government != UINT32_MAX && target.government != UINT32_MAX &&
                      actor.government != target.government && world.tier_three.contains(actor.government) &&
                      world.tier_three.contains(target.government);
            break;
        }
        if (!allowed) return reject(Reason::cause);
    }
    const Simulation::Diplomacy::Int changed = GetAtWarChangeTurn(other, r);
    if (changed == -1) return true;
    const Simulation::Diplomacy::Int earliest = Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(changed) + Simulation::Diplomacy::Id(minimum));
    return earliest <= game.turn || reject(Reason::peace, minimum, Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(earliest) - Simulation::Diplomacy::Id(game.turn)));
}

// Linux XP2 RVA 0x2aa4de0
void Diplomacy::DeclareWarOn(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type, bool force, bool skip_denouncement,
                                   bool joint, Simulation::Diplomacy::WarContext& world) {
    if (other == -1) return;
    const auto& players = world.game.players;
    const Simulation::Diplomacy::Int first = players.at(player).team, second = players.at(other).team;
    if (!force && !CanDeclareWarOn(other, type, skip_denouncement, false, -1, world)) return;
    if (first == -1 || second == -1)
        return IndividualDeclareWarOn(other, type, force, joint, world);
    auto& terms = world.treaties();
    for (Simulation::Diplomacy::Int a : terms.alive) {
        if (players.at(a).team != first) continue;
        for (Simulation::Diplomacy::Int b : terms.alive)
            if (a != b && players.at(b).team == second)
                terms.relations.player(a).IndividualDeclareWarOn(b, type, true, joint, world);
    }
}

// Linux XP2 RVA 0x2aa61d0
void Diplomacy::SetHasDelegationAt(Simulation::Diplomacy::Int other, bool value, const Simulation::Diplomacy::WarContext& world) {
    delegation.at(other) = value;
    if (world.delegation) world.delegation(player, other, value);
}

// Linux XP2 RVA 0x2aa6270
void Diplomacy::SetHasEmbassyAt(Simulation::Diplomacy::Int other, bool value, const Simulation::Diplomacy::WarContext& world) {
    embassy.at(other) = value;
    if (value) {
        auto* sight = world.treaties().relations.effects.sight;
        const auto plot = world.players.at(other).capital_plot;
        if (sight && plot) sight->ChangeRadiusVisibilityCount(player, *plot, 1, 0);
    }
    if (world.embassy) world.embassy(player, other, value);
}

// Linux XP2 RVA 0x2aa5c00
void Diplomacy::IndividualDeclareWarOn(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type, bool force, bool joint, Simulation::Diplomacy::WarContext& world) {
    if (!force && !CanDeclareWarOn(other, type, false, false, -1, world)) return;
    auto& terms = world.treaties();
    auto& r = terms.relations;
    auto& target = r.player(other);
    terms.SetAtWar(world.game, player, other, Simulation::Diplomacy::Int(type));
    SetHasDelegationAt(other, false, world);
    target.SetHasDelegationAt(player, false, world);
    SetHasEmbassyAt(other, false, world);
    target.SetHasEmbassyAt(player, false, world);
    if (world.contacts) {
        RecheckVisibilityOn(other, *world.contacts);
        target.RecheckVisibilityOn(player, *world.contacts);
    } else if (r.effects.recheck_visibility) {
        r.effects.recheck_visibility(player, other);
        r.effects.recheck_visibility(other, player);
    }
    Simulation::Diplomacy::expel_governors(world.players.at(player).governors, player, other);
    Simulation::Diplomacy::expel_governors(world.players.at(other).governors, other, player);
    if (terms.can_receive_influence && terms.can_receive_influence(other)) {
        if (world.envoys) world.envoys->BlockInfluenceFrom(other, player);
        else if (world.block_influence) world.block_influence(other, player);
    }
    if (world.declared) world.declared(player, other, type, joint);
    for (Simulation::Diplomacy::Int recipient : terms.alive) {
        if (recipient != player && recipient != other &&
            (!r.HasMet(recipient, player) || !r.HasMet(recipient, other))) continue;
        const bool majors = world.game.players.at(other).major && world.game.players.at(player).major;
        if (world.notify) world.notify(majors ? 0x2e66c50c : 0xb3eff359, recipient, player, other);
    }
    if (r.effects.report) r.effects.report(0x7dddaff1, player, other, 0);
}

} // namespace GameCore::Player

namespace GameCore::Diplomacy::Action {

// XP2 pending 0x29105a0
void SetWarState::Construct(GameCore::Diplomacy::Action::Types::Type eType) {
    /* XP2 assembly
    0x29105a0: push   rbx
    0x29105a1: mov    rbx,rdi
    0x29105a4: call   1f061d0 <GameCore::Diplomacy::Action::Instance::Instance(GameCore::Diplomacy::Action::Types::Type)@plt>
    0x29105a9: mov    rax,QWORD PTR [rip+0x11fd590]        # 3b0db40 <vtable for GameCore::Diplomacy::Action::SetWarState+0x49a10>
    0x29105b0: add    rax,0x10
    0x29105b4: mov    QWORD PTR [rbx],rax
    0x29105b7: mov    DWORD PTR [rbx+0x28],0xffffffff
    0x29105be: mov    BYTE PTR [rbx+0x2c],0x0
    0x29105c2: pop    rbx
    0x29105c3: ret
    */
    ::xp2::unimplemented(0x29105a0);
}

// XP2 pending 0x2910c00
void SetWarState::Destruct() {
    /* XP2 assembly
    0x2910c00: push   rbx
    0x2910c01: mov    rbx,rdi
    0x2910c04: call   1e37bc0 <GameCore::Diplomacy::Action::Instance::~Instance()@plt>
    0x2910c09: mov    rdi,rbx
    0x2910c0c: pop    rbx
    0x2910c0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2910c00);
}

} // namespace GameCore::Diplomacy::Action

namespace GameCore::Diplomacy::Statement {

// XP2 pending 0x2918e80
void DeclareWar::Construct(GameCore::Diplomacy::Statement::Types::Type eType) {
    /* XP2 assembly
    0x2918e80: push   rbx
    0x2918e81: mov    rbx,rdi
    0x2918e84: call   1e7ba50 <GameCore::Diplomacy::Statement::Instance::Instance(GameCore::Diplomacy::Statement::Types::Type)@plt>
    0x2918e89: mov    rax,QWORD PTR [rip+0x1200838]        # 3b196c8 <vtable for GameCore::Diplomacy::Statement::DeclareWar+0x552e8>
    0x2918e90: add    rax,0x10
    0x2918e94: mov    QWORD PTR [rbx],rax
    0x2918e97: pop    rbx
    0x2918e98: ret
    */
    ::xp2::unimplemented(0x2918e80);
}

// XP2 pending 0x2919040
bool DeclareWar::GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const {
    /* XP2 assembly
    0x2919040: mov    r8,rdx
    0x2919043: mov    rcx,rsi
    0x2919046: mov    rdx,QWORD PTR [rdi]
    0x2919049: mov    rax,QWORD PTR [rdx+0x68]
    0x291904d: lea    rsi,[rip+0x664087]        # 2f7d0db <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x186b>
    0x2919054: mov    rdx,rcx
    0x2919057: mov    rcx,r8
    0x291905a: jmp    rax
    */
    ::xp2::unimplemented(0x2919040);
}

// XP2 pending 0x2919260
void DeclareWar::Destruct() {
    /* XP2 assembly
    0x2919260: push   rbx
    0x2919261: mov    rbx,rdi
    0x2919264: call   1facf10 <GameCore::Diplomacy::Statement::Instance::~Instance()@plt>
    0x2919269: mov    rdi,rbx
    0x291926c: pop    rbx
    0x291926d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2919260);
}

// XP2 pending 0x291b510
bool MakePeace::GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const {
    /* XP2 assembly
    0x291b510: mov    r8,rdx
    0x291b513: mov    rcx,rsi
    0x291b516: mov    rdx,QWORD PTR [rdi]
    0x291b519: mov    rax,QWORD PTR [rdx+0x68]
    0x291b51d: lea    rsi,[rip+0x4ecb78]        # 2e0809c <typeinfo name for GameCore::AI::StateVector+0x1ec>
    0x291b524: mov    rdx,rcx
    0x291b527: mov    rcx,r8
    0x291b52a: jmp    rax
    */
    ::xp2::unimplemented(0x291b510);
}

// XP2 pending 0x291b6a0
void MakePeace::Destruct() {
    /* XP2 assembly
    0x291b6a0: push   rbx
    0x291b6a1: mov    rbx,rdi
    0x291b6a4: call   1f25320 <GameCore::Diplomacy::Statement::ProposeAction::~ProposeAction()@plt>
    0x291b6a9: mov    rdi,rbx
    0x291b6ac: pop    rbx
    0x291b6ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x291b6a0);
}

// XP2 pending 0x291b980
// XP2 pending 0x291b9c0
void ProposeAction::Destruct() {
    /* XP2 assembly
    0x291b980: push   rbx
    0x291b981: mov    rbx,rdi
    0x291b984: mov    rax,QWORD PTR [rip+0x11fb735]        # 3b170c0 <vtable for GameCore::Diplomacy::Statement::ProposeAction+0x524b0>
    0x291b98b: add    rax,0x10
    0x291b98f: mov    QWORD PTR [rbx],rax
    0x291b992: mov    rdi,QWORD PTR [rbx+0x38]
    0x291b996: test   rdi,rdi
    0x291b999: je     291b9a1
    0x291b99b: mov    rax,QWORD PTR [rdi]
    0x291b99e: call   QWORD PTR [rax+0x8]
    0x291b9a1: mov    rdi,QWORD PTR [rbx+0x40]
    0x291b9a5: test   rdi,rdi
    0x291b9a8: je     291b9b0
    0x291b9aa: mov    rax,QWORD PTR [rdi]
    0x291b9ad: call   QWORD PTR [rax+0x8]
    0x291b9b0: mov    rdi,rbx
    0x291b9b3: pop    rbx
    0x291b9b4: jmp    1facf10 <GameCore::Diplomacy::Statement::Instance::~Instance()@plt>
    */
    /* XP2 assembly
    0x291b9c0: ud2
    */
    ::xp2::unimplemented(0x291b980);
}

} // namespace GameCore::Diplomacy::Statement
