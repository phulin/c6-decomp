#include "DefinitionContext.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "ResearchFixture.hpp"
#include "GameCore/Diplomacy/Deal/Item/TermSetup.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameCore/Player/Diplomacy/Actions.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "GameCore/Diplomacy/Deal/Item/Terms.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "ConstructionFixture.hpp"
#include "Serialization/MessageStream.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <tuple>

namespace {
using namespace Simulation::Deals;
using Simulation::Diplomacy::RelationSignal;
using A = GameCore::Diplomacy::Deal::Item::Agreements;
constexpr Id tech_hash = 0xa0b1c2d3;
constexpr Id alliance_hash = 0x89abcdef;

void Check(bool test, const char* description) {
    if (!test) throw std::runtime_error(description);
}

struct Game {
    GameCore::Player::Treasury money{0};
    Simulation::TreasuryInputs gold;
    GameCore::Player::Resources stock{Simulation::Economic{100}, {}};
    GameCore::Player::Diplomacy players[4];
    GameCore::Game::DiplomaticRelations relations{4};
    std::array<Int, 4> alive{0, 2, 1, 3};
    std::array<Id, 2> techs{0x12345678, tech_hash}, alliances{alliance_hash, 0x12345678};
    Treaties rules{relations, techs, alliances, alive};
    Context context;
    GameCore::Diplomacy::Deal::Manager manager{context};

