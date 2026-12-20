#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/AI/ProposePeaceEvaluator.hpp"
#include "GameCore/Diplomacy/Action/SetWarState.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "ConstructionFixture.hpp"
#include "DefinitionContext.hpp"

#include <stdexcept>
#include <utility>

void checkProposePeaceEvaluator() {
    using namespace Simulation;
    using GameCore::AI::ProposePeaceEvaluator;
    using GameCore::FixedPoint;
    using GameCore::PlayerTypes;
    using GameCore::Diplomacy::Deal::Item::Agreements;
    const auto check = [](bool ok, const char* message) {
        if (!ok) throw std::runtime_error(message);
    };
    auto fixture = std::make_unique<Test::ConstructionFixture>();
    auto& game = fixture->game;
    auto context = std::make_unique<Test::DefinitionContext>(game);
    context->context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    GameCore::Game::GlobalParameters parameters;
    const auto* previous = std::exchange(GameCore::Context::Globals::ms_pkParameters, &parameters);
    auto& owner = game.players[0];
    auto& other = game.players[1];
    GameCore::AI::Diplomatic ai;
    GameCore::AI::Military military;
    GameCore::AI::Targets targets;
    owner.Construct(game, 0);
    owner.ever_alive = true;
    auto& inventory = owner.EditWMDs();
    auto row = std::make_unique<GameCore::Definition::WMD>();
    row->SetCollectionIndex(0);
    const_cast<GameCore::Definition::WMDCollection&>(GameCore::Definitions::GetWMDDefinitions()).push_back(std::move(row));
    inventory.Initialize(&owner);
    check(&owner.GetWMDs() == &inventory && inventory.GetWeaponCount(GameCore::WMDTypes{0}) == 0 &&
          inventory.GetWeaponCount(GameCore::WMDTypes{-1}) == -1 && inventory.GetAllWMDCounts() == 0,
          "peace inventory starts at zero and rejects an invalid index");

    owner.external_targets = &targets;
    owner.military_ai = &military;
    owner.m_pkDiplomaticAi = &ai;
    auto& grants = fixture->grants.State(0);
    GameCore::Player::Congress congress;
    GameCore::Player::Stats stats{grants.treasury, congress};
    GameCore::Player::Influence influence;
    GameCore::Player::Resources resources{Economic{100}, {}};
    PlayerUpkeep upkeep{fixture->techs, grants.techs, grants.treasury, fixture->culture,
                        grants.culture, influence, resources};
    owner.upkeep = &upkeep;
    upkeep.stats = &stats;
    GameCore::Game::DiplomaticRelations relations{4};
    GameCore::Player::Diplomacy players[4];
    GameCore::Diplomacy::Manager sessions;
    Contact::Manager contacts{game, relations, sessions, 0};
    Deals::Treaties treaties{relations};
    auto& deals = context->deal_context;
    deals.treaties = &treaties;
    Diplomacy::WarContext wars{deals};
    Diplomacy::ProposalEffects proposals{wars};
    Diplomacy::DiplomacyState state{contacts, proposals};
    game.player_lifecycle.diplomacy = &state;
    TreasuryInputs gold;
    for (int id : {0, 1, 2, 3}) {
        game.players[id].game = &game;
        game.players[id].id = id;
        game.turn_state(id).valid = true;
        game.config.slots[id].level = (id == 0 || id == 3) ? Contact::minor : Initialization::major;
        game.config.slots[id].SetAsAI();
        game.config.slots[id].SetTeam(id);
        players[id].player = id;
        relations.players[id] = &players[id];
        sessions.players[id].ai = true;
        deals.players.emplace(id, Deals::Player{grants.treasury, gold, resources}).first->second.major = id == 1 || id == 2;
    }
    game.lists.majors = {2, 1};
    game.lists.minors = {3, 0};
    const auto seed = game.gameplay.GetSeed();
    const auto calls = game.gameplay.GetCallCount();
    auto& knowledge = targets.EditKnowledgeBase();
    knowledge.m_warKnowledge.resize(64);
    auto& war = knowledge.EditWarKnowledge(PlayerTypes{1});
    const auto score = [&](int raw, int expected) {
        war.Initialize(PlayerTypes{1}, GameCore::WarTypes{0}, FixedPoint(0));
        war.CaptureUnit(GameCore::UnitTypes{0}, FixedPoint::FromRaw(raw));
        check(GameCore::AI::PeaceDealValue(owner, other, &ai).raw == expected &&
              ProposePeaceEvaluator::Desirability(owner, other, &ai).raw == expected &&
              ProposePeaceEvaluator::Cost(owner, other, &ai).raw == -expected,
              "peace Q8 value, desirability and signed cost");
    };
    score(50 * 256, 0);
    score(50 * 256 + 1, -50 * 256 - 1);
    score(-50 * 256, 0);
    score(-50 * 256 - 1, 50 * 256 + 1);
    relations.war_types[relations.index(0, 2)] = 1;
    relations.war_types[relations.index(0, 3)] = 1;
    score(-30 * 256, 15 * 256);
    score(-12 * 256 - 3, 12 * 256 + 3);
    score(51 * 256, -36 * 256);
    stats.history.observations.known_wmd[1] = 1;
    score(51 * 256, 964 * 256);
    stats.history.observations.known_wmd[1] = 0;

    int first = -4;
    unsigned second = 25;
    ProposePeaceEvaluator::PrepareAction(owner, other);
    check(!ProposePeaceEvaluator::EvaluateDeal(owner, other, first, second, GameCore::AI::DealDirection{1}).raw &&
          first == -4 && second == 25, "peace reevaluation leaves the deal data alone");
    players[0].SetLastTurnOfferedDeal(1, 9);
    game.processor.turn = deals.turn = 11;
    check(parameters.AI_TURNS_BETWEEN_PEACE_OFFERS() == 3 &&
          !ProposePeaceEvaluator::IsReady(owner, other, false), "early peace offer");
    game.processor.turn = deals.turn = 12;
    check(ProposePeaceEvaluator::IsReady(owner, other, true), "peace cooldown includes equality");
    sessions.pending_deals.emplace_back(0, 2);
    check(ProposePeaceEvaluator::IsReady(owner, other, false), "pending deal on an unrelated team");
    game.config.slots[2].SetTeam(1);
    check(!ProposePeaceEvaluator::IsReady(owner, other, true), "pending deal with target teammate");
    sessions.pending_deals.clear();
    ai.SetExcludedItem(2, Agreements::type, Agreements::peace);
    ai.SetExcludedItem(1, Agreements::type, Agreements::alliance);
    check(!ai.IsItemExcluded(PlayerTypes{1}, Agreements::type, Agreements::peace) &&
          ProposePeaceEvaluator::IsReady(owner, other, false), "peace exclusions require all three keys");
    ai.SetExcludedItem(1, Agreements::type, Agreements::peace);
    check(ai.IsItemExcluded(PlayerTypes{1}, Agreements::type, Agreements::peace) &&
          !ProposePeaceEvaluator::IsReady(owner, other, false), "matching peace exclusion");

    game.config.slots[1].level = Contact::minor;
    deals.players.at(1).major = false;
    auto& type = relations.war_types.at(relations.index(0, 1));
    type = 0x5064ce64;
    check(!ProposePeaceEvaluator::IsReady(owner, other, false), "minor special war blocks peace");
    game.config.slots[1].level = Initialization::barbarian;
    check(ProposePeaceEvaluator::IsReady(owner, other, false), "barbarian bypasses the minor war filter");
    game.config.slots[1].level = Contact::minor;
    type = 1;
    check(ProposePeaceEvaluator::IsReady(owner, other, false), "minor bypasses major exclusion");
    treaties.permanent_war = true;
    check(!ProposePeaceEvaluator::IsReady(owner, other, false), "shared treaty gate");
    treaties.permanent_war = false;
    int sent = 0;
    sessions.process_action = [&](const auto& action) {
        check(action.type == GameCore::Diplomacy::Action::SetWarState::type && action.from == 0 &&
              action.to == 1 && action.parameter == -1 && !action.alternate, "direct peace action direction");
        ++sent;
    };
    ProposePeaceEvaluator::TakeAction(owner, other);
    check(sent == 1 && players[0].GetLastTurnOfferedDeal(1) == 9 &&
          game.gameplay.GetSeed() == seed && game.gameplay.GetCallCount() == calls,
          "direct minor peace leaves the deal timestamp and RNG unchanged");
    inventory.Uninitialize();
    owner.ever_alive = false;
    inventory.Initialize(&owner);
    check(inventory.GetWeaponCount(GameCore::WMDTypes{0}) == 0, "nonparticipant inventory reset");
    inventory.Uninitialize();
    GameCore::Context::Globals::ms_pkParameters = previous;
}