    Game() {
        context.turn = 12;
        context.treaties = &rules;
        for (Int id : alive) {
            players[id].player = id;
            players[id].alive_majors.assign(alive.begin(), alive.end());
            relations.players[id] = &players[id];
            context.players.emplace(id, Player{money, gold, stock});
        }
    }
};

void Candidates() {
    using namespace Simulation::Research;
    GameCore::Game::Techs graph;
    Simulation::Test::SetResearchNodes(graph, {{0}, {1}});
    graph.definitions = {{20}, {100}};
    graph.boosts = {{0, 50}, {1, 40}};
    GameCore::Player::Techs left{graph}, right{graph};
    Game g;
    auto& c = g.context;
    auto& r = g.relations;
    r.technologies = &graph;
    r.sources[0].techs = &left;
    r.sources[1].techs = &right;
    r.speed.cost_percent = 150;
    left.acquired[0] = true;
    GameCore::Diplomacy::Manager sessions;
    Simulation::Diplomacy::WarContext actions{c};
    Simulation::Diplomacy::ProposalEffects proposals{actions};
    Simulation::Diplomacy::DiplomaticActions legality{sessions, proposals};
    legality.state = [](Int, Int) { return 0; };
    for (Int actor : g.alive) {
        sessions.players[actor] = {};
        actions.players[actor].banned.resize(10);
        c.players.at(actor).team = actor;
    }
    const Id kinds[]{A::alliance, A::open_borders, A::defensive_pact, A::research,
                     A::joint_war, A::third_party_war};
    for (Int index = 0; index < 6; ++index) {
        auto& row = actions.rules[kinds[index]];
        row.index = index;
        row.duration = 20;
        if (index != 2) legality.valid_actions[0].push_back({index});
    }
    legality.Bind();
    g.rules.actions = &actions;
    g.rules.agreement_actions = kinds;
    namespace war = Simulation::Diplomacy::War;
    const Id wars[]{war::formal, war::surprise, war::colonial};
    g.rules.wars = wars;
    actions.rules[0x1379da9e].index = 6;
    actions.rules[0x1379da9e].denouncement_turns = 0;
    legality.valid_actions[0].push_back({6});
    actions.rules[0x79083542].index = 7;
    actions.rules[0x79083542].lead = 2;
    actions.players[0].chronology = 2;
    legality.valid_actions[0].push_back({7});
    for (Int player : {0, 1}) {
        g.players[player].denounced_turn[2] = 0;
        g.players[player].denounced_turn[3] = 0;
    }
    g.players[2].denounced_turn[0] = g.players[2].denounced_turn[1] = 0;
    g.players[3].denounced_turn[0] = g.players[3].denounced_turn[1] = 0;
    r.SetHasMet(0, 2, 1);
    r.SetHasMet(1, 2, 1);
    r.SetHasMet(0, 3, 1);
    r.SetHasMet(1, 3, 1);
    g.rules.SetAtWar(c, 1, 3, 10);

    Items out;
    A::CreatePossible(g.manager, nullptr, 0, 1, 0, out);
    Check(out.size() == 4 && out[0]->subtype == A::open_borders && out[0]->duration == 30 &&
          out[1]->subtype == A::research && out[1]->parameters.empty() &&
          out[2]->subtype == A::joint_war && out[3]->subtype == A::third_party_war,
          "live action validation, ordered placeholders and speed");
    PossibleTable row;
    std::vector<std::string_view> fields;
    row.set_field = [&](std::string_view key, PossibleTable::Field field) {
        fields.push_back(key);
        if (key == "Parameters") {
            const auto map = std::get<PossibleTable::ParameterTable>(field);
            Check(map.flag && map.values == row.parameters, "parameter push and script flag");
        }
        if (key == "ForType" && row.subtype == A::research)
            Check(std::get<Int>(field) == -1, "signed missing value");
    };
    row.action_name = [](Id action) -> PossibleTable::Text {
        if (action == A::research) return std::nullopt;
        Check(action == A::third_party_war, "action lookup by subtype");
        return "LOC_ACTION";
    };
    row.value_id = [](const GameCore::Diplomacy::Deal::Item::Instance& item, std::span<char> buffer) -> const char* {
        Check(buffer.size() == 512, "XP2 value ID buffer size");
        if (item.subtype == A::research) return nullptr;
        buffer[0] = 'A';
        buffer[1] = 0;
        return buffer.data();
    };
    row.value_name_id = [](const GameCore::Diplomacy::Deal::Item::Instance& item, std::span<char> buffer) {
        if (item.subtype == A::research) return "";
        buffer[0] = 'B';
        buffer[1] = 0;
        return static_cast<const char*>(buffer.data());
    };
    out[1]->SetPossibleTableItems(row);
    Check(!row.subtype_name && !row.for_type_name && !row.display_name && row.parameters.empty() &&
          fields.at(7) == "SubTypeName" && fields.at(8) == "ForType" &&
          fields.at(9) == "ForTypeName" && fields.at(10) == "ForTypeDisplayName" &&
          fields.at(11) == "Parameters", "missing action, null ID, empty display and script order");
    Check(!row.valid && row.validation_result == 2 && row.for_type == UINT32_MAX,
          "research category needs a specific technology");
    auto* offer = g.manager.GetWorkingDeal(Direction::outgoing, 0, 1);
    offer->AddItem(out[0]);
    Check(g.manager.EnactWorkingDeal(0, 1) == 1, "use generated term in live proposal");
    out.clear();
    g.manager.GetPossibleDealItems(nullptr, 0, 1, A::type, out);
    Check(out.size() == 3 && out[0]->subtype == A::research, "active agreement suppresses category");
    out.clear();
    g.manager.GetPossibleDealItems(nullptr, 0, 1, A::type, A::open_borders, out);
    Check(out.empty(), "ordinary action generates no value list");
    g.manager.GetPossibleDealItems(nullptr, 0, 1, A::type, A::research, out);
    Check(out.size() == 1 && out[0]->GetValueType() == Parameter{3, tech_hash} &&
          out[0]->IsValid(nullptr) == 1 && A::TranslateValueType(c, A::research, tech_hash) == 1 &&
          g.manager.GetItemValueType(A::type, A::alliance, alliance_hash) == alliance_hash,
          "technology trial by index, result by unsigned hash");
    out.clear();
    r.SetIsAllied(0, 2, 1, 4);
    A::CreatePossible(g.manager, nullptr, 0, 1, A::alliance, out);
    Check(out.size() == 1 && out.front()->GetValueType() == Parameter{3, alliance_hash} &&
          !out.front()->IsValid(nullptr), "alliance type filter precedes item friendship check");
    r.SetIsAllied(0, 2, -1, 5);
    out.clear();
    A::CreatePossible(g.manager, nullptr, 0, 1, A::joint_war, out);
    Check(out.size() == 2 && out[0]->parameters.at(A::war_type_key).bits == war::formal &&
          out[1]->parameters.at(A::war_type_key).bits == war::colonial && out[1]->GetValueType().bits == 2,
          "joint target, then war definition order");
    out.clear();
    A::CreatePossible(g.manager, nullptr, 0, 1, A::third_party_war, out);
    Check(out.size() == 2 && out.front()->GetValueType().bits == 3, "third-party target at war");
    out[0]->SetPossibleTableItems(row);
    Check(row.subtype_name == "LOC_ACTION" && row.for_type_name == "A" && row.display_name == "B",
          "copy the ID before the next writer reuses its buffer");
    Check(row.valid && row.parameters.at(A::war_type_key) == Parameter{3, war::formal} &&
          row.for_type == 3 && row.duration == 30, "war table includes parameter map");
    row.action_name = [](Id) { return ""; };
    row.value_id = [](const GameCore::Diplomacy::Deal::Item::Instance&, std::span<char>) { return ""; };
    row.value_name_id = [](const GameCore::Diplomacy::Deal::Item::Instance&, std::span<char>) -> const char* { return nullptr; };
    out[0]->SetPossibleTableItems(row);
    Check(row.subtype_name == "" && !row.for_type_name && !row.display_name,
          "empty action name retained while empty and null value IDs clear reused fields");
    c.players.at(0).alive = false;
    A::CreatePossible(g.manager, nullptr, 0, 1, A::research, out);
    Check(out.size() == 2, "dead sender does not append");
}

void PlayerEvents() {
    using namespace Simulation::Research;
    GameCore::Game::Techs graph;
    Simulation::Test::SetResearchNodes(graph, {{0}});
    graph.definitions = {{100}};
    graph.boosts = {{0, 50}};
    GameCore::Player::Techs left{graph}, right{graph}, third{graph};
    Game g;
    auto& r = g.relations;
    auto& player = g.players[0];
    player.SetLastTurnOfferedDeal(-1, 77);
    player.SetLastTurnOfferedDeal(64, 7);
    player.SetLastTurnOfferedDeal(63, -8);
    Check(player.GetLastTurnOfferedDeal(64) == 0 && player.GetLastTurnOfferedDeal(-1) == 0 &&
          player.GetLastTurnOfferedDeal(63) == -8, "offered turn range and signed stamp");
    r.technologies = &graph;
    r.sources[0].techs = &left;
    r.sources[1].techs = &right;
    r.sources[2].techs = &third;
    std::vector<Int> triggered;
    for (Int i : {1, 2}) {
        r.SetResearchAgreementTech(0, i, 0, 4);
        r.sources[i].research_effects.boost = [&, i](BoostReport event, Int, Int, Int source) {
            if (event == BoostReport::triggered) {
                Check(source == 5, "agreement source");
                triggered.push_back(i);
            }
        };
    }
    r.sources[0].research_effects.dispatch = [&](ResearchStep step, Int tech) {
        if (step == ResearchStep::early_research_agreement)
            player.CheckForEarlyResearchAgreementTrigger(tech, r);
    };
    left.TriggerBoost(graph, 0, 1, r.sources[0].research_effects);
    player.CheckForEarlyResearchAgreementTrigger(0, r);
    Check(triggered == std::vector<Int>{2, 1} && right.boost_triggered[0] && third.boost_triggered[0],
          "research callback triggers only unboosted partners in alive-major order");

    Simulation::Test::ConstructionFixture f;
    GameCore::Diplomacy::Manager sessions;
    Simulation::Contact::Manager contacts{f.game, r, sessions, 3};
    f.config.slots[1].level = Simulation::Initialization::major;
    player.SetVisibilityOn(1, 2, r);
    player.StartTradeRouteFrom({2, 4}, {1, 6}, contacts);
    Check(player.GetVisibilityOn(1) == 2, "skip other origin");
    player.StartTradeRouteFrom({0, 4}, {1, 6}, contacts);
    Check(!player.GetVisibilityOn(1), "start refreshes destination visibility");
    player.SetVisibilityOn(1, 3, r);
    player.EndTradeRouteFrom(2, 1, contacts);
    Check(player.GetVisibilityOn(1) == 3, "skip another player's ending route");
    player.EndTradeRouteFrom(0, 1, contacts);
    Check(!player.GetVisibilityOn(1), "end refreshes destination visibility");
}

void Proposal() {
    Game g;
    auto& c = g.context;
    auto term = A::Create(c);
    Check(term->subtype == UINT32_MAX && term->GetType() == 0x8bbf84cc &&
          term->from == -1 && !term->stored_type && !term->IsEnacted(), "agreement constructor");
    term->SetAgreementType(A::open_borders);
    Check(term->GetAgreementType() == A::open_borders && !term->IsBidirectional(), "one-way access");
    {
        Simulation::Test::DefinitionContext host;
        auto& repo = host.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
        auto row = std::make_unique<GameCore::Definition::DiplomaticAction>();
        row->m_DiplomaticActionTypeHash = A::open_borders;
        row->m_Name = "BORDERS";
        const_cast<GameCore::Definition::DiplomaticActionCollection&>(
            repo->GetDiplomaticActionDefinitions()).push_back(std::move(row));
        char buffer[8]{};
        Check(!term->GetSubTypeNameID(nullptr, 8) && term->GetSubTypeNameID(buffer, 8) == buffer &&
              std::string_view(buffer) == "BORDERS", "agreement display name");
        term->SetAgreementType(UINT32_MAX);
        Check(term->GetSubTypeNameID(buffer, 8) == buffer && !*buffer, "missing agreement clears buffer");
    }
    A a{c};
    DealTermSetup::ConfigureAgreement(a, 0, 1, 30, A::open_borders);
    A b{c};
    DealTermSetup::ConfigureAgreement(b, 1, 0, 30, A::open_borders);
    a.id = 9;
    a.locked = true;
    a.parameters[43] = {3, 8};
    Check(!a.IsEquivalent(b) && !a.IsAssociatedWith(b) && !g.rules.IsDealItemValid(0, a),
          "directed borders, separate proposal eligibility predicate");
    Check(&term->Assign(a) == term.get() && term->IsEquivalent(a) && term->parameters == a.parameters &&
          &term->Assign(*term) == term.get(), "typed assignment");
    GameCore::Diplomacy::Deal::Item::Gold other{c};
    term->Assign(other);
    Check(term->IsEquivalent(a) && !term->IsMutuallyExclusiveWith(a), "cross-class assignment skipped");
    a.subtype = b.subtype = A::research;
    b.duration = 2;
    b.parameters[A::value_key] = {2, 1};
    Check(a.IsBidirectional() && a.IsEquivalent(b) && a.IsAssociatedWith(b) &&
          a.IsMutuallyExclusiveWith(b), "bilateral equivalence ignores duration and technology");
    b.from = 2;
    Check(a.IsEquivalent(b) && !a.IsAssociatedWith(b), "association requires reversed players");
    Check(a.ValidateAssociated(b) && a.IsAssociatedWith(b) && b.duration == 30 && b.locked &&
          b.parameters.at(A::value_key).bits == UINT32_MAX && !a.ValidateAssociated(other),
          "reverse term receives missing value sentinel");
    a.subtype = b.subtype = A::peace;
    Check(!a.IsMutuallyExclusiveWith(b) && !a.IsEquivalent(other), "peace exception");
    std::vector<std::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance>> linked;
    a.MakeAssociated(linked);
    term->MakeAssociated(linked);
    Check(linked.size() == 1 && a.IsAssociatedWith(*linked.front()), "only bilateral generated");
    GameCore::Diplomacy::Deal::Instance offer{c, 0, 1};
    auto& forward = DealTermSetup::AppendAgreement(offer, 0, 1, 30, A::peace);
    offer.AddItem(linked.front());
    Check(offer.items.size() == 2 && offer.FindItemByType(1, 0, A::type) == &forward &&
          offer.FindItemByType(0, 1, A::type, A::peace) == &forward &&
          !offer.FindItemByType(0, 1, A::type, A::alliance) &&
          !offer.FindItemByType(0, 1, GameCore::Diplomacy::Deal::Instance::any_type), "class exact, zero subtype wildcard");
    c.evaluate_q8 = [](Int, const GameCore::Diplomacy::Deal::Instance&) -> Int { throw std::runtime_error("peace exemption"); };
    g.manager.UpdateDiploModifiers(offer, 0, 1);
    GameCore::Diplomacy::Deal::Instance detached{offer};
    Check(detached.IsEquivalent(offer) && detached.items[0]->deal == &detached &&
          detached.RemoveItemByID(detached.items[0]->id) && detached.items.empty(),
          "proposal copy retains both and removal visits counterpart");
}

void Wire() {
    Game g;
    auto& c = g.context;
    Check(g.rules.TechHash(1) == tech_hash && g.rules.TechHash(tech_hash) == tech_hash &&
          g.rules.TechHash(44) == UINT32_MAX && g.rules.TechIndex(tech_hash) == 1 &&
          g.rules.TechIndex(1) == 1 && g.rules.TechIndex(0xdeadcafe) == -1, "index/hash rules");
    A term{c}, decoded{c};
    DealTermSetup::ConfigureAgreement(term, 0, 1, 10, A::research);
    term.parameters[A::value_key] = {3, 1};
    std::stringstream params;
    term.WriteParameters(params);
    const auto bytes = params.str();
    Check(bytes.size() == 28 && bytes[0] == 1 && bytes[4] == 1 && bytes[12] == 2 &&
          bytes.substr(24) == "\xd3\xc2\xb1\xa0" && term.parameters.at(A::value_key) == Parameter{3, 1},
          "hash on wire, source variant unchanged");
    decoded.SetAgreementType(A::research);
    decoded.ReadParameters(params);
    Check(decoded.parameters.at(A::value_key) == Parameter{2, 1}, "research index restored");
    std::stringstream body;
    term.Write(body);
    Check(body.str().size() == 72 && body.str()[68] == 2, "version two suffix");
    decoded.Read(body);
    Check(decoded.IsEquivalent(term) && decoded.parameters.at(A::value_key).bits == 1, "item reader");
    std::stringstream legacy{body.str().substr(0, 68)};
    legacy.seekp(0, std::ios::end);
    Simulation::MessageStream::Write(legacy, 1);
    Simulation::MessageStream::Write(legacy, A::open_borders);
    decoded.Read(legacy);
    Check(decoded.subtype == A::open_borders, "legacy subtype read after base parameters");
    GameCore::Diplomacy::Deal::Instance offer{c, 0, 1};
    DealTermSetup::AppendAgreement(offer, 0, 1, 3, A::open_borders);
    DealTermSetup::AppendAgreement(offer, 1, 0, 3, A::alliance).parameters[A::value_key] = {3, alliance_hash};
    DealTermSetup::AppendAgreement(offer, 0, 1, 3, A::research).parameters[A::value_key] = {2, 1};
    namespace msg = Simulation::DealMessages;
    GameCore::Messages::DiplomacyDeal order{msg::Action::accepted, 1, 0, offer}, copy{c};
    std::stringstream stream;
    order.PutInBufferBody(stream);
    copy.SetFromBufferBody(stream);
    Check(copy.proposal.IsEquivalent(offer) && copy.proposal.items[1]->parameters == offer.items[1]->parameters &&
          copy.proposal.items[2]->parameters == offer.items[2]->parameters && stream.peek() == EOF,
          "mixed agreement message round trip");
}

void Borders() {
    for (Int tick : {0, 1, 3}) {
        std::vector<Int> events;
        Game g;
        auto& c = g.context;
        auto& recipient = g.players[1];
        auto* deal = g.manager.GetWorkingDeal(Direction::outgoing, 0, 1);
        auto& term = DealTermSetup::AppendAgreement(*deal, 0, 1, 3, A::open_borders);
        g.relations.effects.signal = [&](RelationSignal event, Int a, Int b, Int value) {
            Check(event == RelationSignal::borders && a == 1 && b == 0, "receiver gets access");
            if (value) Check(!term.IsEnacted(), "access before enactment stamp");
            events.push_back(value);
        };
        Check(term.IsValid(deal) == 1 && !deal->FindItemByType(1, 0, A::type) &&
              g.manager.EnactWorkingDeal(0, 1) == 1, "enact live proposal");
        Check(recipient.open_borders_from[0] == 1 && !g.players[0].open_borders_from[1] &&
              A::Find(g.manager, 1, 0, A::open_borders) == &term &&
              !A::Find(g.manager, 0, 1, A::peace), "active lookup accepts either participant");
        c.turn = 14;
        g.manager.DoTurn(0);
        Check(term.IsEnacted() && term.IsStillValid(), "last active turn");
        c.turn = 15;
        Check(!A::Find(g.manager, 0, 1, A::open_borders), "skip expired before cleanup");
        g.manager.DoTurn(tick);
        Check(!recipient.open_borders_from[0] && recipient.borders_closed_turn[0] == 15 &&
              !g.manager.GetDealByID(1000) && events == std::vector<Int>{1, 0},
              "sender, receiver and global removal all revoke once");
    }
    Game g;
    auto& c = g.context;
    auto& count = g.players[1].open_borders_from[0];
    count = 1;
    A term{c};
    DealTermSetup::ConfigureAgreement(term, 0, 1, 30, A::open_borders);
    term.Enact(1);
    c.initialized = false;
    term.Revoke();
    Check(term.IsEnacted() && count == 2, "teardown guard");
    c.initialized = true;
    term.Revoke();
    term.Revoke();
    Check(!term.IsEnacted() && count == 1, "leave another access source intact");
    {
        A temporary{c};
        DealTermSetup::ConfigureAgreement(temporary, 0, 1, 30, A::open_borders);
        temporary.Enact(1);
    }
    Check(count == 1, "destructor revokes active access");
    A pact{c};
    DealTermSetup::ConfigureAgreement(pact, 0, 1, 30, A::defensive_pact);
    pact.Enact(2);
    Check(g.relations.IsInDefensivePact(0, 1), "pact established");
    g.rules.SetAtWar(c, 0, 1, 22);
    pact.DoTurn(2);
    Check(!pact.IsEnacted() && !g.relations.IsInDefensivePact(1, 0), "war revokes pact early");
}

void Alliances() {
    Game g;
    auto& c = g.context;
    A term{c};
    DealTermSetup::ConfigureAgreement(term, 0, 1, 1, A::alliance);
    for (Id kind : {0x8b40aa67u, 0x955d33b6u, 0x0c2ac2e9u, 0x19af6f33u, 0x55d1522du, A::alliance})
        Check(IsActionTypeAlliance(kind), "all six action ids");
    Check(!IsActionTypeAlliance(A::research) && term.IsValid(nullptr) == 2 &&
          g.rules.AllianceIndex(10) == -1 && g.rules.AllianceIndex(alliance_hash) == 0,
          "missing alliance value");
    term.parameters[A::value_key] = {2, alliance_hash};
    Check(!term.IsValid(nullptr), "requires friendship");
    g.relations.SetHasDeclaredFriendship(1, 0, true, 2);
    g.relations.SetIsAllied(1, 2, 0, 3);
    Check(g.rules.GetPlayerWithAllianceType(1, 0) == 2 && !term.IsValid(nullptr), "occupied kind");
    g.relations.SetIsAllied(1, 2, -1, 4);
    Check(term.IsValid(nullptr) == 1 && g.rules.IsDealItemValid(0, term), "available kind");
    term.Enact(9);
    Check(g.relations.GetAllianceType(0, 1) == 0 && g.players[0].open_borders_from[1] == 1 &&
          g.players[1].open_borders_from[0] == 1, "alliance grants both directions");
    ++c.turn;
    term.DoTurn(9);
    Check(!term.IsEnacted() && g.relations.IsAllied(0, 1), "alliance expiry belongs to world upkeep");
    term.to = term.from;
    Check(term.IsValid(nullptr) == 0, "base rejection precedes subtype");
}

void Research() {
    using namespace Simulation::Research;
    for (Int tick : {0, 1}) {
        GameCore::Game::Techs graph;
        Simulation::Test::SetResearchNodes(graph, {{0}, {1}});
        graph.definitions = {{20}, {100}};
        graph.boosts = {{0, 50}, {1, 40}, {1, 10}};
        GameCore::Player::Techs left{graph}, right{graph};
        std::vector<Int> boosts;
        Game g;
        auto& c = g.context;
        auto& r = g.relations;
        r.technologies = &graph;
        r.sources[0].techs = &left;
        r.sources[1].techs = &right;
        for (Int owner : {0, 1}) {
            r.sources[owner].research_effects.boost = [&, owner](BoostReport report, Int tech, Int, Int source) {
                if (report != BoostReport::triggered) return;
                Check(tech == 1 && source == 5 && r.GetResearchAgreementTech(1, 0) == 1, "boost before revoke");
                boosts.push_back(owner);
            };
        }
        g.rules.science_q8 = [](Int) { return 0; };
        Check(g.rules.ComputeResearchAgreementTurns(0, 1, 1) == 100, "no science fallback");
        g.rules.science_q8 = [](Int p) { return p == 0 ? 10 * 256 : 20 * 256 + 128; };
        Check(g.rules.ComputeResearchAgreementTurns(0, 1, 1) == 16, "sum both boosts and floor Q8 duration");
        r.SetResearchAgreementTech(1, 0, 0, 3);
        Check(r.GetResearchAgreementTech(0, 1) == 0 && r.GetResearchAgreementTech(0, 0) == -1,
              "symmetric research");
        auto* deal = g.manager.GetWorkingDeal(Direction::outgoing, 0, 1);
        auto& term = DealTermSetup::AppendAgreement(*deal, 0, 1, 1, A::research);
        Check(g.manager.EnactWorkingDeal(0, 1) == 2 && g.manager.next_id == 1000,
              "missing technology preserves proposal");
        term.parameters[A::value_key] = {2, tech_hash};
        Check(g.rules.IsDealItemValid(0, term), "researchable agreement");
        Check(g.manager.EnactWorkingDeal(0, 1) == 1 && term.duration == 16 && term.IsStillValid() &&
              r.GetResearchAgreementTech(1, 0) == 1, "research duration replaces proposal");
        Check(!g.rules.IsDealItemValid(0, term), "duplicate research agreement");
        c.turn += 16;
        g.manager.DoTurn(tick);
        Check(r.GetResearchAgreementTech(0, 1) == -1 && r.pairs[r.index(0, 1)].research_turn == 28,
              "research cleared on both paths");
        if (tick == 0) {
            Check(boosts == std::vector<Int>{0, 1} && left.boost_triggered[1] && right.boost_triggered[1],
                  "sender upkeep triggers both boosts in order");
        } else {
            Check(boosts.empty() && !left.boost_triggered[1], "destruction alone grants no boost");
            A early{c};
            DealTermSetup::ConfigureAgreement(early, 0, 1, 30, A::research);
            early.parameters[A::value_key] = {2, 1};
            early.Enact(99);
            right.acquired[1] = true;
            Check(!early.IsStillValid() && !early.IsExpired(), "known tech invalidates early");
            early.DoTurn(99);
            Check(!early.IsEnacted() && boosts.empty(), "invalidated agreement grants nothing");
        }
    }
}

void WarTerms() {
    Game g;
    auto& c = g.context;
    auto& r = g.relations;
    A term{c};
    DealTermSetup::ConfigureAgreement(term, 0, 1, 15, A::joint_war);
    Simulation::Diplomacy::WarContext actions{c};
    actions.peace_minimum = 0;
    std::vector<Int> action_actors;
    GameCore::Diplomacy::Manager sessions;
    Simulation::Diplomacy::ProposalEffects proposals{actions};
    Simulation::Diplomacy::DiplomaticActions legality{sessions, proposals};
    legality.state = [](Int, Int) { return 0; };
    legality.valid_actions[0] = {{7}, {8}};
    g.players[0].denounced_turn[2] = 0;
    legality.Bind();
    std::vector<Int> action_indices;
    actions.rules[0x15b9a4db].index = 8;
    actions.rules[0x1379da9e].index = 7;
    const auto validate = actions.action_valid;
    actions.action_valid = [&](Int actor, Int action, Int target, bool first, bool skip_denouncement,
                               bool skip_state, Simulation::Diplomacy::Fields* reasons, bool notifications) {
        Check(target == 2 && !first && !notifications, "war type action query operands");
        action_actors.push_back(actor);
        action_indices.push_back(action);
        return validate(actor, action, target, first, skip_denouncement, skip_state, reasons, notifications);
    };
    g.rules.actions = &actions;
    Check(term.IsValid(nullptr) == 2 && term.IsBidirectional(), "missing target");
    term.parameters[A::value_key] = {2, 2};
    c.players.at(2).major = false;
    Check(term.IsValid(nullptr) == 2, "minor invalid");
    c.players.at(2).major = true;
    Check(!g.rules.IsDealItemValid(0, term), "both must know the target");
    r.SetHasMet(0, 2, 1);
    r.SetHasMet(1, 2, 1);
    r.SetHasDeclaredFriendship(0, 2, true, 1);
    Check(!g.rules.IsDealItemValid(0, term), "friend protected");
    r.SetHasDeclaredFriendship(0, 2, false, 1);
    c.players.at(1).team = c.players.at(2).team = 5;
    Check(!term.IsValid(nullptr), "teammate protected");
    c.players.at(2).team = -1;
    r.SetIsInDefensivePact(1, 2, true, c.turn);
    action_actors.clear(); action_indices.clear();
    Check(term.IsValid(nullptr) == 0 && action_actors == std::vector<Int>{0, 1, 0} &&
          action_indices == std::vector<Int>{8, 8, 7},
          "live defensive pact rejects the second declaration after war type fallback");
    r.SetIsInDefensivePact(1, 2, false, c.turn);
    action_actors.clear(); action_indices.clear();
    Check(term.IsValid(nullptr) == 1 && action_actors == std::vector<Int>{0, 1, 0} &&
          action_indices == std::vector<Int>{8, 8, 7},
          "war eligibility uses direct type and declaration queries");
    std::vector<Int> sent;
    g.rules.send_war_action = [&](Int owner, Int target, Id type, bool enabled) {
        Check(target == 2 && enabled && type == (sent.size() < 2 ? 0x1d3fe969u : Simulation::Diplomacy::War::formal),
              "war action payload");
        sent.push_back(owner);
        g.rules.SetAtWar(c, owner, target, Int(type));
    };
    term.Enact(1);
    Check(term.IsStillValid() && r.GetJointWarTarget(1, 0) == 2 && sent == std::vector<Int>{0, 1},
          "joint target and ordered actions");
    g.rules.SetAtWar(c, 0, 2, -1);
    Check(!term.IsStillValid() && term.IsValid(nullptr) == 0, "joint and third party conditions differ");
    ++c.turn;
    term.DoTurn(1);
    Check(!term.IsEnacted() && r.GetJointWarTarget(1, 2) == 2 &&
          r.pairs[r.index(1, 2)].joint_turn == c.turn, "sentinel partner uses native triangular offset");
    r.SetJointWarTarget(1, 0, -1, c.turn);
    term.subtype = A::third_party_war;
    term.parameters[A::war_type_key] = {3, Simulation::Diplomacy::War::formal};
    action_actors.clear(); action_indices.clear();
    Check(!term.IsBidirectional() && term.IsValid(nullptr) == 1 && action_actors == std::vector<Int>{0, 0} &&
          action_indices == std::vector<Int>{8, 7},
          "explicit war type, third-party sender joins existing war");
    term.Enact(2);
    Check(term.IsStillValid() && sent == std::vector<Int>{0, 1, 0}, "third-party sends once");
    term.Revoke();
    Check(r.GetJointWarTarget(0, 1) == 2 && r.IsAtWar(0, 2), "revocation does not make peace");
}

void Occupation() {
    Game g;
    Simulation::Test::ConstructionFixture fixture;
    Simulation::CityTransfer::World transfers{fixture.cities};
    g.rules.transfers = &transfers;
    transfers.diplomacy[0].no_penalties = true;
    transfers.diplomacy[0].occupying[1] = true;
    const auto add = [&](Int owner, Id id, Int previous, bool occupied) -> auto& {
        auto& city = fixture.cities.players[owner].cities.try_emplace(id,
            Simulation::WorkerCityID{owner, id}, fixture.grants.State(owner).religion).first->second;
        fixture.game.players.at(owner).city_order.push_back(Int(id));
        city.identity.owner_before_occupation = previous;
        city.identity.occupied = occupied;
        return city;
    };
    auto& first = add(0, 42, 1, true);
    auto& third_party = add(0, 11, 2, true);
    auto& free = add(0, 17, 1, false);
    auto& second = add(0, 5, 1, true);
    auto& reverse = add(1, 8, 0, true);
    CityTrade trade{transfers};
    g.context.city_trade = &trade;
    A peace{g.context};
    DealTermSetup::ConfigureAgreement(peace, 0, 1, 10, A::peace);
    std::vector<std::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance>> linked;
    peace.MakeAssociated(linked);
    Check(linked.size() == 4 && linked.front()->GetType() == A::type &&
          linked[1]->GetValueType().bits == 42 && linked[2]->GetValueType().bits == 5 &&
          linked[3]->GetValueType().bits == 8, "reverse first, then each occupied roster");
    Check(linked[1]->from == 1 && linked[1]->to == 0 && linked[1]->subtype == GameCore::Diplomacy::Deal::Item::Cities::cede &&
          linked[3]->from == 0 && linked[3]->to == 1 && peace.IsAssociatedWith(*linked[1]) &&
          peace.ValidateAssociated(*linked[3]), "raw occupation and direction");
    GameCore::Diplomacy::Deal::Item::Cities other{g.context};
    other.from = 0;
    other.SetCityID(11);
    Check(peace.IsAssociatedWith(other) && peace.ValidateAssociated(other),
          "association itself accepts third-party occupation");
    other.SetCityID(17);
    Check(!peace.IsAssociatedWith(other) && !peace.ValidateAssociated(other), "unoccupied city");
    std::vector<Id> events;
    transfers.effects.report = [&](Id event, const auto& city, Int) {
        Check(event == 0xde2d2813 && !city.identity.occupied, "occupation reporting observes cleared state");
        events.push_back(city.key.id);
    };
    g.players[0].ResetOccupiedCities(1, transfers);
    Check(events == std::vector<Id>{42, 5} && third_party.identity.occupied && reverse.identity.occupied &&
          !free.identity.occupied && transfers.diplomacy[0].occupying[1],
          "raw occupation in roster order, unrelated cities and original-city cache unchanged");
    first.identity.occupied = second.identity.occupied = true;
    events.clear();
    g.rules.SetAtWar(g.context, 0, 1, 10);
    g.context.turn += 10;
    g.relations.effects.signal = [&](RelationSignal type, Int, Int, Int) {
        Check(type == RelationSignal::peace && events == std::vector<Id>{42, 5, 8},
              "both occupation passes precede peace signal");
    };
    peace.Enact(1);
    Check(!first.identity.occupied && !second.identity.occupied && !reverse.identity.occupied &&
          third_party.identity.occupied && first.identity.owner_before_occupation == 1,
          "peace term releases only cities occupied from the other party");
}

void Peace() {
    Game g;
    auto& c = g.context;
    auto& r = g.relations;
    auto& rules = g.rules;
    std::vector<Int> events;
    rules.expel = [&](Int a, Int b, Int why) { events.push_back(100 * why + a * 10 + b); };
    rules.visibility_blocker = [&](Int a, Int b, bool value) { events.push_back((value ? 1 : -1) * (10*a+b)); };
    g.players[0].denounced_turn[1] = g.players[1].denounced_turn[0] = 11;
    rules.SetAtWar(c, 0, 1, 10);
    Check(r.HasMet(1, 0) && r.StartedWarWith(0, 1) && !r.StartedWarWith(1, 0) && !r.StartedWarWith(1, 1) &&
          r.GetWarType(1, 0) == 10 && r.GetWarType(0, 0) == -1 &&
          g.players[1].GetAtWarChangeTurn(0, r) == 12 &&
          r.GetWarChangedTurn(1, 0) == 12 && r.GetWarChangedTurn(0, 0) == -1 &&
          !g.players[0].HasDenounced(1) && !g.players[1].HasDenounced(0) &&
          events == std::vector<Int>{301, 310, 10, 10, 1}, "war setup and asymmetric blockers");
    c.turn = 21;
    const char* failure = nullptr;
    Check(!rules.CanMakePeaceWith(c, 0, 1, false, &failure) && failure &&
          std::string_view(failure) == "LOC_DIPLOMACY_ACTION_FAILURE_REASON_WAR_TOO_RECENT" &&
          rules.CanMakePeaceWith(c, 0, 1, true), "minimum duration bypass");
    rules.IndividualMakePeaceWith(c, 0, 1, false);
    Check(r.IsAtWar(0, 1), "premature peace ignored");
    r.speed.scaling = {{0xafc894aa, 100, {{10, 9}}}};
    Check(rules.CanMakePeaceWith(c, 0, 1, false), "diplomatic scaling override");
    r.speed.scaling.clear();
    rules.permanent_war = true;
    Check(!rules.CanMakePeaceWith(c, 0, 1, true, &failure) &&
          std::string_view(failure) == "LOC_DIPLOMACY_ACTION_FAILURE_REASON_WAR_WITHOUT_END", "permanent war");
    rules.permanent_war = false;
    c.players.at(2).major = false;
    c.players.at(2).suzerain = 1;
    failure = nullptr;
    Check(!rules.CanMakePeaceWith(c, 0, 2, true, &failure) && !failure, "silent refusal while fighting suzerain");
    c.turn = 22;
    r.SetHasMet(0, 2, 5);
    r.SetHasMet(1, 2, 5);
    g.players[0].weariness[1] = 2200;
    g.players[1].weariness[0] = 500;
    events.clear();
    rules.can_receive_influence = [](Int) { return true; };
    rules.unblock_influence = [&](Int a, Int b) { events.push_back(500 + 10*a+b); };
    rules.reset_occupied = [&](Int a, Int b) { events.push_back(600 + 10*a+b); };
    r.effects.signal = [&](RelationSignal type, Int, Int, Int) {
        Check(type == RelationSignal::peace && g.players[0].weariness[1] == 200 &&
              !g.players[1].weariness[0], "mutual decay before signal");
        events.push_back(700);
    };
    rules.notify_peace = [&](Id type, Int recipient, Int, Int) {
        Check(type == 0x492b0432, "major peace notification");
        events.push_back(800 + recipient);
    };
    r.effects.report = [&](Id event, Int, Int, Int) {
        Check(event == 0x41d2c9c0, "peace report");
        events.push_back(900);
    };
    A peace{c};
    DealTermSetup::ConfigureAgreement(peace, 0, 1, 10, A::peace);
    peace.Enact(5);
    Check(!r.IsAtWar(0, 1) && !g.players[0].at_war[1] && !r.StartedWarWith(0, 1) &&
          r.GetWarChangedTurn(0, 1) == 22 && events == std::vector<Int>{
              401, 410, -10, -10, -1, 510, 601, 610, 700, 800, 802, 801, 900},
          "peace writes, subscriber order and observers with both contacts");
    Game teams;
    for (Int i : teams.alive) teams.context.players.at(i).team = i % 2;
    teams.rules.SetAtWar(teams.context, 0, 1, 10);
    teams.rules.SetAtWar(teams.context, 2, 3, 10);
    teams.rules.MakePeaceWith(teams.context, 0, 1, false);
    Check(teams.relations.IsAtWar(2, 3), "team gate");
    teams.rules.MakePeaceWith(teams.context, 0, 1, true);
    Check(!teams.relations.IsAtWar(2, 3) && !teams.relations.IsAtWar(0, 1), "peace reaches team pairs");
}
} // namespace

int main() {
    try {
        Candidates();
        PlayerEvents();
        Proposal();
        Wire();
        Borders();
        Alliances();
        Research();
        WarTerms();
        Occupation();
        Peace();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2c6b6e0 Agreements::ItemDescription
// XP2 test 0x2c6d1b0 Agreements::GetSubTypeID
// XP2 test 0x2c6d230 Agreements::GetValueTypeID
// XP2 test 0x2c6d2d0 Agreements::GetValueTypeNameID
