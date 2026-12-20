#include "Simulation/FoundCity/PlotYieldEffect.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Religion.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/Score/Player.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "Simulation/Diplomacy/MessageRegistry.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "Simulation/Stats/Units.hpp"
#include "GameCore/Game/Instance/ComponentEntry.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/AI/Control/PurchasePlotContract.hpp"
#include "GameCore/Tutorial/Instance.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameCore/District/AppealYieldChange.hpp"
#include "Serialization/TypeHelpers.hpp"
#include "GameCore/Analysis/Manager.hpp"
#include "PlotRows.hpp"
#include "Simulation/LocalCommands.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "Simulation/PlayerDecisions.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/Functions.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Homeland.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/Quest.hpp"
#include "GameCore/Player/Culture.hpp"
#include "Serialization/GameQuestStream.hpp"
#include "Simulation/Religion/Types.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "Serialization/TradeGraphStream.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "Serialization/CongressStream.hpp"
#include "GameCore/Definition/ResolutionCollectionBuilder.hpp"
#include "GameCore/Definition/DiscussionCollectionBuilder.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "Serialization/CityBuildStream.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "Serialization/GameEconomyResearchStream.hpp"
#include "Data/TypedVariantManager.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWorkCollectionBuilder.hpp"
#include "GameCore/Definition/ResearchCatalog.hpp"
#include "ResearchFixture.hpp"
#include "GameCore/Scripting/ScriptHost.hpp"
#include "Serialization/PlayerGovernorStream.hpp"
#include "Serialization/PlayerHeroesStream.hpp"
#include "Serialization/StringStream.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"
#include "GameCore/Definition/Adjacent_AppealYieldChange.hpp"
#include "GameCore/Definition/Building_CitizenYieldChange.hpp"
#include "GameCore/Definition/District_Adjacency.hpp"
#include "GameCore/Definition/District_CitizenYieldChange.hpp"
#include "GameCore/Definition/DistrictReplace.hpp"
#include "GameCore/Definition/Feature_YieldChange.hpp"
#include "GameCore/Definition/Improvement_Adjacency.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChange.hpp"
#include "GameCore/Definition/Improvement_YieldChange.hpp"
#include "GameCore/Definition/Resource_Condition.hpp"
#include "GameCore/Definition/Terrain_YieldChange.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "Serialization/UnitStream.hpp"
#include "Serialization/PlayerTradeStream.hpp"
#include "Serialization/PlayerQuestsStream.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Promotions.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "Serialization/ClimateStream.hpp"
#include "GameCore/Definition/DeforestationLevel.hpp"
#include "GameCore/Definition/NamedRiver.hpp"
#include "GameCore/Definition/NamedVolcano.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameComponentFixture.hpp"
#include "Database/Sqlite.hpp"
#include "Simulation/DecisionType.hpp"
#include "GameCore/Utilities.hpp"
#include "GameCore/XP2/Reporting/Notification/Manager.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/Gossip/OccurrenceInstance.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "Serialization/GameLinkedStream.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "CombatParticipants.hpp"
#include "HealingFixture.hpp"
#include "GameCore/Game/RandomEvents/Damage.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "MapComponentFixture.hpp"
#include "MapStreamCatalog.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "Serialization/PlayerID.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/XP2/Context/Instance.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "GameCore/XP2/Map/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "GameEffects/Effects/CityFounding.hpp"
#include "GameEffects/Effects/Attachment.hpp"
#include "GameEffects/Collections/Trade.hpp"
#include "GameEffects/Objects/Alliance.hpp"
#include "GameEffects/Objects/Congress.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/Objects/Game.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/Objects/TradeRoute.hpp"
#include "Serialization/ObjectStream.hpp"
#include "Simulation/TurnEffects.hpp"
#include "ConstructionFixture.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "Serialization/Stream.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/YieldMonitor/Instance.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Player/Elimination.hpp"
#include "GameCore/Game/Eras.hpp"
#include "Serialization/GameStream.hpp"
#include "Serialization/GameSummaryStream.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "Serialization/GameHeroesSocietiesStream.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/Effects/PlayerGrants.hpp"
#include "Serialization/GlobalAiStream.hpp"
#include "Serialization/TradeGraphStream.hpp"
#include "Serialization/CongressStream.hpp"
#include "GameCore/Definition/ResolutionCollectionBuilder.hpp"
#include "GameCore/Definition/DiscussionCollectionBuilder.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Espionage.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "BehaviorTreeGame.hpp"
#include "Serialization/GamePeopleReligionStream.hpp"
#include "Serialization/GameDiplomaticRelationsStream.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/War.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "Serialization/GamePlotStream.hpp"
#include "Serialization/GameStatsErasStream.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/PropertyStream.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "Serialization/PlayerCitiesStream.hpp"
#include "Serialization/PlayerCouncilStream.hpp"
#include "Serialization/PlayerDiplomacyStream.hpp"
#include "Serialization/DistrictStream.hpp"
#include "Serialization/CultureStream.hpp"
#include "GameCore/Definition/GovernmentBonusName.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/Goody_Hut.hpp"
#include "GameCore/Player/NameManager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Map/Improvement/Entry.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "Simulation/Movement/Relations.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Serialization/PlayerFaithStream.hpp"
#include "Serialization/PlayerEconomyStream.hpp"
#include "Serialization/PlayerStatsStream.hpp"
#include "Serialization/PlayerSpyStream.hpp"
#include "Serialization/PlayerManagerStream.hpp"
#include "GameEffects/Requirements/Relation.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Player/EventManager.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

extern "C" {
int sqlite3_open_v2(const char*, sqlite3**, int, const char*);
int sqlite3_close(sqlite3*);
}

namespace GameCore::Definition {
struct RepositoryTest {
    // Compact catalog of observed keys with synthetic indices.
    static void climate(Repository& repo, auto rows) {
        rows(repo.m_ResourceDefinitions, &Resource::hash, {0x13cb7793, 0x64ec0edd, 0xa6573f0a});
        rows(repo.m_DeforestationLevelDefinitions, &DeforestationLevel::m_DeforestationTypeHash, {0x7b0b2b4e});
        rows(repo.m_FeatureDefinitions, &Feature::hash, {0x88307b8b});
        rows(repo.m_RandomEventDefinitions, &RandomEvent::m_RandomEventTypeHash, {
            0x00c97482, 0x0ad0d559, 0x0dbd1140, 0x111c3220, 0x386b619d, 0x38f6860c,
            0x5a399df2, 0x6959c277, 0x76a2ffb3, 0x7aba21d6, 0x7dd7e5cf, 0x8e2aae85,
            0x8ea4c6f3, 0x90ab3904, 0x93d984e3, 0x94b440fa, 0xaebe5e66, 0xb556e997,
            0xbf737622, 0xd9b96ef0, 0xdaf10199, 0xe3b3706c});
        rows(repo.m_NamedRiverDefinitions, &NamedRiver::m_NamedRiverTypeHash, {
            0x0afe2902, 0x0e7355b0, 0x5210abf6, 0x6d9f3dd5, 0x8a91cbba,
            0xdb6f4683, 0xe0ef3437, 0xe6321061, 0xea3d2dd2, 0xf2c84b02});
        rows(repo.m_NamedVolcanoDefinitions, &NamedVolcano::m_NamedVolcanoTypeHash, {
            0x0c93abe6, 0x178c117d, 0x37ac9034, 0x400dea0a, 0x52b219cc, 0x59f64938,
            0x5cd63179, 0x61f464d0, 0x6a13631b, 0x6db98b31, 0x7859c9fa, 0x88075c6c,
            0x89ae42b7, 0x99fa7a39, 0xa17ccc24, 0xb48c9f21, 0xd228c991, 0xd8bd68f5,
            0xf485d35e, 0xf709410a});
    }

    DiplomaticVisibilitySourceCollection& visibility;
    WarCollection& wars;
    TechnologyCollection& technologies;
    AllianceCollection& alliances;
    GovernmentBonusNameCollection& bonuses;
    DistrictCollection& districts;
    District_XP2Collection& district_xp2;
    Building_XP2Collection& building_xp2;
    WMDCollection& inventory;
    UnitCollection& units;
    BuildingCollection& buildings;
    CommemorationTypeCollection& options;
    GreatPersonClassCollection& classes;
    GreatPersonIndividualCollection& individuals;
    EraCollection& eras;
    ReligionCollection& religions;
    BeliefCollection& beliefs;
    GreatWorkCollection& works;
    HeroClassCollection& heroes;
    SecretSocietyCollection& societies;
    YieldCollection& yields;
    PseudoYieldCollection& pseudo_yields;
    ProjectCollection& projects;
    ImprovementCollection& improvements;
    ResourceCollection& resources;
    FeatureCollection& features;
    ResolutionCollection& resolutions;
    DiscussionCollection& discussions;
    CivilizationLevelCollection& levels;
    QuestCollection& quest_types;
    EmergencyAllianceCollection& emergency_types;
    CivicCollection& civics;

    explicit RepositoryTest(Repository& repo)
        : visibility(repo.m_DiplomaticVisibilitySourceDefinitions),
          wars(repo.m_WarDefinitions), technologies(repo.m_TechnologyDefinitions),
          alliances(repo.m_AllianceDefinitions), bonuses(repo.m_GovernmentBonusNameDefinitions),
          districts(repo.m_DistrictDefinitions), district_xp2(repo.m_District_XP2Definitions),
          building_xp2(repo.m_Building_XP2Definitions),
          inventory(repo.m_WMDDefinitions), units(repo.m_UnitDefinitions), buildings(repo.m_BuildingDefinitions),
          options(repo.m_CommemorationTypeDefinitions), classes(repo.m_GreatPersonClassDefinitions),
          individuals(repo.m_GreatPersonIndividualDefinitions), eras(repo.m_EraDefinitions),
          religions(repo.m_ReligionDefinitions), beliefs(repo.m_BeliefDefinitions),
          works(repo.m_GreatWorkDefinitions),
          heroes(repo.m_HeroClassDefinitions), societies(repo.m_SecretSocietyDefinitions),
          yields(repo.m_YieldDefinitions), pseudo_yields(repo.m_PseudoYieldDefinitions),
          projects(repo.m_ProjectDefinitions), improvements(repo.m_ImprovementDefinitions),
          resources(repo.m_ResourceDefinitions), features(repo.m_FeatureDefinitions),
          resolutions(repo.m_ResolutionDefinitions), discussions(repo.m_DiscussionDefinitions),
          levels(repo.m_CivilizationLevelDefinitions), quest_types(repo.m_QuestDefinitions),
          emergency_types(repo.m_EmergencyAllianceDefinitions), civics(repo.m_CivicDefinitions) {}
};
} // namespace GameCore::Definition

namespace {
using namespace Simulation;
using namespace Simulation::Initialization;
using GameCore::Utilities::MakeHash;
using R = GameRecord;
using S = RestoreStep;
using MessageStream::Write;

void check(bool value, const char* what) {
    if (!value) throw std::runtime_error(what);
}

auto rng(const GameCore::Random& r) { return std::tuple(r.seed, r.calls, r.resets, r.sync, r.locks); }

struct PlayerHost {
    CityTransfer::World& cities;
    Initializer& game = cities.cities.grants.game;
    Movement::Relations borders;
    healing_tests::Log health;
    ImprovementEntry::Rules entry;
    std::unique_ptr<GameCore::Game::DiplomaticRelations> pending_relations;
    GameCore::Game::DiplomaticRelations& relations;
    Influence::EnvoyOrders envoys{relations};
    std::map<Id, GameCore::Player::Influence> influence;
    std::map<Id, DismissalCommands::Player> levies;
    std::map<Id, GameCore::Player::Goody_Hut> huts;
    std::map<Id, GameCore::Player::Bonuses> standalone;
    std::map<Id, CityTransfer::Player> owners;
    std::map<Id, CityTransfer::Roster> rosters;
    PlayerManagerStream manager;

    PlayerHost(CityTransfer::World& world, GameCore::Map::Improvement::Builder& build, PlayerStream& codec,
               bool registered = false)
        : cities(world), entry{build, borders, health},
          pending_relations(registered ? GameCore::Game::DiplomaticRelations::CreateComponent()
                                       : std::make_unique<GameCore::Game::DiplomaticRelations>(64)),
          relations(*pending_relations), manager{codec} {
        cities.cities.grants.entry = &entry;
        manager.standalone_bonuses = [&](auto& player) -> auto& { return standalone.at(player.id); };
        // Unrelated components get distinct tokens in synthetic full-game checks.
        manager.write = [](PlayerPart part, auto& out, const auto&) {
            Write(out, part);
            return true;
        };
        manager.read = [](PlayerPart part, auto& in, auto&) {
            PlayerPart actual;
            MessageStream::Read(in, actual);
            return actual == part;
        };
        game.player_lifecycle.construct = [&](PlayerManagerKind kind, auto& player) {
            if (kind != PlayerManagerKind::cities || player.id == Initializer::scratch_id) return;
            const auto id = player.id;
            auto& owner = owners.try_emplace(id, cities, id).first->second;
            rosters.try_emplace(id, owner);
            auto& village = huts.try_emplace(id, cities.cities.grants, &player).first->second;
            village.types.resize(manager.codec.goodies.size());
            village.Initialize(id);
            entry.villages.at(id) = &village;
            if (!game.components || !game.components->ActiveManager()) standalone.try_emplace(id, player);
            envoys.players.try_emplace(id, influence[id], levies[id], Influence::Kind::major);
            envoys.BindGame(game);
        };
        game.player_lifecycle.destroy = [&](PlayerManagerKind kind, auto& player) {
            if (kind != PlayerManagerKind::cities || player.id == Initializer::scratch_id) return;
            const auto id = player.id;
            rosters.erase(id);
            entry.villages.at(id) = nullptr;
            huts.erase(id);
            standalone.erase(id);
            envoys.players.erase(id);
        };
    }
};

struct Fixture : Test::ConstructionFixture, TurnEffects {
    using Test::ConstructionFixture::world;
    Messages::Manager messages;
    std::optional<GameCore::Exports::Context> queue_context;
    Messages::PauseState pause;
    Deals::Context deal_context{};
    GameCore::Diplomacy::Deal::Manager deals{deal_context};
    PlayerStream players{config};
    GameStream stream{game, *this, pause, deals};
    GameCore::Context::Instance context{stream};
    CityTransfer::World transfers{cities};
    PlayerHost slots{transfers, builder, players};
    std::vector<R> records;
    std::vector<S> steps;
    std::vector<Id> order, activated;
    int paused_reports = 0, waits = 0;
    bool phase_report = false;

    Fixture() {
        game.messages = &messages;
        for (auto id : {0, 1, 4}) config.slots[id] = GameCore::Configuration::Player::Instance{3, 123, 345, Initialization::major};
        stream.players = &slots.manager;
        stream.write = [&](R record, std::ostream& out) {
            records.push_back(record);
            out.put(static_cast<char>(record));
        };
        stream.read = [&](R record, std::istream& in) {
            check(in.get() == static_cast<int>(record), "wrong owner or misaligned stream");
            records.push_back(record);
            if (record == R::game_effects) check(waits > 0, "wait for jobs before effects");
        };
        stream.run = [&](S step) {
            steps.push_back(step);
            if (step == S::analysis) order.push_back(-10);
            if (step == S::rules) order.push_back(-20);
            if (step == S::global_ai) order.push_back(-30);
        };
        game.player_lifecycle.post_load = [&](PlayerPostLoad step, Id id) {
            if (step == PlayerPostLoad::targets) order.push_back(id);
        };
        stream.leader_type = [&](const GameCore::Player::Instance& player) {
            order.push_back(100 + player.id);
            return 1;
        };
    }

    void Run(Step step, Id id, Id) override {
        if (step == Step::deals) deals.Initialize();
        if (step == Step::global_defeats) order.push_back(-21);
        if (step == Step::player_victory) order.push_back(10 + id);
        if (step == Step::load_gameplay_scripts) order.push_back(-50);
        if (step == Step::register_xp2_commands) {
            queue_context.emplace(messages, processor, *this);
            queue_context->broadcast = [&](std::string_view bytes) {
                queue_context->QueueMessage(processor.local_player, bytes);
            };
            messages.BindTurns(processor, *this, [&] { return pause.IsPaused(); });
        }
    }
    std::function<void()> on_wait;
    void WaitForJobs() override {
        ++waits;
        if (on_wait) on_wait();
    }
    void ReportLastTurnPhaseType(Hash, GameCore::Configuration::Game::Instance&) override {
        order.push_back(-40);
        phase_report = true;
    }
    void BeginPlayerTurn(Id) override {}
    void BeginWorldTurn(Id) override {}
    void BeginPhase(Id) override {}
    void DoTurnActivate(Id id, bool) override { activated.push_back(id); }
    void DoTurn(Id) override {}
    void DoInactiveAITurn(Id) override {}
    void ReportTurn(TurnReport r) override {
        if (r.type == TurnReport::Type::paused_completion) ++paused_reports;
    }
    Id EndTurnBlockingState(Id, bool) override { return 0; }
    bool IsDoneTurn(Id) override { return false; }
    void DoSetTurnComplete(Id, Hash) override {}
    bool DoAutomation(Id) override { return false; }
    void DoTurnDeactivate(Id) override {}
    void EndPhase(Id) override {}
    void EndPlayerTurn(Id) override {}
    void StartEndTurnTimer() override {}
    double EndTurnSeconds() const override { return 0; }
    void ReportRound(RoundReport) override {}
    void BroadcastGameTurnComplete(GameCore::Messages::GameTurnComplete message) override {
        queue_context.value().BroadcastMessage(message);
    }
    void EndWorldTurn(Id) override {}
    bool TestAutoPlayEndTurn() override { return false; }
    void ProcessPendingDiplomacy() override {}

    void start() {
        game.InitializeGame();
        for (Id id : {4, 0, 1}) {
            game.ManagerInitializePlayer(id, -1)->score = 200 + id;
            processor.players[id].simultaneous = false;
        }
        game.InitializeAliveState(4, false);
        game.InitializeLists();
        game.InitializeLocalPlayer();
        processor.Update(*this);
        processor.Update(*this);
        check(queue_context->PlayerDecisionReady(0), "source ready");
        processor.turn = 333;
        game.max_turns = 600;
        gameplay.Initialize(112233);
        gameplay.Get(19);
        gameplay.Get(20);
        gameplay.SetSynchronous(true);
        gameplay.Reseed(555);
        deals.next_id = 3321;
        activated.clear();
    }

    void complete() {
        check(!queue_context->RequestEndTurnIfReady(1) && queue_context->RequestEndTurnIfReady(0),
              "only the active player can queue an order");
        queue_context->ProcessMessages();
    }
};

struct InstanceHost : Fixture {
    GameState* state = nullptr;
    Components::NameCatalog names;
    TrainingDistricts districts{map, {}};
    TeleportOperations::World lookup{world, districts};
    std::optional<Requirements::RelationQueries> queries;

    void BindCityServices(Components::Game& registry) {
        names.unit_names = {{"PREFIX", "TEST_NAME"}};
        state->names = &names;
        state->transfers = &transfers;
        state->history_cities = &lookup;
        GameCore::Game::DiplomaticRelations::RegisterComponent(registry, "DiplomaticRelations", [this] {
            auto relations = GameCore::Game::DiplomaticRelations::CreateComponent();
            state->history_relations = &queries.emplace(*relations, state->processor.turn,
                std::span<const Id>{}, std::function<bool(Id)>{});
            return relations.release();
        });
    }

    void Run(Step step, Id id, Id arg) override {
        if (step == Step::analysis && state && state->game.graphs)
            throw std::runtime_error("registered research must initialize owned Analysis");
        if (step == Step::register_xp2_commands)
            queue_context.emplace(BindLocalCommands(*state, *this));
        else Fixture::Run(step, id, arg);
    }
    void Attach(GameState& owned) {
        state = &owned;
        state->game.messages = &messages;
    }
};

struct Envoys final : Influence::EnvoyEffects {
    Id GetSuzerain(Id) const override { return -1; }
    Id GetTokensReceived(Id, Id) const override { return 0; }
    Id GetVirtualTokensReceived(Id, Id) const override { return 0; }
    Id GetCurrentGovernment(Id) const override { return -1; }
    bool HasAnyRoute(Id, Id) const override { return false; }
    Id GetReligionInMajorityOfCities(Id) const override { return -1; }
    void ChangeTokensReceived(Id, Id, Id) override {}
    void LogTokenGiven(Id, Id, bool) override {}
};

Components::Factory world_factory(Components::Group, std::string_view) {
    return [] { return std::make_unique<Components::Component>(); };
}

GameCore::Game::CreateComponentFunc world_component(std::string_view name) {
    if (name == "TradeManager" || name == "GameQuests" || name == "GameEras" || name == "GameStats" ||
        name == "NameManager" || name == "GreatPeople" || name == "HistoryManager" ||
        name == "SecretSocietyManager" || name == "HeroesManager" ||
        name == "GameReligion" || name == "EmergencyManager" || name == "WorldCongress") return {};
    return Test::GameFactory(name);
}

void npc_service_registry() {
    using Units = GameCore::Unit::Manager;
    using Notices = GameCore::XP2::Reporting::Notification::Manager;
    using Commands = GameCore::City::Commands::Manager;
    using Operations = GameCore::City::Operations::Manager;
    using Barbarians = GameCore::Barbarian::Manager;
    using FreeCities = GameCore::FreeCities::Manager;
    using Relations = GameCore::Game::DiplomaticRelations;
    using Gossip = GameCore::Game::Gossip::Manager;
    InstanceHost f;
    NpcGame services;
    GameCore::XP2::Context::Instance context;
    GameCore::XP2::Game::Instance owner(context, world_factory, f.config, f.map_rng, f);
    owner.resolve_game = [](std::string_view name) -> GameCore::Game::CreateComponentFunc {
        if (name == "UnitManager" || name == "Notifications" || name == "CityCommands" || name == "CityOperations" ||
            name == "BarbarianManager" || name == "DiplomaticRelations" || name == "GossipManager" ||
            name == "FreeCitiesManager") return {};
        return Test::GameFactory(name);
    };
    auto& state = *owner.state;
    f.Attach(state);
    auto& game = state.game;
    game.map = &f.map;
    StartingGrants grants{game, f.techs, f.culture, f.policies, f.faith, f, f};
    GameCore::City::Placement placement{grants, f.religions};
    game.grants = &grants;
    GameCore::Map::Improvement::Builder builder{placement, f.yields};
    Wonders::World land{builder};
    GameCore::Map::Instance map{f.map, land};
    game.map_instance = &map;
    state.npc = &services;
    owner.resolve_map = Test::MapFactory;
    owner.RegisterComponents();
    check(owner.unit_manager_index == 0 && owner.notifications_index == 1 && owner.city_commands_index == 6 &&
          owner.city_operations_index == 7 && owner.barbarian_index == 13 && owner.relations_index == 14 &&
          owner.gossip_index == 15 && owner.gossip_hash == MakeHash("GossipManager") && owner.free_cities_index == 19 &&
          !Gossip::Get(owner) && !Units::Edit(owner) && !Notices::Get(owner), "registered XP2 service slots");
    owner.CreateComponents();
    auto* units = Units::Edit(owner);
    auto* notices = dynamic_cast<Notices*>(Notices::Edit(owner));
    auto* commands = Commands::Edit(owner);
    auto* operations = Operations::Edit(owner);
    auto* barbarians = Barbarians::Edit(owner);
    auto* relations = Relations::Edit(owner);
    auto* gossip = Gossip::Edit(owner);
    auto* free = FreeCities::Edit(owner);
    check(units && &units->world == &placement && !units->parent && notices && !notices->IsInitialized() &&
          commands && !commands->GetHandler(0) && operations && !operations->GetHandler(0) && barbarians &&
          !barbarians->game && relations && relations->pairs.empty() && gossip && Gossip::Get(owner) == gossip &&
          !gossip->parent && !gossip->turn_start.get() && free && !free->game, "creation precedes attachment");
    gossip->history.emplace_back();
    gossip->items.push_back({});
    gossip->queued.push_back({});
    check(game.InitializeGame(), "initialize active game");
    auto& signals = game.GetSignals();
    check(units->parent == &owner && notices->parent == &owner && notices->players.size() == 64 &&
          notices->players.back().owner == 63 && notices->creators.contains(DecisionType::ChooseTech) &&
          commands->GetHandler(0) && operations->GetHandler(0) && !commands->parent && !operations->parent,
          "notification owners and XP2 city handlers follow base initialization");
    check(barbarians->parent == &owner && free->parent == &owner && barbarians->game == &services &&
          free->game == &services && barbarians->clan_state.manager == barbarians && relations->parent == &owner &&
          relations->archive_id == 0x6ffff && relations->pairs.size() == 2016, "shared NPC services and diplomacy");
    check(gossip->parent == &owner && gossip->archive_id == 0xeffff && gossip->turn_start.get() &&
          gossip->history.empty() && gossip->queued.empty() && gossip->items.empty() && !signals.player_turn_start.Empty(),
          "gossip owns the turn subscription and resets its lists");
    const auto before = rng(state.gameplay);
    signals.player_turn_start.Emit(0);
    gossip->queued.push_back({});
    bool pending = false;
    try {
        signals.player_turn_start.Emit(0);
    } catch (const std::logic_error&) {
        pending = true;
    }
    check(pending && gossip->queued.size() == 1, "unsupported delivery leaves the queue intact");
    gossip->history.emplace_back();
    gossip->Reset();
    check(gossip->parent == &owner && gossip->history.empty() && gossip->queued.empty() && gossip->turn_start.get() &&
          rng(state.gameplay) == before, "empty queue and reset preserve the gameplay stream");
    const auto& aliases = GameCore::Utilities::GetAliasArray(0xc4d568d1);
    check(std::ranges::find(aliases, MakeHash("Message")) != aliases.end(), "notification parameter alias");
    auto pool = std::weak_ptr(notices->base_pool);
    GameStream stream{game, f, state.pause, f.deals};
    stream.run = [&](S step) { f.steps.push_back(step); };
    auto retained = game.signals;
    stream.Uninitialize();
    check(!notices->IsInitialized() && pool.expired() && !commands->GetHandler(0) && !operations->GetHandler(0) &&
          !gossip->turn_start.get() && retained->player_turn_start.Empty() && gossip->archive_id == UINT32_MAX &&
          relations->archive_id == UINT32_MAX && units->parent == &owner && !barbarians->player && !free->player,
          "shutdown releases pools, handlers and subscriptions while preserving registered components");
}

void world_registry() {
    namespace cc = Components;
    InstanceHost f;
    Envoys envoys;
    GameCore::Diplomacy::Manager sessions;
    Diplomacy::MessageRegistry messages;
    Diplomacy::SessionSetup setup{sessions, messages, f};
    Emergency::Events emergency_events;
    ResourceClimate fuel;
    healing_tests::Log health;
    Test::DistrictEffects defenses;
    Relics::Rules rules;
    GameCore::XP2::Context::Instance parent;
    GameCore::XP2::Game::Instance owner(parent, world_factory, f.config, f.map_rng, f);
    owner.resolve_game = [](std::string_view name) -> GameCore::Game::CreateComponentFunc {
        if (name == "UnitManager" || name == "DiplomaticRelations" || name == "Culture" || name == "Techs" ||
            name == "GameNationalParks" || name == "GameArchaeology" ||
            name == "GameClimate" || name == "RandomEvents" || name == "FalloutManager" ||
            name == "GameEconomic" || name == "BoostManager") return {};
        return world_component(name);
    };
    auto& state = *owner.state;
    auto& game = state.game;
    auto& turns = state.processor;
    auto& world = state.world;
    f.Attach(state);
    state.BindWorldTurn(f);
    check(f.TurnEffects::world == &world && &world.gameplay == &game.gameplay, "owned world binding");
    const auto untouched = rng(game.gameplay);
    owner.RegisterComponents();
    const auto registered = owner.m_kComponentRegistry.size();
    state.quest_envoys = &envoys;
    game.diplomacy_setup = &setup;
    state.emergency_events = &emergency_events;
    Relics::Culture works{state.gameplay, rules};
    state.great_works = &works;
    state.fuel = &fuel;
    state.health = &health;
    state.defenses = &defenses;
    f.BindCityServices(owner);
    check(owner.name_manager_index == 17 && owner.great_people_index == 18 && owner.history_index == 22 &&
          owner.society_index == 23 && owner.heroes_index == 26 &&
          owner.name_manager_hash == MakeHash("NameManager") && owner.great_people_hash == MakeHash("GreatPeople") &&
          owner.history_hash == MakeHash("HistoryManager") && owner.society_hash == MakeHash("SecretSocietyManager") &&
          owner.heroes_hash == MakeHash("HeroesManager"), "people and history slots follow XP2 order");
    check(owner.trade_index == 16 && owner.eras_index == 21 && owner.stats_index == 24 &&
          owner.quests_index == 32 && owner.trade_hash == MakeHash("TradeManager") &&
          owner.eras_hash == MakeHash("GameEras") && owner.stats_hash == MakeHash("GameStats") &&
          owner.quests_hash == MakeHash("GameQuests"), "XP2 world registration order and component hashes");
    check(!GameCore::Trade::Manager::Get(owner) && !GameCore::Quests::Manager::Get(owner) &&
          !GameCore::Game::Eras::Get(owner) && !GameCore::Game::Stats::Get(owner),
          "registered managers are absent before creation");
    check(!GameCore::Game::HeroesManager::Edit(owner) && !GameCore::Game::GreatPeople::Get(owner),
          "people and heroes are absent before creation");
    using Faith = GameCore::Game::Religion;
    check(!Faith::Edit(owner) && !GameCore::Emergency::Manager::Get(owner) &&
          !GameCore::Congress::Manager::Get(owner) && owner.religion_index == 10 &&
          owner.religion_hash == MakeHash("GameReligion") && owner.emergency_index == 20 &&
          owner.emergency_hash == MakeHash("EmergencyManager") && owner.congress_index == 29 &&
          owner.congress_hash == MakeHash("WorldCongress") && owner.m_kComponentRegistry.size() == registered,
          "religion, emergency and congress are registered before creation");

    cc::Map empty{owner};
    empty.RegisterComponent("absent", [](auto*) { return std::unique_ptr<GameCore::Map::Component::IInstance>{}; });
    check(!empty.GetComponentCount() && !empty.EditComponentByIndex(0), "map factory is not a live slot");
    empty.CreateComponents();
    check(empty.GetComponentCount() == 1 && !empty.EditComponentByIndex(0), "null map slot retains its index");
    game.map = &f.map;
    StartingGrants grants{game, f.techs, f.culture, f.policies, world.religion, f, f};
    game.grants = &grants;
    GameCore::City::Placement placement{grants, f.religions};
    GameCore::Map::Improvement::Builder builder{placement, f.yields};
    Wonders::World land{builder};
    CityTransfer::World transfers{placement};
    TeleportOperations::World lookup{land, f.districts};
    state.transfers = &transfers;
    state.history_cities = &lookup;
    GameCore::Map::Instance tiles{f.map, land};
    game.map_instance = &tiles;
    owner.CreateComponents();
    auto& features = GameCore::Map::Feature::Manager::Edit(*owner.map);
    auto& rivers = GameCore::Map::River::Manager::Edit(*owner.map);
    check(&features.GetParent() == owner.map.get() && rivers.GetParent() == owner.map.get() &&
          &features.Rules() == &f.yields && &rivers.Rules() == &f.yields &&
          owner.map->GetComponentByIndex(3) == &GameCore::Map::Terrain::Manager::Get(tiles) &&
          owner.map->GetComponentByIndex(4) == &tiles.EditTerritories() &&
          owner.map->GetComponentByIndex(5) == &GameCore::Map::Territory::Builder::Get(tiles),
          "native map factories share the registry, host geometry and plot rules");
    auto& graphs = *game.graphs;
    auto& disasters = *GameCore::Game::RandomEvents::Edit(owner);
    auto& event_state = disasters.world;
    auto* events = &disasters.events;
    auto& boosts = *GameCore::Boost::Manager::Edit(owner);
    auto& sites = *GameCore::Game::Archaeology::Edit(owner);
    auto& fallout = *GameCore::Game::Fallout::Manager::Edit(owner);
    auto* parks = GameCore::Game::NationalParks::Edit(owner);
    auto* economic = GameCore::Game::Economic::Manager::Edit(owner);
    GameCore::Game::Component::IInstance* gameplay[]{
        &fallout, &graphs.culture, parks, &sites, &graphs.techs, &events->climate, &disasters, economic, &boosts
    };
    constexpr unsigned indices[]{8, 9, 11, 12, 25, 27, 28, 31, 33};
    for (unsigned i = 0; i < std::size(indices); ++i)
        check(gameplay[i] && owner.EditComponentByIndex(indices[i]) == gameplay[i] && !gameplay[i]->parent,
              "default XP2 gameplay components start detached in their native slots");
    check(graphs.culture.works == &works && &sites.culture == &works && &sites.harvest == &game.map_instance->GetTerrainBuilder().world &&
          &parks->world == &builder && economic->world == &builder && graphs.techs.culture == &graphs.culture &&
          &disasters.lifetime == GameCore::Unit::Manager::Edit(owner) && owner.national_parks_index == 11 &&
          owner.national_parks_hash == MakeHash("GameNationalParks"), "managers share the same game services");
    sites.land_generated = true;
    graphs.techs.iteration.push_back(GameCore::TechTypes{0});
    check(owner.map->feature_index == 1 && GameCore::Map::Feature::Manager::Get(owner) == &features &&
          GameCore::Map::Feature::Manager::Edit(owner) == &features, "XP2 feature slot follows route");
    check(owner.map->GetComponentCount() == 6 && owner.map->EditComponentByIndex(1) ==
          owner.map->live[1].instance.get() && !owner.map->EditComponentByIndex(6) &&
          !owner.map->EditComponentByIndex(UINT32_MAX), "exact map count and unsigned bounds");
    auto* route = owner.map->EditComponentByIndex(0);
    check(route == GameCore::Map::Route::Manager::Edit(*owner.map) && route && route->parent == &f.map && route->active &&
          route == owner.map->live[0].instance.get(), "base map turn receiver");
    route->DoTurn();
    check(owner.map->GetComponentCount() == 6 && rng(state.gameplay) == untouched, "inert base map turn");
    auto& names = *GameCore::Game::NameManager::Edit(owner);
    auto& people = *GameCore::Game::GreatPeople::Edit(owner);
    auto& history = *GameCore::Game::History::Manager::Edit(owner);
    auto& societies = *GameCore::Game::SecretSocietyManager::Edit(owner);
    auto& heroes = *GameCore::Game::HeroesManager::Edit(owner);
    auto& routes = *GameCore::Trade::Manager::Edit(owner);
    auto& quests = *GameCore::Quests::Manager::Edit(owner);
    auto& eras = *GameCore::Game::Eras::Edit(owner);
    auto& stats = *GameCore::Game::Stats::Edit(owner);
    check(GameCore::Trade::Manager::Get(owner) == &routes && GameCore::Quests::Manager::Get(owner) == &quests &&
          GameCore::Game::Eras::Get(owner) == &eras && GameCore::Game::Stats::Get(owner) == &stats &&
          !routes.parent && !quests.EditParent() && !eras.GetParent() && !stats.EditParent(),
          "factories create detached managers in the registered slots");
    auto& emergencies = *GameCore::Emergency::Manager::Edit(owner);
    auto& session = *GameCore::Congress::Manager::Edit(owner);
    auto& religion = *Faith::Edit(owner);
    check(GameCore::Emergency::Manager::Get(owner) == &emergencies && !emergencies.congress &&
          GameCore::Congress::Manager::Get(owner) == &session && !session.emergency_manager &&
          Faith::Get(owner) == &religion && religion.world == &world.religion && !religion.parent &&
          !heroes.parent && !people.parent && !names.parent && !history.parent && !societies.parent, "game slots before parent initialization");
    auto reject = [&](auto edit, Hash& index) {
        auto old = std::exchange(index, 0);
        check(!edit(owner), "unrelated component type rejected");
        index = old;
    };
    reject(GameCore::Trade::Manager::Get, owner.trade_index);
    reject(GameCore::Trade::Manager::Edit, owner.trade_index);
    reject(GameCore::Quests::Manager::Edit, owner.quests_index);
    reject(GameCore::Game::Eras::Get, owner.eras_index);
    reject(GameCore::Game::Stats::Edit, owner.stats_index);
    reject(GameCore::Emergency::Manager::Edit, owner.emergency_index);
    reject(GameCore::Congress::Manager::Edit, owner.congress_index);
    reject(GameCore::Game::NameManager::Edit, owner.name_manager_index);
    reject(GameCore::Game::GreatPeople::Get, owner.great_people_index);
    reject(GameCore::Game::History::Manager::Edit, owner.history_index);
    reject(GameCore::Game::SecretSocietyManager::Edit, owner.society_index);
    reject(GameCore::Game::HeroesManager::Edit, owner.heroes_index);
    reject(Faith::Edit, owner.religion_index);
    check(rng(state.gameplay) == untouched, "no registration or lookup draws");

    f.config.start_era = 0x10000;
    f.config.eras = {{0x10000, 0}};
    f.config.start_eras = {{0x10000, -4000}};
    f.config.sync_seed = 3;
    GameCore::Game::Capabilities::Manager capabilities;
    capabilities.Initialize(Capabilities::Rules{{0x7237dec9u, 0x72ce2afbu, 0x82ef2304u, SecretSocieties::capability}});
    game.capability_manager = &capabilities;
    people.eras = {{0, 50}};
    people.classes.resize(1);
    people.individuals = {{0, 0}, {0, 0}};
    people.start_era = 0;
    graphs.techs.definitions = {{11}};
    graphs.culture.definitions = {{17}};
    game.InitializeGameInstance();
    const auto& research = owner.GetAnalysisManager().GetTechnology().Graph();
    const auto& civics = owner.GetAnalysisManager().GetCivic().Graph();
    check(research.size() == 1 && research.front().distanceCost == 11 &&
          civics.size() == 1 && civics.front().distanceCost == 17,
          "fresh Analysis consumes the registered components after both finish");
    for (auto* component : gameplay)
        check(component->parent == &owner, "initialization supplies the XP2 parent to every gameplay component");
    check(!sites.land_generated && graphs.techs.iteration.size() == 1 && event_state.manager == events &&
          events->damage_manager == &disasters && game.boosts == &boosts && boosts.world &&
          &boosts.world->techs == &graphs.techs && &boosts.world->culture == &graphs.culture &&
          boosts.world->game_signals == &game.GetSignals() && works.slots && works.objects,
          "research, climate events and Great Works initialize from registered managers");
    check(names.parent == &owner && names.unit_parts.size() == 1 && &names.world == &placement &&
          people.parent == &owner && people.session == &game && people.gameplay == &state.gameplay &&
          people.listeners.game_era && !people.listeners.player_era && history.parent == &owner &&
          eras.live_history == &history && &history.diplomacy == state.history_relations &&
          societies.parent == &owner && societies.GetParent() == &game &&
          societies.relations == GameCore::Game::DiplomaticRelations::Get(owner) &&
          !game.GetSignals().diplomatic_visibility_changed.Empty() && heroes.GetParent() == &owner &&
          grants.hero_manager == &heroes && heroes.handles.size() == 18,
          "all five game services bind the live parent, rules, signals and roster");
    check(routes.parent == &owner && quests.EditParent() == &owner && eras.EditParent() == &owner &&
          stats.EditParent() == &owner && &routes.map == game.map && routes.gameplay == &state.gameplay &&
          &quests.gameplay == &state.gameplay && &quests.envoys == &envoys && quests.map == game.map &&
          quests.techs == &graphs.techs && quests.culture == &graphs.culture && quests.people == &people &&
          &eras.game == &game && &eras.people == &people && eras.technologies == &graphs.techs &&
          eras.civics == &graphs.culture && eras.GetCurrentEra() == GameCore::EraTypes(0) && !eras.listeners.handles.empty() &&
          quests.era_signal == Quests::EraSignal::game && !game.GetSignals().unit_destroyed.Empty() && game.GetSignals().trade == &routes,
          "base initialization connects world managers to the same game and graph storage");
    boosts.world->definitions = {{4}};
    boosts.Reset();
    check(boosts.GetParent() == &owner && boosts.handles.size() == 1 &&
          !game.GetSignals().building_constructed.Empty(), "boost reset attaches to live construction signals");
    for (Id id : {1, 0}) game.ManagerInitializePlayer(id, -1);
    game.InitializeLocalPlayer();
    check(game.GetAliveMajors() == std::vector<Id>{1, 0}, "allocation order differs from turn order");
    eras.Reset();
    check(religion.parent == &owner && religion.GetMinimumFaithNextPantheon() == 25 &&
          session.GetParent() == &owner && session.EditParent() == &owner && world.congress.manager == &session &&
          emergencies.GetParent() == &owner && emergencies.EditParent() == &owner &&
          &emergencies.Session() == &session && &emergencies.diplomacy == &sessions &&
          emergencies.events == &emergency_events && session.emergency_manager == &emergencies &&
          !game.GetSignals().turn_phase_started.Empty() && !game.GetSignals().turn_phase_ended.Empty() &&
          !game.GetSignals().player_new_turn_phase_started.Empty(), "all slots exist before manager attachment");
    world.congress.turns_between_sessions = 20;
    session.rules.baseline = 2;
    for (Id id : game.GetAliveMajors()) session.players[id].id = id;
    sessions.players[0] = {};
    emergencies.signals.emplace_back(0, GameCore::Emergency::Instance{}, Emergency::start_event);
    std::vector<Hash> reports;
    emergencies.effects.report = [&](Hash kind, Id, Id, Id) { reports.push_back(kind); };
    game.GetSignals().player_turn_start.Emit(0);
    check(reports == std::vector<Hash>{Emergency::start_event, Emergency::update_event},
          "one first activation delivers one emergency start and update");
    emergencies.effects.report = {};
    world.congress.segments = {{{World::Congress::special, 1}}, {false, false}};
    int notices = 0;
    session.notify = [&](Id player, Hash kind) {
        check(player == 1 && kind == 0x7179594d, "activation uses the live player and special session");
        ++notices;
    };
    game.GetSignals().player_new_turn_phase_started.Emit(game.GameGetPlayer(1));
    check(notices == 1, "Congress receives one notification per activation");
    session.notify = {};
    auto& relations = *GameCore::Game::DiplomaticRelations::Edit(owner);
    GameCore::Player::Diplomacy a, b;
    a.player = 0;
    b.player = 1;
    relations.players[0] = &a;
    relations.players[1] = &b;
    relations.SetHasMet(0, 1, 1);
    relations.grievance_decay_rate = 4;
    relations.ChangeGrievanceScore(0, 1, 11, 0);
    fuel.definitions[0] = {4, 500};
    fuel.ConsumeResource(0, 0, 2, 3, true);
    auto& climate = *GameCore::Game::Climate::Manager::Edit(owner);
    int cleared = 0;
    auto detach = game.GetSignals().potential_trade_routes_cleared.Subscribe([&] {
        check(!routes.CountTempRoutes(), "preview destruction precedes the trade signal");
        ++cleared;
    });
    routes.temporary.emplace_back();
    quests.current = {{2, 1, 0, 3, 4, 1, 7, -1, -1}, {3, 1, 0, 3, 5, 2, 7, -1, -1}};
    GameCore::Map::River::Instance river{7, {3}, {{7, 1, 2, true}}};
    rivers.rivers = {&river};
    event_state.volcanoes.normal = {{2, 6, 5, {1}, {{6, 2, 1}}}};
    {
        auto& terrain = tiles.GetTerrainBuilder();
        check(terrain.volcanoes == &event_state.volcanoes && !terrain.owned_volcanoes &&
              features.m_syncArchive.variables[1].value == &event_state.volcanoes.normal &&
              features.m_syncArchive.variables[2].value == &event_state.volcanoes.wonders,
              "map features and random events share the archived volcano collections");
        const Hash names[]{1000, 2000, 3000};
        Map::Stream catalog{tiles};
        catalog.volcanoes = catalog.events = names;
        climate.ice = {{4, 1}};
        std::stringstream bytes;
        Serialization::OStream out{bytes, f.defs, {}, &catalog};
        Serialization::IStream in{bytes, f.defs, {}, nullptr, &catalog};
        check(features.Write(out), "write active event sites");
        event_state.volcanoes.normal.clear();
        climate.ice.clear();
        check(features.Read(in, unsigned(bytes.view().size())) && bytes.peek() == EOF &&
              terrain.IsVolcano(6) && event_state.volcanoes.GetVolcano(2) && event_state.volcanoes.GetVolcano(2)->plot == 6 &&
              climate.ice.size() == 1 && climate.ice.front().event == 1 && climate.ice.front().plot == 4,
              "feature read restores the active climate and event sites before turn processing");
        climate.ice.clear();
    }
    event_state.configured_realism = 3;
    event_state.choices.events = {{17}};
    std::vector<std::string> log;
    features.reports.revealed_state = [](int, int) { return 2; };
    features.reports.send = [&](const MapTurn::Report& report) {
        check(!report.active && climate.EditValues().first_resource_turn == -1, "map expiry before climate");
        log.emplace_back(report.type == MapTurn::Report::Type::eruption ? "eruption" : "flood");
    };
    rivers.reports = features.reports;
    people.report_timeline = [&] {
        check(climate.EditValues().first_resource_turn == 7 && routes.temporary.empty() && world.religion.pantheon_player == -1 &&
              quests.current.size() == 2 && people.turn == 8 && state.gameplay_changed,
              "map, climate and trade precede timeline and the report observes the dirty RNG");
        log.emplace_back("timeline");
    };
    eras.effects.era_changed = [&](Id, Id) {
        check(world.religion.pantheon_player == 1 && quests.completed.size() == 1 && event_state.choices.events.empty() &&
              a.GetGrievancesFromPlayer(1, relations) == 7 && !emergencies.signals.empty(),
              "religion, quests, events and grievance decay precede eras and emergency");
        log.emplace_back("era");
    };
    auto& economy = *GameCore::Game::Economic::Manager::Edit(owner);
    std::unique_ptr<GameCore::Game::Component::IInstance> replacement(
        owner.m_kComponentRegistry.at(owner.heroes_index).m_kCreator());
    auto& next_heroes = dynamic_cast<GameCore::Game::HeroesManager&>(*replacement);
    economy.capability = [&](Hash) {
        check(emergencies.signals.empty() && session.players[1].favor == 2 &&
              session.players[0].this_co2 == 2 && session.average_last_co2 == 1,
              "Congress consumes current emissions and awards favor before economy");
        log.emplace_back("economy");
        heroes.Uninitialize();
        owner.live.at(owner.heroes_index).instance = std::move(replacement);
        next_heroes.Initialize(&owner);
        return false;
    };
    next_heroes.track = [&](int turn, auto players, auto) {
        check(turn == 8 && players.size() == 2 && players[0].ePlayer == GameCore::PlayerTypes(1) &&
              players[1].ePlayer == GameCore::PlayerTypes(0),
              "hero manager receives the live major order");
        log.emplace_back("heroes");
    };
    turns.turn = 7;
    turns.new_game = false;
    turns.turn_complete = turns.advance_turn = true;
    state.gameplay_changed = false;
    const auto map_before = rng(f.map_rng);
    f.processor.players[0].valid = true;
    try {
        f.processor.BeginTurn(f);
        throw std::runtime_error("accepted another game's processor");
    } catch (const std::invalid_argument&) {}
    check(log.empty() && !state.gameplay_changed && routes.temporary.size() == 1,
          "foreign processor rejected before any world work");
    fallout.plots.resize(1);
    fallout.plots.front().turns = 2;
    turns.BeginTurn(f);
    check(world.fallout == &fallout && events->fallout == &fallout && fallout.plots.front().turns == 1,
          "world events and turn dispatch use the registered fallout manager");
    check(log == std::vector<std::string>{"eruption", "eruption", "flood", "timeline", "era", "economy", "heroes"} &&
          turns.turn == 8 && turns.ActivePlayer() == 0 && world.features.manager == &features &&
          events->rivers == &rivers && world.relations == &relations && world.economy == &economy &&
          world.hero_manager == &next_heroes, "ordered world activation resolves each receiver at its call site");
    check(people.GetAvailablePersonByClass(0) == 1 && state.gameplay.calls == 1 &&
          state.gameplay.seed == 0xc5531b80 && state.gameplay_changed && rng(f.map_rng) == map_before,
          "single first-turn timeline draw from the owned synchronous stream");
    check(world.trade == &routes && world.quest_manager == &quests && world.game_eras == &eras,
          "world turn resolves the registered managers");
    check(routes.turn == 8 && routes.ever_alive == game.GetWasEverAlive() && quests.turn == 8 &&
          quests.ever_alive == game.GetWasEverAlive() && quests.current.empty() &&
          quests.completed.front().m_iID == 4 && events->alive_players == game.GetAlive() &&
          events->alive_majors == game.GetAliveMajors() && climate.EditValues().realism == 3 &&
          event_state.GetExpectedGameTurns() == 500 && world.congress.era == 0 &&
          session.alive_majors == game.GetAliveMajors(), "current player lists and game settings");
    const auto after = rng(state.gameplay);
    state.gameplay_changed = false;
    routes.temporary.emplace_back();
    try {
        turns.BeginTurn(f);
        throw std::runtime_error("second begin accepted");
    } catch (const std::invalid_argument&) {}
    check(routes.temporary.size() == 1 && rng(state.gameplay) == after && !state.gameplay_changed,
          "rejected duplicate leaves the world and random streams alone");
    game.InitializeAliveState(1, false);
    game.InitializeLists();
    next_heroes.track = {};
    economy.capability = {};
    event_state.choices.events = {{9}};
    Simulation::Weather::Context weather{*events};
    events->weather = &weather;
    climate.weather = &weather;
    climate.map = &f.yields;
    events->definitions = {{.type = 0, .effect_operator = Simulation::RandomEvents::drought, .frequencies = {{3, 1.f}}}};
    climate.EditValues().droughts.emplace_back(0, 7, 3, 9, 3, 1, std::vector<Id>{3});
    climate.InitializeLists(8);
    capabilities.Initialize(Capabilities::Rules{});
    game.SetCurrentGameTurn(9);
    world.DoBeginTurn(9);
    check(routes.temporary.empty() && quests.turn == 9 && session.alive_majors == std::vector<Id>{0} &&
          session.players[0].favor == 2 && event_state.choices.events.size() == 1 &&
          events->alive_majors == game.GetAliveMajors() && climate.EditValues().ever_alive_majors == std::vector<Id>{1, 0} &&
          rng(state.gameplay) == after && !state.gameplay_changed && rng(f.map_rng) == map_before,
          "changed roster, disabled capabilities and initialized timeline consume no RNG");
    check(climate.GetDroughtModel().HaveActiveDrought() && f.yields.climate.droughts[0]->active,
          "disabled random events defer drought expiry");
    capabilities.Initialize(Capabilities::Rules{{0x72ce2afbu}});
    game.SetCurrentGameTurn(10);
    world.DoBeginTurn(10);
    check(!weather.HaveActiveDrought() && !climate.m_kValues.EditDroughtByID(0)->active &&
          !f.yields.climate.droughts[0]->active && events->features == &features,
          "world turn expires the same drought in climate, weather and plot yields");
    check(event_state.choices.GetTotalWeight() == 5000 && event_state.choices.events.size() == 2 &&
          events->history.empty() && state.gameplay_changed && state.gameplay.calls == 2 &&
          state.gameplay.seed == 0x1bc3e5b9 && rng(f.map_rng) == map_before,
          "roll 542 selects the no-event entry after the drought weight of ten");
    GameStream stream{game, f, state.pause, f.deals};
    bool analysis_live = false, analysis_released = false;
    stream.run = [&](S step) {
        if (step == S::unsubscribe_lua)
            analysis_live = !game.GetSignals().player_turn_start.Empty();
        if (step == S::uninitialize_operations)
            analysis_released = game.GetSignals().player_turn_start.Empty();
    };
    check(cleared == 2, "only nonempty trade previews signal at turn start");
    detach();
    auto signals = game.signals;
    sites.land_generated = true;
    fallout.plots.resize(1);
    graphs.techs.iteration.push_back(GameCore::TechTypes{0});
    stream.Uninitialize();
    check(analysis_live && analysis_released && signals->player_turn_start.Empty(),
          "Analysis survives component shutdown and detaches before operations and signal release");
    check(!tiles.GetTerrainBuilder().volcanoes && !tiles.GetTerrainBuilder().IsVolcano(6),
          "shutdown releases borrowed event sites and plot links");
    check(!sites.land_generated && fallout.plots.empty() && graphs.techs.iteration.empty() &&
          boosts.handles.empty() && boosts.requirements.empty() && signals->building_constructed.Empty(),
          "reverse shutdown clears gameplay managers");
    check(!grants.hero_manager && !eras.live_history && names.unit_parts.empty() &&
          next_heroes.handles.empty() && next_heroes.archive_id == UINT32_MAX &&
          signals->great_person_points.Empty() && signals->diplomatic_visibility_changed.Empty(),
          "shutdown removes manager subscriptions, live pointers and loaded name parts");
    check(!quests.meeting_signal && quests.completed.empty() && eras.listeners.handles.empty() &&
          signals->unit_destroyed.Empty() && !signals->trade && signals->game_era_changed.Empty() &&
          signals->turn_phase_started.Empty() && signals->turn_phase_ended.Empty() &&
          signals->player_new_turn_phase_started.Empty() && !world.congress.manager &&
          !session.emergency_manager && !emergencies.congress && religion.GetMinimumFaithNextPantheon() == INT32_MAX &&
          stats.archive_id == UINT32_MAX, "world shutdown releases subscriptions and resets the live records");
    tiles.InitializeComponents();
    check(tiles.GetTerrainBuilder().volcanoes == &event_state.volcanoes, "rebind registered event sites");
    owner.map.reset();
    check(!tiles.GetTerrainBuilder().volcanoes, "registry deletion detaches borrowed sites from a surviving map");
}

template<class T>
void add_definition(GameCore::Definition::DefinitionCollectionWithTypeIndex<T>& rows, Hash T::*field, Hash hash) {
    auto row = std::make_unique<T>();
    row.get()->*field = hash;
    row->SetCollectionIndex(rows.GetCount());
    rows.push_back(std::move(row));
}

GameCore::Definition::RepositoryTest stream_definitions(Fixture& f) {
    f.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    GameCore::Context::Globals::ms_pkCurrentContext = &f.context;
    return GameCore::Definition::RepositoryTest{*f.context.m_pkDefinitions};
}

using GameRelations = GameCore::Game::DiplomaticRelations;

std::string relation_bytes(const GameRelations& relations) {
    std::ostringstream bytes;
    Serialization::OStream out{bytes, {}, {}};
    out << relations;
    return bytes.str();
}

void appeal_record() {
    Fixture f;
    auto repo = stream_definitions(f);
    add_definition(repo.yields, &GameCore::Definition::Yield::m_YieldTypeHash, 0x81234567);
    std::ostringstream bytes, expected;
    Serialization::OStream out{bytes, {}, {}};
    for (int index : {0, int(0x81234567u), -2}) {
        GameCore::District::AppealYieldChange row{GameCore::YieldTypes(index), -3, 41};
        check(&(out << row) == &out, "appeal stream identity");
        for (int word : {15, index == -2 ? -1 : int(0x81234567u), -3, 41}) Write(expected, word);
    }
    check(bytes.str() == expected.str(), "appeal record index, hash and missing yield");
}

void diplomatic_relations() {
    Fixture f;
    auto repo = stream_definitions(f);
    namespace def = GameCore::Definition;
    add_definition(repo.wars, &def::War::m_WarTypeHash, 0xaabbccddu);
    add_definition(repo.alliances, &def::Alliance::m_AllianceTypeHash, 777);
    add_definition(repo.technologies, &def::Technology::hash, 888);

    check(Serialization::ValidateHash(0xaabbccddu, repo.wars) == 0xaabbccddu &&
          Serialization::ValidateHash(0, repo.wars) == 0xaabbccddu &&
          Serialization::ValidateHash(99, repo.wars) == UINT32_MAX, "war hash, ordinal and unresolved value");
    GameRelations game{3};
    GameCore::Player::Diplomacy players[3];
    for (Id id : {0, 1, 2}) {
        players[id].player = id;
        game.players[id] = &players[id];
    }
    auto& context = f.deal_context;
    Deals::Treaties treaties{game};
    context.treaties = &treaties;
    GameCore::Player::Treasury money{0};
    TreasuryInputs gold;
    GameCore::Player::Resources stock{Economic{100}, {}};
    for (Id id : {0, 1, 2}) context.players.emplace(id, Deals::Player{money, gold, stock});
    context.players.at(2).major = false;
    context.players.at(2).suzerain = 1;
    const auto before = rng(f.gameplay);
    const auto empty = relation_bytes(game);
    context.turn = 7;
    treaties.SetAtWar(context, 0, 2, 0); // Ordinal resolves to the War type hash.
    context.turn = 14;
    treaties.SetAtWar(context, 1, 0, 0);
    game.SetHasMet(1, 2, 3);
    game.SetIsAllied(1, 2, 0, 11);
    game.SetPermanentAlliance(1, 2, 5);
    game.SetResearchAgreementTech(1, 2, 0, 9);
    game.SetAllianceModifierAmount(1, 2, 0, -8);
    game.SetSharesSuzerain(1, 2, true, 10);
    game.SetJointWarTarget(1, 2, 0, 13);
    game.ChangeGrievanceAndTension(2, 0, 31, 4);
    game.pairs.at(game.index(2, 0)).holder_turn = 8;
    game.SetAlliesShareVisFlag(false);
    game.grievance_log.emplace_back(2, 0, 4, -31, "WHY", "ARG");
    game.grievance_log.emplace_back(1, 2, 6, 22, "", "");
    const auto saved = relation_bytes(game);
    std::ostringstream log;
    for (int field : {2, 16, 2, 0, -31, 4, 3}) Write(log, field);
    log << "WHY";
    Write(log, 3);
    log << "ARG";
    for (int field : {16, 1, 2, 22, 6, 0, 0}) Write(log, field);
    check(empty.size() == 360 && saved.substr(356) == log.str(), "v16 pair widths and grievance order");
    auto load = [&](const std::string& data) {
        std::istringstream bytes(data);
        Serialization::IStream in{bytes, {}, {}};
        in >> game;
        check(bytes.peek() == EOF, "diplomacy boundary");
    };
    int signals = 0;
    game.effects.signal = [&](auto, int, int, int) { ++signals; };
    load(empty);
    check(!game.HasMet(2, 0) && !players[0].met[2] && !players[1].allied[2] && !players[2].at_war[0] &&
          game.grievance_log.empty(), "empty reload clears both player views and log");
    load(saved);
    load(saved);
    check(!signals && relation_bytes(game) == saved && players[0].HasMet(2, game) && game.GetMetTurn(1, 2) == 3 &&
          players[1].allied[2] && players[0].at_war[1] && game.IsPermanentlyAllied(2, 1) &&
          game.GetDeclaredFriendshipTurn(2, 1) == 5 && game.GetDeclaredAllianceTurn(2, 1) == 11 &&
          game.GetAllianceModifierAmount(2, 1) == -8 && game.GetSharesSuzerainTurn(1, 2) == 10 &&
          game.GetJointWarTarget(2, 1) == 0 && game.GetGrievanceScore(0, 2) == -31 &&
          game.GetLastTensionIncreaseTurn(0, 2) == 4 && game.pairs[0].holder_turn == 8 &&
          !game.GetAlliesShareVisFlag() && game.grievance_log.size() == 2 &&
          game.grievance_log[0].detail == "ARG", "repeated load replaces the game tables without events");

    auto reject = [&](const std::string& data) {
        try { load(data); }
        catch (const std::runtime_error&) {
            check(relation_bytes(game) == saved, "rejected diplomatic data changed the live tables");
            return;
        }
        throw std::runtime_error("accepted malformed diplomatic record");
    };
    for (auto index : {0, 4, 8, 12, 144, 196, 328, 356, 360}) {
        auto damaged = saved;
        damaged[index] = char(127);
        reject(damaged);
    }
    reject(saved.substr(0, saved.size() - 1));

    repo.technologies.clear();
    repo.alliances.clear();
    for (Hash key : {889, 888}) add_definition(repo.technologies, &def::Technology::hash, key);
    for (Hash key : {778, 777}) add_definition(repo.alliances, &def::Alliance::m_AllianceTypeHash, key);
    load(saved);
    check(game.GetAllianceType(1, 2) == 1 && game.GetAllianceModifierType(2, 1) == 1 &&
          game.GetResearchAgreementTech(2, 1) == 1 && Hash(game.GetWarType(0, 2)) == 0xaabbccddu &&
          game.StartedWarWith(1, 0) && relation_bytes(game) == saved, "definition remapping and stable hashes");
    context.turn = 23;
    treaties.IndividualMakePeaceWith(context, 0, 2, true);
    treaties.IndividualMakePeaceWith(context, 0, 1, false);
    check(context.AtWar(0, 2) && context.AtWar(1, 0) && !signals, "minor protected by suzerain and recent war");
    context.turn = 24;
    treaties.IndividualMakePeaceWith(context, 0, 1, false);
    treaties.IndividualMakePeaceWith(context, 0, 2, false);
    check(!context.AtWar(0, 1) && !context.AtWar(0, 2) && !players[2].at_war[0] &&
          !game.StartedWarWith(1, 0) && game.GetWarChangedTurn(2, 0) == 24 && signals == 2 &&
          rng(f.gameplay) == before, "making peace with suzerain unlocks minor peace without RNG");
    repo.wars.clear();
    repo.technologies.clear();
    repo.alliances.clear();
    load(saved);
    check(!game.IsAtWar(0, 1) && !game.IsAllied(1, 2) && game.GetResearchAgreementTech(2, 1) == -1 &&
          game.GetWarChangedTurn(1, 0) == 14, "missing definitions become absent without losing turn stamps");
}

void archived_linked_records(std::istream&, Fixture&, bool);

// ff31 owner trace, call 175316. The standalone archive check can also
// use the three observed war keys and five alliance keys in catalog order.
void archived_relations(std::istream& in, const char* catalog, const char* war_capture) {
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> database(nullptr, sqlite3_close);
    auto fixture = std::make_unique<Fixture>();
    if (catalog) {
        sqlite3* raw{};
        const auto status = sqlite3_open_v2(catalog, &raw, 1, nullptr);
        database.reset(raw);
        check(!status, "open diplomacy gameplay catalog read-only");
        fixture->context.Initialize(nullptr, std::make_unique<Database::SQLiteConnection>(raw));
        fixture->context.StartupGame();
    } else {
        auto repo = stream_definitions(*fixture);
        namespace def = GameCore::Definition;
        for (Hash hash : {1133958949u, Hash(-82274681), 1348783716u})
            add_definition(repo.wars, &def::War::m_WarTypeHash, hash);
        for (Hash hash : {Hash(-768844443), 1086560305u, 1591607776u, Hash(-945164097), Hash(-686676514)})
            add_definition(repo.alliances, &def::Alliance::m_AllianceTypeHash, hash);
    }
    archived_linked_records(in, *fixture, catalog != nullptr);
    constexpr std::streamoff start = 72493107, end = 72688728;
    in.seekg(start);
    GameRelations game;
    GameCore::Player::Diplomacy first, second;
    first.player = 2;
    second.player = 63;
    game.players[2] = &first;
    game.players[63] = &second;
    Serialization::IStream stream{in, {}, {}};
    stream >> game;
    check(in.tellg() == end && game.player_count == 64 && game.pairs.size() == 2016 &&
          game.HasMet(63, 0) && game.StartedWarWith(63, 2) && game.GetWarType(2, 63) == 1133958949 &&
          game.GetWarChangedTurn(63, 1) == 334 && !game.IsAtWar(1, 63) &&
          game.GetGrievanceScore(2, 63) == 140 && game.GetTensionScore(63, 2) == 290 &&
          game.GetLastTensionIncreaseTurn(2, 63) == 362 && game.HasDeclaredFriendship(7, 16) &&
          game.IsInDefensivePact(7, 16) && game.GetAllianceType(7, 16) == 1 &&
          game.SharesSuzerain(0, 12) && game.GetSharesSuzerainTurn(12, 0) == 571 &&
          game.GetAllianceModifierAmount(8, 9) == -1 && game.grievance_log.empty(),
          "archived reverse triangular slots, signed grievances and independent changed turns");
    std::string bytes(end - start, 0);
    in.seekg(start);
    in.read(bytes.data(), bytes.size());
    check(relation_bytes(game) == bytes, "archived DiplomaticRelations bytes");
    std::cout << "Matched 195,621 DiplomaticRelations bytes.\n";
    if (!war_capture) return;

    GameCore::Player::Diplomacy sender, receiver;
    sender.player = 0;
    receiver.player = 1;
    game.players[0] = &sender;
    game.players[1] = &receiver;
    const auto before = rng(fixture->gameplay);
    auto compare = [&](bool war) {
        const auto name = war ? "after-core.bin" : "before-core.bin";
        std::ifstream capture(std::filesystem::path(war_capture) / name, std::ios::binary);
        const auto offset = war ? 1123719 : 1123765;
        std::string body(war ? 195685 : 195621, 0);
        capture.seekg(offset);
        capture.read(body.data(), body.size());
        check(capture.get() == 3, "trade-war diplomacy boundary before Gossip v3");
        std::istringstream input(body);
        Serialization::IStream reader{input, {}, {}};
        reader >> game;
        check(input.peek() == EOF && relation_bytes(game) == body && sender.HasMet(1, game) &&
              game.IsAtWar(0, 1) == war && sender.at_war[1] == war && receiver.at_war[0] == war &&
              game.StartedWarWith(0, 1) == war && game.GetGrievanceScore(1, 0) == (war ? 150 : 0) &&
              game.GetTensionScore(0, 1) == (war ? 150 : 0) && game.GetNumGrievanceLogEntries() == int(war) &&
              rng(fixture->gameplay) == before, "trade-war archive replaces live player relations and log");
        if (war) {
            const auto& entry = game.grievance_log.front();
            check(entry.player == 1 && entry.other == 0 && entry.amount == 150 && entry.turn == 1 &&
                  entry.reason == "LOC_DIPLO_GRIEVANCE_LOG_WAR_DECLARED" && entry.detail.IsEmpty(),
                  "recorded declaration grievance");
        }
    };
    compare(false);
    compare(true);
    compare(false);
    std::cout << "Matched trade-war diplomacy before and after declaration and on reload.\n";
}

void add_inventory_type(GameCore::Definition::WMDCollection& rows, const char* name) {
    auto row = std::make_unique<GameCore::Definition::WMD>();
    row->SetWeaponType(name);
    row->SetCollectionIndex(rows.GetCount());
    rows.push_back(std::move(row));
}

void inventory_stream() {
    Fixture f;
    auto repo = stream_definitions(f);
    add_inventory_type(repo.inventory, "WMD_NUCLEAR_DEVICE");
    add_inventory_type(repo.inventory, "WMD_THERMONUCLEAR_DEVICE");
    const auto first = repo.inventory.At(0)->GetTypeHash(), second = repo.inventory.At(1)->GetTypeHash();
    auto& owner = f.game.players[0];
    GameCore::Player::WMDs state{&owner};
    state.Initialize(&owner);
    const auto before = rng(f.gameplay);
    std::stringstream bytes;
    Serialization::IStream input{bytes, f.defs, {}};
    auto words = [](std::ostream& out, auto... values) { (Write(out, values), ...); };
    words(bytes, 1, 3, second, 8, UINT32_MAX, 12, first, -7);
    words(bytes, 1, 1, first, 0);
    input >> state;
    check(state.GetWMDs()[0] == -7 && state.GetWMDs()[1] == 8, "inventory follows definition keys");
    input >> state;
    std::ostringstream expected, output;
    words(expected, 1, 2, first, 0, second, 8);
    Serialization::OStream save{output, f.defs, {}};
    save << state;
    check(output.view() == expected.view(), "inventory writes in definition order and keeps omitted values");
    for (std::size_t i = 0; i < expected.view().size(); ++i) {
        std::istringstream short_body(expected.str().substr(0, i));
        Serialization::IStream cut{short_body, f.defs, {}};
        try { cut >> state; }
        catch (const std::runtime_error&) { continue; }
        throw std::runtime_error("accepted a truncated inventory");
    }
    check(rng(f.gameplay) == before, "inventory record consumed a random draw");
}

void stats_eras() {
    Fixture f;
    auto repo = stream_definitions(f);
    auto& units = repo.units;
    auto& buildings = repo.buildings;
    using Unit = GameCore::Definition::Unit;
    using Building = GameCore::Definition::Building;
    add_definition(units, &Unit::m_UnitTypeHash, 111);
    add_definition(units, &Unit::m_UnitTypeHash, 222);
    add_definition(buildings, &Building::m_BuildingTypeHash, 333);
    GameCore::Game::Stats stats;
    stats.unit_count = 2;
    stats.building_count = 1;
    stats.Reset();
    stats.constructed = {4, 9};
    stats.buildings.counts = {6};
    stats.alliances = 3;
    stats.emergency_alliances = 2;
    stats.free_cities = 7;
    stats.smallest = 1;
    stats.largest = 4;
    stats.average = 2.5f;
    stats.killed = 91;
    std::stringstream bytes;
    bytes << stats;
    bytes.put('!');
    units.clear();
    add_definition(units, &Unit::m_UnitTypeHash, 222);
    add_definition(units, &Unit::m_UnitTypeHash, 444);
    stats.buildings.fallback = 100;
    bytes >> stats;
    check(bytes.get() == '!' && stats.constructed == std::vector<int>{9, 0} &&
          stats.buildings.GetNumBuildingsBuilt(0) == 6 && !stats.buildings.fallback &&
          stats.alliances == 3 && stats.emergency_alliances == 2 && stats.free_cities == 7 &&
          stats.smallest == 1 && stats.largest == 4 && stats.average == 2.5f && stats.killed == 91,
          "Stats resets, skips missing unit hashes and follows reordered definitions");
    auto reject = [](std::string data, auto& target) {
        std::istringstream in(data);
        try {
            in >> target;
        } catch (const std::runtime_error&) {
            return;
        }
        throw std::logic_error("accepted malformed game record");
    };
    reject(bytes.str().substr(0, 62), stats);
    reject(std::string(4, 0), stats);

    f.config.eras = {{111, 0}, {222, 1}};
    GameCore::Game::GreatPeople people;
    Score::Eras scores;
    GameCore::Game::Eras eras{f.game, people, f.techs, f.culture, scores};
    eras.Reset();
    people.current_era = 1;
    eras.start_turn = 23;
    eras.countdown = 6;
    eras.player_eras_changed = eras.thresholds_calculated = true;
    eras.dark[63] = eras.golden[0] = true;
    using Choice = GameCore::CommemorationTypes;
    using Type = GameCore::Definition::CommemorationType;
    auto& options = repo.options;
    add_definition(options, &Type::m_CommemorationTypeHash, 555);
    add_definition(options, &Type::m_CommemorationTypeHash, 666);
    auto& row = eras.choices[63];
    row.vCommemorateOptions = {Choice(1), Choice(0)};
    row.vActiveCommemorations = {Choice(0)};
    row.vComplimentOptions = {-2, 37};
    row.iNumAllowedCommemorations = 3;
    scores.current[63].vEraScores = {17};
    scores.current[63].iEraScorePerCityReligionConversion = 12;
    scores.current[63].iEraScorePerUnitPromotionEarned = 13;
    scores.previous[63].vEraScores[21] = 11;
    eras.older_scores[63].vEraScores[2] = 10;
    eras.thresholds[63].iGoldenAgeBaseThreshold = 50;
    eras.thresholds[63].iBaseline = 35;
    eras.thresholds[63].vThresholdShifts = {-4};
    eras.previous_thresholds[63].iDarkAgeBaseThreshold = 30;
    eras.previous_thresholds[63].vThresholdShifts.resize(12, 0);
    eras.previous_thresholds[63].vThresholdShifts[11] = 100;
    eras.credits[63] = 2;
    eras.always_allowed[63] = 3;
    scores.extra_per_pride_moment[63] = 4;
    scores.minimum_for_extra[63] = 5;
    std::stringstream saved;
    saved << eras;
    saved.put('!');
    eras.Reset();
    options.clear();
    add_definition(options, &Type::m_CommemorationTypeHash, 666);
    add_definition(options, &Type::m_CommemorationTypeHash, 555);
    std::swap(f.config.eras[0], f.config.eras[1]);
    saved >> eras;
    const auto& loaded = eras.choices[63];
    check(saved.get() == '!' && eras.GetCurrentEra() == GameCore::EraTypes(0) && !f.techs.current_era && !f.culture.current_era &&
          eras.start_turn == 23 && eras.countdown == 6 && eras.player_eras_changed && eras.thresholds_calculated &&
          eras.HasDarkAge(63) && eras.HasGoldenAge(0) &&
          loaded.vCommemorateOptions == GameCore::Game::Eras::CommemorateOptions{Choice(0), Choice(1)} &&
          loaded.vActiveCommemorations.front() == Choice(1) && loaded.vComplimentOptions[1] == 37 &&
          loaded.iNumAllowedCommemorations == 3, "Eras restores definition hashes and ordered choices");
    check(scores.current[63].vEraScores.size() == 22 && scores.GetPlayerCurrentScore(63) == 17 &&
          scores.current[63].iEraScorePerCityReligionConversion == 12 &&
          scores.current[63].iEraScorePerUnitPromotionEarned == 13 && scores.GetPlayerPreviousScore(63) == 11 &&
          eras.older_scores[63].GetTotalScore() == 10 && eras.thresholds[63].GetBaseline() == 35 &&
          eras.thresholds[63].vThresholdShifts.size() == 11 && eras.GetPlayerGoldenAgeThreshold(63) == 46 &&
          eras.GetPlayerPreviousDarkAgeThreshold(63) == 30 && eras.credits[63] == 2 && eras.always_allowed[63] == 3 &&
          scores.extra_per_pride_moment[63] == 4 && scores.minimum_for_extra[63] == 5,
          "three score generations, modifiers, threshold shift widths and player counters");
    auto damaged = saved.str();
    damaged[18] = 63;
    reject(damaged, eras);
    damaged = saved.str();
    damaged[158] = 0;
    reject(damaged, eras);
    reject(saved.str().substr(0, saved.str().size() - 2), eras);
}

// Isolate the two records on either side of the already verified History v2 body.
void archived_plot_records(std::istream& in, Fixture& f) {
    auto repo = stream_definitions(f);
    // Observed hashes with synthetic indices. The checkpoint map is 106 by 66.
    for (Hash key : {0x53804a82u, 0xe7d909feu, 0x91a5c357u, 0x3293c0c9u, 0xa503a0d0u})
        add_definition(repo.eras, &GameCore::Definition::Era::m_EraTypeHash, key);
    Simulation::Map::LiveCityMap grid{106, 66, true, false};
    GameCore::Map::Improvement::Yields yields{grid, f.defs};
    GameCore::Map::Improvement::Builder builder{f.cities, yields};
    GameCore::Map::Player::Visibility::Manager sight{f.game};
    Harvest::World harvest{builder, sight};
    Relics::Rules rules;
    Relics::Culture works{f.gameplay, rules};
    GameCore::Game::NationalParks parks{builder};
    GameCore::Game::Archaeology sites{harvest, works, 7};
    GameCore::Game::Fallout::Manager fallout{grid};
    const auto before = rng(f.gameplay);
    auto compare = [&](std::streamoff begin, std::streamoff end, auto& manager) {
        in.seekg(begin);
        Serialization::IStream reader{in, f.defs, {}};
        reader >> manager;
        check(in.tellg() == end, "checkpoint plot manager boundary");
        std::ostringstream bytes;
        Serialization::OStream writer{bytes, f.defs, {}};
        writer << manager;
        std::string original(end - begin, 0);
        in.seekg(begin);
        in.read(original.data(), original.size());
        check(original == bytes.str(), "checkpoint plot manager bytes");
    };
    compare(71573103, 71573526, parks);
    compare(72485525, 72489887, sites);
    compare(73219919, 73282899, fallout);
    check(parks.GetCount() == 7 && parks.GetNationalParkName(grid.GetPlotXY(1910)) == "Olonets National Park" &&
          parks.GetNationalParkName(grid.GetPlotXY(1890)) == "Jönköping National Park" &&
          builder.tiles.at(1910).national_park, "checkpoint park indices and UTF-8 names");
    check(sites.records.size() == 136 && sites.GetObjectAtPlot(grid.GetPlotIndex(105, 29)) == 0 &&
          sites.land_generated && sites.sea_generated && sites.records[0].first_player == 15 &&
          sites.records[0].second_player == 63 && sites.records[1].second_era == -1,
          "checkpoint acting and target players and site generation");
    check(fallout.plots.size() == 6996 && !fallout.GetReactorCount() && fallout.GetFalloutDamageOverride() == -1 &&
          !fallout.HasFallout(6995) && rng(f.gameplay) == before, "checkpoint inactive fallout and RNG");
    std::cout << "Matched 423 National Parks, 4,362 Archaeology and 62,980 Fallout bytes.\n";
}

void archived_stats_eras(std::istream& in, Fixture& f) {
    auto repo = stream_definitions(f);
    constexpr std::streamoff stats_start = 71573526, history_start = 71575366;
    constexpr std::streamoff eras_start = 72439167, eras_end = 72485525;
    // Recover definition order from the archive keys only. Values are checked separately.
    in.seekg(stats_start + 4);
    auto catalog = [&](auto& rows, auto field, Hash expected) {
        Hash count, key;
        MessageStream::Read(in, count);
        check(count == expected, "archive definition count");
        for (; count; --count) {
            MessageStream::Read(in, key);
            add_definition(rows, field, key);
            in.ignore(4);
        }
    };
    catalog(repo.units, &GameCore::Definition::Unit::m_UnitTypeHash, 116);
    catalog(repo.buildings, &GameCore::Definition::Building::m_BuildingTypeHash, 109);
    auto compare = [&](std::streamoff start, std::streamoff end, auto& component) {
        in.seekg(start);
        in >> component;
        check(in.tellg() == end, "archive record boundary");
        std::ostringstream out;
        out << component;
        std::string original(end - start, 0);
        in.seekg(start);
        in.read(original.data(), original.size());
        check(out.str() == original, "archive record re-encoding");
    };
    GameCore::Game::Stats stats;
    stats.unit_count = 116;
    stats.building_count = 109;
    compare(stats_start, history_start, stats);
    check(stats.buildings.GetNumBuildingsBuilt(0) == 243 && stats.buildings.GetNumBuildingsBuilt(1) == 64 &&
          !stats.GetNumUnitsKilled(), "archived game counts");
    f.config.eras = {{0x81393e1d, 0}};
    for (Hash key : {0xc4e88fc6u, 0x4382e748u, 0x0d5d1328u, 0x27f4292du, 0xb0c4eb12u, 0x2ba6c4d6u,
                     0xdaf51617u, 0x5b26c5b8u, 0xc4fb7059u, 0xf44f6976u, 0x7186473bu})
        add_definition(repo.options, &GameCore::Definition::CommemorationType::m_CommemorationTypeHash, key);
    GameCore::Game::GreatPeople people;
    Score::Eras scores;
    GameCore::Game::Eras eras{f.game, people, f.techs, f.culture, scores};
    compare(eras_start, eras_end, eras);
    check(eras.start_turn == 418 && eras.countdown == -1 && eras.choices[0].vCommemorateOptions.size() == 4 &&
          scores.GetPlayerCurrentScore(0) == 185 && scores.GetPlayerPreviousScore(0) == 143 &&
          eras.older_scores[0].GetTotalScore() == 139 && eras.thresholds[0].GetBaseline() == 143,
          "archived player choices, scores and thresholds");
    std::cout << "Matched 1,840 Stats and 46,358 Eras bytes.\n";
}

void people_religion() {
    auto filter = []<class T>() {
        eastl::vector<T> values{T(-1), T(3), T(-2), T(-1), T(3), T(-1)};
        Serialization::RemoveNullTypes(values);
        check(values == eastl::vector<T>{T(3), T(-2), T(3)}, "remove only null types in order");
        values.clear();
        Serialization::RemoveNullTypes(values);
        check(values.empty(), "empty type list");
    };
    filter.operator()<GameCore::BeliefTypes>();
    filter.operator()<GameCore::BuildingTypes>();
    filter.operator()<GameCore::UnitTypes>();
    Fixture f;
    auto repo = stream_definitions(f);
    namespace def = GameCore::Definition;
    add_definition(repo.classes, &def::GreatPersonClass::m_GreatPersonClassTypeHash, 501);
    add_definition(repo.classes, &def::GreatPersonClass::m_GreatPersonClassTypeHash, 502);
    add_definition(repo.individuals, &def::GreatPersonIndividual::m_GreatPersonIndividualTypeHash, 601);
    add_definition(repo.eras, &def::Era::m_EraTypeHash, 701);
    add_definition(repo.religions, &def::Religion::m_ReligionTypeHash, 801);
    add_definition(repo.beliefs, &def::Belief::m_BeliefTypeHash, 901);
    add_definition(repo.buildings, &def::Building::m_BuildingTypeHash, 1001);
    add_definition(repo.units, &def::Unit::m_UnitTypeHash, 1101);
    GameCore::Game::GreatPeople people;
    people.classes.resize(2);
    people.Reset();
    people.timeline_initialized = true;
    people.present[0] = {0, 3, 0, 0, 45, 21};
    people.present[1] = {1, 4, 0, 0, 70, 9};
    people.rejections.emplace_back(0, 4);
    people.guarantees.emplace_back(0, 5, 0);
    std::stringstream bytes;
    bytes << people;
    check(bytes.str().size() == 113, "Great People v5 entry widths");
    repo.classes.clear();
    add_definition(repo.classes, &def::GreatPersonClass::m_GreatPersonClassTypeHash, 503);
    add_definition(repo.classes, &def::GreatPersonClass::m_GreatPersonClassTypeHash, 501);
    people.Reset();
    bytes >> people;
    check(bytes.peek() == EOF && people.timeline_initialized && !people.IsClassAvailable(GameCore::GreatPersonClassTypes(0)) &&
          people.GetAvailablePersonByClass(1) == 0 && people.present.at(1).person_class == 1 &&
          people.present.at(1).cost == 45 && people.present.at(1).turn == 21 &&
          people.GetNumActiveClaims(3) == 1 && !people.GetNumActiveClaims(4) &&
          people.rejections.at(0).individual == 0 && people.rejections.at(0).player == 4 &&
          people.guarantees.at(0).person_class == 1 && people.guarantees.at(0).player == 5 &&
          people.guarantees.at(0).era == 0, "remap present and guarantee classes, consume a removed class");

    World::Religion world;
    GameCore::Game::Religion religion(f.map, f, world);
    religion.Reset();
    auto& founded = religion.religions.Edit().emplace_back();
    founded.type = 0;
    founded.founder = 6;
    founded.founded_turn = 18;
    founded.holy_city = {4, 3};
    founded.custom_name = "Daybreak";
    founded.beliefs = {GameCore::BeliefTypes{0}, GameCore::BeliefTypes{-1}, GameCore::BeliefTypes{0}};
    founded.enabled_buildings = {GameCore::BuildingTypes{-1}, GameCore::BuildingTypes{0}};
    founded.enabled_units = {GameCore::UnitTypes{0}, GameCore::UnitTypes{-1}};
    founded.anyone_condemns_favor = -3;
    founded.condemn_prohibited = true;
    founded.auto_spreads = true;
    founded.envoy_pressure = 12;
    std::stringstream faith;
    faith << religion;
    religion.Reset();
    faith >> religion;
    const auto* row = religion.GetReligionCreatedByPlayer(6);
    check(faith.peek() == EOF && row && row->type == 0 && row->founded_turn == 18 &&
          row->holy_city == PlotCoord{4, 3} && row->custom_name == "Daybreak" &&
          row->beliefs == GameCore::Game::BeliefList{GameCore::BeliefTypes{0}, GameCore::BeliefTypes{0}} && row->enabled_buildings == GameCore::Game::ReligiousBuildingList{GameCore::BuildingTypes{0}} &&
          row->enabled_units == GameCore::Game::ReligiousUnitList{GameCore::UnitTypes{0}} && row->anyone_condemns_favor == -3 &&
          row->condemn_prohibited && row->auto_spreads && !row->awards_envoy && row->envoy_pressure == 12,
          "ReligionData retains ordered duplicates but removes null types from each definition list");

    auto reject = [](auto& target, std::string bad) {
        std::istringstream in(bad);
        try {
            in >> target;
        } catch (const std::runtime_error&) {
            return;
        }
        throw std::runtime_error("accepted malformed world record");
    };
    reject(people, bytes.str().substr(0, 112));
    reject(people, bytes.str().replace(5, 4, 4, char(0xff)));
    reject(people, bytes.str().replace(17, 4, 4, char(0)));
    reject(religion, faith.str().substr(0, faith.str().size() - 1));
    reject(religion, faith.str().replace(16, 4, 4, char(0)));
    reject(religion, faith.str().replace(40, 4, 4, char(0xff)));
}

// Captured owner ranges. Only the test catalog uses the observed keys, with
// synthetic scalar indices and the original class order for the present array.
void archived_people_religion(std::istream& in, Fixture& f) {
    auto repo = stream_definitions(f);
    namespace def = GameCore::Definition;
    constexpr std::streamoff faith_start = 4695864, faith_end = 4696361;
    constexpr std::streamoff people_start = 71497442, people_end = 71502203;
    auto key = [&] {
        Hash value;
        MessageStream::Read(in, value);
        return value;
    };
    auto install = [&](auto& rows, auto field) {
        const auto hash = key();
        if (!rows.Find(hash)) add_definition(rows, field, hash);
    };
    auto list = [&](auto& rows, auto field) {
        const auto count = key();
        check(count <= 4, "captured religious definition count");
        for (Hash i = 0; i < count; ++i) install(rows, field);
    };
    auto compare = [&](std::streamoff start, std::streamoff end, auto& manager) {
        in.seekg(start);
        in >> manager;
        check(in.tellg() == end, "captured Game component boundary");
        std::ostringstream out;
        out << manager;
        std::string original(end - start, 0);
        in.seekg(start);
        in.read(original.data(), original.size());
        check(out.str() == original, "captured Game component bytes");
    };
    in.seekg(faith_start + 12);
    check(key() == 7, "captured religion count");
    for (int i = 0; i < 7; ++i) {
        in.ignore(4);
        install(repo.religions, &def::Religion::m_ReligionTypeHash);
        in.ignore(16);
        check(!key(), "captured custom name");
        list(repo.beliefs, &def::Belief::m_BeliefTypeHash);
        list(repo.buildings, &def::Building::m_BuildingTypeHash);
        list(repo.units, &def::Unit::m_UnitTypeHash);
        in.ignore(11);
    }
    World::Religion world;
    GameCore::Game::Religion religion(f.map, f, world);
    compare(faith_start, faith_end, religion);
    const auto* first = religion.GetReligionCreatedByPlayer(10);
    check(world.pantheon_player == -1 && religion.GetMinimumFaithNextPantheon() == 25 &&
          religion.GetReligions().size() == 7 && religion.GetReligions()[2].envoy_pressure == 200 &&
          first && first->GetNumBeliefs() == 4 && first->holy_city == PlotCoord{55, 46} &&
          religion.IsUnitEnabledByThisReligion(0, 0),
          "captured holy city effects and founder");
    in.seekg(people_start + 5);
    check(key() == 159, "captured past timeline size");
    for (int i = 0; i < 159; ++i) {
        in.ignore(4);
        install(repo.individuals, &def::GreatPersonIndividual::m_GreatPersonIndividualTypeHash);
        in.ignore(4);
        install(repo.eras, &def::Era::m_EraTypeHash);
        in.ignore(12);
    }
    check(key() == 9, "captured class count");
    for (int i = 0; i < 9; ++i) {
        install(repo.classes, &def::GreatPersonClass::m_GreatPersonClassTypeHash);
        in.ignore(28);
    }
    GameCore::Game::GreatPeople people;
    people.classes.resize(9);
    people.Reset();
    compare(people_start, people_end, people);
    check(people.timeline_initialized && people.past.timeline.size() == 159 &&
          people.GetPersonBeenRecruitedBy(0) == 10 && people.past.timeline.front().turn == 36 &&
          people.past.timeline.back().turn == 440 && people.GetNumActiveClaims(-1) == 9 &&
          people.rejections.empty() && people.guarantees.empty(), "captured timeline, claims and recruitment");
    std::cout << "Matched 497 Religion and 4,761 Great People bytes.\n";
}

void add_hero(GameCore::Definition::HeroClassCollection& rows, const char* name) {
    auto row = std::make_unique<GameCore::Definition::HeroClass>();
    row->SetHeroClassType(name);
    row->SetCollectionIndex(rows.GetCount());
    rows.push_back(std::move(row));
}

void add_society(GameCore::Definition::SecretSocietyCollection& rows, const char* name) {
    auto row = std::make_unique<GameCore::Definition::SecretSociety>();
    row->SetSecretSocietyType(name);
    row->SetCollectionIndex(rows.GetCount());
    rows.push_back(std::move(row));
}

void heroes_societies() {
    using GameCore::PlayerTypes;
    using GameCore::SecretSocietyTypes;
    Fixture f;
    auto repo = stream_definitions(f);
    const auto before = rng(f.gameplay);
    add_hero(repo.heroes, "HERO_A");
    add_hero(repo.heroes, "HERO_B");
    PlayerEffects::Grants projects{f.game.players[0]};
    GameCore::Player::Congress congress{};
    GameCore::Player::Stats stats{f.grants.State(0).treasury, congress};
    stats.constructed = {3};
    GameCore::Game::HeroesManager heroes{f.transfers.pressure};
    const GameCore::Game::HeroesManager::HeroTrackingData blank_hero;
    const GameCore::Game::HeroesManager::PlayerHeroesTrackingData blank_player;
    check(blank_hero.eClass == GameCore::HeroClassTypes(-1) && blank_hero.eClaimPlayer == PlayerTypes(-1) &&
          !blank_hero.iNumDiscoveries && !blank_hero.iNumAppearances && blank_player.ePlayer == PlayerTypes(-1) &&
          !blank_player.iNumDiscovered && !blank_player.iNumClaimed && !blank_player.iNumRecalled,
          "hero tracking starts with invalid identities and zero counters");
    heroes.classes[0].unit = 0;
    heroes.classes[1].unit = 1;
    heroes.claimants = {-1, 0};
    heroes.valid = {true, false};
    std::stringstream bytes;
    Serialization::OStream out{bytes, {}, {}};
    out << heroes;
    std::ostringstream expected;
    for (Hash word : {3u, 2u, MakeHash("HERO_A"), UINT32_MAX, MakeHash("HERO_B"), 0u, 2u, MakeHash("HERO_A")})
        Write(expected, word);
    Write(expected, true);
    Write(expected, MakeHash("HERO_B"));
    Write(expected, false);
    check(bytes.str() == expected.str(), "hero claims precede separately keyed byte flags");
    repo.heroes.clear();
    add_hero(repo.heroes, "HERO_B");
    add_hero(repo.heroes, "HERO_C");
    heroes.claimants = {-1, 7};
    heroes.valid = {true, true};
    Serialization::IStream in{bytes, {}, {}};
    in >> heroes;
    check(heroes.GetHeroClaimPlayer(0) == 0 && !heroes.IsHeroClassValid(0) &&
          heroes.GetHeroClaimPlayer(1) == 7 && heroes.IsHeroClassValid(1),
          "removed hero hashes consumed and omitted destinations preserved");
    auto& owner = heroes.players.try_emplace(0, heroes, 0, projects, stats).first->second;
    owner.discovered = {true, false};
    bool tracked = false;
    heroes.track = [&](int turn, auto players, auto rows) {
        tracked = turn == 8 && players.size() == 1 && rows.size() == 2 &&
            players[0].iNumClaimed == 1 && players[0].iNumRecalled == 2 &&
            rows[0].eClaimPlayer == PlayerTypes(0) && rows[0].iNumAppearances == 3 &&
            rows[1].eClaimPlayer == PlayerTypes(-1);
    };
    const Id majors[] = {0};
    heroes.DoTurn(8, majors);
    check(tracked && rng(f.gameplay) == before, "tracking uses the loaded claimant without drawing");

    auto reject = [](auto& target, std::string raw) {
        std::istringstream stream(raw);
        Serialization::IStream input{stream, {}, {}};
        try { input >> target; }
        catch (const std::runtime_error&) { return; }
        throw std::runtime_error("accepted malformed hero or society row");
    };
    reject(heroes, bytes.str().substr(0, 37));
    reject(heroes, bytes.str().replace(0, 4, 4, char(0)));
    reject(heroes, bytes.str().replace(37, 1, 1, char(2)));
    reject(heroes, bytes.str().replace(4, 4, 4, char(0xff)));

    add_society(repo.societies, "SOCIETY_A");
    GameCore::Game::SecretSocietyManager societies;
    auto& row = societies.societies.emplace_back(SecretSocietyTypes(0));
    row.level = 3;
    row.turn = 14;
    row.location = {12, 9};
    row.members = {PlayerTypes(5), PlayerTypes(5)};
    row.aware = {PlayerTypes(5), PlayerTypes(1), PlayerTypes(4)};
    auto copy = row;
    GameCore::Game::SecretSociety assigned;
    assigned = copy;
    copy.members.clear();
    GameCore::Game::SecretSociety moved(std::move(assigned));
    copy = std::move(moved);
    check(copy.members == row.members && copy.aware == row.aware && copy.level == 3 &&
          copy.location == row.location && copy.turn == row.turn && copy.type == row.type &&
          copy.members.data() != row.members.data(), "society copy and move retain independent player lists");
    std::stringstream records;
    Serialization::OStream save{records, {}, {}};
    save << societies;
    std::ostringstream wire;
    for (Hash word : {1u, 1u, 1u, MakeHash("SOCIETY_A"), 3u, 14u, 12u, 9u, 2u, 5u, 5u, 3u, 5u, 1u, 4u})
        Write(wire, word);
    check(records.str() == wire.str(), "society versions, founding data and ordered player lists");
    repo.societies.clear();
    add_society(repo.societies, "SOCIETY_B");
    add_society(repo.societies, "SOCIETY_A");
    Serialization::IStream load{records, {}, {}};
    load >> societies;
    const auto* loaded = societies.GetSociety(1);
    check(loaded && loaded->level == 3 && loaded->turn == 14 && loaded->location == copy.location &&
          loaded->members == copy.members && loaded->aware == copy.aware && societies.IsAware(1, 1) &&
          societies.GetNumPlayersInSociety(1) == 2 && rng(f.gameplay) == before, "society hash remap and duplicates");
    societies.societies.emplace_back(SecretSocietyTypes(0));
    records.seekg(0);
    load >> societies;
    check(societies.societies.size() == 1 && societies.GetNumPlayersInSociety(1) == 2,
          "repeated load replaces every existing society");
    repo.societies.clear();
    records.seekg(0);
    load >> societies;
    check(societies.societies.front().type == SecretSocietyTypes(-1) &&
          societies.societies.front().aware == copy.aware, "unknown society keeps its payload");
    reject(societies, records.str().substr(0, 59));
    check(societies.societies.size() == 1 && societies.societies[0].members == copy.members &&
          societies.societies[0].aware.size() == 3, "interrupted player read leaves the appended slot");
    reject(societies, records.str().replace(4, 4, 4, char(0xff)));
    check(societies.societies.empty(), "societies clear before the incoming count");
    reject(societies, records.str().replace(8, 4, 4, char(0)));
    reject(societies, records.str().replace(32, 4, 4, char(0xff)));
}

void archived_heroes_societies(std::istream& in, Fixture& f) {
    stream_definitions(f);
    GameCore::Game::SecretSocietyManager societies;
    GameCore::Game::HeroesManager heroes{f.transfers.pressure};
    constexpr std::streamoff start = 73282899;
    in.seekg(start);
    std::string raw(20, 0);
    in.read(raw.data(), raw.size());
    std::istringstream bytes(raw);
    Serialization::IStream load{bytes, {}, {}};
    load >> societies >> heroes;
    std::ostringstream encoded;
    Serialization::OStream save{encoded, {}, {}};
    save << societies << heroes;
    check(societies.societies.empty() && heroes.claimants.empty() && heroes.valid.empty() &&
          bytes.peek() == EOF && encoded.str() == raw, "empty captured Societies and Heroes before Economy");
    std::cout << "Matched 8 Secret Society and 12 Heroes bytes.\n";
}

namespace SavedGossip = GameCore::Game::Gossip;
using CityEvent = SavedGossip::OccurrenceInstance<SavedGossip::CityData, GameCore::GossipTypes::GOSSIP_FOUND_CITY>;

std::shared_ptr<CityEvent> city_event(int turn, unsigned city) {
    auto item = std::make_shared<CityEvent>(GameCore::PlayerTypes(1));
    item->m_iGameTurn = turn;
    item->data.cityID = city;
    return item;
}

void linked_records() {
    Fixture f;
    auto repo = stream_definitions(f);
    const auto before = rng(f.gameplay);
    const auto encode = [&](const auto& value) {
        std::ostringstream bytes;
        Serialization::OStream out{bytes, f.defs, {}};
        out << value;
        return bytes.str();
    };
    const auto decode = [&](auto& value, const std::string& data) {
        std::istringstream bytes(data + '!');
        Serialization::IStream in{bytes, f.defs, {}};
        in >> value;
        check(bytes.get() == '!', "linked component alignment");
    };
    const auto reject = [&](auto& value, const std::string& data) {
        std::istringstream bytes(data);
        Serialization::IStream in{bytes, f.defs, {}};
        try {
            in >> value;
        } catch (const std::runtime_error&) {
            return;
        }
        throw std::logic_error("accepted malformed linked record");
    };

    namespace def = GameCore::Definition;
    using Kind = Simulation::Congress::TargetKind;
    using Ballot = GameCore::Congress::Resolution;
    GameCore::Congress::Manager session;
    session.accumulate_start_votes = 7;
    session.established_turns = 11;
    session.last_regular = 10;
    session.last_special = 6;
    session.alive_majors = {0, 63};
    add_definition(repo.discussions, &def::Discussion::m_DiscussionTypeHash, 3001);
    add_definition(repo.discussions, &def::Discussion::m_DiscussionTypeHash, 3002);
    add_definition(repo.yields, &def::Yield::m_YieldTypeHash, 4001);
    add_definition(repo.yields, &def::Yield::m_YieldTypeHash, 4002);
    add_definition(repo.units, &def::Unit::m_UnitTypeHash, 5001);
    for (Kind kind : {Kind::player, Kind::religion, Kind::resource, Kind::promotion_class, Kind::district,
                      Kind::policy, Kind::government, Kind::project, Kind::great_work_object,
                      Kind::great_person_class, Kind::minor_civ_bonus, Kind::governor, Kind::yield,
                      Kind::building, Kind::feature, Kind::unit_operation}) {
        auto row = std::make_unique<def::Resolution>();
        row->id = repo.resolutions.GetCount();
        row->hash = 2001 + row->id;
        row->kind = kind;
        Ballot ballot(row->id, kind);
        repo.resolutions.push_back(std::move(row));
        ballot.target->SetFinalTarget(kind == Kind::yield ? 1 : 0);
        if (kind == Kind::yield) {
            session.target_definitions[kind] = {{4001, "A"}, {4002, "B"}};
            ballot.target->FindResolutionOptions(session);
            ballot.target->SubmitTarget(session, GameCore::PlayerTypes(63), GameCore::YieldTypes(1));
            ballot.votes[63] = 19;
            ballot.options[63] = 2;
            ballot.winner = 63;
            session.history.emplace(ballot.type, ballot);
            const auto data = encode(ballot);
            check(data.substr(536, 4) == std::string("\xa2\x0f\0\0", 4) &&
                  data.substr(548, 4) == std::string("\1\0\0\0", 4), "final yield hash and raw yield options");
        }
        if (kind == Kind::unit_operation)
            check(encode(ballot).substr(536, 4) == std::string("\x89\x13\0\0", 4), "operation final uses Unit hash");
        session.resolutions_for_injection.push_back(ballot);
    }
    session.discussions.emplace_back(44, 2, 0, std::vector<int>{1, 0, 1}, 6, 1);
    session.discussions.back().votes[62] = 9;
    session.resolutions.emplace_back(0);
    session.resolutions.back().target->FindResolutionOptions(session);
    const auto congress_data = encode(session);
    session.resolutions.clear();
    session.history.clear();
    for (int pass = 0; pass < 2; ++pass) {
        decode(session, congress_data);
        check(session.accumulate_start_votes == 7 && session.established_turns == 11 &&
              session.last_regular == 10 && session.last_special == 6 && session.resolutions.size() == 1 &&
              session.resolutions_for_injection.size() == 16 && session.history.size() == 16 &&
              !session.history.at(0).target && session.discussions.size() == 1 &&
              session.discussions[0].votes[62] == 9 && session.discussions[0].choices == std::vector<int>{1, 0, 1} &&
              session.discussions[0].applied_turn == 6 && session.discussions[0].passed == 1,
              "Congress replaces ordinary, injected, discussion and history ballots");
        const auto& saved = session.history.at(12);
        GameCore::Congress::ResolutionTarget::Indices indices{};
        saved.target->GetChosenTargetIndices(indices);
        check(saved.winner == 63 && saved.votes[63] == 19 && saved.options[63] == 2 &&
              saved.target->GetFinalTargetIndex() == 1 && indices[63] == 1 && indices[0] == UINT32_MAX &&
              saved.target->GetPossibleResolutionTargetsFor(GameCore::PlayerTypes(63), GameCore::YieldTypes(0)).size() == 2 &&
              encode(session) == congress_data && rng(f.gameplay) == before, "restored history ballot and typed target");
    }
    reject(session, congress_data.substr(0, congress_data.size() - 1));

    // Change catalog order but keep the original hashes and target kinds.
    auto& definitions = repo.resolutions.m_Definitions;
    std::swap(definitions[0], definitions[12]);
    definitions[0]->SetCollectionIndex(0);
    definitions[12]->SetCollectionIndex(12);
    decode(session, congress_data);
    check(session.resolutions.front().type == 12 && session.history.at(0).type == 0 &&
          session.history.at(0).target->GetFinalTargetIndex() == 1 && !session.history.at(12).target,
          "resolution and history slot hashes remap independently of their saved indices");
    repo.units.clear();

    using Key = GameCore::Player::ComponentID;
    const Key a{GameCore::PlayerTypes(5), 40, Key::CITY};
    const Key b{GameCore::PlayerTypes(1), 17, Key::DISTRICT};
    const Key child{GameCore::PlayerTypes(5), 91, Key::UNIT};
    GameCore::ObjectPairing::Manager pairs;
    pairs.AddChild(a, child);
    pairs.AddChild(b, child);
    const auto links = encode(pairs);
    pairs.Reset();
    pairs.report = [](auto, auto, auto) { throw std::logic_error("pairing replayed an event"); };
    decode(pairs, links);
    decode(pairs, links);
    check(links.size() == 68 && pairs.GetNumChildren(a) == 1 && pairs.GetNumChildren(b) == 1 &&
          pairs.GetParent(child) == b && encode(pairs) == links, "both pairing maps saved independently");
    reject(pairs, links.substr(0, links.size() - 1));
    reject(pairs, std::string(links).replace(4, 4, 4, char(0xff)));

    Components::NameCatalog catalog;
    catalog.unit_names = {{"TEST", "part"}};
    GameCore::Game::NameManager names{f.cities, catalog};
    names.Initialize();
    names.used = {"A", "", "A", "name"};
    const auto used = encode(names);
    names.used = {"stale"};
    decode(names, used);
    decode(names, used);
    check(names.used.size() == 4 && names.used[1].empty() && names.unit_parts.size() == 1 &&
          encode(names) == used, "names restore order and duplicates without rebuilding unit parts");
    reject(names, used.substr(0, used.size() - 1));
    reject(names, std::string(used).replace(4, 4, 4, char(0xff)));

    using Source = GameCore::Definition::DiplomaticVisibilitySource;
    add_definition(repo.visibility, &Source::m_VisibilitySourceTypeHash, 0xb135571d);
    add_definition(repo.units, &GameCore::Definition::Unit::m_UnitTypeHash, 0x34567890);
    SavedGossip::Manager gossip;
    check(!gossip.CreateOccurrence(GameCore::GossipTypes::NO_GOSSIP), "missing factory");
    auto& row = gossip.history.emplace_back();
    row.SetTurn(65537);
    row.SetViewingPlayer(0);
    row.SetViewedPlayer(1);
    row.SetVisibility(4);
    row.SetSource(0);
    row.SetSourceNameIndex(300);
    auto first = city_event(12, 15), second = city_event(12, 17);
    using Training = SavedGossip::OccurrenceInstance<SavedGossip::UnitData, GameCore::GossipTypes::GOSSIP_TRAIN_UNIT>;
    auto training = std::make_shared<Training>(GameCore::PlayerTypes(3));
    training->data.eUnit = GameCore::UnitTypes(0);
    gossip.items = {first, second, training};
    gossip.queued = {second, city_event(13, 17), first};
    const auto saved = encode(gossip);
    gossip.queued.clear();
    repo.visibility.clear();
    repo.units.clear();
    add_definition(repo.visibility, &Source::m_VisibilitySourceTypeHash, 0xb135571c);
    add_definition(repo.visibility, &Source::m_VisibilitySourceTypeHash, 0xb135571d);
    add_definition(repo.units, &GameCore::Definition::Unit::m_UnitTypeHash, 0x12345678);
    add_definition(repo.units, &GameCore::Definition::Unit::m_UnitTypeHash, 0x34567890);
    for (int pass = 0; pass != 2; ++pass) {
        decode(gossip, saved);
        const auto& recent = gossip.GetMostRecent(0, 1);
        check(gossip.history.size() == 1 && recent.GetTurn() == 1 && recent.GetVisibility() == 4 &&
              recent.GetSource() == 1 && recent.GetSourceNameIndex() == 300 && gossip.items.size() == 3 &&
              dynamic_cast<Training&>(*gossip.items.back()).data.eUnit == GameCore::UnitTypes(1),
              "visibility and typed Gossip definitions remap on repeated loads");
        check(gossip.queued.size() == 2u * (pass + 1) && gossip.queued.front() == gossip.items.front() &&
              gossip.queued.back() == gossip.items.front() && gossip.queued.front() != first &&
              dynamic_cast<CityEvent&>(*gossip.queued.front()).data.cityID == 15,
              "queued copies select first matching occurrence and omit unmatched turns");
    }
    reject(gossip, std::string(saved).replace(8, 4, 4, char(0xff)));
    reject(gossip, std::string(saved).replace(12, 4, 4, char(0xff)));
    reject(gossip, saved.substr(0, saved.size() - 1));
    gossip.queued.clear();
    decode(gossip, saved);
    check(gossip.queued.size() == 2 && rng(f.gameplay) == before, "retry after interruption preserves RNG");
}

void archived_linked_records(std::istream& in, Fixture& f, bool full_catalog) {
    GameCore::Definition::RepositoryTest repo{*f.context.m_pkDefinitions};
    using Source = GameCore::Definition::DiplomaticVisibilitySource;
    if (!full_catalog) {
        for (const char* name : {"SOURCE_DELEGATE", "SOURCE_ALLY", "SOURCE_TECH", "SOURCE_GREAT_PERSON_JOURNALISM",
                                "SOURCE_TRADER", "SOURCE_HIGHLEVEL_SPY", "SOURCE_SPY"})
            add_definition(repo.visibility, &Source::m_VisibilitySourceTypeHash, MakeHash(name));
    }
    auto compare = [&](auto& manager, std::streamoff start, std::streamoff end, std::size_t skip = 0) {
        in.seekg(start);
        std::string raw(end - start, 0);
        in.read(raw.data(), raw.size());
        std::istringstream bytes(raw);
        Serialization::IStream load{bytes, f.defs, {}};
        load >> manager;
        std::ostringstream encoded;
        Serialization::OStream save{encoded, f.defs, {}};
        save << manager;
        check(bytes.peek() == EOF && encoded.view().size() == raw.size(), "archived game component range");
        const auto match = std::mismatch(raw.begin() + skip, raw.end(), encoded.view().begin() + skip);
        if (match.first != raw.end())
            throw std::runtime_error("linked record mismatch at " + std::to_string(start + (match.first - raw.begin())));
    };
    GameCore::ObjectPairing::Manager pairs;
    compare(pairs, 72489887, 72493107);
    SavedGossip::Manager gossip;
    // The compact catalog supplies visibility source hashes only.
    compare(gossip, 72688728, 73197381, full_catalog ? 0 : 73152741 - 72688728);
    check(gossip.items.size() == 17451 && gossip.history.size() == 1594 && gossip.queued.empty() &&
          dynamic_cast<CityEvent&>(*gossip.items.front()).data.cityID == 65536 &&
          gossip.GetMostRecent(16, 10).GetSourceNameIndex() == 25, "archived Gossip lists and visibility");
    Components::NameCatalog catalog;
    GameCore::Game::NameManager names{f.cities, catalog};
    compare(names, 73197381, 73203799);
    check(names.used.size() == 251 && names.CityNameWasUsed("LOC_CITY_NAME_TYRE"), "archived city naming");
    std::cout << "Matched 3220 pairing, " << (full_catalog ? 508653 : 44640) << " Gossip and 6418 name bytes.\n";
}

void archived_congress(const char* catalog) {
    namespace def = GameCore::Definition;
    Fixture f;
    auto repo = stream_definitions(f);
    Rules::Catalog db{catalog};
    Rules::Query resolutions(db, def::ResolutionCollectionBuilder::GetBuilderSql());
    while (resolutions.Next()) {
        std::unique_ptr<def::Resolution> row{def::ResolutionCollectionBuilder::BuildDefinition(&resolutions)};
        row->SetCollectionIndex(repo.resolutions.GetCount());
        repo.resolutions.push_back(std::move(row));
    }
    Rules::Query discussions(db, def::DiscussionCollectionBuilder::GetBuilderSql());
    while (discussions.Next()) {
        std::unique_ptr<def::Discussion> row{def::DiscussionCollectionBuilder::BuildDefinition(&discussions)};
        row->SetCollectionIndex(repo.discussions.GetCount());
        repo.discussions.push_back(std::move(row));
    }

    const auto before = rng(f.gameplay);
    const std::string raw{std::istreambuf_iterator<char>(std::cin), {}};
    GameCore::Congress::Manager session;
    for (int pass = 0; pass < 2; ++pass) {
        std::istringstream bytes(raw);
        Serialization::IStream load{bytes, f.defs, {}};
        load >> session;
        check(bytes.peek() == EOF && session.accumulate_start_votes == 224 && session.last_regular == -1 &&
              session.last_special == -1 && session.established_turns == 0 && session.resolutions.size() == 2 &&
              session.resolutions_for_injection.empty() && session.discussions.size() == 8 &&
              session.history.size() == 19 && !session.history.at(14).target, "archived Congress sessions");
        const auto& first = session.resolutions.front();
        const auto& last = session.discussions.back();
        check(first.type == 14 && first.winner == 3 && session.resolutions.back().winner == 5 &&
              first.target->GetFinalTargetIndex() == 3 &&
              first.target->GetPossibleResolutionTargetsFor(GameCore::PlayerTypes(0), GameCore::PlayerTypes(0)).size() == 14 &&
              last.target == 7 && last.proposer == 16 && last.passed == 1 && last.applied_turn == -1 &&
              last.choices == std::vector<int>{last.type}, "archived Congress winners, options and proposals");
        std::ostringstream encoded;
        Serialization::OStream save{encoded, f.defs, {}};
        save << session;
        check(raw.size() == 16120 && encoded.view() == raw && rng(f.gameplay) == before,
              "archived Congress byte alignment and unchanged RNG");
    }
}

// Calls 201393, 201446 and 201736 of the checkpoint-203 owner trace.
void archived_economy_graphs(const char* catalog) {
    namespace def = GameCore::Definition;
    Fixture f;
    auto repo = stream_definitions(f);
    Research::LoadResearchCatalog(catalog, f.techs, f.culture);
    Rules::Catalog db{catalog};
    Rules::Query works_query(db, def::GreatWorkCollectionBuilder::GetBuilderSql());
    while (works_query.Next()) {
        std::unique_ptr<def::GreatWork> row{def::GreatWorkCollectionBuilder::BuildDefinition(&works_query)};
        row->SetCollectionIndex(repo.works.GetCount());
        repo.works.push_back(std::move(row));
    }
    Rules::Query resources(db, "SELECT ResourceType, ResourceClassType FROM Resources ORDER BY rowid");
    f.defs.resources.clear();
    while (resources.Next()) {
        const auto type = resources.Text(0), category = resources.Text(1);
        f.defs.resources.push_back(PlotRows::resource({MakeHash(type.c_str()), MakeHash(category.c_str()), category}));
    }
    Relics::Rules rules;
    Relics::Culture works{f.gameplay, rules};
    f.culture.works = &works;
    f.techs.BindGameplay(f.gameplay);
    GameCore::Game::Economic::Manager economy;
    economy.world = &f.builder;
    economy.Reset();
    const auto before = rng(f.gameplay);
    const std::string raw{std::istreambuf_iterator<char>(std::cin), {}};
    check(raw.size() == 31346, "unexpected archived economy and research chain");
    for (int pass = 0; pass != 2; ++pass) {
        std::istringstream bytes(raw);
        Serialization::IStream in{bytes, f.defs, {}};
        in >> economy;
        check(bytes.tellg() == 14212 && economy.GetNumControlledResources(63, 51) == 0 &&
              economy.GetResourceMonopolyPlayer(51) == -1 && economy.industries.empty() &&
              economy.corporations.empty(), "captured inactive economy and summary arrays");
        in >> f.culture;
        check(bytes.tellg() == 29358 && works.works.size() == 228 && works.works.front().type == 0 &&
              works.works.front().player == 8 && works.works.front().turn == 68 &&
              works.works.front().name == "LOC_GREAT_PERSON_INDIVIDUAL_BHASA_NAME" &&
              works.works.back().player == 24 && works.works.back().turn == 590,
              "captured Great Work types, owners, turns and names");
        in >> f.techs;
        check(bytes.tellg() == 31341, "captured Techs boundary");
        f.game.EditDynamicProperties()[7].Set(-1);
        MessageStream::ReadProperties(bytes, f.game.EditDynamicProperties(), MessageStream::DefaultPropertyNames());
        check(bytes.tellg() == 31345 && f.game.GetDynamicProperties().empty(), "empty Game properties replace stale keys");
        f.pause.paused = true;
        MessageStream::Read(bytes, f.pause.paused);
        check(!f.pause.IsPaused(), "captured unpaused game");
        f.techs.InitializePostLoad();
        f.culture.InitializePostLoad();
        check(bytes.peek() == EOF && f.culture.nodes.size() == 61 && f.techs.nodes.size() == 75 &&
              f.culture.GetActiveCivics().size() == 61 && f.techs.GetActiveTechs().size() == 75 &&
              f.culture.GetCivicCost(0, true) == 20 && f.techs.GetTechCost(0, true) == 25 &&
              works.FindOrAddGreatWork(0) == 0 && rng(f.gameplay) == before,
              "captured graph costs and work lookup survive reload without gameplay draws");
        std::ostringstream encoded;
        Serialization::OStream out{encoded, f.defs, {}};
        out << economy << f.culture << f.techs;
        MessageStream::WriteProperties(encoded, f.game.GetDynamicProperties(), MessageStream::PropertyKeys::names,
                                       MessageStream::DefaultPropertyNames());
        MessageStream::Write(encoded, f.pause.paused);
        check(encoded.str() == raw, "captured manager chain re-encodes byte for byte");
        economy.industries.emplace_back(1, 1);
        works.works.emplace_back(0, 7, "stale", 3);
        f.techs.iteration.clear();
    }
}

// Read ff31 and compare with 85d8. Each input is the uncompressed canonical
// stream. Rebuilding both hash maps changes order within colliding buckets.
void archived_trade(const char* benchmark, const char* captured) {
    constexpr std::streamoff start = 71027796, end = 71497442;
    std::ifstream source(benchmark, std::ios::binary), expected(captured, std::ios::binary);
    source.seekg(start);
    expected.seekg(start);
    Fixture f;
    GameCore::Trade::Manager trade{f.map};
    constexpr Hash keys[] = {0x24f057ec, 0xbb19ce0a, 0xb761634a, 0x3a81f8ab, 0xeb3f55e8, 0x7f0f8e76};
    Serialization::IStream input{source, f.defs, keys};
    input >> trade;
    check(source.tellg() == end && trade.next_id == 1925 && trade.graph.next_id == 1571 &&
          trade.graph.edges.size() == 1571 && trade.graph.outgoing.size() == 179 && trade.graph.Validate() &&
          std::ranges::count(trade.graph.edges, true, &GameCore::Trade::Edge::active) == 182,
          "archived trade graph and route counters");
    std::ostringstream encoded;
    Serialization::OStream output{encoded, f.defs, keys};
    output << trade;
    std::string original(end - start, 0);
    expected.read(original.data(), original.size());
    check(expected && encoded.view() == original, "captured manager after rebuilding both hash tables");
    GameCore::Trade::Manager reloaded{f.map};
    expected.seekg(start);
    Serialization::IStream captured_input{expected, f.defs, keys};
    captured_input >> reloaded;
    check(expected.tellg() == end && reloaded.graph.Validate() && reloaded.next_id == trade.next_id &&
          reloaded.graph.next_id == trade.graph.next_id && reloaded.graph.edges.size() == trade.graph.edges.size(),
          "both archived managers restore the same set of edge IDs");
    for (const auto& saved : trade.graph.edges) {
        const auto* loaded = reloaded.graph.GetEdge(saved.origin, saved.destination);
        check(loaded && loaded->id == saved.id && loaded->active == saved.active &&
              loaded->route.id == saved.route.id && loaded->route.trader == saved.route.trader &&
              loaded->path == saved.path && loaded->cursor == saved.cursor && loaded->forward == saved.forward,
              "both archived graphs resolve each directed path and trader");
    }
    for (auto* manager : {&trade, &reloaded}) {
        auto* edge = manager->graph.EditEdge(1515);
        check(edge && edge->route.id == 1859 && edge->route.turn == 576 && edge->cursor == 16 &&
              manager->HasOutgoingRoute({10, 1114127}, {5, 851977}, {10, 8716323}) &&
              edge->AdvancePathToNextPlot() == 5670, "archived trader continues at the next saved plot");
    }
    std::cout << "Matched 469646 Trade bytes and resumed route 1859.\n";
}

void quest_catalog(GameCore::Definition::RepositoryTest& repo, GameCore::Quests::Manager& quests) {
    using enum Quests::Kind;
    quests.Initialize({conversion, trade_route, clear_camp, train_unit, district, tech_boost, civic_boost, great_person});
    for (auto hash : quests.definitions)
        add_definition(repo.quest_types, &GameCore::Definition::Quest::m_QuestTypeHash, hash);
}

void quest_records() {
    Fixture f;
    auto repo = stream_definitions(f);
    namespace def = GameCore::Definition;
    Envoys envoys;
    GameCore::Quests::Manager quests(f.gameplay, envoys);
    quest_catalog(repo, quests);
    add_definition(repo.units, &def::Unit::m_UnitTypeHash, 301);
    add_definition(repo.districts, &def::District::m_DistrictTypeHash, 302);
    add_definition(repo.technologies, &def::Technology::hash, 303);
    add_definition(repo.civics, &def::Civic::hash, 304);
    add_definition(repo.classes, &def::GreatPersonClass::m_GreatPersonClassTypeHash, 305);
    add_definition(repo.emergency_types, &def::EmergencyAlliance::m_EmergencyTypeHash, 306);
    quests.assigned = 18;
    for (int type = 0; type != 8; ++type) {
        auto& rows = type < 4 ? quests.current : quests.completed;
        rows.emplace_back(type < 4 ? 1 : 2, 20, 3, type, type + 1, 42, type < 4 ? -1 : 48,
                          type == 0 ? 11 : type < 3 ? -1 : 0, -1);
    }
    quests.completed.emplace_back();
    auto current = quests.current, completed = quests.completed;
    std::stringstream bytes;
    Serialization::OStream out{bytes, f.defs, {}};
    out << quests;
    check(bytes.view().size() == 16 + 9 * 32 + 6 * 8, "quest fixed records and parameter runs");
    std::istringstream parameters(bytes.str().substr(16 + 9 * 32));
    for (int expected : {11, 301, 302, 303, 304, 305}) {
        int version, value;
        MessageStream::Read(parameters, version);
        MessageStream::Read(parameters, value);
        check(version == 1 && value == expected, "quest parameter type and order");
    }
    repo.units.clear();
    add_definition(repo.units, &def::Unit::m_UnitTypeHash, 310);
    add_definition(repo.units, &def::Unit::m_UnitTypeHash, 301);
    current.back().m_iPrimaryParameter = 1;
    quests.assigned = 0;
    quests.current.clear();
    Serialization::IStream in{bytes, f.defs, {}};
    in >> quests;
    check(quests.assigned == 18 && quests.current == current && quests.completed == completed,
          "quest definitions remap and parameterless quests consume no bytes");

    GameCore::Diplomacy::Manager diplomacy;
    GameCore::Congress::Manager session;
    GameCore::Emergency::Manager emergencies(session, diplomacy);
    auto& e = emergencies.add(7, 0);
    e.start = 34;
    e.failed = true;
    e.scores[63] = -8;
    e.strings = {"", "name"};
    emergencies.signals.emplace_back(3, e, Emergency::target_end);
    emergencies.signals.emplace_back(4, e, Emergency::start_event);
    out << emergencies;
    session.emergencies.entries.clear();
    in >> emergencies;
    const auto& restored = session.emergencies.entries.front();
    const auto& signal = emergencies.signals.front();
    check(bytes.peek() == EOF && restored.scores[63] == -8 && restored.failed &&
          restored.strings == std::vector<std::string>{"", "name"} && emergencies.signals.size() == 2 &&
          int(signal.player) == 3 && int(signal.type) == 0 && int(signal.target) == 7 && signal.start == 34 &&
          std::uint32_t(signal.event) == Emergency::target_end && int(emergencies.signals.back().player) == 4,
          "ordered pending emergency notifications, flags, strings and scores");
    std::istringstream short_bytes(bytes.str().substr(0, bytes.str().size() - 1));
    Serialization::IStream truncated{short_bytes, f.defs, {}};
    truncated >> quests;
    try {
        truncated >> emergencies;
        throw std::logic_error("accepted short emergency signal");
    } catch (const std::runtime_error&) {}
    check(emergencies.signals.size() == 1 && std::uint32_t(emergencies.signals.front().event) == Emergency::target_end,
          "truncated queue retains only fully populated signals");
}

void archived_quests(std::istream& in, Fixture& f) {
    namespace def = GameCore::Definition;
    auto repo = stream_definitions(f);
    Envoys envoys;
    GameCore::Quests::Manager quests(f.gameplay, envoys);
    quest_catalog(repo, quests);
    // Observed keys with synthetic indices from both checkpoint-203 streams.
    auto install = [&](auto& rows, auto field, std::initializer_list<Hash> keys) {
        for (auto key : keys) add_definition(rows, field, key);
    };
    install(repo.units, &def::Unit::m_UnitTypeHash, {
        0xc188ff4, 0x1aa6ef1d, 0x2bccbf89, 0x2e57ead3, 0x3463e533, 0x3a8b634d, 0x3fa6e833,
        0x5b289877, 0x5bfd41af, 0x62675468, 0x66b8fe4e, 0x6ab62dff, 0x6f4233bf, 0x74833954,
        0x76b4132a, 0x95a6fac9, 0x995de680, 0xa37dea23, 0xab3f20c8, 0xb217e58f, 0xb92d66f5,
        0xbc46841a, 0xc2ee6a29, 0xd536734b, 0xe11aef71, 0xedf4841b, 0xf95f82a4});
    install(repo.districts, &def::District::m_DistrictTypeHash, {
        0x22e60fde, 0x32b15d10, 0x5ef18d30, 0x66db35b9, 0x71d9cd60, 0x762430e5, 0x885fdf1e,
        0x98117336, 0x9ac880cb, 0xbe8c19bb, 0xcbecc739, 0xd28784a8, 0xddbde5ca, 0xe317d371});
    install(repo.technologies, &def::Technology::hash, {
        0x802394, 0x2b81b90, 0x9ff51dd, 0xc5e45f1, 0x166ecf01, 0x24793884, 0x2fafc921,
        0x31c59cff, 0x4e7655f1, 0x558cd07b, 0x5a4a7357, 0x70cdec42, 0x722df1cd, 0x828ea81c,
        0x8a1b1084, 0x8e2b0d4f, 0x9b6ac79e, 0xbda3136e, 0xdb491a81, 0xdf460ffd, 0xe3ecf839,
        0xf13db16d});
    install(repo.civics, &def::Civic::hash, {
        0x98b1eb2, 0xe9f1674, 0x1c3efcd9, 0x27a096db, 0x548bf44b, 0x641f05a3, 0x8c66e1c8,
        0x92f4a3e1, 0xad59ccbb, 0xb2385bb3, 0xb9627b15, 0xc123f7ca, 0xc531df23, 0xd7b9aa57,
        0xfd48ca5f});
    install(repo.classes, &def::GreatPersonClass::m_GreatPersonClassTypeHash, {
        0xe6ca616, 0x35a7f88e, 0x9895e813, 0xa0426fed, 0xd51bb7b6});
    install(repo.emergency_types, &def::EmergencyAlliance::m_EmergencyTypeHash, {
        0x498eecd0, 0xa2fd7694, 0xe6106c98, 0xf25ab6ee, 0xf70b2f54});
    GameCore::Diplomacy::Manager diplomacy;
    GameCore::Congress::Manager session;
    GameCore::Emergency::Manager emergencies(session, diplomacy);
    constexpr std::streamoff start = 71502203, middle = 71513699, end = 71530029;
    in.seekg(start);
    Serialization::IStream input{in, f.defs, {}};
    input >> quests;
    check(in.tellg() == middle && quests.assigned == 650 && quests.current.size() == 105 &&
          quests.completed.size() == 197 && quests.current.front().m_iID == 27, "captured quest lists");
    input >> emergencies;
    const auto& first = session.emergencies.entries.front();
    check(in.tellg() == end && session.emergencies.entries.size() == 44 && emergencies.signals.empty() &&
          first.target == 3 && first.start == 142 && first.end == 172 && first.complete && first.expired &&
          first.members == std::vector<Id>{1, 4, 15, 16}, "captured emergency list");
    std::ostringstream bytes;
    Serialization::OStream output{bytes, f.defs, {}};
    output << quests << emergencies;
    std::string original(end - start, 0);
    in.seekg(start);
    in.read(original.data(), original.size());
    // Emergency 40 contains ten noncanonical bool bytes in its 14
    // m_InviteesLooked slots. Native HasPlayerExamined tests nonzero.
    constexpr auto offset = 71528281 - start;
    const auto& invitees = *std::next(session.emergencies.entries.begin(), 39);
    check(invitees.target == 7 && invitees.start == 584 && invitees.examined.size() == 14,
          "captured invitee list");
    for (int i = 0; i < 14; ++i) {
        const auto raw = static_cast<unsigned char>(original[offset + i]);
        const bool changed = i < 5 || (i >= 8 && i < 13);
        check((raw > 1) == changed && invitees.examined[i] == (raw != 0), "nonzero invitee flag");
        original[offset + i] = char(raw != 0);
    }
    check(bytes.view() == original, "captured quest and emergency bytes after ten invitee conversions");
    std::istringstream again(bytes.str());
    Serialization::IStream reload{again, f.defs, {}};
    reload >> quests >> emergencies;
    std::ostringstream repeated;
    Serialization::OStream save{repeated, f.defs, {}};
    save << quests << emergencies;
    check(again.peek() == EOF && repeated.view() == bytes.view(), "stable second quest and emergency round trip");
    std::cout << "Matched 11496 Quests and 16330 Emergency bytes after normalizing ten invitee flags.\n";
}

void archived_notifications() {
    const std::string raw(std::istreambuf_iterator<char>(std::cin), {});
    check(raw.size() == 4709, "notifications up to the GameSummary boundary");
    std::istringstream in(raw);
    GameCore::XP2::Reporting::Notification::Manager notices;
    notices.Initialize(nullptr);
    Serialization::IStream input{in, {}, {}};
    check(notices.Read(input) && in.peek() == EOF, "captured notification manager extent");
    const auto& first = notices.GetPlayerNotifications(0);
    const auto* flood = first.Find(17);
    const auto* housing = first.Find(18);
    const auto* storm = first.Find(23);
    const auto* moment = first.Find(47);
    check(first.owner == 0 && first.next_id == 49 && first.records.size() == 12 &&
          first.records.back().id == 48 && notices.GetPlayerNotifications(63).records.empty(),
          "captured player list, ID gaps and last slot");
    check(flood && flood->location == PlotCoord{32, 45} && flood->added_turn == 592 &&
          flood->message == "Record-Setting River Flooding" && housing && housing->target.GetID() == 0x50004 &&
          storm && storm->dismissed && storm->activated, "captured targets, turn and status");
    check(moment && moment->auto_activate && moment->Integer(0x68081e66) == 10438 &&
          moment->parameters.GetVariant(0xa63970dd).AsUnsigned() == 0xd2b63f0d && moment->duplicate_check,
          "signed and unsigned named parameters and registered historic moment behavior");
    std::ostringstream out;
    Serialization::OStream output{out, {}, {}};
    check(notices.Write(output) && out.str() == raw, "captured notification record bytes");
    notices.Uninitialize();
}

void notification_stream() {
    GameCore::XP2::Reporting::Notification::Manager notices;
    notices.Initialize(nullptr);
    auto& last = notices.EditPlayerNotifications(63);
    auto& current = last.records.emplace_back();
    current.SetID(63, 42);
    last.next_id = 61;
    current.type = static_cast<unsigned>(DecisionType::ChooseTech);
    current.severity = 3;
    current.message = "LOC_CHOOSE_TECH";
    current.message_arguments.push_back({-5, "turn"});
    current.parameters.SetVariant(0xfedcba98, "era");
    current.integers.emplace(0x55c7a3f8, -13);
    current.automatic = current.blocks_turn_advancement = true;
    current.count = 12;
    current.locks = 2;
    current.blocking = 7;
    std::stringstream data;
    Serialization::OStream output{data, {}, {}};
    notices.Write(output);
    data.put('!');
    last.records.emplace_back();
    Serialization::IStream input{data, {}, {}};
    notices.Read(input);
    const auto* restored = last.Find(42);
    check(data.get() == '!' && last.records.size() == 1 && last.next_id == 61 && restored &&
          restored->GetPlayerID() == 63 && restored->automatic && restored->blocks_turn_advancement &&
          restored->count == 12 && !restored->locks && restored->duplicate_key == -13 &&
          restored->parameters.GetVariant(0xfedcba98).AsString() && !restored->message_arguments.empty() &&
          std::string_view(restored->parameters.GetVariant(0xfedcba98).AsString()) == "era" &&
          restored->message_arguments.front().name == "turn" &&
          std::get<int>(restored->message_arguments.front().value) == -5, "restored typed prompt and transient locks");
    const CityDecision cities[] = {{1, false, false}};
    PlayerDecisions player{.player = 63, .human = true, .strategic_commands = true,
                           .cities = cities, .more_to_research = true};
    check(static_cast<unsigned>(notices.GetEndTurnBlocking(player)) == 0xeef11bf9u,
          "factory restores the research blocker without choosing research");
    player.researching_tech = 5;
    player.can_research_current = true;
    check(!notices.GetEndTurnBlocking(player), "external research choice resolves the restored blocker");
    std::istringstream truncated(data.str().substr(0, data.str().size() - 2));
    Serialization::IStream short_input{truncated, {}, {}};
    try {
        notices.Read(short_input);
        throw std::logic_error("truncated notification accepted");
    } catch (const std::runtime_error&) {
        check(truncated.fail() && last.records.empty(), "only complete notification bodies are linked");
    }
    notices.Uninitialize();
}

void world_reload() {
    InstanceHost f;
    Envoys envoys;
    GameCore::Diplomacy::Manager sessions;
    Diplomacy::MessageRegistry messages;
    Diplomacy::SessionSetup setup{sessions, messages, f};
    Emergency::Events emergency_events;
    Relics::Rules work_rules;
    GameCore::XP2::Context::Instance parent;
    GameCore::XP2::Game::Instance owner(parent, world_factory, f.config, f.map_rng, f);
    owner.resolve_game = [&](std::string_view name) -> GameCore::Game::CreateComponentFunc {
        if (name == "Notifications") return {};
        if (name == "ObjectPairing" || name == "GossipManager" || name == "Culture" || name == "Techs") return {};
        if (name == "GameEconomic") return [&] {
            auto manager = GameCore::Game::Economic::Manager::CreateComponent();
            manager->world = &f.builder;
            return manager.release();
        };
        if (name == "UnitManager") return [&] { return GameCore::Unit::Manager::CreateComponent(f.cities).release(); };
        return world_component(name);
    };
    auto& state = *owner.state;
    auto& game = state.game;
    f.Attach(state);
    game.map = &f.map;
    Relics::Culture works{state.gameplay, work_rules};
    state.great_works = &works;
    f.defs.resources = PlotRows::resources({{0x92345678u, 0, "A"}, {0x82345678u, 0, "B"}});
    state.quest_envoys = &envoys;
    game.diplomacy_setup = &setup;
    state.emergency_events = &emergency_events;
    owner.RegisterComponents();
    f.BindCityServices(owner);
    owner.resolve_map = Test::MapFactory;
    owner.CreateComponents();
    auto& graphs = *game.graphs;
    auto& economy = *GameCore::Game::Economic::Manager::Edit(owner);
    auto& trade = *GameCore::Trade::Manager::Edit(owner);
    auto& quests = *GameCore::Quests::Manager::Edit(owner);
    auto& eras = *GameCore::Game::Eras::Edit(owner);
    auto& stats = *GameCore::Game::Stats::Edit(owner);
    auto& religion = *GameCore::Game::Religion::Edit(owner);
    auto& session = *GameCore::Congress::Manager::Edit(owner);
    auto& emergencies = *GameCore::Emergency::Manager::Edit(owner);
    auto& heroes = *GameCore::Game::HeroesManager::Edit(owner);
    auto& people = *GameCore::Game::GreatPeople::Edit(owner);
    auto& names = *GameCore::Game::NameManager::Edit(owner);
    auto& societies = *GameCore::Game::SecretSocietyManager::Edit(owner);
    auto& history = *GameCore::Game::History::Manager::Edit(owner);
    GameCore::Game::Capabilities::Manager capabilities;
    capabilities.Initialize(Capabilities::Rules{{0x82ef2304u, SecretSocieties::capability}});
    game.capability_manager = &capabilities;
    heroes.classes[0] = {};
    auto& relations = *GameRelations::Edit(owner);
    auto definitions = stream_definitions(f);
    quests.definitions = {MakeHash("QUEST_TRAIN_UNIT_TYPE")};
    add_definition(definitions.quest_types, &GameCore::Definition::Quest::m_QuestTypeHash, quests.definitions.front());
    add_hero(definitions.heroes, "HERO_A");
    add_society(definitions.societies, "SOCIETY_A");
    add_definition(definitions.units, &GameCore::Definition::Unit::m_UnitTypeHash, 123);

    add_definition(definitions.classes, &GameCore::Definition::GreatPersonClass::m_GreatPersonClassTypeHash, 201);
    for (Hash key : {301, 302, 303, 304})
        add_definition(definitions.individuals, &GameCore::Definition::GreatPersonIndividual::m_GreatPersonIndividualTypeHash, key);
    add_definition(definitions.eras, &GameCore::Definition::Era::m_EraTypeHash, 401);
    add_definition(definitions.religions, &GameCore::Definition::Religion::m_ReligionTypeHash, 501);
    add_definition(definitions.beliefs, &GameCore::Definition::Belief::m_BeliefTypeHash, 601);
    people.classes.resize(1);
    people.eras = {{0, 60}};
    people.start_era = 0;
    f.config.start_era = 401;
    f.config.eras = {{401, 0}};
    f.config.start_eras = {{401, -4000}};
    people.individuals = {{0, 0}, {0, 0}, {0, 0}, {0, 0}};
    add_definition(definitions.works, &GameCore::Definition::GreatWork::m_GreatWorkTypeHash, 0x9abcdef0u);
    game.InitializeGame();
    graphs.techs.definitions = {{11}, {15}};
    graphs.culture.definitions = {{12}, {16}};
    graphs.techs.definitions[0].hash = 701;
    graphs.techs.definitions[1].hash = 702;
    graphs.culture.definitions[0].hash = 801;
    graphs.culture.definitions[1].hash = 802;
    Test::SetResearchNodes(graphs.techs, {{0}, {1, true, 35 * 256, {0}}});
    Test::SetResearchNodes(graphs.culture, {{0}, {1, true, 25 * 256, {0}}});
    graphs.techs.iteration = {GameCore::TechTypes{0}, GameCore::TechTypes{1}};
    graphs.culture.iteration = {GameCore::CivicTypes{0}, GameCore::CivicTypes{1}};
    works.works.emplace_back(0, 2, "Original", 8);
    economy.industries.emplace_back(2, 0, true);
    auto& company = economy.corporations.emplace_back();
    company.player = 1;
    company.resource = 1;
    company.location = {2, 3};
    company.name = "Original Co";
    heroes.claimants[0] = 2;
    heroes.valid[0] = false;
    const auto host_random = rng(f.gameplay);
    const auto calls = game.gameplay.calls;
    std::string city_name;
    check(names.PickWeightedRandomName({"first", "second"}, city_name) && game.gameplay.calls == calls + 1 &&
          rng(f.gameplay) == host_random, "city naming draws from the attached game");
    names.MarkCityNamedAsUsed(city_name);
    auto& pairs = GameCore::ObjectPairing::Manager::GetInstance(owner);
    auto& units = *GameCore::Unit::Manager::Edit(owner);
    auto& gossip = *GameCore::Game::Gossip::Manager::Edit(owner);
    using Key = GameCore::Player::ComponentID;
    const Key host{GameCore::PlayerTypes(0), 17, Key::DISTRICT};
    const Key child{GameCore::PlayerTypes(0), 81, Key::UNIT};
    const Key stale{GameCore::PlayerTypes(0), 82, Key::UNIT};
    check(&units.GetPairings() == &pairs && pairs.AddChild(host, child), "registered UnitManager pairing owner");
    gossip.items.push_back(city_event(12, 8));
    gossip.queued.push_back(gossip.items.front());
    auto& sight = gossip.history.emplace_back();
    sight.SetViewingPlayer(0);
    sight.SetViewedPlayer(1);
    sight.SetVisibility(2);
    sight.SetTurn(12);
    societies.CreateSociety(0, {3, 3});
    societies.EditSociety(0)->members = {GameCore::PlayerTypes(0)};
    societies.EditSociety(0)->aware = {GameCore::PlayerTypes(0), GameCore::PlayerTypes(1)};
    religion.minimum_faith_next_pantheon = 41;
    religion.world->pantheon_player = 1;
    auto& founded = religion.religions.Edit().emplace_back();
    founded.type = founded.founder = 0;
    founded.beliefs = {GameCore::BeliefTypes{0}};
    founded.enabled_units = {GameCore::UnitTypes{0}};
    founded.awards_envoy = true;
    people.timeline_initialized = true;
    people.past.timeline.push_back({0, 1, 0, 0, 60, 8});
    people.present.at(0) = {0, 0, 1, 0, 80};
    people.rejections.emplace_back(1, 1);
    people.guarantees.emplace_back(0, 1, 0);
    for (Hash key : {501, 502, 503, 504})
        add_definition(definitions.emergency_types, &GameCore::Definition::EmergencyAlliance::m_EmergencyTypeHash, key);
    auto& summary = owner.EditGameSummary();
    check(&owner.GetGameSummary() == &summary && &std::as_const(owner).GetGameSummary() == &summary &&
          summary.GetOldRepository().GetDataSetCount() == 24, "game-owned summary");
    auto& summary_repo = summary.EditRepository();
    summary_repo.CreateObject("Unit", GameCore::PlayerTypes(0), "Scout", child, 33, "", "");
    session.last_special = 7;
    emergencies.add(1, 3).members = {0};
    auto old = game.signals;
    trade.players[0].Initialize(0, true, {});
    trade.players[1].Initialize(1, true, {});
    const Trade::CityID from{0, 7}, to{1, 9};
    trade.cities = {{from, 1}, {to, 3}};
    GameCore::Trade::Route route;
    route.Initialize(1, 1, {0, 12}, from, to, trade.yield_count);
    trade.graph.AddPath(from, to, {1, 3});
    trade.graph.AddRoute(from, to, route);
    check(trade.HasOutgoingRoute(from, to) && !quests.IsTradeRouteValid(1, 0) && quests.IsTradeRouteValid(0, 1),
          "quest eligibility checks the live directed trade graph");
    eras.ChangePlayerEraScorePerTradeRouteCompleted(0, 4);
    old->war_declared.Emit(0, 1, 0, false);
    check(!trade.HasOutgoingRoute(from, to) && quests.IsTradeRouteValid(1, 0),
          "live war removes the registered route");
    relations.ChangeGrievanceAndTension(1, 0, 38, 22);
    relations.SetSharesSuzerain(1, 2, true, 12);
    trade.next_id = 9;
    route.SetResourceAttached(1, 3);
    route.AdjustOriginYieldAmount(2, -129);
    trade.graph.AddRoute(from, to, route);
    f.defs.yields = {{101}, {102}, {103}, {104}, {105}, {106}};
    quests.assigned = 3;
    quests.current.emplace_back(1, 1, 0, 0, 2, 12, -1, 0, -1);
    stats.IncrementNumUnitsConstructed(0);
    eras.ChangePlayerEraScorePerTechBoost(0, 5);
    auto& inbox = GameCore::Reporting::Notification::Manager::Edit(owner)->EditPlayerNotifications(1);
    inbox.next_id = 107;
    auto& pending = inbox.records.emplace_back();
    pending.SetID(1, 106);
    pending.type = static_cast<unsigned>(DecisionType::ChooseTech);
    // Supply scalar bodies at the component record boundaries.
    GameStream stream{game, f, state.pause, f.deals};
    stream.run = [](S step) {
        check(step != S::analysis && step != S::heroes && step != S::culture && step != S::techs, "live managers handle post-load");
    };
    stream.write = [&](R record, std::ostream&) {
        check(record != R::economy && record != R::culture && record != R::techs, "registered economy and graphs");
        check(record != R::pairings && record != R::gossip && record != R::names, "linked records use game owners");
        check(record != R::relations && record != R::heroes && record != R::societies && record != R::religion &&
              record != R::great_people, "live manager writers");
        check(record != R::congress, "live Congress record");
        check(record != R::emergencies && record != R::quests, "live emergency and quest writers");
        check(record != R::summary, "live game summary record");
        check(record != R::notifications, "registered notification manager");
        check(record != R::trade, "live trade writer");
        check(record != R::properties, "owned property writer");
        check(record != R::game_effects, "owned GameEffects writer");
        check(record != R::stats && record != R::history && record != R::eras, "live component writer");
    };
    stream.read = [&](R record, std::istream&) {
        check(record != R::economy && record != R::culture && record != R::techs, "registered economy and graphs");
        check(record != R::pairings && record != R::gossip && record != R::names, "linked records use game owners");
        check(record != R::relations && record != R::heroes && record != R::societies && record != R::religion &&
              record != R::great_people, "live manager readers");
        check(record != R::congress, "live Congress record");
        check(record != R::emergencies && record != R::quests, "live emergency and quest readers");
        check(record != R::summary, "live game summary record");
        check(record != R::properties, "owned property reader");
        check(record != R::game_effects, "owned GameEffects reader");
        check(record != R::notifications, "registered notification manager");
        check(record != R::trade, "live trade reader");
        if (record == R::free_cities) {
            check(trade.graph.edges.empty() && !trade.next_id && !quests.assigned && !stats.GetNumUnitsConstructed(0) &&
                  !eras.GetPlayerEraScorePerTechBoost(0), "reset precedes the first world record");
        }
        check(record != R::stats && record != R::history && record != R::eras, "live component reader");
    };
    check(!eras.scores.GetPlayerCurrentScore(0), "a cancelled trade route awards no era points");
    old->route_ended.Emit(from, to, true);
    check(eras.scores.GetPlayerCurrentScore(0) == 4, "completed routes award the origin player");
    const auto before = rng(state.gameplay);
    auto& registry = *Data::TypedVariantManager::GetDefault();
    const auto property = registry.RegisterKey("ScenarioCounter");
    game.EditDynamicProperties()[property].Set(-9);
    game.EditDynamicProperties()[42].Set("saved");
    state.pause.paused = true;
    state.effects->GetModifierSystem().SetNextModifierId(66789);
    std::stringstream bytes;
    bytes << stream;
    bytes.put('!');
    registry.names.erase(property);
    game.EditDynamicProperties().clear();
    game.EditDynamicProperties()[13].Set(true);
    state.pause.paused = false;
    std::ostringstream section;
    const Hash yields[] = {101, 102, 103, 104, 105, 106};
    Serialization::OStream trade_bytes{section, f.defs, yields};
    trade_bytes << trade;
    const auto pos = bytes.view().find(section.view());
    check(pos != std::string_view::npos, "registered manager writes the full trade record");
    std::weak_ptr<SavedGossip::Occurrence> old_item = gossip.items.front();
    std::istringstream truncated(bytes.str().substr(0, pos + section.view().size() - 1));
    game.gameplay.Get(100);
    try {
        truncated >> stream;
        throw std::logic_error("truncated Game trade record succeeded");
    } catch (const std::runtime_error&) {
        check(truncated.fail() && trade.graph.Validate() && trade.HasOutgoingRoute(from, to) &&
              !trade.next_id && !quests.assigned && rng(state.gameplay) == before,
              "gameplay RNG and graph precede the final trade counter, Great People and quests");
    }
    std::swap(f.defs.resources[0], f.defs.resources[1]);
    definitions.works.clear();
    for (Hash key : {0x87654321u, 0x9abcdef0u})
        add_definition(definitions.works, &GameCore::Definition::GreatWork::m_GreatWorkTypeHash, key);
    works.works.clear();
    economy.corporations.clear();
    trade.graph.AddPath(to, from, {3, 1});
    pairs.AddChild(host, stale);
    names.MarkCityNamedAsUsed("stale");
    bool waited = false;
    f.on_wait = [&] {
        check(heroes.GetHeroClaimPlayer(0) == 2 && !heroes.IsHeroClassValid(0) && societies.IsAware(1, 0),
              "both manager records load before validity is rebuilt");
        check(state.pause.IsPaused() && state.effects->GetModifierSystem().GetNextModifierId() != 66789,
              "wait after pause and before GameEffects");
        waited = true;
    };
    bytes >> stream;
    f.on_wait = {};
    check(waited && state.effects->GetModifierSystem().GetNextModifierId() == 66789,
          "Game v22 restores owned GameEffects after waiting");
    check(&summary_repo == &summary.GetRepository() && summary_repo.GetObjects().size() == 2 &&
          summary_repo.GetObjects().back().Name.matches("Scout") && summary_repo.GetObjects().back().Icon.empty() &&
          std::string_view(summary.GetOldRepository().GetDataSetName(summary.GetDataSetCulture())) == "REPLAYDATASET_CULTURE",
          "summary reader appends to the game repository and rebinds datasets");
    const auto& loaded = GameCore::Reporting::Notification::Manager::Get(owner)->GetPlayerNotifications(1);
    check(loaded.next_id == 107 && loaded.Find(106) && loaded.Find(106)->blocking,
          "Game restores pending prompts through the registered manager");
    check(old_item.expired(), "reset releases saved Gossip occurrences");
    const auto& restored_properties = game.GetDynamicProperties();
    check(restored_properties.size() == 2 && restored_properties.at(property).AsInt() == -9 &&
          std::string_view(restored_properties.at(42).AsString()) == "saved" && registry.names.at(property) == "ScenarioCounter" &&
          state.pause.IsPaused(), "named and numeric game properties replace stale state before pause");
    check(economy.industries.size() == 1 && economy.industries.front().deactivated &&
          economy.HasIndustryOf(2, 1) && economy.GetCorporationName(1, 0) == "Original Co" &&
          economy.corporations.front().location == PlotCoord{2, 3} && works.works.size() == 1 &&
          works.FindOrAddGreatWork(1) == 0 && works.works.front().name == "Original" &&
          graphs.techs.GetTechCost(1) == 35 && graphs.culture.GetCivicCost(1) == 25 &&
          graphs.techs.nodes.back().GetPrereqs().size() == 1 && graphs.culture.nodes.back().GetPrereqs().size() == 1,
          "loaded economy, Great Works and graph queries use remapped types and saved costs");
    const auto& analysis = owner.GetAnalysisManager();
    const auto& tech_path = analysis.GetTechnology().Graph();
    const auto& civic_path = analysis.GetCivic().Graph();
    check(&analysis == &owner.EditAnalysisManager() &&
          tech_path.size() == 2 && tech_path[1].distanceCost == 46 &&
          tech_path[1].previousNodeID == GameCore::TechTypes{0} &&
          civic_path.size() == 2 && civic_path[1].distanceCost == 37 &&
          civic_path[1].previousNodeID == GameCore::CivicTypes{0},
          "postload derives both analysis graphs from restored costs and edges");
    economy.SetCorporationName(1, 0, "Renamed");
    check(economy.GetCorporationName(1, 0) == "Renamed" && works.FindOrAddGreatWork(0) == 1 &&
          rng(state.gameplay) == before, "continued use of restored managers without gameplay draws");
    check(GameCore::Game::HeroesManager::Edit(owner) == &heroes && heroes.GetHeroClaimPlayer(0) == 2 &&
          f.grants.hero_manager == &heroes && heroes.handles.size() == 18 && heroes.valid.at(0) &&
          GameCore::Game::GreatPeople::Get(owner) == &people && people.gameplay == &game.gameplay &&
          GameCore::Game::NameManager::Get(owner) == &names && names.used.size() == 1 &&
          names.CityNameWasUsed(city_name) && names.unit_parts.size() == 1 &&
          GameCore::Game::History::Manager::Get(owner) == &history && eras.live_history == &history &&
          GameCore::Game::SecretSocietyManager::Get(owner) == &societies && societies.IsAware(1, 0) &&
          societies.GetNumPlayersInSociety(0) == 1 && societies.GetSociety(0)->location == PlotCoord{3, 3} &&
          old->great_person_points.Empty() && old->diplomatic_visibility_changed.Empty() && old->game_started.Empty() &&
          !game.GetSignals().great_person_points.Empty() && !game.GetSignals().diplomatic_visibility_changed.Empty() &&
          !game.GetSignals().game_started.Empty(), "reload keeps service identity and replaces signal subscriptions");
    check(GameRelations::Edit(owner) == &relations && relations.GetGrievanceScore(0, 1) == -38 &&
          relations.GetTensionScore(1, 0) == 38 && relations.SharesSuzerain(2, 1),
          "Game v22 restored the live diplomatic component");
    check(bytes.get() == '!' && GameCore::Trade::Manager::Get(owner) == &trade && trade.next_id == 9 &&
          GameCore::Quests::Manager::Get(owner) == &quests && quests.assigned == 3 &&
          quests.current.size() == 1 && quests.current.front().m_iID == 2 && quests.current.front().m_iPrimaryParameter == 0 &&
          GameCore::Game::Stats::Get(owner) == &stats && stats.GetNumUnitsConstructed(0) == 1 &&
          GameCore::Game::Eras::Get(owner) == &eras && eras.GetPlayerEraScorePerTechBoost(0) == 5 &&
          eras.technologies == &graphs.techs && eras.civics == &graphs.culture && rng(state.gameplay) == before,
          "post-load preserves registered objects, research graphs and RNG");
    check(GameCore::Game::Religion::Get(owner) == &religion && religion.GetMinimumFaithNextPantheon() == 41 &&
          GameCore::Congress::Manager::Get(owner) == &session && session.last_special == 7 &&
          GameCore::Emergency::Manager::Get(owner) == &emergencies && session.emergency_manager == &emergencies &&
          &emergencies.Session() == &session && state.world.congress.manager == &session &&
          session.emergencies.entries.size() == 1 && session.emergencies.entries.front().type == 3 &&
          old->turn_phase_started.Empty() && old->turn_phase_ended.Empty() &&
          old->player_new_turn_phase_started.Empty() && !game.GetSignals().turn_phase_started.Empty() &&
          !game.GetSignals().turn_phase_ended.Empty() && !game.GetSignals().player_new_turn_phase_started.Empty(),
          "reload reconnects Congress and Emergency on the new game signal collection");
    check(old != game.signals && old->game_era_changed.Empty() && old->building_constructed.Empty() &&
          old->route_ended.Empty() && old->war_declared.Empty() && old->player_destroyed.Empty() && old->city_destroyed.Empty() &&
          old->unit_destroyed.Empty() && !old->trade && game.GetSignals().trade == &trade &&
          !game.GetSignals().game_era_changed.Empty() && !game.GetSignals().building_constructed.Empty() &&
          trade.game_signals == game.signals.get(), "only the new signal collection has listeners");
    GameCore::Unit::Trade trader{{0, 12}, 1, from, to};
    const auto* restored_edge = trade.graph.EditEdge(from, to);
    check(trade.graph.Validate() && trade.graph.next_id == 1 && !trade.graph.GetEdge(to, from) &&
          restored_edge && restored_edge->starts == 2 && restored_edge->ends == 1 &&
          restored_edge->route.resource == 0 && restored_edge->route.GetOriginYieldBonus(2) == -129 &&
          trader.IsOnActiveRoute(&trade) && trade.players.at(0).CountOutgoingRoutes(&trade) == 1 &&
          !quests.IsTradeRouteValid(1, 0), "restored route shared by trader, player and city-state quests");
    auto* previous_game = std::exchange(GameCore::Context::Globals::ms_pkCurrentGame, &owner);
    game.GetSignals().war_declared.Emit(0, 1, 0, false);
    GameCore::Context::Globals::ms_pkCurrentGame = previous_game;
    check(quests.current.front().m_eState == GameCore::Quests::QuestStates::CANCELLED,
          "war cancels the restored training quest");
    check(!trader.IsOnActiveRoute(&trade) && quests.IsTradeRouteValid(1, 0) &&
          restored_edge->ends == 2 && rng(state.gameplay) == before, "war interrupts restored route without a draw");
    check(eras.scores.GetPlayerCurrentScore(0) == 4, "route points survive load without replay");
    eras.events.tech_boost.Emit(0);
    stats.IncrementNumUnitsConstructed(0);
    check(eras.scores.GetPlayerCurrentScore(0) == 9 && stats.GetNumUnitsConstructed(0) == 2 &&
          rng(state.gameplay) == before, "live scoring and construction resume on restored rows");
    check(units.GetPairings().GetParent(child) == host && pairs.GetParent(stale) == Key{} &&
          units.GetPairings().RemoveChild(host, child) && !pairs.GetNumChildren(host) &&
          gossip.GetMostRecent(0, 1).GetVisibility() == 2 && gossip.items.size() == 1 &&
          gossip.queued.size() == 1 && gossip.queued.front() == gossip.items.front() &&
          gossip.items.front()->m_iGameTurn == 12 && gossip.turn_start.get() && rng(state.gameplay) == before,
          "active pairing and visibility queries use restored links without advancing RNG");
    auto& restored = session.emergencies.entries.front();
    old->player_destroyed.Emit(0);
    check(restored.ContainsPlayerID(0), "retired game signals no longer deliver emergency events");
    game.GetSignals().player_destroyed.Emit(0);
    check(!restored.ContainsPlayerID(0), "new game signals update the reloaded Congress record");
    check(religion.world == &state.world.religion && religion.world->CanFoundPantheonThisTurn(1) &&
          religion.IsUnitEnabledByThisReligion(0, 0) && religion.IsInSomeReligion(0) &&
          religion.GetReligion(0)->IsAwardsEnvoy() && people.timeline_initialized && people.current_era == 0 &&
          people.GetPersonBeenRecruitedBy(0) == 1 && people.GetAvailablePersonByClass(0) == 1 &&
          people.GetNumActiveClaims(0) == 1 && people.rejections.size() == 1 && people.guarantees.size() == 1,
          "linked religion and Great People state restored in place");
    const Id majors[] = {0, 1};
    religion.world->DoTurn(majors);
    check(religion.world->CanFoundPantheonThisTurn(0), "loaded pantheon selector skips the previous founder");
    check(game.ManagerInitializePlayer(1, -1) && game.IsMajor(1) && societies.IsAllowedToUse(1),
          "discovery attempt requires an allocated major");
    GameCore::Random expected;
    expected = state.gameplay;
    check(societies.GetSocietyMembership(0) == 0 && !societies.IsMember(1, 0),
          "loaded awareness and membership remain distinct");
    expected.Get(100);
    societies.AttemptDiscoverSociety(1, 0, {4, 4}, 200);
    check(societies.GetSociety(0)->aware.size() == 2 && rng(state.gameplay) == rng(expected),
          "the loaded society consumes one roll and suppresses duplicate discovery");
    const auto next = 2 + expected.Get(2);
    check(people.RemoveAndReplacePerson(people.present.at(0)) && people.GetPersonBeenRecruitedBy(1) == 0 &&
          people.GetAvailablePersonByClass(0) == next && rng(state.gameplay) == rng(expected),
          "post-load replacement skips both prior recruits and uses exactly one gameplay draw");
    GameCore::Game::NameManager::Names candidates{city_name, "left", "right"};
    names.RemoveCityNamesInUse(candidates);
    expected.Get(3);
    std::string selected;
    check(candidates.size() == 2 && names.PickWeightedRandomName(candidates, selected) &&
          selected != city_name && rng(state.gameplay) == rng(expected), "restored names filter before the next draw");
    stream.Uninitialize();
}

struct EmptyGameplayDatabase final : Database::IDatabaseConnection1 {
    void Destroy() override {
        std::destroy_at(this);
        ::operator delete(this);
    }
    Database::IDatabaseQuery1* Query(const char*, int) override { return nullptr; }
};

void tuner_lifetime() {
    struct Host : Simulation::Test::ScriptHost {
        std::string calls;
        bool available = true;
        lua_State* token() { return reinterpret_cast<lua_State*>(this); }
        lua_State* CreateLuaThread(const char* title, bool flag) override {
            check(std::string_view(title) == "GameCore_Tuner" && flag, "tuner thread arguments");
            calls += 'C';
            return available ? token() : nullptr;
        }
        void FreeLuaThread(lua_State* state) override {
            check(state == token(), "free owned tuner state");
            calls += 'F';
        }
        void ExposeStateToTuner(lua_State* state) override {
            check(state == token(), "expose created tuner state");
            calls += 'E';
        }
    } host;
    {
        GameCore::Tuner::Manager::StateEntry entry;
        GameCore::Tuner::Manager tuner;
        tuner.Initialize();
        host.available = false;
        tuner.Initialize();
        tuner.Uninitialize();
        check(host.calls == "CEFC", "replace tuner state before a rejected creation");
        host.available = true;
        tuner.Initialize();
    }
    check(host.calls == "CEFCCEF", "tuner destruction releases the last thread");
}

void context_lifetime() {
    using GameCore::Context::Globals;
    InstanceHost f;
    struct Session : GameCore::XP2::Context::Instance {
        using Instance::Instance;
        unsigned tutorials = 0;
        GameCore::Tutorial::Instance* CreateTutorial() override {
            using namespace GameCore::AI::BehaviorTree;
            auto& owner = *GetGame()->components;
            const auto trees = archiveFactories.at("BehaviorTree");
            check(Globals::GetParameters() == &GetGame()->GetParameters() &&
                  owner.GetComponentCount() == 34 && owner.behavior_tree_factory_index == 30 &&
                  owner.GetComponentByIndex(30) == &Factory::Get() &&
                  trees.create == static_cast<decltype(trees.create)>(Manager::CreateBehaviorTree) &&
                  trees.destroy == Manager::DestroyBehaviorTree &&
                  archiveFactories.size() == 10 && !GetTutorial(),
                  "XP2 behavior factory and archive callbacks precede tutorial creation");
            ++tutorials;
            return Instance::CreateTutorial();
        }
    } context{f.stream};
    context.Initialize({}, std::make_unique<EmptyGameplayDatabase>());
    context.resolve = world_factory;
    context.resolve_map = Test::MapFactory;
    context.resolve_game = [&](std::string_view name) {
        check(context.GetGame() && context.GetGame() == Globals::GetGame() && !Globals::GetParameters() &&
              context.GetStream().game.components == context.GetGame()->components &&
              context.GetGame()->components->rules, "publish game and rules before XP2 registrations");
        if (name == "BehaviorTreeFactory") return GameCore::Game::CreateComponentFunc{};
        return Test::GameFactory(name);
    };
    f.config.sync_seed = 813;
    f.config.EditMapConfiguration().SetSeedInput(517);
    f.config.start_era = 0x10000;
    f.config.eras = {{0x10000, 0}};
    f.config.start_eras = {{0x10000, -4000}};
    f.config.slots[4].status = 2;
    f.config.slots[0].position = {3, 0};
    f.config.slots[1].position = {7, 0};
    const auto host_rng = rng(f.gameplay);
    const auto map_rng = rng(f.map_rng);
    const auto factories = context.resolve_game;
    struct Rejected {};
    context.resolve_game = [](std::string_view) -> GameCore::Game::CreateComponentFunc { throw Rejected{}; };
    try {
        context.StartupGame();
        throw std::runtime_error("expected component registration failure");
    } catch (Rejected) {}
    check(!Globals::GetGame() && !Globals::GetParameters() && !context.GetGame() && &context.GetStream() == &f.stream,
          "failed registration releases the incomplete game before retry");
    check(!context.GetTutorial() && !GameCore::WorldBuilder::Manager::ms_pkInstance &&
          context.archiveFactories.empty(), "failed startup has no published managers or factories");
    auto* builder = &context.GetWorldBuilder();
    check(builder == &context.GetWorldBuilder() && !builder->IsGenerating() &&
          builder == &GameCore::WorldBuilder::Manager::GetInstance(), "lazy builder belongs to context");
    builder->SetAdvancedMode(true);
    builder->SetMod(false);
    context.resolve_game = factories;
    context.StartupGame();
    check(builder->IsMod() && !builder->IsAdvancedMode(), "startup resets editor flags");
    Types::GUID id{1, 2, 3, {4, 5, 6, 7, 8, 9, 10, 11}};
    builder->SetID(id);
    builder->SetMod(false);
    builder->SetAdvancedMode(true);
    check(builder->GetID() == id && !builder->IsMod() && builder->IsAdvancedMode(), "builder identity");
    auto* tutorial = context.GetTutorial();
    auto* tuner = &context.GetTuner();
    check(tutorial && &context.GetWorldBuilder() == builder, "startup reuses builder and creates tutorial");
    const auto modifier = context.archiveFactories.at("DynamicModifier");
    check(modifier.create == GameEffects::ModifierSystem::CreateDynamicModifier &&
          modifier.destroy == GameEffects::ModifierSystem::DestroyDynamicModifier,
          "archive registry selects both dynamic modifier callbacks");
    check(context.archiveFactories.contains("BehaviorTree") && context.archiveFactories.contains("AI::Operation") &&
          context.archiveFactories.contains("AI::CityBuild"), "context registered AI archive factories");
    auto* owner = dynamic_cast<GameCore::XP2::Game::Instance*>(context.GetGame());
    check(owner && owner->GetComponentCount() == 34 && owner->rules->entries.size() == 20 &&
          owner->map->GetComponentCount() == 6 && owner->players.HasInstance() &&
          Globals::GetParameters() == &owner->GetParameters(), "XP2 game and map factories");
    auto& state = *owner->state;
    f.Attach(state);
    auto& game = context.GetStream().game;
    check(&game == &state.game && &game.processor == &state.processor && &game.gameplay == &owner->gameplay &&
          &context.GetStream().pause == &state.pause && &owner->GetParent() == &context &&
          game.capability_manager == context.GetCapabilities() && !game.IsInitialized() &&
          rng(game.gameplay) == std::tuple{0u, 0u, 1u, 1u, 0u} && rng(f.map_rng) == map_rng,
          "creation publishes the archive without starting turns or drawing");
    {
        FAutoArchiveHeader invalid{UINT64_MAX, "District::Instance"};
        const auto district = context.archiveFactories.at("District::Instance");
        std::stringstream packet;
        const std::array<Hash, 6> yields{101, 102, 103, 104, 105, 106};
        Serialization::IStream input{packet, {}, yields};
        check(!district.create(invalid, input) && !district.destroy(invalid) && packet.good(),
              "invalid district archive rejected before payload access");
        check(context.archiveFactories.size() == 10, "complete XP2 archive registry");
        for (auto name : {"Unit", "Formation", "City::Instance", "Control::Contract"}) {
            auto callbacks = context.archiveFactories.at(name);
            check(!callbacks.create(invalid, input) && !callbacks.destroy(invalid) && packet.good(),
                  "reject invalid archive identity without touching payload");
        }
        const auto edge = context.archiveFactories.at("Trade::Edge");
        FAutoArchiveHeader missing{0x1d000dffffULL, "Trade::Edge"};
        check(!edge.create(missing, input) && !edge.destroy(missing) && packet.good(),
              "missing trade component rejects callbacks without reading");
    }
    auto& players = Globals::GetPlayerManager();
    const auto oldPlayer = game.processor.local_player;
    const auto oldObserver = game.local_observer;
    game.processor.local_player = 7;
    players.InitializeLocalObserver(GameCore::PlayerTypes(1000));
    check(&players == owner->ActiveManager() && int(Globals::GetLocalPlayer()) == 7 &&
          int(Globals::GetLocalObserver()) == 1000 && int(players.GetLocalObserver()) == 1000 &&
          players.ObserverCanSeePlayer(GameCore::PlayerTypes(3)), "local observer shares the active roster");
    game.local_observer = oldObserver;
    game.processor.local_player = oldPlayer;
    check(int(players.GetLocalObserver()) == oldObserver && !Globals::IsGenerating(),
          "processor updates feed the observer getter");
    game.generating = true;
    check(Globals::IsGenerating(), "game generation alone sets the global flag");
    game.generating = false;
    check(context.InitializeNewGame(nullptr, nullptr) && game.IsInitialized() && owner->ActiveManager()->allocated == 2 &&
          game.GetAlive() == std::vector<Id>{0, 1} && game.GetPlayer(0)->game == &game,
          "new game uses the owned player roster");
    check(f.steps == std::vector{S::startup_scripts, S::startup_achievements}, "new-game service order");
    check(rng(game.gameplay) == std::tuple{813u, 0u, 2u, 1u, 0u} &&
          rng(f.map_rng) == std::tuple{517u, 0u, 2u, 0u, 0u} && rng(f.gameplay) == host_rng,
          "new game seeds the owned gameplay RNG and supplied map RNG without a draw");
    game.GetRandNum(7);
    const auto drawn = rng(game.gameplay);
    auto previous = game.signals;
    context.StartupGame();
    check(context.tutorials == 1 && context.GetTutorial() == tutorial && &context.GetTuner() == tuner &&
          &context.GetWorldBuilder() == builder, "catalog refresh preserves managers");
    check(context.GetGame() == owner && game.signals == previous && rng(game.gameplay) == drawn &&
          game.capability_manager == context.GetCapabilities(), "catalog replacement keeps the live game");
    struct MapBoundary {};
    std::stringstream bytes;
    auto& bound = context.GetStream();
    bound.write = [&](R record, std::ostream&) {
        check(record == R::map, "owned context writes keyed parameters before the map");
        throw MapBoundary{};
    };
    bound.read = [&](R record, std::istream&) {
        check(record == R::map, "owned context reads keyed parameters before the map");
        throw MapBoundary{};
    };
    state.keyed_parameters.scalars[77].Set(95);
    try {
        context.Write(bytes);
        throw std::runtime_error("missed context map write boundary");
    } catch (MapBoundary) {}
    state.keyed_parameters.clear();
    try {
        context.Read(bytes);
        throw std::runtime_error("missed context map read boundary");
    } catch (MapBoundary) {}
    check(context.IsLoading() && bytes.peek() == EOF && state.keyed_parameters.scalars.at(77).AsInt() == 95,
          "context reload restores the same registered archive");
    context.SetLoadingState(false);
    check(!previous->map_initialized.count && game.signals != previous && game.manager_initialized &&
          rng(game.gameplay) == drawn && !owner->ActiveManager()->allocated, "reload resets one live owner");
    previous = game.signals;
    bool observed = false;
    auto& stream = context.GetStream();
    GameCore::Cache::Player::Instance cached{state.processor, 0, false};
    const GameCore::Cache::Player::Instance* slots[]{&cached};
    GameCore::Cache::Player::Manager cache{slots};
    stream.cached_players = &cache;
    GameCore::Cache::Player::Manager rebound{slots};
    const auto callback = stream.run;
    stream.run = [&](S step) {
        if (step == S::unsubscribe_lua) {
            check(!cache.IsInitialized() && !cache.GetPlayer(0), "cache detached before game shutdown");
            stream.cached_players = &rebound;
        }
        if (step == S::unsubscribe_lua)
            observed = builder->GetID() == Types::GUID{} && builder->IsMod() && builder->IsAdvancedMode() &&
                       context.GetTutorial() == tutorial && GameCore::WorldBuilder::Manager::ms_pkInstance == builder &&
                       Globals::GetGame() == owner && Globals::GetParameters() == &owner->GetParameters() &&
                       context.GetDefinitions() && owner->rules && game.IsUninitializing() && rng(game.gameplay) == drawn;
        callback(step);
    };
    context.ShutdownGame();
    check(!context.GetTutorial() && !GameCore::WorldBuilder::Manager::ms_pkInstance &&
          context.archiveFactories.contains("DynamicModifier"), "shutdown keeps factories until uninitialize");
    check(observed && !rebound.IsInitialized() && !rebound.GetPlayer(0) && !previous->map_initialized.count && !context.GetGame() && !Globals::GetGame() &&
          !Globals::GetParameters() && !context.GetDefinitions() && !f.deal_context.registered &&
          &context.GetStream() == &f.stream && !f.game.initialized && rng(f.gameplay) == host_rng,
          "game teardown runs before rules and globals are released");
    context.ShutdownGame();
    context.resolve_game = [](std::string_view) -> GameCore::Game::CreateComponentFunc { throw Rejected{}; };
    try {
        context.StartupGame();
        throw std::runtime_error("expected rejected restart");
    } catch (Rejected) {}
    check(context.archiveFactories.size() == 10 && !context.GetGame() && context.tutorials == 1,
          "failed restart retains the previous registry");
    context.resolve_game = factories;
    context.StartupGame();
    auto& fresh = context.GetStream().game;
    f.Attach(*OwnedState(fresh));
    check(!fresh.IsInitialized() && !fresh.signals && rng(fresh.gameplay) == std::tuple{0u, 0u, 1u, 1u, 0u},
          "restart constructs fresh synchronous gameplay state");
    Data::TypedVariantMap options;
    options[42].Set(12);
    context.SetConfiguration(options);
    check(f.config.GetRootValues().values.at(42).AsInt() == 12, "context assigns the source configuration");
    fresh.InitializeGame();
    previous = fresh.signals;
    GameCore::Cache::Player::Instance current{fresh.processor, 0, false};
    const GameCore::Cache::Player::Instance* currentSlots[]{&current};
    GameCore::Cache::Player::Manager direct{currentSlots};
    auto& restarted = context.GetStream();
    restarted.cached_players = &direct;
    Test::ScriptHost scripts;
    bool directObserved = false;
    restarted.run = [&](S step) {
        if (step == S::unsubscribe_lua)
            directObserved = !context.IsInitialized() && !direct.IsInitialized() && !direct.GetPlayer(0) &&
                !context.GetTutorial() && !fresh.components->rules && Globals::GetGame() &&
                Globals::GetScriptSystem() == &scripts && context.archiveFactories.size() == 10;
        callback(step);
    };
    context.Uninitialize();
    check(directObserved && context.tutorials == 2 && !Globals::GetScriptSystem(),
          "direct release clears cache and rules before game callbacks and host interfaces last");
    check(!context.GetTutorial() && !GameCore::WorldBuilder::Manager::ms_pkInstance,
          "direct uninitialize releases both managers");
    check(context.archiveFactories.empty() && !previous->map_initialized.count && !context.GetGame() && !Globals::GetGame() &&
          !context.GetGameplayDatabase() && context.GetDefinitions(), "full context release also uninitializes a live game");
}

void instance_lifetime() {
    InstanceHost f;
    GameCore::XP2::Context::Instance parent;
    f.map_rng.Initialize(193);
    f.map_rng.Get(7);
    const auto map_state = rng(f.map_rng);
    f.config.sync_seed = 813;
    auto factory = [](Components::Group, std::string_view) -> Components::Factory {
        return [] { return std::make_unique<Components::Component>(); };
    };
    {
        Components::Game owner(parent, factory, f.config, f.map_rng, f);
        auto& state = *owner.state;
        auto& game = state.game;
        check(Components::Game::IsInstanced(game) && &Components::Game::Get(game) == &owner &&
              &Components::Game::Edit(game) == &owner, "context accesses its live game");
        game.components = nullptr;
        check(!Components::Game::IsInstanced(game), "detached game context");
        game.components = &owner;
        check(game.components == &owner && &owner.GetParent() == &parent &&
              &game.processor == &state.processor && &game.gameplay == &state.gameplay &&
              &game.map_random == &f.map_rng && !owner.map && !owner.ActiveManager() &&
              !owner.GetComponentCount() && owner.m_kComponentRegistry.empty(), "base game binds fresh storage");
        check(state.archive_id == 0x4ffff && game.GetCurrentGameTurn() == 1 && !game.GetMaxGameTurns() &&
              game.GetDynamicProperties().empty() && !state.pause.IsPaused() && !game.IsInitialized() &&
              !game.initializing && !game.IsUninitializing() && !game.game_state_locks &&
              game.processor.auto_player_game && !game.signals && !game.GetGameEffects() &&
              !state.map_initialized.get(), "game archive fields and lifetime flags");
        check(state.gameplay_changed && rng(game.gameplay) == std::tuple{0u, 0u, 1u, 1u, 0u} &&
              rng(f.map_rng) == map_state, "constructor marks synchronous RNG without a draw");
        auto registry = owner.CreateMap();
        Simulation::Map::LiveCityMap grid(4, 3, true, false);
        check(!registry->Geometry().GetPlotCount(), "map interface before binding");
        game.map = &grid;
        check(&registry->Geometry() == &grid && registry->Geometry().GetPlotCount() == 12,
              "map interface shares the live grid");
        game.map = nullptr;
        check(!registry->Geometry().GetPlotCount(), "map interface after grid release");
        const auto untouched = rng(state.gameplay);
        state.OnMapInitialized(nullptr);
        check(owner.RegisterComponent(nullptr, {}) == UINT32_MAX && !game.initialized &&
              !game.signals && rng(state.gameplay) == untouched, "map callback and rejected registration");
    }

    GameCore::XP2::Game::Instance owner(parent, factory, f.config, f.map_rng, f);
    owner.resolve_game = Test::GameFactory;
    auto& state = *owner.state;
    auto& game = state.game;
    check(&owner.GetParent() == &parent && game.components == &owner && state.archive_id == 0x4ffff &&
          !game.signals && state.gameplay_changed && rng(game.gameplay) == std::tuple{0u, 0u, 1u, 1u, 0u},
          "XP2 delegates to the base constructor");
    f.Attach(state);
    GameStream stream{game, f, state.pause, f.deals};
    stream.run = [&](S step) { f.steps.push_back(step); };
    stream.Uninitialize();
    check(f.steps.empty() && !game.signals && !state.map_initialized.get(), "no shutdown before startup");
    owner.RegisterComponents();
    owner.resolve_map = Test::MapFactory;
    owner.CreateComponents();
    check(&owner.EditAnalysisManager() == owner.analysis.get(), "owned analysis service");
    state.gameplay_changed = false;
    game.map = &f.map;
    StartingGrants starting{game, f.techs, f.culture, f.policies, f.faith, f, f};
    GameCore::City::Placement placement{starting, f.religions};
    Modifiers::Events::Objects objects{placement, f.yields, {}};
    state.effect_objects = &objects;
    f.config.EditMapConfiguration().SetSeedInput(517);
    f.config.start_era = 0x10000;
    f.config.eras = {{0x10000, 0}};
    f.config.start_eras = {{0x10000, -4000}};
    f.config.slots[4].status = 2;
    f.config.slots[0].position = {3, 0};
    f.config.slots[1].position = {7, 0};
    check(game.InitializeNewGame() && game.GetAlive() == std::vector<Id>{0, 1} && game.GetLocalPlayer() == 0 &&
          owner.ActiveManager()->allocated == 2 && state.processor.players[1].alive &&
          rng(f.map_rng) == std::tuple{517u, 1u, 1u, 0u, 0u},
          "owned new game allocates human slots and resets only the supplied map stream");
    const auto generated = rng(f.map_rng);
    check(owner.GetComponentCount() == 34 && owner.players.HasInstance() && game.IsInitialized() &&
          game.manager_initialized && state.effects && game.GetGameEffects() == &state.effects->GetModifierSystem() &&
          game.GetSignals().map_initialized.count == 1 && state.map_initialized.get() &&
          state.gameplay_changed && rng(game.gameplay) == std::tuple{813u, 0u, 2u, 1u, 0u},
          "registered game starts with the owned RNG, signal and modifier system");
    auto player_owner = objects.MakeObject(game.GetPlayer(0), 0, 0);
    check(&state.effects->pool() == &objects.pool &&
          state.effects->pool().FindObject(player_owner->GetInstanceId()) == player_owner,
          "game owns effects using the live player factory pool");
    auto previous = game.signals;
    state.gameplay_changed = false;
    check(game.InitializeGame() && game.signals == previous && previous->map_initialized.count == 1 &&
          !state.gameplay_changed, "repeat initialization neither subscribes nor edits RNG");
    check(game.GetRandomSeed() == 813 && !state.gameplay_changed, "const seed query leaves archive clean");
    game.InitializeGameInstance();
    check(state.gameplay_changed && rng(game.gameplay) == std::tuple{813u, 0u, 2u, 1u, 0u},
          "new-game seed check uses the mutable getter even when already seeded");
    state.gameplay_changed = false;
    game.SetRandomSeed(23);
    check(state.gameplay_changed && game.gameplay.seed == 23, "seed writes use the tracked stream");
    state.gameplay_changed = false;
    game.GetRandNum(7);
    check(state.gameplay_changed && game.gameplay.calls == 1, "draw through the owned game");
    const auto before = rng(game.gameplay);
    game.processor.auto_player_game = false;
    state.pause.paused = true;
    game.properties[7].Set(22);
    state.keyed_parameters.scalars[77].Set(-9);
    game.SetCurrentGameTurn(85);
    stream.Uninitialize();
    check(objects.pool.GetObjects().empty(), "shutdown clears pooled player identities");
    player_owner.reset();
    check(!game.signals && !previous->map_initialized.count && !state.map_initialized.get() &&
          !game.GetGameEffects() && !state.effects && !game.IsInitialized() && !game.manager_initialized &&
          game.GetCurrentGameTurn() == 1 && game.processor.auto_player_game && stream.pause.IsPaused() &&
          game.properties.at(7).AsInt() == 22 && rng(game.gameplay) == before &&
          owner.GetComponentCount() == 34 && owner.rules->entries.empty() && !owner.ActiveManager()->allocated &&
          !game.GetPlayer(0), "shutdown releases players and retains archive and components");
    check(std::ranges::find(f.steps, S::unsubscribe_map) == f.steps.end() &&
          std::ranges::find(f.steps, S::destroy_effects) == f.steps.end() &&
          std::ranges::find(f.steps, S::clear_keyed_parameters) == f.steps.end() &&
          state.keyed_parameters.empty(), "bound lifecycle clears the owned ordinary map");
    const auto steps = f.steps;
    stream.Uninitialize();
    check(f.steps == steps && rng(state.gameplay) == before && rng(f.map_rng) == generated,
          "repeat shutdown does nothing");
    stream.Reset();
    check(game.signals != previous && game.GetSignals().map_initialized.count == 1 &&
          state.effects && &state.effects->pool() == &objects.pool && rng(game.gameplay) == before,
          "restart installs fresh service objects");
    stream.Uninitialize();
    state.effect_objects = nullptr;
}

struct MapHost : InstanceHost {
    struct MapServices {
        InstanceHost& f;
        Initializer& live;
        Relics::Rules relic_rules;
        Relics::Culture works{live.gameplay, relic_rules};
        // StartingGrants borrows these managers before the registry takes ownership.
        std::unique_ptr<GameCore::Game::Techs> pending_techs;
        std::unique_ptr<GameCore::Game::Culture> pending_culture;
        StartingGrants starting{live, pending_techs ? *pending_techs : f.techs,
                                pending_culture ? *pending_culture : f.culture, f.policies, f.faith, f, f};
        std::unique_ptr<GameCore::Game::Religion> pending_religion;
        GameCore::City::Placement placement{starting, pending_religion ? *pending_religion : f.religions};
        GameCore::Map::Improvement::Builder improvements{placement, f.yields};
        Wonders::World land{improvements};
        healing_tests::Log health;
        ResourceClimate climate;
        UnitPillage::World pillage{improvements, health};
        GameCore::Map::Route::Builder routes{pillage, climate};
        CityTransfer::World cities_world{placement};
        PlayerHost live_slots;
        Test::DistrictEffects defenses;
        GameCore::Diplomacy::Manager sessions;
        Diplomacy::MessageRegistry messages;
        Diplomacy::SessionSetup setup{sessions, messages, f};
        Emergency::Events emergency_events;
        TeleportOperations::World lookup{land, f.districts};
        Requirements::RelationQueries queries{live_slots.relations, live.processor.turn, {}, [](Id) { return true; }};

        MapServices(InstanceHost& fixture, Initializer& game, bool religion)
            : f(fixture), live(game),
              pending_techs(religion ? GameCore::Game::Techs::CreateComponent() : nullptr),
              pending_culture(religion ? GameCore::Game::Culture::CreateComponent() : nullptr),
              pending_religion(religion ? GameCore::Game::Religion::CreateComponent(f.map, f, f.faith) : nullptr),
              live_slots(cities_world, improvements, f.players, religion) {
            if (religion) {
                auto& state = *live.components->state;
                state.quest_envoys = &live_slots.envoys;
                live.diplomacy_setup = &setup;
                state.emergency_events = &emergency_events;
                state.great_works = &works;
                state.fuel = &climate;
                state.health = &health;
                state.defenses = &defenses;
                state.names = &f.names;
                state.transfers = &cities_world;
                state.history_cities = &lookup;
                state.history_relations = &queries;
                pending_culture->works = &works;
                pending_culture->slot_index = [](Hash hash) {
                    return int(GameCore::Types::GetIndex(GameCore::GreatWorkSlotTypes(hash)));
                };
                pending_culture->object_index = [](Hash hash) {
                    return int(GameCore::Types::GetIndex(GameCore::GreatWorkObjectTypes(hash)));
                };
            }
            live.grants = &starting;
            auto& tiles = live.components->BindMap(f.map, land);
            tiles.GetTerrainBuilder().world.routes = &routes;
        }
    };
    std::optional<MapServices> services;
    struct Session : GameCore::XP2::Context::Instance {
        MapHost& fixture;
        bool religion;
        Session(MapHost& f, bool plot_records, bool bind_religion, sqlite3* database)
            : Instance(f.stream), fixture(f), religion(bind_religion) {
            resolve = world_factory;
            resolve_game = [&f, plot_records, bind_religion](std::string_view name) -> GameCore::Game::CreateComponentFunc {
                if (name == "TradeManager") return {};
                if (bind_religion) {
                    if (name == "Culture") return [&f] { return f.services->pending_culture.release(); };
                    if (name == "Techs") return [&f] { return f.services->pending_techs.release(); };
                    if (name == "DiplomaticRelations")
                        return [&f] { return f.services->live_slots.pending_relations.release(); };
                    for (auto component : {"BehaviorTreeFactory", "GreatPeople", "BarbarianManager",
                                           "FreeCitiesManager", "GameQuests", "EmergencyManager", "GameClimate",
                                           "RandomEvents", "GameNationalParks", "GameStats", "HistoryManager",
                                           "GameEras", "GameArchaeology", "ObjectPairing", "GossipManager",
                                           "NameManager", "WorldCongress", "FalloutManager", "SecretSocietyManager",
                                           "HeroesManager", "GameEconomic"})
                        if (name == component) return {};
                }
                if (name == "ObjectPairing") return {};
                if (name == "UnitManager")
                    return [&f] { return GameCore::Unit::Manager::CreateComponent(f.services->placement).release(); };
                if (bind_religion && name == "GameReligion")
                    return [&f] { return f.services->pending_religion.release(); };
                if (plot_records) {
                    if (name == "FalloutManager" || name == "GameNationalParks") return {};
                    if (name == "GameArchaeology") return [&f] {
                        auto& sites = *f.services;
                        auto& harvest = sites.live.map_instance->GetTerrainBuilder().world;
                        return GameCore::Game::Archaeology::CreateComponent(harvest, sites.works, 7).release();
                    };
                }
                return Test::GameFactory(name);
            };
            if (database) Initialize({}, std::make_unique<Database::SQLiteConnection>(database));
            else Initialize({}, std::make_unique<EmptyGameplayDatabase>());
        }
        GameCore::Game::Instance* CreateGame() override {
            std::unique_ptr<GameCore::Game::Instance> game(GameCore::XP2::Context::Instance::CreateGame());
            auto& state = *game->components->state;
            fixture.Attach(state);
            fixture.services.emplace(fixture, state.game, religion);
            return game.release();
        }
    } session;
    GameStream& body;
    Initializer& live;
    Components::Game& owner;
    GameCore::Map::Instance* tiles;

    explicit MapHost(bool plot_records = false, bool religion = false, sqlite3* database = nullptr)
        : session(*this, plot_records, religion, database), body((session.StartupGame(), session.GetStream())),
          live(body.game), owner(*live.components), tiles(live.map_instance) {
        check(tiles && tiles->GetGame() == &owner && GameCore::Context::Globals::GetMap() == tiles &&
              owner.map->World() == tiles && owner.m_pkMap.get() == tiles, "registered map shares game and roster");
        body.players = &services->live_slots.manager;
    }
};

void plot_records() {
    MapHost f{true};
    auto& game = f.live;
    auto& map = *f.tiles;
    auto repo = GameCore::Definition::RepositoryTest{*f.session.m_pkDefinitions};
    auto add_era = [&](Hash hash) {
        add_definition(repo.eras, &GameCore::Definition::Era::m_EraTypeHash, hash);
    };
    add_era(0xabcd1234);
    add_era(0xabcdbbbb);
    const Hash sizes[]{0xbadcafe};
    Map::Stream catalog{map, sizes};
    f.body.map_stream = &catalog;
    game.InitializeGame();
    game.ManagerInitializePlayer(0, -1);
    game.InitializeLocalPlayer();
    game.SetCurrentGameTurn(53);
    map.Initialize({4, 3, 60, -70, true, false, 0});
    auto* area = map.EditAreas().Add();
    area->Initialize(area->GetID(), false);
    auto* land = map.EditLandmasses().Add();
    for (int i = 0; i < 12; ++i) {
        f.services->improvements.tiles.at(i).area = area->GetID();
        f.services->placement.plots.at(i).landmass = land->GetID();
        f.yields.plots.at(i).terrain = 0;
    }
    auto& parks = *GameCore::Game::NationalParks::Edit(f.owner);
    auto& sites = *GameCore::Game::Archaeology::Edit(f.owner);
    auto& fallout = *GameCore::Game::Fallout::Manager::Edit(f.owner);
    auto& park = parks.parks.emplace_back();
    park.founder = GameCore::PlayerTypes{0};
    park.turn = 37;
    park.name = "Peaks";
    park.plots = {1, 4, 5, 9};
    const auto location = f.map.GetPlotXY(5);
    sites.WriteRecord(3, location, 0, 1, 4, 0);
    sites.land_generated = true;
    check(fallout.AddFallout(5, 3), "map initialized fallout slots");
    fallout.SetFalloutPreventsWork(5, false);
    fallout.AddNuclearReactor(7, 4);
    fallout.UpdateNuclearReactorStatus();
    fallout.SetReactorAccidentTurn(7, 14);
    fallout.SetFalloutDamageOverride(29);
    f.owner.EditSyncRandom().Initialize(3291);
    const auto before = rng(game.gameplay), generator = rng(f.map_rng);
    std::ostringstream bytes;
    bytes << f.body;
    check(rng(game.gameplay) == before, "plot record save preserves gameplay RNG");
    const auto next = game.GetRandNum(51);
    const auto after = rng(game.gameplay);
    repo.eras.clear();
    add_era(0xabcdbbbb);
    add_era(0xabcd1234);
    int reports = 0;
    fallout.signal = [&](PlotCoord, int, bool) { ++reports; };
    parks.report = [&](auto) { ++reports; };
    for (int pass = 0; pass < 2; ++pass) {
        const auto previous = game.signals;
        const int prior_reports = reports;
        std::istringstream in(bytes.str() + "!");
        in >> f.body;
        check(in.get() == '!' && reports == prior_reports && game.signals != previous &&
              GameCore::Game::NationalParks::Get(f.owner) == &parks &&
              GameCore::Game::Archaeology::Get(f.owner) == &sites &&
              GameCore::Game::Fallout::Manager::Get(f.owner) == &fallout &&
              f.state->world.fallout == &fallout, "plot owners survive reload without replay");
        previous->map_initialized.Dispatch(&map);
        check(parks.GetCount() == 1 && parks.GetNationalParkName(location) == "Peaks" &&
              parks.GetAtLocation(location)->turn == 37 && f.services->improvements.tiles[5].national_park,
              "park lookup and builder flags agree");
        check(sites.GetObjectAtPlot(5) == 0 && sites.GetArchaeologyList().size() == 1 &&
              sites.records[0].first_era == 0 && sites.records[0].second_era == 1 &&
              sites.land_generated && !sites.sea_generated, "both archaeology eras follow changed definitions");
        check(f.services->improvements.HasFallout(5) && fallout.HasFallout(location) && !fallout.GetFalloutPreventsWork(5) &&
              fallout.GetFalloutTurnsRemaining(5) == 3 && fallout.GetFalloutDamage() == 29 &&
              fallout.GetReactorCount() == 1 && fallout.GetReactorAge(7) == 1 &&
              fallout.GetReactorByIndex(0)->owner == GameCore::PlayerTypes{4} &&
              fallout.GetReactorByIndex(0)->last_accident == 14, "live fallout ignores retired signal owners");
        std::vector<Hash> visible;
        auto& sight = map.EditPlayerVisibility();
        sight.effects.report = [&](const Visibility::Report& row) { visible.push_back(row.event); };
        sight.PropagateVisibilityChanges(0, 5, Visibility::State::visible, 9, false, 5, 0, {});
        sight.effects.report = {};
        check(visible == std::vector<Hash>{0x827289e6, 0x8cbda9f3, 0xd5243371},
              "visibility resolves fallout and park through the current registry");
        parks.RemovePark(5);
        sites.WriteRecord(1, location, 1, 1);
        f.state->world.FalloutDoTurn();
        check(!parks.IsNationalPark(location) && !f.services->improvements.tiles[5].national_park &&
              fallout.GetFalloutTurnsRemaining(5) == 2 && fallout.GetReactorAge(7) == 2 &&
              rng(game.gameplay) == before && rng(f.map_rng) == generator &&
              game.GetRandNum(51) == next && rng(game.gameplay) == after, "live mutations resume with the saved RNG");
    }
    for (auto record : {R::national_parks, R::archaeology, R::fallout})
        check(std::ranges::find(f.records, record) == f.records.end(), "registered managers bypass host callbacks");

    auto encode = [&](const auto& owner) {
        std::ostringstream out;
        Serialization::OStream writer{out, f.defs, {}};
        writer << owner;
        return out.str();
    };
    auto reject = [&](auto& owner, const std::string& data) {
        std::istringstream input(data);
        Serialization::IStream reader{input, f.defs, {}};
        try {
            reader >> owner;
            throw std::logic_error("malformed plot record accepted");
        } catch (const std::runtime_error&) {}
    };
    auto& restored = parks.parks.emplace_back();
    restored.plots = {5};
    f.services->improvements.tiles[5].national_park = true;
    auto invalid = encode(parks);
    invalid[24] = char(99);
    reject(parks, invalid);
    check(parks.IsNationalPark(location) && f.services->improvements.tiles[5].national_park, "invalid plot preserves live park");
    invalid = encode(sites);
    invalid[8] = 1;
    reject(sites, invalid);
    invalid = encode(fallout);
    invalid.pop_back();
    reject(fallout, invalid);
    check(sites.records.size() == 2 && fallout.GetReactorAge(7) == 2 && rng(game.gameplay) == after,
          "failed child and truncated manager leave active records intact");
    f.body.Uninitialize();
    check(!parks.GetCount() && !f.services->improvements.tiles[5].national_park && sites.records.empty() &&
          fallout.plots.empty(), "plot owners release map data on teardown");
}

void district_domains(bool bridge_complete) {
    namespace def = GameCore::Definition;
    MapHost f;
    auto& game = f.live;
    auto& map = *f.tiles;
    auto& services = *f.services;
    auto& placement = services.placement;
    const Hash sizes[]{0xbadcafe};
    const Hash buildings[]{MakeHash("BUILDING_GOLDEN_GATE_BRIDGE"), MakeHash("BUILDING_PANAMA_CANAL")};
    const Hash districts[]{PlotYield::city_center, MakeHash("DISTRICT_CANAL"), MakeHash("DISTRICT_WONDER")};
    auto repo = def::RepositoryTest{*f.session.m_pkDefinitions};
    for (Hash key : districts) add_definition(repo.districts, &def::District::m_DistrictTypeHash, key);
    repo.districts.m_Definitions[2]->SetIsInternalOnly(true);
    add_definition(repo.district_xp2, &def::District_XP2::m_DistrictTypeHash, districts[1]);
    repo.district_xp2.m_Definitions[0]->SetIsCanal(true);
    for (Hash key : buildings) add_definition(repo.buildings, &def::Building::m_BuildingTypeHash, key);
    for (Hash key : {buildings[1], buildings[0]})
        add_definition(repo.building_xp2, &def::Building_XP2::building_type_hash, key);
    repo.building_xp2.m_Definitions[0]->SetIsCanalWonder(true);
    repo.building_xp2.m_Definitions[1]->SetIsBridge(true);

    Map::Stream catalog{map, sizes, {}, {buildings}};
    f.body.map_stream = &catalog;
    f.defs.yields = {{PlotYield::food}, {PlotYield::production}, {PlotYield::gold},
                     {PlotYield::science}, {PlotYield::culture}, {PlotYield::faith}};
    f.defs.terrain_changes = {{100, {PlotYield::food, 1}}};
    f.defs.districts = {{districts[0]}, {districts[1]}, {districts[2]}};
    game.InitializeGame();
    game.ManagerInitializePlayer(0, -1);
    game.InitializeLocalPlayer();
    map.Initialize({8, 4, 60, -70, true, false, 0});
    auto* area = map.EditAreas().Add();
    area->Initialize(area->GetID(), false);
    auto* land = map.EditLandmasses().Add();
    for (int i = 0; i < 32; ++i) {
        services.improvements.tiles.at(i).area = area->GetID();
        placement.plots.at(i).landmass = land->GetID();
        f.yields.plots.at(i).terrain = i == 24 ? 1 : 0;
    }
    const WorkerCityID key{0, 42};
    for (int i : {9, 10, 12, 14, 24}) {
        auto& tile = placement.EditCityAttributes(*f.map.GetPlot(i));
        tile.SetOwningCity(key);
        if (i == 9) tile.working = key;
        if (i == 14) f.yields.plots.at(i).wonder = 1;
        if (i == 24) f.yields.plots.at(i).wonder = 0;
    }
    std::stringstream wire;
    const auto before = rng(game.gameplay);
    wire << f.body;
    const ZoningDefinition zones[]{{.hash = districts[0]}, {.hash = districts[1]}, {.hash = districts[2]}};
    DistrictManager manager;
    manager.definitions = zones;
    DistrictConstruction::World sites{services.land, zones};
    GameCore::City::Districts production{manager, f.yields, {}, 10};
    std::optional<DistrictConstruction::Construction> build;
    auto& slots = services.live_slots.manager;
    const auto read = slots.read;
    slots.read = [&](PlayerPart part, std::istream& in, auto& player) {
        if (!read(part, in, player)) return false;
        if (part == PlayerPart::cities) {
            auto& city = placement.players[0].cities.try_emplace(key.id, key, services.starting.State(0).religion).first->second;
            city.identity.location = f.map.GetPlot(10)->location;
            city.buildings.entries.resize(2);
            if (bridge_complete) city.buildings.entries[0].location = 24;
            f.yields.cities = {{key, 10, &city.buildings}};
            build.emplace(sites, city);
        }
        if (part == PlayerPart::districts) {
            manager.Initialize(player, {}, f.defs.features.size());
            build->Bind(production);
            for (int i : {9, 10, 12, 14, 24}) {
                auto* work = build->Create(f.map.GetPlot(i)->location, i == 10 ? 0 : i < 14 ? 1 : 2, false, false);
                check(work && work->native, "district placement belongs to the restored player");
                work->state.complete = i != 12;
            }
        }
        return true;
    };
    wire >> f.body;
    auto valid = [&](Id i, Id mask) { return placement.plots.at(i).AreAllDomainsValid(mask); };
    check(valid(9, 1) && valid(10, 1) && !valid(12, 1) && valid(14, 1) && valid(24, 4) == bridge_complete,
          "district canal, adjacent center, unfinished district, canal wonder and bridge completion");
    auto& effects = f.state->effects->GetPlotYields();
    check(&effects == &placement.PlotModifiers() && effects.GetCollection().size() == 1 &&
          f.yields.plots[9].effects && f.yields.plots[9].effects == effects.GetPlotYields(placement.plots[9].GetPlotYieldEffect()) &&
          f.yields.plots[9].district == &sites.placed.at(9).state, "restored working plot and district owners");
    check(f.state->yield_monitor && rng(game.gameplay) == before, "plot restoration preserves gameplay RNG");
    const auto& observer = f.state->yield_monitor->monitor;
    check(&observer.terrain == &f.yields && &observer.turns == &f.state->processor &&
          &observer.trade == GameCore::Trade::Manager::Get(f.owner) &&
          observer.plot_yields.size() == 32 && observer.plot_yields[10][0] == f.defs.city_food &&
          observer.plot_yields[0][0] == 1 && observer.bindings.size() == 4,
          "monitor reads the restored world with the owned processor and trade manager");
    for (auto step : {S::plot_yields, S::valid_domains, S::district_domains, S::yield_monitor})
        check(std::ranges::find(f.steps, step) == f.steps.end(), "no delegated plot fixups");
    f.body.Uninitialize();
    check(!f.state->yield_monitor, "monitor released on teardown");
}

void archive_factories(MapHost& f) {
    using Key = GameCore::Player::ComponentID;
    using GameCore::PlayerTypes;
    using namespace GameCore::AI::Control;
    auto& game = f.live;
    auto& registry = f.session.archiveFactories;
    const auto before = rng(game.gameplay);
    const auto unit = registry.at("Unit"), formation = registry.at("Formation");
    const Hash uid = 0x10002, fid = 0x20001;
    FAutoArchiveHeader u{Key{PlayerTypes{1}, uid, Key::UNIT}.GetBits(), "Unit"};
    FAutoArchiveHeader g{Key{PlayerTypes{1}, fid, Key::FORMATION}.GetBits(), "Formation"};
    auto& roster = f.services->starting.State(1);
    std::stringstream packet;
    Serialization::IStream input{packet, {}, {}};
    check(!unit.create(u, input) && !unit.destroy(g), "unit requires a bound archive loader and matching type");
    f.body.load_unit = [](auto& stream, auto& record, auto& moving) {
        MessageStream::Read(stream.bytes, record.ai_type);
        MessageStream::Read(stream.bytes, moving.remaining_q8);
    };
    auto truncated = [&](const auto& callback, FAutoArchiveHeader& header) {
        std::istringstream bytes("x");
        Serialization::IStream shortInput{bytes, input.definitions, {}};
        try {
            (void)callback.create(header, shortInput);
        } catch (const std::runtime_error&) {
            return;
        }
        throw std::runtime_error("truncated archive should fail");
    };
    truncated(unit, u);
    truncated(formation, g);
    check(!roster.FindByID(uid) && !roster.movement.units.contains(uid) && !roster.movement.formations.Find(fid),
          "failed loads roll back new unit and formation slots");
    MessageStream::Write(packet, 17);
    MessageStream::Write(packet, 378);
    auto* loaded = unit.create(u, input);
    auto* record = roster.FindByID(uid);
    check(loaded && record && loaded->owner == record && loaded->GetID() == u.GetID() &&
          record->ai_type == 17 && roster.movement.units.at(uid).remaining_q8 == 378,
          "registered unit callback publishes the live slot");
    f.body.load_unit = {};
    GameCore::Formation::Instance group;
    group.id = fid;
    group.owner = 1;
    group.members = {uid};
    group.remaining_q8 = 251;
    std::ostringstream save;
    PlayerStream::WriteFormation(save, group);
    auto fields = save.str().substr(4);
    fields.insert(4 + sizeof(PlotCoord) + 4 + 4 + 4 + 8, 1, char(1));
    packet << fields << '!';
    auto* restored = formation.create(g, input);
    check(restored && restored->GetID() == g.GetID() && packet.get() == '!' &&
          roster.movement.formations.at(fid).evaluating && roster.movement.units.at(uid).formation == fid,
          "registered formation consumes evaluation state and repairs unit membership");
    check(formation.destroy(g) && !formation.destroy(g), "registered formation removed once");
    record->PostAutoArchiveCreate(f.services->starting);
    check(unit.destroy(u) && !unit.destroy(u), "registered unit removed through immediate kill");
    auto* player = game.GetPlayer(1);
    const auto city = registry.at("City::Instance");
    FAutoArchiveHeader cityHeader{Key{PlayerTypes{1}, 0x70003, Key::CITY}.GetBits(), "City::Instance"};
    auto& cities = f.services->placement.players.at(1);
    check(!city.create(cityHeader, input), "unbound player city codec leaves the payload untouched");
    auto* existing = cities.CreateAt(0x80003, roster.religion);
    check(existing && city.destroy(cityHeader) && !city.destroy(cityHeader) && !cities.Size(),
          "registered city destruction resolves the occupied slot in the current transfer world");
    GameCore::AI::Control::Manager control;
    auto* previous = player->ai_control;
    player->ai_control = &control;
    const auto contract = registry.at("Control::Contract");
    FAutoArchiveHeader c{Key{PlayerTypes{1}, 0x30029, Key::AI_CONTRACT}.GetBits(), "Control::Contract"};
    FAutoArchiveHeader unknown{Key{PlayerTypes{1}, 0x50029, Key::AI_CONTRACT}.GetBits(), "Control::Contract"};
    for (int value : {2, 70, 9, 4, 41, 12, 1, 256}) MessageStream::Write(packet, value);
    MessageStream::Write(packet, PlotCoord{2, 3});
    packet << '!';
    check(!contract.create(unknown, input) && !contract.destroy(u), "contract type and component dispatch");
    truncated(contract, c);
    check(control.contracts.empty(), "failed contract load never publishes ownership");
    auto* archive = contract.create(c, input);
    auto* request = control.FindContract(41);
    check(archive && archive->GetID() == c.GetID() && request && archive == &request->GetAutoArchive() &&
          dynamic_cast<PurchasePlotContract*>(request) && request->GetPriority() == 70 &&
          request->GetTimeLimit() == 9 && request->GetPlayer() == PlayerTypes{1} && packet.get() == '!',
          "contract type in upper half selects derived payload, lower half selects registration");
    GameCore::AI::Control::Handle handle;
    handle.Subscribe(request);
    check(handle.get() == request && contract.destroy(c) && !handle.get() && !control.FindContract(41) && contract.destroy(c),
          "deleting destructor removes contract and missing ID still succeeds");
    player->ai_control = previous;
    check(before == rng(game.gameplay), "archive callbacks leave gameplay RNG unchanged");
}

void map_reload() {
    MapHost f;
    auto& game = f.live;
    auto& map = *f.tiles;
    const Hash sizes[]{0xbadcafe}, continents[]{0x1234abcd}, rivers[]{0xabcd1234};
    Map::Stream catalog{map, sizes, continents};
    catalog.rivers = rivers;
    f.body.map_stream = &catalog;
    game.InitializeGame();
    for (Id id : {1, 0}) game.ManagerInitializePlayer(id, -1);
    game.InitializeLocalPlayer();
    f.owner.global_ai = &f.global_ai;
    const auto ai_player = GameCore::PlayerTypes{1};
    f.global_ai.GetEspionageManager().OnPlayerIntroduced(ai_player);
    game.SetCurrentGameTurn(53);
    f.state->keyed_parameters.scalars[12].Set(101);
    map.Initialize({2, 1, 60, -70, true, false, 0});
    using GameCore::Context::Globals;
    const auto observer = game.local_observer;
    game.local_observer = 1000;
    check(&Globals::GetPlayerVisibility() == &map.GetPlayerVisibility() &&
          &Globals::GetLocalObserverVisibility() == &map.GetPlayerVisibility(1000),
          "observer all uses map visibility");
    game.local_observer = -1;
    check(&Globals::GetLocalObserverVisibility() == &map.GetPlayerVisibility(-1),
          "invalid observer uses no visibility");
    game.local_observer = observer;
    archive_factories(f);
    {
        std::stringstream packet;
        const std::array<Hash, 6> yields{101, 102, 103, 104, 105, 106};
        Serialization::IStream input{packet, {}, yields};
        using GameCore::Trade::Vertex;
        GameCore::Trade::Edge original;
        original.Initialize(29, Vertex(Vertex::Kind::city, 1, 3), Vertex(Vertex::Kind::city, 2, 7));
        Serialization::OStream output{packet, input.definitions, yields};
        original.Write(output);
        packet.seekg(4); // Host strips the save version for archive payloads.
        const auto edge = f.session.archiveFactories.at("Trade::Edge");
        auto& header = original.GetAutoArchive().getHeader();
        auto& graph = GameCore::Trade::Manager::Edit(f.owner)->graph;
        auto* loaded = edge.create(header, input);
        check(loaded && graph.EditEdge(29) && &graph.EditEdge(29)->GetAutoArchive() == loaded &&
              packet.peek() == EOF && edge.destroy(header) && !edge.destroy(header) && !graph.EditEdge(29),
              "registered trade callbacks load and remove an edge on the current game");
    }
    auto* area = map.EditAreas().Add();
    area->Initialize(area->GetID(), false);
    auto* land = map.EditLandmasses().Add();
    for (int i : {0, 1}) {
        f.services->improvements.tiles.at(i).area = area->GetID();
        f.services->placement.plots.at(i).landmass = land->GetID();
        f.yields.plots.at(i).terrain = 0;
    }
    f.yields.plots.at(1).continent = 0;
    auto& water = *GameCore::Map::River::Manager::Edit(f.owner);
    water.AddRiver(17)->SetType(0);
    water.next_id = 20;
    using ID = GameCore::Player::ComponentID;
    const ID unit{GameCore::PlayerTypes{1}, 123, ID::UNIT};
    map.EditUnits().AddUnit(unit, 1, 0, 0u);
    f.services->starting.layer_zero_counts[1] = 1;
    auto& sight = map.EditPlayerVisibility().EditVisibility(1);
    sight.SetGroupRevealed(Visibility::own, 1, true);
    sight.SetGroupVisibilityCount(Visibility::own, 1, 4);
    sight.AddOutgoingVisibility(0);
    f.owner.EditSyncRandom().Initialize(3579);
    game.GetRandNum(19);
    const auto before = rng(f.owner.GetSyncRandom()), generator = rng(f.map_rng);
    std::ostringstream archive;
    auto previous = game.signals;
    auto prior_primary = f.state->effect_objects->MakeObject(game.GetPlayer(1));
    check(prior_primary && !previous->unit_moved.Empty(), "nonempty owned object pool before save");
    check(!f.session.Write(archive) && f.records.front() == R::religion &&
          std::ranges::find(f.records, R::map) == f.records.end(), "owned map precedes delegated religion");
    const auto expected = game.GetRandNum(57);
    const auto next = rng(game.gameplay);
    const auto read = f.body.read;
    f.body.read = [&](R record, std::istream& in) {
        read(record, in);
        if (record == R::religion)
            check(game.GetCurrentGameTurn() == 53 && game.allocation.empty() &&
                  f.state->keyed_parameters.scalars.at(12).AsInt() == 101 &&
                  map.GetUnits().IsUnitAt(unit, 1, 0, 0u) && map.GetPlayerVisibility().GetPlayerCount() == 2,
                  "map and keyed parameters precede the player allocation");
        if (record == R::barbarians)
            check(map.GetPlayerVisibility(0).GetVisibilityCount(1) == 4 &&
                  game.GetPlayer(1)->GetEspionageAI().GetOwner() == ai_player,
                  "shared sight and GlobalAi owner links precede barbarians");
    };
    for (int pass = 0; pass < 2; ++pass) {
        f.records.clear();
        std::istringstream input(archive.str() + "!");
        check(!f.session.Read(input) && input.get() == '!' && !f.session.IsLoading() &&
              std::ranges::find(f.records, R::map) == f.records.end(), "context reload continuation");
        check(game.signals != previous && previous->unit_moved.Empty() &&
              !game.GetSignals().unit_moved.Empty() && &f.state->effects->GetSignals() == &game.GetSignals(),
              "plot movement subscriptions follow the reinitialized game");
        auto* current = game.GetPlayer(1);
        auto& pool = f.state->effects->pool();
        check(!current->GetModifierObject() && pool.GetObjects().empty(),
              "a saved unreferenced primary is released after the effects record");
        auto primary = f.state->effect_objects->MakeObject(current);
        check(primary && primary != prior_primary && primary == current->GetModifierObject() &&
              pool.FindObject(primary->GetInstanceId()) == primary, "new primary is indexed in the live pool");
        prior_primary = std::move(primary);
        previous = game.signals;
        check(std::ranges::find(f.records, R::global_ai) == f.records.end() &&
              std::ranges::find(f.steps, S::global_ai) == f.steps.end() &&
              game.GetPlayer(1)->game == &game && game.GetPlayer(1)->EditCities() &&
              &game.GetPlayer(1)->roster->player.world == &f.services->cities_world &&
              &map.GetImprovementBuilder().game == &f.services->placement,
              "post-load AI, city and map lookups reach the context-owned game");
        check(f.state->yield_monitor && f.state->yield_monitor->monitor.bindings.size() == 4 &&
              f.state->yield_monitor->monitor.plot_yields.size() == 2, "one monitor subscription set per reload");
        check(game.GetMap() == &map && map.GetMapSize() == 0 && f.yields.plots.at(1).continent == 0 &&
              map.View(1).IsUnit() && map.GetUnits().IsUnitAt(unit, 1, 0, 0u) &&
              water.GetNumRivers() == 1 && water.EditRiverByID(17) && water.EditRiverByID(17)->GetType() == 0 && water.next_id == 20,
              "one restored river, shared geography and live occupant");
        check(map.GetPlayerVisibility(1).IsRevealed(1) && map.GetPlayerVisibility(0).GetVisibilityCount(1) == 4 &&
              map.GetPlayerVisibility(1).GetVisibilityCount(1) == 4, "visibility indexed by restored player order");
        check(rng(game.gameplay) == before && rng(f.map_rng) == generator &&
              game.GetRandNum(57) == expected && rng(game.gameplay) == next, "next gameplay draw after reload");
        map.EditUnits().RemoveUnit(unit, 1, 0, 0u);
        water.AddRiver(32);
    }
    const auto oldRun = f.body.run;
    bool releasedYields = false;
    f.body.run = [&](S step) {
        if (step == S::unsubscribe_lua)
            releasedYields = f.state->yield_monitor && f.state->yield_monitor->monitor.plot_yields.empty();
        oldRun(step);
    };
    f.session.ShutdownGame();
    check(releasedYields, "cached plot yields released at game shutdown");
    check(f.global_ai.GetEspionageManager().empty() && !f.session.GetGame() && !GameCore::Context::Globals::GetMap() &&
          !f.session.GetStream().map_stream, "map binding released with game");
}

// Check fresh evaluations separately from the state bytes in RequirementSystem.
// PlayerIsAtWar reads the city subject's player ID. These probes use a player as the independent context.
void archived_war_requirements(GameEffects::Instance& effects) {
    using State = GameEffects::RequirementState;
    namespace req = GameEffects::Requirements;
    auto& system = effects.GetRequirementSystem();
    auto resolve = [&]<class T>(const char* name, int context, int subject, State expected) {
        auto owner = effects.pool().FindObject(context);
        auto target = effects.pool().FindObject(subject);
        auto leaf = std::dynamic_pointer_cast<T>(system.GetRequirement(owner, target, name));
        check(leaf && leaf->GetDefinition() == system.GetRequirementDefinition(name) &&
              leaf->GetState() == expected && leaf->Test() == expected, name);
        check(system.GetRequirement(owner, target, name) == leaf, "stock relationship cache");
    };
    resolve.operator()<req::PlayerDeclaredWar>("REQUIRES_PLAYER_DECLARED_JOINT_WAR", 337, 339, State::NotMet);
    resolve.operator()<req::PlayerHasMet>("REQUIRES_PLAYERS_HAVE_MET", 337, 337, State::NotMet);
    resolve.operator()<req::PlayerHasMet>("REQUIRES_PLAYERS_HAVE_MET", 337, 339, State::AlwaysMet);
    resolve.operator()<req::PlayerIsAtPeaceWithAllMajors>("REQUIRES_PLAYER_AT_PEACE_WITH_ALL_MAJORS", 347, 3184, State::Met);
    resolve.operator()<req::PlayerIsAtWar>("REQUIRES_PLAYER_IS_AT_WAR", 337, 862, State::NotMet);
    resolve.operator()<req::PlayerIsAtWar>("REQUIRES_PLAYER_IS_AT_WAR", 337, 682, State::Met);
}

void participant_objects(MapHost& f, DistrictConstruction::World& sites,
                         const GameEffects::ModifierObjectReferenceList& refs) {
    auto& game = f.live;
    auto& state = *f.owner.state;
    auto* codec = state.ObjectStream(f.body.players);
    const auto* global = GameCore::Context::Globals::GetMap();
    check(global && global == game.map_instance && codec && &global->grid == &codec->objects.plots.map &&
          &state.effects->GetSignals() == &game.GetSignals() &&
          state.effects->units() && state.effects->units()->lifetime &&
          state.effects->units()->lifetime == GameCore::Unit::Manager::Edit(f.owner) &&
          state.effects->units()->yields == &f.defs && &codec->objects == state.effect_objects &&
          &codec->objects.world == &f.services->placement && &codec->objects.plots == &f.yields &&
          &codec->objects.pool == &state.effects->pool() &&
          state.effects->units()->objects == state.effect_objects &&
          &state.effects->GetPlotYields() == f.services->placement.plot_modifiers.get(),
          "map effects share the active placement, pool and unit services");
    check(refs.size() == 10211, "complete game-owned object pool");
    auto& pool = state.effects->pool();
    namespace owners = GameEffects::Objects;
    auto* player = game.GetPlayer(0);
    auto* city = player->EditCities()->cities.Slots().Find(65536);
    auto* unit = game.GetPlayer(8)->EditUnits()->FindByID(393219);
    auto* district = sites.EditDistrict(0, 65536);
    auto* governors = GameCore::Player::Governors::Edit(*f.owner.ActiveManager(), 15);
    auto require = [&]<class T>(int id) {
        auto object = std::dynamic_pointer_cast<T>(pool.FindObject(id));
        check(bool(object), "expected archived owner class");
        return object;
    };
    check(player && city && district && unit && governors && unit->unit_services.lock().get() == state.effects->units() &&
          require.operator()<owners::Player>(337)->GetPlayer() == player &&
          require.operator()<owners::City>(676)->GetCity() == city &&
          require.operator()<owners::District>(677)->GetDistrict() == district->native &&
          require.operator()<owners::Governor>(1952)->GetGovernor() == governors->GetGovernorByID(65536) &&
          require.operator()<owners::Unit>(2111)->GetUnit() == unit,
          "native object IDs resolve to restored owners");
    const auto* relations = GameCore::Game::DiplomaticRelations::Get(f.owner);
    const auto* trade = GameCore::Trade::Manager::Get(f.owner);
    const auto* congress = GameCore::Congress::Manager::Get(f.owner);
    check(codec->alliances == &GameCore::Definitions::GetAllianceDefinitions() &&
          codec->beliefs == &GameCore::Definitions::GetBeliefDefinitions() &&
          codec->religions == &GameCore::Definitions::GetReligionDefinitions() &&
          codec->emergencies == &GameCore::Definitions::GetEmergencyAllianceDefinitions() &&
          codec->improvements && &codec->improvements->world == &f.services->improvements &&
          congress && codec->emergency_store == &congress->emergencies &&
          codec->routes && &codec->routes->game == trade && &codec->routes->groups.relations == relations,
          "object stream shares the game catalogs, map, Congress, Trade and diplomacy");
    const auto mound = require.operator()<owners::Improvement>(2637);
    const auto belief = require.operator()<owners::Belief>(1086);
    check(require.operator()<owners::Game>(675)->GetInitializer() == &game &&
          require.operator()<owners::Congress>(83878)->GetInitializer() == &game &&
          belief->GetInitializer() == &game && belief->belief >= 0 && belief->religion >= 0 &&
          require.operator()<owners::Belief>(1125)->belief == -1 &&
          mound->GeometryPlot() == global->grid.GetPlot(3912) && mound->GetPlayer() == game.GetPlayer(39) &&
          mound->GetCity() == game.GetPlayer(39)->EditCities()->cities.Slots().Find(65536),
          "game, Congress, pantheon and improvement identities");
    int teams = 0, beliefs = 0, routes = 0, improvements = 0, emergencies = 0, alliances = 0;
    for (const auto& object : refs) {
        if (auto* route = dynamic_cast<owners::TradeRoute*>(object.get())) {
            const auto* live = route->GetRoute();
            check(live && live == trade->GetRoute(live->origin, live->destination) &&
                  route->GetPlayer() == game.GetPlayer(live->origin.owner), "live active trade route");
            ++routes;
        } else if (auto* plot = dynamic_cast<owners::Improvement*>(object.get())) {
            check(plot->GeometryPlot() == global->grid.GetPlot(plot->GetPlotIndex()) &&
                  int(plot->GetImprovement()) >= 0, "map plot and improvement catalog");
            ++improvements;
        } else if (auto* event = dynamic_cast<owners::Emergency*>(object.get())) {
            const auto [target, type, start] = event->GetEmergency();
            check(&event->emergencies() == codec->emergency_store &&
                  congress->emergencies.GetEmergency(int(target), int(type), start), "saved emergency history");
            ++emergencies;
        } else if (auto* pact = dynamic_cast<owners::Alliance*>(object.get())) {
            const auto [first, second, type] = pact->GetAlliance();
            check(relations->GetAllianceType(int(first), int(second)) == int(type), "live alliance partners");
            ++alliances;
        } else if (auto* team = dynamic_cast<owners::Team*>(object.get())) {
            check(team->GetTeamPlayers() == game.GetTeamPlayers(team->GetTeam()) &&
                  team->GetTeamPlayers(), "live team roster");
            ++teams;
        } else if (dynamic_cast<owners::Belief*>(object.get())) ++beliefs;
    }
    check(routes == 159 && improvements == 1151 && emergencies == 4 && alliances == 26 &&
          teams == 14 && beliefs == 40, "all remaining archived object classes");
    const auto& factories = state.effects->collectionFactories();
    auto collect = [&](const char* name, int owner) {
        auto it = std::ranges::find_if(factories, [&](auto& factory) {
            return factory->type == GameCore::Utilities::MakeHash(name);
        });
        check(it != factories.end(), "registered live collection");
        auto collection = (*it)->create(pool.FindObject(owner));
        Modifiers::Objects items;
        check(collection && collection->GetItems(items), "enumerated restored owners");
        return items;
    };
    auto verify_cache = [&](const auto* actor) {
        auto primary = codec->objects.MakeObject(actor);
        check(primary && primary == actor->GetModifierObject() &&
              pool.FindObject(primary->GetInstanceId()) == primary, "primary in the restored pool");
    };
    verify_cache(player);
    verify_cache(city);
    verify_cache(unit);
    int moves = 0;
    auto off = state.effects->GetGameEventHandler().WhenUnitMoves(
        UnitLifetime::GetComponentID(*unit), [&](const auto& moved, PlotCoord, PlotCoord) {
            if (&moved == unit) ++moves;
        });
    game.GetSignals().unit_moved.Emit(unit, PlotCoord{1, 1}, PlotCoord{1, 2});
    off();
    check(moves == 1, "one movement callback through the live effects instance");
    const auto owner_unit = collect("COLLECTION_OWNER_UNIT", 2111);
    check(collect("COLLECTION_OWNER_PLAYER", 676) == Modifiers::Objects{pool.FindObject(337)} &&
          owner_unit == Modifiers::Objects{unit->GetModifierObject()} &&
          !collect("COLLECTION_TEAM_CITIES", 337).empty() &&
          !collect("COLLECTION_TEAM_UNITS", 337).empty(), "live player, city and unit collections");
    archived_war_requirements(*state.effects);
}

// Use the already resolved XP2 repository. The plot and production views
// retain its collection indices, including definitions absent from the map.
void stock_plot_rules(const GameCore::Definition::Repository& repo, GameCore::AI::ValueManager& defs,
                      std::vector<BuildingDefinition>& buildings, std::vector<ZoningDefinition>& zones) {
    const auto index = [](const auto* row) { return row ? Id(row->GetCollectionIndex()) : -1; };
    const auto copy = [](auto& view, const auto& rows) {
        view.clear();
        view.reserve(rows.GetCount());
        for (const auto& row : rows) view.emplace_back(*row);
    };
    defs = GameCore::AI::ValueManager{};
    for (const auto& row : repo.GetGreatPersonClassDefinitions())
        defs.great_person_classes.push_back(Id(row->GetCollectionIndex()));
    // Project plot rules only. The repository owns the properties and all
    // linked targets throughout the replay.
    for (const auto& row : repo.GetTerrainDefinitions()) {
        auto& view = defs.terrains.emplace_back();
        view.SetTerrainType(row->GetTerrainType());
        view.SetCollectionIndex(row->GetCollectionIndex());
        view.water = row->IsWater();
        view.hills = row->IsHills();
        view.mountain = row->IsMountain();
        view.impassable = row->IsImpassable();
        view.shallow_water = row->IsShallowWater();
        view.appeal = row->GetAppeal();
        view.defense_modifier = row->GetDefenseModifier();
        view.sight_modifier = row->GetSightModifier();
        view.sight_through_modifier = row->GetSightThroughModifier();
        view.movement_cost = row->movement_cost;
        view.terrain_classes = row->GetTerrainClasses();
    }
    for (const auto& row : repo.GetFeatureDefinitions()) {
        auto& view = defs.features.emplace_back();
        view.SetFeatureType(row->GetFeatureType());
        view.SetCollectionIndex(row->GetCollectionIndex());
        view.natural_wonder = row->IsNaturalWonder();
        view.double_adjacent_terrain = row->IsDoubleAdjacentTerrainYield();
        view.no_resource = row->IsNoResource();
        view.appeal = row->GetAppeal();
        view.adds_fresh_water = row->IsAddsFreshWater();
        view.forest = row->IsForest();
        view.impassable = row->IsImpassable();
        view.removable = row->IsRemovable();
        view.sight_through_modifier = row->GetSightThroughModifier();
        view.movement_change = row->GetMovementChange();
        view.defense_modifier = row->GetDefenseModifier();
        view.adjacent_yields = row->GetAdjacentYields();
        view.removal_yields = row->GetFeatureRemoveCollection();
        view.yield_changes = row->GetYieldChanges();
        view.remove_tech = row->GetRemoveTechReference();
        view.adjacent_feature_refs = row->GetAdjacentFeatures();
        view.adjacent_terrain_refs = row->GetAdjacentTerrains();
        view.not_adjacent_terrain_refs = row->GetNotAdjacentTerrains();
        view.not_near_feature_refs = row->GetNotNearFeatures();
        view.valid_terrain_refs = row->GetValidTerrains();
    }
    for (const auto& row : repo.GetResourceDefinitions()) {
        auto& view = defs.resources.emplace_back();
        view.SetResourceType(row->GetResourceType());
        view.SetResourceClassType(row->GetResourceClassType());
        view.SetCollectionIndex(row->GetCollectionIndex());
        view.SetPrereqTechReference(row->GetPrereqTechReference());
        view.SetPrereqCivicReference(row->GetPrereqCivicReference());
        view.happiness = row->GetHappiness();
        view.no_river = row->IsNoRiver();
        view.lake_eligible = row->IsLakeEligible();
        view.requires_river = row->IsRequiresRiver();
        view.adjacent_land = row->IsAdjacentToLand();
        view.harvests = row->GetHarvests();
        view.improvements = row->GetImprovementCollection();
        view.valid_terrain_refs = row->GetValidTerrains();
        view.yield_change_collection = row->GetYieldChangeCollection();
    }
    copy(defs.terrain_changes, repo.GetTerrain_YieldChangeDefinitions());
    copy(defs.feature_changes, repo.GetFeature_YieldChangeDefinitions());
    defs.terrain_class_count = repo.GetTerrainClassDefinitions().GetCount();
    for (const auto& row : repo.GetYieldDefinitions())
        defs.yields.push_back({row->GetTypeHash(), row->GetDefaultValue()});
    for (const auto& row : repo.GetResource_ConditionDefinitions())
        defs.conditions.emplace_back(PlotYield::Condition{row->GetResourceTypeHash(), row->IsUnlocksFromEffect()});
    for (const auto& row : repo.GetDistrict_XP2Definitions())
        defs.district_xp2.push_back({row->GetDistrictTypeHash(), row->IsPreventsDrought()});
    for (const auto& row : repo.GetImprovement_XP2Definitions())
        defs.improvement_xp2.push_back({row->GetImprovementTypeHash(), row->IsPreventsDrought()});

    for (const auto& row : repo.GetAdjacency_YieldChangeDefinitions()) {
        auto& rule = defs.adjacency.emplace_back();
        rule.id = row->GetID();
        rule.change = {index(row->GetYieldTypeReference()), row->GetYieldChange()};
        rule.tiles_required = row->GetTilesRequired();
        rule.civic = index(row->GetPrereqCivicReference());
        rule.obsolete_civic = index(row->GetObsoleteCivicReference());
        rule.tech = index(row->GetPrereqTechReference());
        rule.obsolete_tech = index(row->GetObsoleteTechReference());
        rule.self = row->IsSelf();
        rule.river = row->IsAdjacentRiver();
        rule.sea_resource = row->IsAdjacentSeaResource();
        rule.resource = row->IsAdjacentResource();
        rule.resource_class = row->GetAdjacentResourceClass();
        rule.wonder = row->IsAdjacentWonder();
        rule.other_district = row->IsOtherDistrictAdjacent();
        rule.natural_wonder = row->IsAdjacentNaturalWonder();
        rule.feature = index(row->GetFeatureReference());
        rule.improvement = index(row->GetImprovementReference());
        rule.terrain = index(row->GetTerrainReference());
        rule.district = index(row->GetDistrictReference());
    }
    for (const auto& row : repo.GetImprovementDefinitions()) {
        auto& view = defs.improvements.emplace_back();
        view.hash = row->GetTypeHash();
        view.appeal = row->m_Appeal;
        view.appeal_yield = row->GetYieldFromAppealHash();
        view.appeal_percent = row->GetYieldFromAppealPercent();
        view.goody = row->m_Goody;
        view.goody_notify = row->IsGoodyNotify();
        for (const auto* change : row->GetYieldChanges())
            view.changes.push_back({index(change->GetYieldReference()), change->GetYieldChange()});
        for (const auto* bonus : row->GetBonusYieldChanges())
            view.bonuses.emplace_back(PlotYield::Bonus{{index(bonus->GetYieldReference()), bonus->GetBonusYieldChange()},
                index(bonus->GetPrereqTechReference()), index(bonus->GetPrereqCivicReference())});
        for (const auto* link : row->GetAdjacencyYieldChanges()) {
            const auto* rule = link->GetYieldChangeReference();
            view.adjacency.push_back({rule ? Id(rule->m_CollectionIndex) : -1, MakeHash(link->GetYieldChangeId())});
        }
    }
    const auto citizens = [](auto& view, const auto& row) {
        for (const auto* change : row.GetCitizenYieldChangesReference())
            view.citizens.emplace_back(PlotYield::NamedChange{change->GetYieldTypeHash(), change->GetYieldChange()});
    };
    for (const auto& row : repo.GetDistrictDefinitions()) {
        auto& view = defs.districts.emplace_back();
        auto& zone = zones.emplace_back();
        zone.hash = view.hash = row->GetTypeHash();
        zone.internal = view.internal_only = row->IsInternalOnly();
        view.appeal = row->m_Appeal;
        citizens(view, *row);
        for (const auto* link : row->GetAdjacencyYieldChanges()) {
            const auto* rule = link->GetYieldChangeReference();
            view.adjacency.push_back(rule ? Id(rule->m_CollectionIndex) : -1);
        }
        for (const auto* change : row->GetAdjacencyAppealYieldChanges())
            view.adjacent.push_back({{index(change->GetYieldReference()), change->GetYieldChange()},
                change->GetMinimumValue(), change->GetMaximumValue(), change->GetBuildingTypeHash(), change->IsUnimproved()});
        for (const auto* link : row->GetReplacedByCollection())
            view.replaced_by.push_back(index(link->GetReplacementDistrictReference()));
        zone.type = row->GetDistrictType();
        zone.cost = row->GetCost();
        zone.requires_placement = row->IsRequiresPlacement();
        zone.requires_population = row->IsRequiresPopulation();
        zone.one_per_city = row->IsOnePerCity();
        zone.city_center = row->IsCityCenter();
        zone.military_domain = row->GetMilitaryDomain();
        zone.hit_points = row->GetHitPoints();
        zone.technology = index(row->GetPrereqTechReference());
        zone.civic = index(row->GetPrereqCivicReference());
        if (const auto* xp2 = repo.GetDistrict_XP2Definitions().Find(zone.hash)) {
            zone.canal = xp2->IsCanal();
            zone.one_per_river = xp2->IsOnePerRiver();
        }
    }
    for (const auto& row : repo.GetBuildingDefinitions()) {
        auto& view = defs.buildings.emplace_back();
        auto& building = buildings.emplace_back();
        building.rules.type_hash = view.hash = row->GetTypeHash();
        citizens(view, *row);
        building.rules.cost = row->GetCost();
        building.rules.wonder = row->IsIsWonder();
        building.rules.prerequisite_district = index(row->GetPrereqDistrictReference());
        building.internal = row->IsInternalOnly();
        building.capital = row->IsCapital();
        building.requires_placement = row->IsRequiresPlacement();
        building.technology = index(row->GetPrereqTechReference());
        building.civic = index(row->GetPrereqCivicReference());
        building.outer_defense_hp = row->GetOuterDefenseHitPoints().value_or(0);
        building.outer_defense_strength = row->GetOuterDefenseStrength();
        if (const auto* xp2 = repo.GetBuilding_XP2Definitions().Find(view.hash)) building.BindXP2(*xp2);
    }
}

void player_prefix(const char* path) {
    sqlite3* raw{};
    const int status = sqlite3_open_v2(path, &raw, 1, nullptr);
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> database(raw, sqlite3_close);
    check(!status, "open the archived player gameplay database read-only");
    namespace def = GameCore::Definition;
    MapHost f(false, true, raw);
    auto& game = f.live;
    auto& slots = f.services->live_slots;
    Test::MapStreamCatalog map;
    auto catalog = map.Read(std::cin, *f.tiles, f.defs);
    f.body.map_stream = &catalog;
    auto& segments = game.processor.segments;
    for (Hash hash : {0xf980657bu, 0x4c376b13u, 0x7bcc921du, 0x8ac162adu, 0xb52a667bu, 0x2c2337c1u, 0xd74f83e5u})
        segments.indices.emplace(hash, segments.indices.size());

    auto keys = [] {
        Hash count;
        MessageStream::Read(std::cin, count);
        std::vector<Hash> rows(count);
        for (auto& row : rows) MessageStream::Read(std::cin, row);
        return rows;
    };
    const auto roster = keys(), difficulties = keys(), goodies = keys(), bonuses = keys(), minors = keys(),
               resolutions = keys(), units = keys(), buildings = keys(), districts = keys(), projects = keys(),
               features = keys(), terrains = keys(), resources = keys(), yields = keys(), improvements = keys(),
               religions = keys(), beliefs = keys(), eras = keys(), classes = keys(), individuals = keys(),
               happiness = keys(), loyalty = keys(), continents = keys(), actions = keys(), sources = keys(),
               civs = keys(), abilities = keys(), promotions = keys(), technologies = keys(), civics = keys(),
               governments = keys(), policies = keys(), tiers = keys(), unit_promotions = keys(), operations = keys();
    const auto governors = keys(), governor_promotions = keys(), hero_classes = keys();
    check(roster.size() == 43 && roster.front() == 0, "expected traced player order");
    const auto agendas = keys(), random_events = keys();
    f.players.agendas = agendas;
    f.players.random_events = random_events;
    const auto configuration = keys();
    check(configuration.size() == roster.size() * 6, "stock XP2 configuration");
    for (std::size_t i = 0; i < roster.size(); ++i) {
        const auto* row = configuration.data() + i * 6;
        f.config.slots[roster[i]] = GameCore::Configuration::Player::Instance{
            Id(row[0]), row[1], row[2], row[3], Id(row[4]), row[5]};
    }
    for (auto hash : difficulties) f.config.difficulties.emplace(hash, f.config.difficulties.size());
    auto install = [](auto& rows, const auto& values) {
        rows.resize(values.size());
        for (std::size_t i = 0; i < values.size(); ++i) rows[i].hash = values[i];
    };
    auto& graphs = *game.graphs;
    Research::LoadResearchCatalog(path, graphs.techs, graphs.culture);
    check(graphs.techs.eras.size() == eras.size(), "stock research eras");
    f.config.eras.clear();
    for (std::size_t i = 0; i < eras.size(); ++i)
        f.config.eras.push_back({eras[i], graphs.techs.eras[i].chronology});
    install(f.policies.governments, governments);
    install(f.policies.policies, policies);
    f.policies.governments_by_tier.resize(tiers.size());
    f.players.districts = {districts};
    f.players.projects = {projects};
    f.players.goodies = goodies;
    f.players.units = units;
    f.players.features = features;
    f.players.continents = continents;
    f.players.promotion_classes = promotions;
    f.players.improvements = improvements;
    slots.manager.minor_bonuses = minors;
    slots.manager.resolutions = resolutions;

    auto& world = f.services->cities_world;
    std::vector<BuildingDefinition> rows;
    std::vector<ZoningDefinition> zones;
    const auto& repo = *f.session.m_pkDefinitions;
    stock_plot_rules(repo, f.defs, rows, zones);
    f.session.indices.Initialize(f.defs);
    f.yields.cities.clear();
    f.yields.techs = &graphs.techs;
    f.yields.culture = &graphs.culture;
    catalog.continents = continents;
    catalog.buildings = {buildings};
    const auto ordered = [](const auto& view, const auto& keys) {
        return std::ranges::equal(view, keys, {}, [](const auto& row) { return row.hash; });
    };
    check(ordered(f.defs.terrains, terrains) && ordered(f.defs.features, features) &&
          ordered(f.defs.resources, resources) && ordered(f.defs.improvements, improvements) &&
          ordered(f.defs.yields, yields) && ordered(f.defs.buildings, buildings) &&
          ordered(f.defs.districts, districts) && ordered(zones, districts),
          "plot, zoning and production definitions match SQLite row order");
    check(f.defs.terrain_changes.size() == 15 && f.defs.feature_changes.size() == 28 &&
          f.defs.adjacency.size() == 95 && zones.at(24).canal && zones.at(13).internal &&
          rows.at(107).rules.wonder && rows.at(108).rules.wonder &&
          repo.GetBuilding_XP2Definitions().Find(buildings.at(107))->IsCanalWonder() &&
          repo.GetBuilding_XP2Definitions().Find(buildings.at(108))->IsBridge(),
          "stock XP2 yield changes, canal and bridge definitions");
    Tourism::Rules tourism{f.services->placement};
    CityStream city{{f.map, {buildings}, {units}, {districts}, {projects}, features}, yields, terrains, resources,
                    improvements, religions, eras, classes, happiness, loyalty};
    DistrictConstruction::World sites{f.services->land, zones};
    auto& sessions = f.services->sessions;
    Contact::Manager contacts{game, slots.relations, sessions, 5};
    Deals::Treaties terms{slots.relations};
    f.deal_context.treaties = &terms;
    terms.transfers = &f.services->cities_world;
    Diplomacy::WarContext wars{f.deal_context};
    for (std::size_t i = 0; i < actions.size(); ++i) wars.rules[actions[i]].index = i;
    Diplomacy::ProposalEffects proposals{wars};
    Diplomacy::DiplomacyState state{contacts, proposals};
    state.unit_count = units.size();
    state.yield_count = yields.size();
    Research::Stream::CultureCatalog culture{graphs.culture, f.policies, tiers, buildings, districts, improvements, features};
    GameCore::XP2::Unit::Commands::Manager command_manager;
    UnitCommands::Codec commands{command_manager, unit_promotions};
    std::vector<def::UnitOperation> operation_rows;
    install(operation_rows, operations);
    UnitOperations::Definitions definitions(std::move(operation_rows));
    const auto domains = keys();
    install(f.services->starting.types, units);
    check(domains.size() == units.size(), "unit domains");
    for (std::size_t i = 0; i < units.size(); ++i) f.services->starting.types[i].domain = domains[i];
    for (auto era : eras) f.config.eras.push_back({era, 0});
    auto& routes = *GameCore::Trade::Manager::Edit(f.owner);
    auto& camps = *GameCore::Barbarian::Manager::Edit(f.owner);
    auto& rebels = *GameCore::FreeCities::Manager::Edit(f.owner);
    std::vector<NpcUnitDefinition> types_for_npcs;
    const auto& catalog_units = f.session.m_pkDefinitions->GetUnitDefinitions();
    for (unsigned i = 0; i < catalog_units.GetCount(); ++i) {
        const auto& row = *catalog_units.At(i);
        types_for_npcs.push_back({row.GetTypeName(), {}, row.GetCombat(), Id(domains.at(i))});
    }
    NpcPlayer tribes{63, f.yields, types_for_npcs}, free{62, f.yields, types_for_npcs};
    NpcGame npc;
    npc.occupants = &f.tiles->GetUnits();
    std::map<Hash, NpcUnit> barbarian_views, free_views;
    auto& lifetime = *GameCore::Unit::Manager::Edit(f.owner);
    f.owner.state->npc = &npc;
    npc.resolve_player = [&](int id) -> NpcPlayer* {
        auto* owner = game.IsBarbarian(id) ? &tribes : game.IsFreeCities(id) ? &free : nullptr;
        if (!owner || !game.GetPlayer(id)) return nullptr;
        owner->BindUnits(lifetime, owner == &tribes ? barbarian_views : free_views);
        if (owner->live != game.GetPlayer(id)) throw std::logic_error("detached NPC roster");
        return owner;
    };
    auto& congress_world = *GameCore::Congress::Manager::Edit(f.owner);
    TradeOperations::World route_orders{routes, f.services->placement, congress_world, f.defs};
    UnitOperations::Registry registry{definitions};
    for (auto hash : operations) {
        if (hash == SkipTurn::move_to_hash) GameCore::Unit::Operations::MoveTo::Register(registry);
        else if (hash == TradeOperations::make_route)
            GameCore::Unit::Operations::XP2::MakeTradeRoute::Register(registry, route_orders);
        else registry.Register(std::make_unique<GameCore::Unit::Operations::BaseHandler>(hash));
    }
    UnitStreamTypes types{abilities, terrains, features, classes, promotions, unit_promotions,
                          individuals, religions, buildings, {}, {}, yields, districts, improvements, technologies};
    f.services->starting.operation_definitions = &definitions;
    f.services->starting.terrain_count = terrains.size();
    f.services->starting.feature_count = features.size();
    f.services->starting.person_class_count = classes.size();
    f.services->starting.abilities.resize(abilities.size());
    std::vector<PromotionUnitType> unit_classes(units.size());
    std::vector<PromotionType> promotion_types(unit_promotions.size());
    SpyOperations::Types missions{definitions, {}};
    struct Components {
        bool ready = false, notify = false;
        GameCore::Unit::Experience experience;
        SpyUnit spy{experience};
        GameCore::Unit::Espionage espionage;
        Components(GameCore::Unit::Instance& unit, PlayerPromotions& pool, const SpyOperations::Types& types)
            : experience{unit, unit.health, pool, ready, notify}, espionage(spy, types) {}
    };
    std::map<const GameCore::Unit::Instance*, Components> children;
    UnitStream unit{f.services->starting, registry, types};
    unit.experience = [&](const auto& value) -> const auto& { return children.at(&value).experience; };
    unit.espionage = [&](const auto& value) -> auto& { return children.at(&value).espionage; };
    std::vector<TrainingDefinition> training_definitions(units.size());
    auto& people = *GameCore::Game::GreatPeople::Edit(f.owner);
    people.LoadIndividuals(repo.GetGreatPersonIndividualDefinitions());
    f.yields.great_people = &people.past;
    people.classes.resize(classes.size());
    people.yield_count = yields.size();
    std::vector<Stats::UnitDefinition> kinds(units.size());
    auto& pairing = *GameCore::ObjectPairing::Manager::Edit(f.owner);
    Governors::Rules governor_rules;
    install(governor_rules.governors, governors);
    install(governor_rules.promotions, governor_promotions);
    auto& history = *GameCore::Game::History::Manager::Edit(f.owner);
    auto& heroes = *GameCore::Game::HeroesManager::Edit(f.owner);
    f.owner.global_ai = &f.global_ai;
    GameCore::AI::BehaviorTree::InitializeBehaviorTreeNodeIndices();
    struct Participant {
        Id id;
        MapHost& host;
        GrantPlayer& grant;
        GameCore::Trade::Manager& routes;
        GameCore::Game::GreatPeople& people;
        GameCore::ObjectPairing::Manager& pairing;
        std::span<const BuildingDefinition> buildings;
        std::span<const TrainingDefinition> units;
        PlayerPromotions promotion_pool;
        GameCore::Player::Resources stock;

        GameCore::Player::NameManager& names = *grant.name_manager;
        PlayerBuildingProduction production{};
        CityTransfer::BuildingOverrides overrides{host.services->cities_world, id, buildings,
                                                 {.leader = std::span<const Id>{}}};
        DistrictManager zoning{};
        GameCore::Player::Diplomacy contact{};
        Diplomacy::WearinessDistribution distribution{};
        Tourism::Player visitor{id};
        GameCore::Player::Espionage espionage{id};
        Elimination::Captivity captivity{};
        PlayerUpkeep account{host.live.graphs->techs, grant.techs, grant.treasury, host.live.graphs->culture, grant.culture,
                             host.services->live_slots.influence[id], stock};
        GameCore::Player::Trade& trade = routes.players[id];
        PlayerUnitProduction unit_production{};
        UnitTraining training{units, unit_production, nullptr, host.config.slots.at(id).IsMajor(), &stock};
        UnitManager unit_manager{grant, training, promotion_pool};
        TrainingTraits traits{host.config.slots.at(id).level};
        PlotYield::Player viewer{&grant.techs, &grant.culture};
        GreatPeople::Player person_owner{id};
        GameCore::Player::GreatPeoplePoints points{people};
        GameCore::Player::Quests quests{};
        Influence::Player quest_owner{id, false, Influence::CivilizationLevel{
            host.config.slots.at(id).IsMajor(), host.config.slots.at(id).IsMinor()}};
        Score::Player score{};
        std::optional<GameCore::Player::Stats> stats{};
        ImprovementCapture capture{id, host.config.slots.at(id).IsMajor(), host.map, pairing};
        PlayerEffects::Grants projects_owner{host.live.players[id]};
        GameCore::AI::Control::Manager control{};
        GameCore::AI::InfluenceMap danger{};
        GameCore::AI::Planning::Manager planning{};
        GameCore::AI::CultureAi culture_ai{};
        GameCore::Formation::Instance formation{};
        GameCore::Rules::Players::Shared::Instance placement{host.map, formation, grant.movement.units, id, 0};
        CityRangeAttack::DistrictStrength strength{host.services->starting, placement};
        GameCore::AI::GrandStrategic strategy{};
        GameCore::AI::Homeland homeland{};
        GameCore::AI::Military military{};
        GameCore::AI::Research research{};
        GameCore::AI::Tactical tactical{};
        GameCore::AI::Targets targets{};
        GameCore::AI::BehaviorTree::Manager trees{};
    };
    std::map<Id, std::unique_ptr<Participant>> participants;
    for (Id id : roster) {
        auto& slot = participants[id];
        slot.reset(new Participant{id, f, f.services->starting.State(id), routes, people, pairing,
            rows, training_definitions, {game.gameplay, 5, unit_classes, promotion_types},
            {Economic{100}, std::vector<std::optional<def::Resource_Consumption>>(resources.size())}});
        auto& p = *slot;
        slots.relations.players[id] = &p.contact;
        state.city_weariness[id] = &p.distribution.losses;
        state.tourism[id] = &p.visitor;
        p.trade.definitions = {Id(yields.size()), Id(improvements.size()), Id(terrains.size())};
        p.account.trade.emplace(routes, id);
        p.account.espionage = &p.espionage;
        p.account.quests = &p.quests;
        p.account.diplomacy = &p.contact;
        p.account.great_people.emplace(p.points, PlotYield::YieldTypes{});
        p.score.id = id;
        p.person_owner.plot_player = &p.viewer;
        f.yields.players.slots[id] = {id, &p.viewer};
        p.grant.unit_manager = &p.unit_manager;
        p.zoning.definitions = zones;
        world.city_rules[id].buildings = &p.production;
    }
    f.services->starting.experience = [&](auto& value) -> auto& {
        auto& p = *participants.at(value.owner);
        return children.try_emplace(&value, value, p.promotion_pool, missions).first->second.experience;
    };
    GameCore::Player::Governors::Register(*f.owner.ActiveManager(), "Governors", [&] {
        return new GameCore::Player::Governors(world.pressure, governor_rules);
    });
    struct Codecs {
        PlayerCitiesStream cities;
        PlayerDiplomacyStream diplomacy;
        DistrictStream district;
        PlayerSpyStream spies;
        PlayerReligionStream religion;
        ResourcesStream goods;
        TreasuryStream gold;
        PlayerUnitStream units;
        PlayerTradeStream trade;
        GreatPeoplePointsStream points;
        InfluenceStream influence;
        PlayerQuestsStream quests;
        PlayerImprovementsStream improved;
        PlayerGovernorStream titles;
        PlayerHeroesStream heroes;
        PlayerStatsStream statistics;
    };
    std::map<Id, Codecs> codecs;
    int planning_shutdowns = 0;
    game.player_lifecycle.initialize = [&](PlayerManagerKind kind, const PlayerParameters& params) {
        const auto id = params.id;
        auto& p = *participants.at(id);
        auto& player = game.players[id];
        if (kind == PlayerManagerKind::resources) {
            check(params.serialization, "restore from the archived manager");
            if (codecs.empty()) f.global_ai.Initialize();
            player.roster->manager.upkeep = &p.account;
            state.Bind();
            p.unit_manager.parent = &player;
            auto& orders = slots.envoys.players.at(id);
            orders.kind = game.IsMajor(id) ? Influence::Kind::major : game.IsMinor(id) ? Influence::Kind::minor :
                          game.IsBarbarian(id) ? Influence::Kind::barbarian : Influence::Kind::free_cities;
            orders.yield_per_given_token.resize(yields.size());
            p.stock.Initialize(player, p.viewer);
            p.viewer.terrain_work_source = &player.terrain_work_impassable;
            auto& congress = *GameCore::Player::Congress::Edit(*f.owner.ActiveManager(), id);
            auto& live = p.stats.emplace(p.grant.treasury, congress, std::span<const Stats::Unit>{},
                                        std::span<const CityYields* const>{}, kinds, yields.size(), projects.size());
            live.score = &p.score;
            player.culture_ai = &p.culture_ai;
            player.m_pkDiplomaticAi = &world.diplomacy.at(id);
            player.grand_strategic_ai = &p.strategy;
            player.m_pkHomelandAI = &p.homeland;
            player.military_ai = &p.military;
            player.research_ai = &p.research;
            player.m_pkTacticalAI = &p.tactical;
            player.external_targets = &p.targets;
            p.targets.bindServices(sites, p.strength);
            p.targets.relations = &slots.borders;
            player.behavior_trees = &p.trees;
            player.ai_control = &p.control;
            player.influence_map = &p.danger;
            player.unit_planning = &p.planning;
            p.capture.improvements = &f.services->improvements.players[id];
            player.roster->manager.improvements = &p.capture;
            auto& manager = *GameCore::Player::Governors::Edit(*f.owner.ActiveManager(), id);
            p.account.governors = world.city_rules[id].governors = &manager;
            auto& owner = heroes.players.try_emplace(id, heroes, id, p.projects_owner, live).first->second;
            p.account.congress = orders.congress = &congress;
            state.stats[id] = p.account.stats = p.grant.statistics = congress.statistics = &live;
            codecs.emplace(id, Codecs{
                {city, p.overrides, continents, &tourism},
                {p.contact, world.diplomacy[id], p.distribution.losses, p.visitor,
                 yields, units, actions, sources, civics, technologies, civs},
                {p.zoning, sites, {districts}, yields, classes, features, improvements, abilities, promotions, technologies, civics},
                {p.espionage, p.captivity, commands, definitions},
                {p.grant.religion, f.faith, graphs.techs, {districts}, beliefs, individuals, promotions},
                {p.stock, f.defs}, {p.grant.treasury, improvements},
                {unit, p.unit_manager, p.traits, civics, technologies, resources, [&](auto& value) { children.erase(&value); }},
                {player, p.trade, yields, improvements, terrains},
                {p.points, p.person_owner, f.defs, classes, yields},
                {orders, yields}, {p.quests, game, p.quest_owner}, {*p.capture.improvements}, {manager},
                {owner, History::Archive{history}, hero_classes},
                {live, {units}, f.players.projects, MessageStream::YieldArrayStream{yields}}});
        }
        if (kind == PlayerManagerKind::districts) p.zoning.Initialize(player, {}, features.size());
        if (kind == PlayerManagerKind::names) p.names.Initialize();
        if (kind == PlayerManagerKind::espionage) p.espionage.Reset(p.captivity);
        if (kind == PlayerManagerKind::religion) p.grant.religion.WallAttackCountsByClass().resize(promotions.size());
    };
    game.player_lifecycle.uninitialize = [&](PlayerManagerKind kind, Id id) {
        auto& p = *participants.at(id);
        if (kind == PlayerManagerKind::cities) {
            f.services->placement.players.at(id).Destroy();
            world.states.at(id).clear();
        }
        if (kind == PlayerManagerKind::districts) DistrictStream::DestroyContainer(p.zoning);
        if (kind == PlayerManagerKind::resources) p.stock.Uninitialize();
        if (kind == PlayerManagerKind::units) {
            if (!p.planning.IsInitialized() && !p.danger.boundTo(game.players[id]) &&
                !game.players[id].unit_planning && !game.players[id].influence_map)
                ++planning_shutdowns;
        }
        if (kind == PlayerManagerKind::heroes) {
            codecs.erase(id);
            heroes.players.erase(id);
            p.stats.reset();
            if (codecs.empty()) {
                children.clear();
                sites.placed.clear();
                sites.players.clear();
            }
        }
        if (kind == PlayerManagerKind::improvements)
            p.account.governors = world.city_rules[id].governors = nullptr;
        if (kind == PlayerManagerKind::stats) {
            state.stats[id] = p.grant.statistics = p.account.stats = p.account.congress->statistics = nullptr;
            p.account.congress = slots.envoys.players.at(id).congress = nullptr;
        }
    };
    slots.manager.bind = [&](const auto& player, PlayerRecords& records) {
        auto& c = codecs.at(player.id);
        records.cities = &c.cities;
        records.diplomacy_stream = &c.diplomacy;
        records.district_stream = &c.district;
        records.name_manager = &participants.at(player.id)->names;
        records.culture_catalog = &culture;
        records.spy_stream = &c.spies;
        records.religion_stream = &c.religion;
        records.resources_stream = &c.goods;
        records.stats_stream = &c.statistics;
        records.tech_rules = &graphs.techs;
        records.treasury_stream = &c.gold;
        records.unit_stream = &c.units;
        records.trade_stream = &c.trade;
        records.great_people_points_stream = &c.points;
        records.influence_stream = &c.influence;
        records.quests_stream = &c.quests;
        records.wmd_definitions = &f.defs;
        records.improvements_stream = &c.improved;
        records.governor_stream = &c.titles;
        records.heroes_stream = &c.heroes;
    };
    struct Shutdown {
        MapHost& host;
        ~Shutdown() {
            host.session.ShutdownGame();
            host.services->starting.hero_manager = nullptr;
        }
    } shutdown{f};
    slots.manager.participant_definitions = &f.defs;
    slots.manager.read = {};
    slots.manager.write = {};
    auto check_pool = [](GameCore::Player::Instance& player) {
        auto* pool = player.GetCityManager();
        check(pool && pool == player.owned_city_ai.get() && pool == player.roster->city_manager &&
              pool->m_pkPlayer == &player && pool->IsInitialized() && pool->m_cityAis.size() == player.GetCities()->Size(),
              "player and roster share the restored city AI pool");
        for (auto& record : player.EditCities()->cities.Native()) {
            auto* build = pool->Find(record.city_build_ai_id);
            check(build && record.HasCityBuildAI() && &record.GetCityBuildAI() == build &&
                  build->GetCity() == &record && build->GetComponentID().GetID() == record.city_build_ai_id &&
                  build->yields == &*record.yields && build->evaluation.IsUpdated(), "city and AI identities");
            const auto& center = build->evaluators.front().GetEvaluation();
            check(center.Location == record.GetLocation() && center.Reservation == build->reservations().data() &&
                  center.UnitPresentValue == build->unitValues().data() &&
                  center.ProjectPresentValue == build->projectValues().data() &&
                  center.BuildingAdjacencyBonuses == build->buildingValues().data(), "live city AI score rows");
        }
        return pool;
    };
    // End at the first RequirementSystem byte. Hold the actual references
    // while the reader unwinds, before its local object list is destroyed.
    struct Boundary {};
    struct PrefixInput final : std::stringbuf {
        MapHost& host;
        GameEffects::ModifierObjectReferenceList refs;
        PrefixInput(MapHost& host, const std::string& frame) : std::stringbuf(frame, std::ios::in), host(host) {}
        int_type underflow() override {
            const auto byte = std::stringbuf::underflow();
            if (byte != traits_type::eof()) return byte;
            auto& pool = host.owner.state->effects->pool();
            for (const auto& [id, weak] : pool.GetObjects()) {
                auto object = weak.lock();
                check(object && object->GetInstanceId() == id, "live owner at archived instance ID");
                refs.push_back(std::move(object));
            }
            throw Boundary{};
        }
    };
    struct PrefixOutput final : std::streambuf {
        explicit PrefixOutput(std::string& frame) { setp(frame.data(), frame.data() + frame.size()); }
        int_type overflow(int_type) override { throw Boundary{}; }
    };
    f.body.read = [](R, std::istream&) { throw std::logic_error("missing registered game reader"); };
    f.body.write = [](R, std::ostream&) { throw std::logic_error("missing registered game writer"); };
    std::string context_frame, canonical;
    MessageStream::ReadString(std::cin, context_frame);
    constexpr std::size_t trade_start = 71027796, people_start = 71497442;
    check(context_frame.size() == 73741108, "Context fixture boundary");
    const auto generator = rng(f.map_rng);
    const auto gameplay = std::tuple{872261551u, 922992u, 0u, std::uint8_t{1}, 0u};
    // The outer and inner hash tables can reorder on reload. Check each
    // serialized edge independently of iteration order on the second pass.
    auto edge_records = [&](const auto& graph) {
        std::map<int, std::string> records;
        for (const auto& edge : graph.edges) {
            std::ostringstream bytes;
            Serialization::OStream out{bytes, f.defs, yields};
            edge.Write(out);
            check(records.emplace(edge.id, bytes.str()).second, "duplicate trade edge");
        }
        return records;
    };
    std::map<int, std::string> saved_edges;
    auto write_prefix = [&](std::size_t size) {
        std::string storage(size, '\0');
        PrefixOutput buffer(storage);
        std::ostream output(&buffer);
        output.exceptions(std::ios::badbit);
        try {
            f.session.Write(output);
            throw std::runtime_error("missing requirement writer boundary");
        } catch (const Boundary&) {}
        return storage;
    };
    auto& first = *participants.at(0);
    for (int pass = 0; pass < 2; ++pass) {
        const auto waits = f.waits;
        PrefixInput frame(f, context_frame);
        std::istream input(&frame);
        input.exceptions(std::ios::badbit);
        try {
            f.session.Read(input);
            throw std::runtime_error("missing requirement reader boundary");
        } catch (const Boundary&) {}
        input.clear();
        check(input.tellg() == std::streamoff(context_frame.size()) && f.session.IsLoading() &&
              game.PlayerCount() == roster.size() && std::ranges::equal(roster, game.allocation) &&
              std::ranges::equal(roster, game.lists.ever_alive) && game.lists.alive.size() == 35 &&
              game.IsFreeCities(62) && game.IsBarbarian(63), "partial restore cursor, allocation and levels");
        const auto& canal = f.yields.plots.at(4491);
        check(canal.owner == 10 && canal.city_id == 2097157 && canal.wonder == 107 &&
              canal.terrain == 4 && canal.GetDistrictType() == 13 &&
              buildings.at(canal.wonder) == MakeHash("BUILDING_PANAMA_CANAL") &&
              f.yields.cities.size() == 245, "stock Panama Canal plot, district and city owners");
        auto& player = *game.GetPlayer(0);
        check(player.GetTreasury() == &first.grant.treasury && player.GetReligion() == &first.grant.religion &&
              player.GetDiplomacy() == &first.contact && player.GetStats() == &*first.stats &&
              player.GetQuests() == &first.quests && player.GetTrade() == &first.trade, "live player components");
        check(player.GetLocation() == PlotCoord{74, 43} && player.GetFormations()->size() == 35 &&
              player.GetCities()->Size() == 11 &&
              std::ranges::equal(player.GetGoodyHut()->PlayerGoodies(), std::vector<Id>{1, 2, 0, 0, 0, 0, 0}) &&
              GameCore::Player::Bonuses::Get(*f.owner.ActiveManager(), 0)->FlatBonuses().at(7) == 50 &&
              GameCore::Player::Congress::Get(*f.owner.ActiveManager(), 0)->favor == 104 &&
              GameCore::Game::Religion::Get(f.owner)->GetReligions().size() == 7 &&
              first.contact.wars_declared == 3 && first.grant.name_manager->UsageCounts().size() == 40 &&
              first.grant.GetCount() == 36 && first.quests.influence == &first.quest_owner && &first.quests.GetPlayer() == &player &&
              player.GetInfluence()->points_earned_q8 == 27008, "live player views");
        const auto inventory = player.GetWMDs().GetWMDs();
        const auto plots = player.GetImprovements()->GetImprovementPlots();
        check(inventory.size() == 2 && inventory[0] == 0 && inventory[1] == 8 &&
              plots.size() == 157 && plots.front() == 4631 && plots.back() == 4046 &&
              plots.data() == f.services->improvements.players.at(0).Plots().data(), "inventory and improved plots");
        const auto& manager = *GameCore::Player::Governors::Get(*f.owner.ActiveManager(), 0);
        check(&manager == first.account.governors && manager.GetNumGovernors() == 7 && manager.points == 15 &&
              manager.GetGovernorByID(65536) && manager.GetGovernorByID(65536)->GetTurnsOnSite({19, 65536}) == 5 &&
              &manager.identity() == player.GetCulturalIdentity() && manager.identity().m_pkPlayer.get() == &player &&
              !manager.identity().AlwaysLoyalCoastalHomeContinentCount(), "registered governors and identity");
        const auto& restored = player.GetHeroes();
        check(&restored == &heroes.players.at(0) && restored.influence_chance.size() == 64 &&
              restored.suzerain_count.size() == 64 && restored.discovered.empty() && restored.claims.empty(),
              "inactive Heroes record");
        check(std::ranges::count(player.encountered_units, true) == 86 &&
              std::ranges::count(player.revealed_features, true) == 7 &&
              std::ranges::count(player.found_continents, true) == 6, "participant discovery arrays");
        check(first.control.owner == &player && first.control.IsInitialized() && first.control.running_as_human &&
              first.control.priority == 4 && first.control.controllers.size() == 39 && first.control.contracts.size() == 59 &&
              first.control.FindContract(51495), "restored Control manager");
        check(planning_shutdowns == pass * 43 && first.danger.boundTo(player) && &player.GetInfluenceMap() == &first.danger &&
              first.danger.NumCells() == 6996 && first.danger.GetInfluence(f.map.GetPlotXY(971)) == 554 &&
              first.danger.religiousCells().empty() && first.planning.boundTo(player) &&
              &player.EditUnitPlanning() == &first.planning, "live influence cells and planning manager");
        auto* pool = check_pool(player);
        check(pool->m_cityAis.Generation() == 0xe0000 && pool->m_cityAis.FirstFree() == 11,
              "player zero city pool generation and free list");
        const auto& destinations = first.culture_ai.GetRockBandDestinations();
        check(first.culture_ai.boundTo(player) && &player.GetCultureAI() == &first.culture_ai &&
              first.culture_ai.GetCivicAnalyzers().size() == civics.size() &&
              first.culture_ai.GetPolicyAnalyzers().size() == policies.size() &&
              first.culture_ai.BestPolicyValue(GameCore::GovernmentSlotTypes{0}).raw == 0x199300 &&
              destinations.size() == 3165 && destinations[0].Location() == PlotCoord{5, 0} &&
              destinations[3164].Location() == PlotCoord{87, 65} &&
              first.culture_ai.GetGreatWorkValue(GameCore::GreatWorkListIndex{0}, true).raw == 0x21d05 &&
              first.culture_ai.greatWorkManager().workingGreatWorkValues().size() == 228,
              "restored culture AI analysis, rock band destinations and Great Works");
        auto* governors_ai = GameCore::AI::Governors::Find(player);
        check(player.GetDiplomaticAI().GetPlayer() == &player && player.GetEconomicAI().IsInitialized() &&
              governors_ai && governors_ai->boundTo(player) && first.strategy.boundTo(player) && first.homeland.boundTo(player) &&
              first.military.boundTo(player) && first.research.GetTechModifierAnalyzers().size() == technologies.size() &&
              first.tactical.boundTo(player) && first.targets.boundTo(player) && first.trees.GetOwner() == &player &&
              first.targets.GetKnowledgeBase().game == &game, "participant receivers share the restored slot");
        check(player.agendas == std::vector<Id>{66, 21, 14} && player.agenda_visibility == std::vector<Id>{0, 2, 3} &&
              player.hut_replacements.size() == improvements.size(), "agendas and player tail");
        check(first.military.GetAllOperations().size() == 1, "one active naval operation");
        for (const auto& op : first.military.GetAllOperations())
            check(op.GetOwner() == &player && first.military.GetOperationForTree(op.GetTreeControlId()) == &op &&
                  first.trees.FindById(op.GetTreeManagerId()), "operation, controller and behavior tree identities");
        check(f.waits > waits && !f.body.pause.IsPaused() && game.GetDynamicProperties().empty(),
              "game properties, pause and job barrier before GameEffects");
        const auto& quests = *GameCore::Quests::Manager::Get(f.owner);
        const auto& emergency = *GameCore::Emergency::Manager::Get(f.owner);
        check(quests.techs == &graphs.techs && quests.culture == &graphs.culture &&
              &quests.envoys == &slots.envoys && quests.assigned == 650 && quests.current.size() == 105 &&
              quests.completed.size() == 197 && quests.current.front().m_iID == 27 &&
              quests.logic.size() == GameCore::Definitions::GetQuestDefinitions().GetCount(),
              "registered quests use live envoy and research services");
        check(emergency.congress == &congress_world && congress_world.emergencies.entries.size() == 44 &&
              congress_world.resolutions.size() == 2 && congress_world.discussions.size() == 8 &&
              congress_world.history.size() == 19, "Congress retains the earlier Emergency records");
        const auto& invitees = *std::next(congress_world.emergencies.entries.begin(), 39);
        check(invitees.target == 7 && invitees.start == 584 && invitees.examined.size() == 14,
              "emergency invitees");
        for (int i = 0; i < 14; ++i)
            check(invitees.examined[i] == (context_frame[71528281 + i] != 0), "nonzero invitee flag");
        const auto& events = *GameCore::Game::RandomEvents::Get(f.owner);
        check(&events.events.climate == GameCore::Game::Climate::Manager::Get(f.owner) &&
              events.events.history.size() == 329 && f.services->climate.consumed.size() == 20 &&
              events.events.climate.GetValues().storms.size() == 95 &&
              GameCore::Game::NationalParks::Get(f.owner)->GetCount() == 7 &&
              f.services->improvements.tiles.at(1910).national_park &&
              GameCore::Game::Archaeology::Get(f.owner)->records.size() == 136 &&
              GameCore::Game::Fallout::Manager::Get(f.owner)->plots.size() == 6996,
              "restored climate, event and map managers");
        const auto& moments = history.GetMomentList();
        check(moments.size() == 10439 && moments.back().id == 10438 && moments.back().turn == 592 &&
              moments.back().era == 8 && GameCore::Game::Eras::Get(f.owner)->live_history == &history &&
              GameCore::Game::Eras::Get(f.owner)->start_turn == 418 &&
              GameCore::Game::Stats::Get(f.owner)->buildings.GetNumBuildingsBuilt(0) == 243,
              "history and game counts");
        check(&slots.relations == GameCore::Game::DiplomaticRelations::Get(f.owner) &&
              slots.relations.players[0] == &first.contact && slots.relations.HasMet(63, 0) &&
              slots.relations.GetGrievanceScore(2, 63) == 140 &&
              GameCore::Game::Gossip::Manager::Get(f.owner)->items.size() == 17451 &&
              GameCore::Game::NameManager::Get(f.owner)->CityNameWasUsed("LOC_CITY_NAME_TYRE"),
              "registered diplomatic relations, gossip and names");
        const auto& analysis = f.owner.GetAnalysisManager();
        check(analysis.GetTechnology().Graph().empty() && analysis.GetCivic().Graph().empty(),
              "research restored before post-load builds the analysis graphs");
        const auto& works = f.services->works.works;
        check(GameCore::Game::SecretSocietyManager::Get(f.owner)->societies.empty() &&
              heroes.claimants.empty() && f.services->starting.hero_manager == &heroes &&
              GameCore::Game::Economic::Manager::Get(f.owner)->trade == &routes &&
              graphs.culture.works == &f.services->works && works.size() == 228 &&
              works.front().player == 8 && works.back().turn == 590 &&
              graphs.culture.nodes.size() == 61 && graphs.techs.nodes.size() == 75 &&
              &f.services->starting.techs == &graphs.techs && &f.services->starting.civics == &graphs.culture,
              "shared heroes, economy, Great Works, civics and technologies");
        for (Id id : roster)
            for (auto& build : game.GetPlayer(id)->GetCityManager()->m_cityAis)
                check(!std::as_const(build.workingContract()).get(), "deferred city contract");
        check(participants.at(2)->captivity.GetNumSpiesCaptured() == 4 &&
              participants.at(10)->captivity.GetNumSpiesCaptured() == 5 && !game.processor.players[1].alive && game.GetPlayer(1)->GetCities()->Size() == 0 &&
              game.GetPlayer(1)->GetUnits()->GetCount() == 1 && game.GetPlayer(17)->GetLocation() == PlotCoord{0, 48} &&
              game.GetPlayer(17)->GetUnits()->GetCount() == 5 && game.GetPlayer(62)->GetCities()->Size() == 15 &&
              game.GetPlayer(62)->GetUnits()->GetCount() == 29 && game.GetPlayer(63)->GetUnits()->GetCount() == 9,
              "eliminated major, minor, Free Cities and barbarian rosters");
        unsigned builds = 0, unit_count = 0;
        for (Id id : roster) {
            auto& actor = *game.GetPlayer(id);
            auto& slot = *participants.at(id);
            auto& requests = slot.control;
            const auto& turn = game.processor.players[id];
            slot.quest_owner.alive = turn.alive;
            unit_count += actor.GetUnits()->GetCount();
            for (const auto& member : actor.EditUnits()->units.Native())
                check(bool(member.archaeology.unsubscribe_home) == (member.archaeology.home_city != none),
                      "home building subscription matches the restored unit");
            if (!pass) {
                Write(std::cout, id);
                Write(std::cout, turn.alive);
                Write(std::cout, actor.WasEverAlive());
                Write(std::cout, actor.GetCities()->Size());
                Write(std::cout, Hash(actor.GetUnits()->GetCount()));
            }
            check(actor.IsInitialized() && actor.GetDiplomacy() == &slot.contact &&
                  actor.GetTreasury() == &slot.grant.treasury && actor.GetReligion() == &slot.grant.religion &&
                  actor.GetResources() == &slot.stock && actor.GetUnits() == &slot.grant &&
                  actor.GetQuests() == &slot.quests && slot.quests.influence == &slot.quest_owner &&
                  actor.GetStats() == &*slot.stats && actor.GetTrade() == &slot.trade &&
                  actor.GetCulturalIdentity() == &slot.account.governors->identity() &&
                  actor.GetCulturalIdentity()->m_pkPlayer.get() == &actor && slot.planning.boundTo(actor) &&
                  requests.owner == &actor && slot.danger.boundTo(actor), "live participant services");
            auto* pool = check_pool(actor);
            builds += pool->m_cityAis.size();
            if (game.IsMinor(id)) {
                for (auto& build : pool->m_cityAis) {
                    if (id == 19 || id == 21) {
                        // Computed probes with a fixed seed, independent of the
                        // saved gameplay stream. Only player 19 has a tied score.
                        GameCore::Random decision;
                        decision.Initialize(1);
                        auto at = PlotCoord::Default();
                        check(build.GetBestDistrict(at, decision) == 10 &&
                              districts.at(10) == MakeHash("DISTRICT_NEIGHBORHOOD") &&
                              at == (id == 19 ? PlotCoord{63, 47} : PlotCoord{99, 49}) &&
                              decision.calls == unsigned(id == 19) && decision.seed == (id == 19 ? 1103527590u : 1u),
                              "restored city-state district choice and tie draw");
                    }
                }
            }
        }
        check(builds == 245 && unit_count == 1262 && game.GetPlayer(34)->GetAiControlManager().FindContract(56885) &&
              f.global_ai.GetNumStartingCities() == 42 && f.global_ai.GetMayhemTracker().GetMayhem() == 26928.5f &&
              game.GetPlayer(63)->GetEspionageAI().GetOwner() == GameCore::PlayerTypes{63} &&
              game.GetPlayer(62)->GetReligiousAI().GetOwner() == GameCore::PlayerTypes{62},
              "city pools, control requests and global AI roster");
        check(std::ranges::equal(roster, map.players) &&
              f.tiles->GetPlayerVisibility().GetPlayerCount() == roster.size(), "full visibility roster");
        const auto storage = write_prefix(context_frame.size());
        const auto encoded = std::string_view(storage);
        // Team IDs differ on the native reload. Compare each pool to its own capture.
        constexpr std::size_t pool_start = 73314265;
        check(encoded.substr(pool_start) == std::string_view(context_frame).substr(pool_start),
              "archived object IDs, versions, types, component keys, subtypes and payloads");
        check(rng(game.gameplay) == gameplay && rng(f.map_rng) == generator, "no random draws through the object pool");
        check(camps.player == &tribes && tribes.live == game.GetPlayer(63) && camps.current_turn == game.GetCurrentGameTurn() &&
              camps.tribes.size() == 197 && camps.num_camps == 3 && !camps.regions.empty() &&
              std::ranges::count_if(camps.tribes, [](const auto& tribe) { return tribe.IsAlive(); }) == 3 &&
              !tribes.live->GetSignals().turn_activate.Empty(), "restored camps, region evaluators and activation");
        check(rebels.player == &free && free.live == game.GetPlayer(62) && rebels.cities.size() == 55 &&
              std::ranges::count(rebels.cities, true, &GameCore::FreeCities::Instance::alive) == 15 &&
              rebels.cities[21].retaliation_tree == 4259874 && rebels.cities[21].retaliation_target == 2 &&
              free.tree_exists(rebels.cities[21].retaliation_tree), "restored Free Cities retaliation tree");
        for (auto* npc : {&tribes, &free}) {
            auto& control = npc->live->GetAiControlManager();
            auto& roster = npc->live->EditUnits()->units;
            check(!control.turn_cache && npc->units.size() == roster.size() && npc->units == control.units,
                  "shared NPC unit views before post-load builds the turn cache");
            for (const auto* unit : npc->units)
                check(&roster.at(unit->record->GetID()) == unit->record &&
                      unit->controller == unit->record->GetAiController(), "live NPC unit and controller");
        }
        auto* edge = routes.graph.EditEdge(1515);
        const auto& trader = participants.at(10)->grant.units.at(8716323);
        check(routes.gameplay == &game.gameplay && game.GetSignals().trade == &routes &&
              routes.next_id == 1925 && routes.graph.Validate() && routes.graph.edges.size() == 1571 &&
              edge && edge->route.id == 1859 && edge->cursor == 16 && trader.GetTrade().IsOnActiveRoute(&routes),
              "restored trade graph resolves player ten's active trader");
        check(people.gameplay == &game.gameplay && people.timeline_initialized && people.past.timeline.size() == 159 &&
              people.GetPersonBeenRecruitedBy(people.past.timeline.front().individual) == 10 &&
              people.past.timeline.back().turn == 440 && people.GetNumActiveClaims(-1) == 9,
              "registered recruitment timeline and claims");
        if (!pass) {
            std::cout << encoded;
            canonical.assign(encoded);
            MessageStream::ReadString(std::cin, context_frame);
            check(context_frame.size() == canonical.size() && std::cin.peek() == EOF, "captured Context boundary");
            saved_edges = edge_records(routes.graph);
        } else {
            check(encoded.substr(0, trade_start) == std::string_view(canonical).substr(0, trade_start) &&
                  encoded.substr(people_start, pool_start - people_start) ==
                      std::string_view(canonical).substr(people_start, pool_start - people_start) &&
                  saved_edges == edge_records(routes.graph), "canonical roster, NPCs, RNG, routes and timeline");
            std::istringstream bytes(std::string(encoded.substr(trade_start, people_start - trade_start)));
            Serialization::IStream input{bytes, f.defs, yields};
            GameCore::Trade::Manager decoded{f.map};
            input >> decoded;
            check(bytes.peek() == EOF && decoded.graph.Validate() && decoded.next_id == routes.next_id &&
                  decoded.graph.next_id == routes.graph.next_id && saved_edges == edge_records(decoded.graph),
                  "second graph write retains all edges");
        }
        if (pass) {
            // Exercise the plot portion of Game::Read separately after both writes.
            game.InitializeLocalPlayer();
            RestorePlots(f.body);
            const auto& monitor = f.state->yield_monitor->monitor;
            check(&monitor.terrain == &f.yields && &monitor.turns == &f.state->processor &&
                  &monitor.trade == &routes && monitor.bindings.size() == 4 &&
                  monitor.plot_yields.size() == 6996 &&
                  monitor.plot_yields.at(4027) == std::vector<Id>{2,0,0,0,0,0} &&
                  monitor.plot_yields.at(5087) == std::vector<Id>{1,2,0,0,0,0} &&
                  monitor.plot_yields.at(2283) == std::vector<Id>{1,0,1,0,0,0} &&
                  monitor.plot_yields.at(2287) == std::vector<Id>{1,0,0,0,0,0} &&
                  monitor.plot_yields.at(4491) == std::vector<Id>(6) &&
                  f.services->placement.plots.at(4491).AreAllDomainsValid(1),
                  "stock grass, plains hills, coast, ocean and Panama Canal post-load");

            // Separate participant fixup check after both archived round trips.
            // The prefix does not reach the game's full post-load sequence.
            for (Id id : roster) InitializePlayerAIPostLoad(*game.GetPlayer(id));
            for (auto* npc : {&tribes, &free}) {
                auto& control = npc->live->GetAiControlManager();
                check(control.turn_cache && npc->units == control.units, "post-load NPC turn cache shares the restored units");
            }
            auto& economy = game.GetPlayer(0)->GetEconomicAI();
            check(economy.contracts().size() == 5 && economy.contracts()[0].get() == first.control.FindContract(0xdf1c) &&
                  economy.contracts()[0].get(), "economic requests share restored control contracts");
            auto* request = participants.at(21)->control.FindContract(55710);
            for (auto& build : game.GetPlayer(21)->GetCityManager()->m_cityAis)
                check(request && std::as_const(build.workingContract()).get() == request &&
                      build.contracts().size() == 1 && std::as_const(build.contracts()[0]).get() == request,
                      "city-state working and queued requests share an allocation");
            const auto restored = write_prefix(context_frame.size());
            check(std::string_view(restored).substr(trade_start) == encoded.substr(trade_start) &&
                  rng(game.gameplay) == gameplay && rng(f.map_rng) == generator,
                  "isolated player fixups preserve game managers and both RNGs");
            std::cout << std::string_view(restored).substr(0, trade_start);
        }
        // The collection probe can allocate new primary objects.
        participant_objects(f, sites, frame.refs);
        check(edge->AdvancePathToNextPlot() == 5670 && game.GetRandNum(1000) == 548 &&
              game.gameplay.seed == 2356275132u && game.gameplay.calls == 922993 && rng(f.map_rng) == generator,
              "computed next trader step and synchronized draw");
        if (pass) break;
        f.body.pause.paused = true;
        game.EditDynamicProperties()[7].Set(-1);
        f.services->works.works.clear();
        graphs.techs.iteration.clear();
        camps.num_camps = 0;
        rebels.cities[21].retaliation_target = -1;
        people.past.timeline.clear();
        player.agendas.clear();
        player.hut_replacements.clear();
        player.GetDiplomaticAI().TrackTradedFavor(42);
        player.EditGoodyHut()->EditPlayerGoodies()[0] = 99;
        first.capture.improvements->EditPlots().clear();
        first.account.governors->points = 0;
        player.EditHeroes().influence_chance.clear();
        player.encountered_units.clear();
        first.culture_ai.greatWorkManager().workingGreatWorkValues().clear();
        first.control.priority = -1;
        pool->Find(65536)->defaultBuildValue().raw ^= 1;
        first.danger.bindMap(f.map).at(971) = -1;
        first.danger.religiousCells().push_back(27);
    }
}

void map_prefix() {
    MapHost f;
    Test::MapStreamCatalog rows;
    auto catalog = rows.Read(std::cin, *f.tiles, f.defs);
    f.body.map_stream = &catalog;
    auto& segments = f.state->processor.segments;
    for (Hash hash : {0xf980657bu, 0x4c376b13u, 0x7bcc921du, 0x8ac162adu, 0xb52a667bu, 0x2c2337c1u, 0xd74f83e5u})
        segments.indices.emplace(hash, segments.indices.size());
    struct EndMap {};
    auto stop = [](R record, auto&) {
        check(record == R::religion, "unexpected owner in Context through Map");
        throw EndMap{};
    };
    f.body.read = stop;
    f.body.write = stop;
    try {
        f.session.Read(std::cin);
        throw std::runtime_error("missing map boundary");
    } catch (EndMap) {}
    check(f.session.IsLoading() && std::cin.get() == '!' && std::cin.get() == EOF &&
          f.tiles->GetPlayerVisibility().GetPlayerCount() == rows.players.size() &&
          !f.live.gameplay.calls && !f.map_rng.calls, "archived map cursor, visibility and random counters");
    try {
        f.session.Write(std::cout);
        throw std::runtime_error("missing religion boundary");
    } catch (EndMap) {}
    f.session.ShutdownGame();
    check(!f.session.GetGame() && !GameCore::Context::Globals::GetMap() &&
          !f.session.GetStream().map_stream, "map binding released with game");
}

void owned_command_handoff() {
    struct Host final : InstanceHost, NotificationEffects {
        Id local = 3;
        Id EngineLocalPlayer() const override { return local; }
        std::vector<TurnReport> reports;
        void ReportTurn(TurnReport r) override {
            check(messages.IsExecutingMessage() && messages.HasPendingMessages(), "turn report before queue pop");
            reports.push_back(r);
        }
        void WaitForJobs() override {
            TurnEffects::WaitForJobs();
            Fixture::WaitForJobs();
        }
        void DoTurn(Id) override { throw std::runtime_error("unbound player turn manager"); }
        void DoInactiveAITurn(Id) override { throw std::runtime_error("inactive major needs external input"); }
        void DoSetTurnComplete(Id, Hash) override { throw std::runtime_error("missing completion roster"); }
        Id EndTurnBlockingState(Id, bool) override { throw std::runtime_error("missing notification manager"); }
        bool DoAutomation(Id) override { throw std::runtime_error("missing automation roster"); }
        void DoTurnDeactivate(Id) override { throw std::runtime_error("missing deactivation manager"); }
        void ProcessPendingDiplomacy() override { throw std::runtime_error("missing diplomacy manager"); }
        void Added(Id, const GameCore::Reporting::Notification::Instance&) override {}
        void Activated(Id, const GameCore::Reporting::Notification::Instance&, bool) override {}
        void Dismissed(Id, const GameCore::Reporting::Notification::Instance&) override {}
        void LocalBlockingChanged(Id, Id) override {}
    } f;
    const Id local = f.EngineLocalPlayer(), next = 7;
    f.config.slots[local] = {3, 123, 345, Initialization::major};
    f.config.slots[next] = {1, 456, 678, Initialization::major};
    GameCore::Diplomacy::Manager sessions;
    Diplomacy::MessageRegistry registry;
    Diplomacy::SessionSetup setup{sessions, registry, f};
    GameCore::XP2::Context::Instance parent;
    GameCore::XP2::Game::Instance owner(parent, world_factory, f.config, f.map_rng, f);
    owner.resolve_game = [](std::string_view name) -> GameCore::Game::CreateComponentFunc {
        if (name == "Notifications") return {};
        return Test::GameFactory(name);
    };
    auto& state = *owner.state;
    auto& game = state.game;
    auto& turns = state.processor;
    f.Attach(state);
    state.BindWorldTurn(f);
    game.diplomacy_setup = &setup;
    game.map = &f.map;
    owner.RegisterComponents();
    owner.resolve_map = Test::MapFactory;
    owner.CreateComponents();
    StartingGrants grants{game, f.techs, f.culture, f.policies, f.faith, f, f};
    GameCore::City::Placement placement{grants, f.religions};
    GameCore::Map::Improvement::Builder improvements{placement, f.yields};
    CityTransfer::World cities{placement};
    PlayerHost players{cities, improvements, f.players};
    // The player manager calls back into players during teardown, including
    // when an assertion interrupts the round trip.
    struct ReleasePlayers {
        Initializer& game;
        ~ReleasePlayers() { game.UninitializePlayerManager(); }
    } release{game};
    GameStream stream{game, f, state.pause, f.deals};
    stream.players = &players.manager;
    stream.write = f.stream.write;
    stream.read = f.stream.read;
    stream.run = f.stream.run;
    stream.leader_type = f.stream.leader_type;
    GameCore::Context::Instance context{stream};

    game.InitializeGame();
    for (Id id : {next, local}) game.ManagerInitializePlayer(id, -1);
    game.InitializeLists();
    game.InitializeLocalPlayer();
    turns.phase = 0;
    turns.new_game = false;
    turns.turn = turns.last_ai_turn = 592;
    turns.players[local].active = turns.human_first_activated = true;
    turns.players[local].needs_activation = false;
    turns.players[local].needs_activation_event = false;
    turns.players[local].first_activation = false;
    turns.players[local].phase_updates = turns.players[local].turn_updates = 5;
    check(turns.players[next].needs_activation, "next major has not started");
    turns.active_count = 1;
    state.pause.paused = true;
    std::stringstream bytes;
    const auto gameplay = rng(game.gameplay), map = rng(f.map_rng);
    check(!context.Write(bytes), "save active decision");
    const auto records = std::exchange(f.records, {});
    state.pause.paused = false;
    turns.players[local].active = false;
    check(!context.Read(bytes) && !context.IsLoading() && bytes.peek() == EOF && records == f.records,
          "read whole synthetic context before issuing orders");
    game.PostInitialize(true, f.autoplay_effects);
    auto& commands = f.queue_context.value();
    auto& sender = turns.players[local];
    auto& receiver = turns.players[next];
    check(&commands.turns == &turns && &commands.manager == game.messages && &commands.effects == &f &&
          f.diplomacy == &sessions && f.TurnEffects::world == &state.world &&
          turns.ActivePlayer() == local && sender.phase_updates == 5 && sender.turn_updates == 5 &&
          !sender.ai_updates && f.reports.empty() && f.activated.empty() && !commands.HasPendingMessages() &&
          state.pause.IsPaused() && rng(game.gameplay) == gameplay, "restore active human without activation");

    auto& roster = players.rosters.at(local);
    auto* manager = game.GetPlayer(local)->EditTurnManager();
    check(manager == &roster.manager && roster.CityOrder().empty() && roster.UnitOrder().empty(),
          "empty live city and unit rosters");
    PlayerCities completion{sender, {}};
    manager->completion_cities = &completion;
    f.managers[local] = manager;
    std::vector<GameCore::Unit::Operations::Manager*> operations;
    f.automation[local] = &operations;
    TurnNotifications notices{*GameCore::Reporting::Notification::Manager::Edit(owner), f};
    notices.update.configured_human = true;
    f.notifications[local] = &notices;
    std::vector<ActivationStep> steps;
    roster.run = [&](ActivationStep step) { steps.push_back(step); };
    const auto unrelated = f.processor;
    using T = TurnReport::Type;
    commands.RequestAction(Messages::Action::end_turn, -1);
    check(commands.HasPendingMessages() && f.reports.empty(), "submission only queues");
    commands.ProcessMessages();
    check(f.reports == std::vector<TurnReport>{{T::paused_completion, local}} && !sender.turn_complete &&
          sender.phase_updates == 5 && !commands.HasPendingMessages(), "owned pause rejects during execution");
    commands.RequestAction(Messages::Action::pause, -1);
    commands.ProcessMessages();
    check(!state.pause.IsPaused(), "queued unpause reaches owned game");
    f.global_ai.ProcessAi();
    check(!commands.RequestEndTurnIfReady(local), "pending jobs block driver");
    f.global_ai.EndAiProcessing();
    auto& prompt = notices.manager.EditPlayerNotifications(local).records.emplace_back();
    prompt.SetID(local, 1);
    prompt.blocking = 7;
    turns.UpdateEndTurnBlockingState(local, f);
    check(sender.blocking_state == 7, "live notification blocks normal completion");
    check(notices.manager.Dismiss(prompt.GetID(), f), "external dismissal");
    turns.UpdateEndTurnBlockingState(local, f);
    check(!sender.blocking_state && commands.PlayerDecisionReady(local) &&
          !commands.RequestEndTurnIfReady(next), "local decision is externally supplied");
    f.reports.clear();
    unsigned delivered = 0;
    f.messages.signal = [&](Hash type) {
        check(type == 0x9ea4c222 && !commands.HasPendingMessages() && !f.messages.IsExecutingMessage() &&
              turns.ActivePlayer() == next, "queue pop and signal follow handoff");
        ++delivered;
    };
    check(commands.RequestEndTurnIfReady(local) && commands.HasPendingMessages() &&
          !commands.RequestEndTurnIfReady(local) && !sender.turn_complete && sender.phase_updates == 5,
          "pending request suppresses duplicates without updating player");
    commands.ProcessMessages();
    auto& packet = f.messages.GetMessage<GameCore::Messages::PlayerTurnComplete>(
        GameCore::Messages::PlayerTurnComplete::type);
    check(packet.player == local && packet.reason == 0xb6fa1284u && delivered == 1 &&
          f.reports == std::vector<TurnReport>{{T::local_inactive, local}, {T::deactivated, local},
                                               {T::other_active, next}} &&
          sender.turn_complete && !sender.game_turn_complete && !sender.active &&
          sender.phase_updates == 6 && sender.turn_updates == 6 && !sender.ai_updates &&
          sender.automation_processed && !steps.empty(), "completion, one update and deactivation in order");
    check(receiver.active && receiver.major && !receiver.human && receiver.needs_activation_event &&
          !receiver.turn_updates && !receiver.ai_updates && !commands.PlayerDecisionReady(next) &&
          turns.turn == 592 && !turns.NeedsTurnAdvance() && f.activated.empty() &&
          f.processor == unrelated && rng(game.gameplay) == gameplay && rng(f.map_rng) == map,
          "stop at the next major for external orders before running any further update");
    f.messages.signal = {};
    stream.Uninitialize();
}

void owned_parameters() {
    InstanceHost f;
    Components::Context parent;
    auto factory = [](Components::Group, std::string_view) -> Components::Factory {
        return [] { return std::make_unique<Components::Component>(); };
    };
    Components::Game owner(parent, factory, f.config, f.map_rng, f);
    owner.resolve_map = Test::MapFactory;
    owner.CreateComponents();
    auto& state = *owner.state;
    f.Attach(state);
    GameStream stream{state.game, f, state.pause, f.deals};
    stream.run = [](S) {};
    state.game.InitializeGame();
    state.keyed_parameters.scalars[42].Set(-7);
    state.keyed_parameters.arrays[81].Set("saved");
    struct EndPrefix {};
    stream.write = [](R record, std::ostream&) {
        check(record == R::map, "live parameters precede first delegated map record");
        throw EndPrefix{};
    };
    stream.read = [](R record, std::istream&) {
        check(record == R::map, "live parameters consumed before the map");
        throw EndPrefix{};
    };
    std::stringstream bytes;
    try {
        bytes << stream;
        throw std::runtime_error("expected to stop before writing the map");
    } catch (EndPrefix) {}
    state.keyed_parameters.clear();
    try {
        bytes >> stream;
        throw std::runtime_error("expected to stop before reading the map");
    } catch (EndPrefix) {}
    check(bytes.peek() == EOF && state.keyed_parameters.scalars.at(42).AsInt() == -7 &&
          state.keyed_parameters.arrays.at(81).bytes == std::string("saved\0", 6),
          "owned ordinary scalar and array values round trip");
    stream.Uninitialize();
}

void instance_destruction() {
    InstanceHost f;
    Components::Context parent;
    using Log = std::vector<std::string>;
    Log log;
    struct Release final : GameCore::Player::Component::IInstance {
        void Initialize(GameCore::Player::IInstance* owner) override { parent = owner; }
        void Reset() override {}
        Log& log;
        std::string name;
        Release(Log& trace, std::string name) : log(trace), name(std::move(name)) {}
        ~Release() override { log.push_back(name); }
        void Uninitialize() override { log.push_back("shutdown"); }
    };
    struct GameRelease final : GameCore::Game::Component::IInstance {
        Release release;
        GameRelease(Log& log, const char* name) : release(log, name) {}
        void Initialize(GameCore::Game::IInstance* owner) override { parent = owner; }
        void Uninitialize() override { release.Uninitialize(); }
    };
    auto resolve = [&](Components::Group, std::string_view name) -> Components::Factory {
        return [&, text = std::string(name)] { return std::make_unique<Release>(log, text); };
    };
    const auto before = rng(f.map_rng);
    std::shared_ptr<GameCore::Game::Signals> signals;
    {
        Components::Game owner(parent, resolve, f.config, f.map_rng, f);
        for (const auto* name : {"one", "two"}) {
            auto held = std::make_shared<Release>(log, std::string("factory ") + name);
            owner.RegisterComponent(name, [&, name, held] { return new GameRelease(log, name); });
        }
        struct Route final : GameCore::Map::Component::IInstance {
            Release release;
            Route(GameCore::Map::IInstance* map, Log& log) : IInstance(map), release(log, "Route") {}
        };
        owner.resolve_map = [&](std::string_view name) {
            check(name == "Route", "base map service");
            return [&](auto* map) { return std::make_unique<Route>(map, log); };
        };
        owner.CreateComponents();
        auto& game = owner.state->game;
        f.Attach(*owner.state);
        game.InitializeGame();
        owner.ActiveManager()->roster[0].AddComponent(new Release(log, "player"));
        signals = game.signals;
        game.properties[1].entries = std::shared_ptr<PlotYield::PropertyMap>(
            new PlotYield::PropertyMap, [&](auto* values) { delete values; log.push_back("properties"); });
        check(signals->map_initialized.count == 1 && log.empty() &&
              rng(game.gameplay) == std::tuple{0u, 0u, 1u, 1u, 0u}, "direct destruction with services live");
    }
    check(!signals->map_initialized.count && rng(f.map_rng) == before &&
          log == Log{"player", "Route", "GlobalAi", "VictoryManager", "GlobalParameters",
                     "GameSummary", "factory two", "factory one", "properties", "two", "one"},
          "manager order, unsubscribe, reversed factories, archive and reversed live components");
    log.clear();
    struct Rejected {};
    try {
        Components::Game owner(parent, resolve, f.config, f.map_rng, f);
        owner.RegisterComponent("first", [&] { return new GameRelease(log, "first"); });
        owner.RegisterComponent("reject", []() -> GameCore::Game::Component::IInstance* { throw Rejected{}; });
        owner.CreateComponents();
        throw std::runtime_error("component factory failure ignored");
    } catch (Rejected) {}
    check(log == Log{"GlobalParameters", "first"} && rng(f.map_rng) == before,
          "interrupted creation releases only completed objects");
}

void analysis_lifecycle() {
    Fixture f;
    auto& game = f.game;
    auto previous = game.signals;
    check(previous->player_turn_start.Empty(), "no analysis before game setup");
    {
        GameCore::Analysis::Manager manager;
        manager.Bind(f.techs, f.culture, &game);
        manager.Initialize();
        const auto* economy = &manager.GetEconomy();
        manager.Initialize();
        check(!previous->player_turn_start.Empty() && &manager.GetEconomy() == economy,
              "fresh initialization installs the player watcher and keeps the owned economy");
        previous->player_turn_start.Emit(0);
        game.signals = make_signals();
        manager.Initialize();
        check(previous->player_turn_start.Empty() && !game.GetSignals().player_turn_start.Empty(),
              "signal replacement removes every watcher on the old game");
        manager.Uninitialize();
        manager.Uninitialize();
        check(game.GetSignals().player_turn_start.Empty(), "repeat teardown releases the only watcher");
        manager.Bind(f.techs, f.culture, &game);
        manager.InitializePostLoad();
        check(game.GetSignals().player_turn_start.Empty(), "postload has no new-game subscription");
        manager.Initialize();
        std::weak_ptr<GameCore::Game::Signals> retired = game.signals;
        game.signals = make_signals();
        check(retired.expired(), "manager does not retain game signals");
        manager.Initialize();
        check(!game.GetSignals().player_turn_start.Empty(), "fresh subscription after signal destruction");
    }
    check(game.GetSignals().player_turn_start.Empty(), "manager destructor releases the final watcher");
}

void lifecycle() {
    Fixture f;
    auto& game = f.game;
    auto& processor = f.processor;
    processor.autoplay.turns = 9;
    const auto state = processor;
    UninitializeAutoplay(processor.autoplay);
    check(processor == state, "empty autoplay cleanup");
    UninitializeProcessor(processor);
    check(processor == state, "processor cleanup only delegates");
    f.stream.Uninitialize();
    check(f.steps.empty(), "no shutdown before initialization");
    f.stream.Reset();
    check(processor.auto_player_game, "game creation starts with inactive processing suppressed");
    auto previous = game.signals;
    auto* owner = game.ManagerInitializePlayer(0, -1);
    owner->InitializeListeners(f);
    owner->score = 237;
    owner->additional_pillage.push_back({1, 2, 3, 4});
    std::weak_ptr<Initialization::EventManager> events = owner->events;
    check(!previous->players_met.Empty(), "previous game listeners active");
    game.game_state_locks = 7;
    f.processor.turn = 18;
    f.gameplay.Initialize(8);
    const auto before = rng(f.gameplay);
    f.stream.Reset();
    check(f.steps == std::vector<S>{S::uninitialize_components, S::unsubscribe_lua,
              S::unsubscribe_map, S::uninitialize_victory, S::uninitialize_analysis,
              S::destroy_effects, S::uninitialize_summary, S::uninitialize_diplomacy,
              S::uninitialize_operations, S::uninitialize_combat, S::uninitialize_trade_movement,
              S::uninitialize_formation_movement, S::uninitialize_map, S::uninitialize_rules,
              S::clear_keyed_parameters}, "ordered teardown with bound messages and deals");
    check(game.signals && game.signals != previous && game.manager_initialized && game.initialized &&
          !game.GetPlayer(0) && !game.game_state_locks && !game.uninitializing &&
          processor.turn == 1 && rng(f.gameplay) == before, "reset uses base initialization, no reseed");
    check(events.expired() && previous->players_met.Empty() && game.ManagerInitializePlayer(0, 3) == owner &&
          owner->EditEvents()->owner == owner && owner->additional_pillage.empty() && !owner->score &&
          game.GetSignals().players_met.Empty() && rng(f.gameplay) == before,
          "game restart releases old player listeners and creates fresh state on demand");
    processor.auto_player_game = false;
    f.stream.Uninitialize();
    check(processor.auto_player_game && !game.initialized && !game.manager_initialized && !game.uninitializing && !game.signals &&
          !f.deal_context.registered, "release game-owned state");
}

void victory_manager() {
    Fixture f;
    stream_definitions(f);
    auto& rows = const_cast<GameCore::Definition::VictoryCollection&>(GameCore::Definitions::GetVictoryDefinitions());
    const auto diplomatic = MakeHash("VICTORY_DIPLOMATIC");
    add_definition(rows, &GameCore::Definition::Victory::m_VictoryTypeHash, diplomatic);
    Elimination::World host{f.transfers, f};
    host.victories = {{diplomatic, true, false}};
    host.defeats = {{MakeHash("DEFEAT_DEFAULT"), true, false}};
    GameCore::Game::VictoryManager manager(host);
    f.game.victory = &manager;
    f.config.slots[0].team = 7;
    f.config.slots[1].team = 3;
    f.start();
    auto snapshot = rng(f.gameplay);
    std::stringstream pending;
    pending << f.stream;
    check(!std::ranges::count(f.records, R::victory), "bound manager owns Game v22 tail");
    GameCore::Congress::Manager congress;
    GameCore::Player::Stats first{f.grants.State(0).treasury, congress.players[0]};
    GameCore::Player::Stats second{f.grants.State(1).treasury, congress.players[1]};
    f.slots.manager.bind = [&](const auto& player, PlayerRecords&) {
        if (player.id != 4) f.slots.rosters.at(player.id).grants.statistics = player.id ? &second : &first;
    };
    int wins = 0;
    host.team_won = [&](int team, int type) {
        check(team == 7 && type == 0, "restored diplomatic signal winner");
        ++wins;
    };
    pending >> f.stream;
    check(pending.peek() == EOF && manager.GetVictoryRequirements().size() == 2 &&
          manager.GetDefeatRequirements(0, 1), "post-load binds requirements for living teams and players");
    first.ChangeDiplomaticVictoryPoints() = ::TrackedValue(true, FixedPointT<8>::FromRaw(20 * 256));
    f.game.GetSignals().player_turn_start.Emit(0);
    check(wins == 1 && manager.GetWinningTeam() == 7, "post-load begin signal records a win");
    std::stringstream won;
    won << f.stream;
    won.put('!');
    won >> f.stream;
    int current, total;
    check(won.get() == '!' && manager.GetWinningTeam() == 7 && manager.GetWinningVictoryType() == 0 &&
          manager.GetVictoryRequirements().empty() && manager.GetDefeatRequirements(0, 0) &&
          manager.GetVictoryProgress(3, 0, current, total) && current == 0 && total == 20 &&
          manager.GetVictoryProgress(7, 0, current, total) && current == 1 && total == 1,
          "Game v22 restores both teams' progress before registering defeats");
    f.game.GetSignals().player_turn_start.Emit(1);
    check(wins == 1 && !std::ranges::count(f.records, R::victory) && rng(f.gameplay) == snapshot,
          "restored winner suppresses repeat victories without drawing gameplay random");
}

void global_ai_stream() {
    namespace ai = GameCore::AI;
    namespace def = GameCore::Definition;
    Fixture f;
    f.start();
    auto repo = stream_definitions(f);
    add_definition(repo.yields, &def::Yield::m_YieldTypeHash, 111);
    add_definition(repo.yields, &def::Yield::m_YieldTypeHash, 222);
    add_definition(repo.religions, &def::Religion::m_ReligionTypeHash, 333);
    add_definition(repo.beliefs, &def::Belief::m_BeliefTypeHash, 444);
    auto& global = f.global_ai;
    Test::BehaviorTreeGame active(&global);
    const auto before = rng(f.gameplay);

    auto expected = f.gameplay;
    // Supply a v4 body with no rosters and yield hashes in reverse definition order.
    std::stringstream initial;
    for (int value : {4, 15, 1, 0x3fc00000, 1, 211, 1, 0, 2, 0, 511, 4, 7, 33, 50, 12,
                      2, 222, -123, 111, 456, 2, 222, 11, 111, 22}) Write(initial, value);
    Serialization::IStream input{initial, {}, {}};
    global.Read(input);
    check(global.GetNumStartingCities() == 15 && global.GetMayhemTracker().GetMayhem() == 1.5f &&
          global.GetHorizon(ai::ValueHorizon::STANDARD) == 33 && global.GetDefaultAiDiscount().raw == 511 &&
          global.GetAverageYield(GameCore::YieldTypes{1}).raw == -123 &&
          global.GetAverageYieldError(GameCore::YieldTypes{0}).raw == 22 &&
          global.m_syncArchive.GetID() == 0x2effff, "GlobalAi v4 values and archive ID");

    const auto id = GameCore::PlayerTypes{1};
    global.GetEspionageManager().OnPlayerIntroduced(id);
    global.GetReligiousManager().OnPlayerIntroduced(id);
    auto& faith = f.game.GetPlayer(1)->GetReligiousAI();
    faith.SetFavoredReligion(GameCore::ReligionTypes{0});
    faith.yieldPriorityBoosts()[1] = GameCore::FixedPoint::FromRaw(-71);
    std::ostringstream saved;
    saved << f.stream;
    check(std::ranges::find(f.records, R::global_ai) == f.records.end() && rng(f.gameplay) == before,
          "live global AI writer, no draws");
    for (int i = 0; i < 2; ++i) {
        global.ProcessAi();
        f.records.clear();
        f.steps.clear();
        std::istringstream load(saved.str() + '!');
        load >> f.stream;
        check(load.get() == '!' && std::ranges::find(f.records, R::global_ai) == f.records.end() &&
              std::ranges::find(f.steps, S::global_ai) == f.steps.end() && !global.IsProcessingAi() &&
              rng(f.gameplay) == before, "global AI linked reload and processing reset");
        auto& player = *f.game.GetPlayer(1);
        check(player.GetEspionageAI().GetOwner() == id && player.GetReligiousAI().GetOwner() == id &&
              player.GetReligiousAI().GetFavoredReligion() == GameCore::ReligionTypes{0} &&
              player.GetReligiousAI().YieldBonus(GameCore::YieldTypes{1}).raw == -71,
              "player access reaches restored global managers");
        auto contract = global.GetControlFactory().CreateContract(ai::Control::ContractType::CreateUnit);
        check(contract->GetId() == 211, "restored next contract ID");
    }
    initial.clear();
    initial.seekg(0);
    global.Read(input);
    check(global.GetEspionageManager().empty() && global.GetReligiousManager().empty() &&
          rng(f.gameplay) == before, "empty AI managers replace nonempty rosters");
    std::stringstream disabled;
    Write(disabled, 2);
    Write(disabled, 1u);
    Write(disabled, 6);
    Write(disabled, false);
    Serialization::IStream inactive{disabled, {}, {}};
    inactive >> global.GetReligiousManager();
    global.GetReligiousManager().OnPlayerIntroduced(id);
    check(f.game.players[1].GetReligiousAI().GetOwner() == id, "ownerless record precedes introduced player");
    global.GetReligiousManager().Destroy();
    std::stringstream invalid;
    Write(invalid, 3u);
    Serialization::IStream unsupported{invalid, {}, {}};
    bool rejected = false;
    try { unsupported >> global; } catch (const std::invalid_argument&) { rejected = true; }
    check(rejected && rng(f.gameplay) == before, "unsupported global AI version rejected");
    check(f.game.GetRandNum(201) == expected.Get(201) && rng(f.gameplay) == rng(expected),
          "first gameplay draw after repeated global AI reload");
}

void archived_global_ai(std::istream& in, Fixture& f) {
    namespace def = GameCore::Definition;
    constexpr std::streamoff start = 70566134, end = 70934595;
    auto repo = stream_definitions(f);
    // Rebuild definition order from the first religious AI and the global yield array.
    auto keys = [&](std::streamoff offset, auto& rows, auto field, unsigned count, unsigned width) {
        in.seekg(offset);
        for (unsigned i = 0; i < count; ++i) {
            Hash key;
            MessageStream::Read(in, key);
            add_definition(rows, field, key);
            in.ignore(width - sizeof(key));
        }
    };
    keys(70796383, repo.beliefs, &def::Belief::m_BeliefTypeHash, 59, 25);
    keys(end - 100, repo.yields, &def::Yield::m_YieldTypeHash, 6, 8);
    for (Hash key : {4075175685u, 810081221u, 1816441899u, 3543996112u, 1171606002u, 35560851u, 2986589082u})
        add_definition(repo.religions, &def::Religion::m_ReligionTypeHash, key);
    for (int id = 0; id < 64; ++id) {
        if (id > 40 && id < 62) continue;
        f.processor.players[id].valid = true;
        f.game.players[id].id = id;
        f.game.players[id].game = &f.game;
    }
    auto& global = f.global_ai;
    Test::BehaviorTreeGame active(&global);
    const auto before = rng(f.gameplay);
    // Supply player 34's city-state control before restoring its AI receivers.
    auto& player = f.game.players[34];
    auto& slot = f.config.slots[34];
    slot.SetAsAI();
    slot.level = Simulation::Religion::minor_level;
    GameCore::AI::Control::Manager control;
    control.initialized = true;
    control.players = f.game.player_view.storage;
    control.owner = &player;
    player.ai_control = &control;
    f.game.player_to_index[34] = 34;
    in.seekg(start);
    Serialization::IStream reader{in, {}, {}};
    reader >> global;
    check(in.tellg() == end && global.GetNumStartingCities() == 42 &&
          global.GetMayhemTracker().GetMayhem() == 26928.5f &&
          global.GetAverageYield(GameCore::YieldTypes{0}).raw == 351 &&
          global.GetAverageYieldError(GameCore::YieldTypes{5}).raw == 21 &&
          f.game.players[63].GetEspionageAI().GetOwner() == GameCore::PlayerTypes{63} &&
          f.game.players[62].GetReligiousAI().GetOwner() == GameCore::PlayerTypes{62},
          "captured global AI boundary, yields and NPC owners");
    std::ostringstream out;
    Serialization::OStream writer{out, {}, {}};
    writer << global;
    in.seekg(start);
    std::string original(end - start, 0);
    in.read(original.data(), original.size());
    check(out.str() == original && rng(f.gameplay) == before, "captured global AI bytes and random state");
    // The player manager precedes the global AI block. Supply the matching
    // control request for the captured managed handle in player 34's row.
    auto request = global.GetControlFactory().CreateContract(GameCore::AI::Control::ContractType::CreateUnit);
    check(request->GetId() == 57616, "captured control factory counter");
    request->editPlayer() = GameCore::PlayerTypes{34};
    request->editId() = 56885;
    request->instance = &player;
    control.DirectlyAddContract(request.get());
    auto& ai = player.GetReligiousAI();
    ai.InitializePostLoad();
    ai.InitializePostLoad();
    check(request->m_numHandles == 2 && rng(f.gameplay) == before, "one restored religious contract subscription");
    ai.yieldPriorityBoosts()[5].raw = 19;
    check(control.update.size() == 1 && control.update.front()(2) &&
          !ai.YieldBonus(GameCore::YieldTypes{5}).raw && rng(f.gameplay) == before,
          "restored city-state control polls the loaded religious AI");
    ai.Uninitialize();
    check(request->m_numHandles == 1 && control.update.empty(), "release restored handle and poll");
    player.ai_control = nullptr;
    std::cout << "Matched 368,461 GlobalAi bytes.\n";
}

void player_bindings() {
    Fixture source, target;
    source.start();
    auto& manager = source.slots.manager;
    auto& player = *source.game.GetPlayer(4);
    auto& village = *player.EditGoodyHut();
    auto rejected = [](auto call) {
        try { call(); }
        catch (const std::invalid_argument&) { return; }
        throw std::runtime_error("accepted mismatched player binding");
    };
    std::ostringstream out;
    rejected([&] { manager.Write(out, target.game); });
    check(out.str().empty(), "catalog checked before manager header");
    village.m_pkParent = source.game.GetPlayer(1);
    rejected([&] { manager.Write(out, source.game); });
    check(out.tellp() == 12, "village checked before v47 header");
    village.m_pkParent = &player;
    std::ostringstream valid;
    manager.Write(valid, source.game);
    auto test = [&](bool wrong_owner) {
        target.stream.Reset();
        auto record = valid.str();
        if (wrong_owner) record.at(16) = 0;
        else record.at(12) = 46;
        std::istringstream input(record);
        rejected([&] { target.slots.manager.Read(input, target.game); });
        check(target.game.allocation == std::vector<Id>{4} && input.tellg() == (wrong_owner ? 20 : 16),
              "allocation precedes v47 validation and stops on mismatch");
    };
    test(true);
    test(false);
    target.stream.Reset();
    std::istringstream short_record(valid.str().substr(0, 21));
    try { target.slots.manager.Read(short_record, target.game); }
    catch (const std::runtime_error&) {
        check(target.game.PlayerCount() == 1 && !short_record, "truncated v47 body");
        return;
    }
    throw std::runtime_error("accepted truncated player");
}

void handoff() {
    Fixture source, loaded;
    source.start();
    source.pause.paused = true;
    std::stringstream bytes;
    auto snapshot = rng(source.gameplay);
    check(&(bytes << source.stream) == &bytes && rng(source.gameplay) == snapshot,
          "save preserves gameplay random");
    const std::vector<R> expected{R::keyed_parameters, R::map, R::religion, R::global_ai,
        R::barbarians, R::free_cities, R::trade, R::great_people, R::quests, R::emergencies,
        R::climate, R::random_events, R::national_parks, R::stats, R::history, R::eras,
        R::archaeology, R::pairings, R::relations, R::gossip, R::names, R::congress, R::fallout,
        R::societies, R::heroes, R::economy, R::culture, R::techs, R::properties,
        R::game_effects, R::notifications, R::summary, R::victory};
    check(source.records == expected && bytes.str().substr(0, 4) == std::string("\26\0\0\0", 4),
          "game v22 writer order");
    bytes.put('!');
    loaded.gameplay.Initialize(999);
    loaded.map_rng.Initialize(64);
    auto map_state = rng(loaded.map_rng);
    int pause_reports = 0;
    loaded.pause.changed = [&](Hash, bool) { ++pause_reports; };
    check(&(bytes >> loaded.stream) == &bytes && bytes.get() == '!' && loaded.records == expected,
          "save/load stream alignment");
    check(loaded.steps == std::vector<S>{S::outgoing_visibility, S::plot_yields, S::valid_domains,
          S::district_domains, S::yield_monitor, S::techs, S::culture, S::heroes, S::analysis,
          S::rules, S::barbarians, S::global_ai} && loaded.waits == 1 &&
          loaded.order == std::vector<Id>{-10, 4, 0, 1, -20, -21, 10, 11, 100, 101, -30, -40},
          "post-load includes eliminated players, victory and leader checks only for living players");
    check(loaded.processor == source.processor && loaded.activated.empty() && loaded.phase_report &&
          loaded.game.GetMaxGameTurns() == 600 && loaded.game.players[4].score == 204 &&
          loaded.deals.next_id == 3321 && rng(loaded.gameplay) == snapshot &&
          rng(loaded.map_rng) == map_state && !pause_reports && loaded.pause.paused,
          "continue at same decision without reports, allocation drift or draws");
    loaded.complete();
    check(loaded.paused_reports == 1 && loaded.processor == source.processor &&
          rng(loaded.gameplay) == snapshot, "paused rejection leaves the live decision intact");
    for (auto* fixture : {&source, &loaded}) {
        fixture->pause.paused = false;
        fixture->complete();
        check(fixture->processor.ActivePlayer() == 1 && !fixture->queue_context->PlayerDecisionReady(1),
              "end turn hands off before activation");
        fixture->processor.Update(*fixture);
        check(fixture->queue_context->PlayerDecisionReady(1) && fixture->activated == std::vector<Id>{1},
              "next activation exactly once");
    }
    check(loaded.processor == source.processor && rng(loaded.gameplay) == snapshot &&
          rng(loaded.map_rng) == map_state, "restored schedule agrees with uninterrupted schedule");
    check(loaded.game.GetRandNum(201) == source.game.GetRandNum(201) &&
          rng(loaded.gameplay) == rng(source.gameplay) && loaded.gameplay.calls == 3,
          "first subsequent gameplay draw");
}

void rules() {
    RuleStream rules;
    check(GameCore::Rules::Placement::Instance::ID == 0xf3e6941e, "placement hash");
    std::stringstream data;
    rules.WritePlacement(data);
    check(data.str() == std::string("\x1e\x94\xe6\xf3\1\0\0\0", 8), "placement hash and version");
    data.ignore(4);
    Hash field = 45;
    rules.ReadPlacement(data, field);
    check(field == 1, "reader enters after ID");
    std::stringstream current;
    rules.Write(current);
    check(current.str() == std::string("\1\0\0\0\1\0\0\0", 8) + data.str(), "exact rules v1");
    rules.Read(current, nullptr);
    check(rules.placement_version == 1, "read placement");
    std::stringstream wrong;
    for (auto v : {1u, 17u, 55u, 23u}) Write(wrong, v);
    rules.Read(wrong, nullptr);
    check(wrong.tellg() == 12 && rules.placement_version == 1, "unknown v1 ID has no skipped payload");
    std::stringstream legacy;
    for (auto v : {2u, 15u, 93u, GameCore::Rules::Placement::Instance::ID, 29u, 0u}) Write(legacy, v);
    std::vector<Hash> looked_up;
    rules.read_legacy_rule = [&](Hash key, std::istream& in) {
        looked_up.push_back(key);
        if (key == 15) in.ignore(4);
    };
    rules.Read(legacy, nullptr);
    check(looked_up == std::vector<Hash>{15, 0} && rules.placement_version == 29 &&
          legacy.tellg() == 24, "legacy sentinel comes after lookup");
}

void index_initialization() {
    Fixture f;
    auto& indices = f.context.indices;
    indices.SetNoVersion();
    auto& defs = f.defs;
    defs.yields = {{PlotYield::gold}, {42}, {PlotYield::food}, {PlotYield::culture},
                   {PlotYield::faith}, {PlotYield::science}, {PlotYield::production}};
    indices.Initialize(defs);
    const auto& types = defs.types;
    check(indices.GetVersion() == 1 && indices.yield_count == 7 && types.faith == 4 &&
          types.culture == 3 && types.food == 2 && types.gold == 0 && types.production == 6 &&
          types.science == 5, "yield indices follow the live definition collection");
    defs.yields.clear();
    indices.Initialize(defs);
    check(indices.yield_count == 0 && types.faith == -1 && types.culture == -1 && types.food == -1 &&
          types.gold == -1 && types.production == -1 && types.science == -1, "missing yield rows");
}

void metadata() {
    Fixture f;
    auto& context = f.context;
    context.SetLoadingState(true);
    check(context.IsLoading(), "loading setter");
    context.SetLoadingState(false);
    check(!context.IsLoading(), "clear loading");
    auto& index = context.indices;
    index.SetNoVersion();
    check(index.GetVersion() == -1, "no index version before v4");
    std::stringstream versions;
    index.SaveVersion(versions);
    Write(versions, 9);
    check(versions.str() == std::string("\1\0\0\0\11\0\0\0", 8), "writer always saves current version");
    index.LoadVersion(versions);
    check(index.GetVersion() == 1, "read index");
    index.LoadVersion(versions);
    check(index.GetVersion() == 9, "index read has no version gate");
    index.InitializePostLoad();
    check(index.GetVersion() == 1, "post-load resets the version");
    const auto meta = context.MakeMetaData();
    check(meta.major == 1 && meta.minor == 0 && meta.guid == "347AB2C4-678F-4AE1-BCC5-211FB7A53AB2",
          "XP2 identity");
    check(context.ReadMetaData({1, UINT32_MAX, "347ab2c4-678f-4ae1-bcc5-211fb7a53ab2"}) == 0 &&
          context.ReadMetaData({0, 0, "00000000-0000-0000-0000-000000000000"}) == 0 &&
          context.ReadMetaData({2, 0, {}}) == 2 &&
          context.ReadMetaData({1, 0, "347AB2C4-678F-4AE1-BCC5-211FB7A53AB3"}) == 2,
          "unsigned major and nonempty GUID are enforced, minor ignored");
    check(!context.ReadMetaData({1, 0, " {347ab2c4678F4ae1-Bc-c5-211Fb7A53AB2}suffix"}) &&
          !context.ReadMetaData({1, 0, "malformed"}) &&
          !context.ReadMetaData({1, 0, "347AB2C4-678F-4AE1-BCC5-211FB7A53A"}) &&
          context.ReadMetaData({1, 0, "347AB2C4-678F-4AE1-BCC5-211FB7A53AB"}) == 2,
          "host GUID field separators, ignored suffix, cleared failure and short last byte");
    context.InitializeExistingGame();
    check(f.steps == std::vector<S>{S::startup_scripts, S::startup_achievements, S::startup_summary} &&
          f.order == std::vector<Id>{-50}, "script load and startup hooks");
    f.steps.clear();
    Simulation::Test::ScriptHost scripts;
    context.InitializeExistingGame();
    check(scripts.queries == 1 && f.order.size() == 1 &&
          f.steps == std::vector<S>{S::startup_scripts, S::startup_achievements, S::startup_summary},
          "live load replaces host step and failure still starts achievements and summary");
    f.steps.clear();
    context.scripting = context.achievements = f.game.game_attached = false;
    context.InitializeExistingGame();
    check(f.steps.empty() && f.order.size() == 1, "absent context services");
}

void context() {
    Fixture source, target;
    source.start();
    std::stringstream data;
    const auto state = rng(source.gameplay);
    auto& tail = source.context.trailers;
    tail.tutorial = tail.newton = tail.comet_strike = true;
    tail.civic_boosts = {1, 2};
    tail.dido_continents = {UINT32_MAX, 7};
    tail.pillaged_districts = {{{GameCore::PlayerTypes(5), 7, GameCore::Player::ComponentID::GAME}, 3},
                               {{GameCore::PlayerTypes(2), 1, GameCore::Player::ComponentID::GAME}, 4}};
    tail.cities_lost_in_dark_age = -2;
    tail.tech_boosts_past_era = 12;
    check(source.context.Write(data) == 0 && data.str().ends_with("CONTEXT_ACHIEVEMENTS") &&
          rng(source.gameplay) == state, "context write");
    const auto raw = data.str();
    target.start();
    const auto prior = target.game.signals;
    for (int offset : {0, 44, 97}) {
        auto broken = raw;
        broken.at(offset) = offset == 0 ? 6 : offset == 44 ? '5' : 2;
        std::istringstream in(broken);
        check(target.context.Read(in) == 2 && !target.context.IsLoading() && target.steps.empty() &&
              target.game.signals == prior && rng(target.gameplay) == state &&
              target.queue_context->PlayerDecisionReady(0) && in.tellg() == (offset ? 101 : 4),
              "reject context before index, reset, players or RNG");
    }
    PlotYield::PropertyMap fields;
    fields[0xf4e540d8].Set("bad-guid");
    fields[0x12345678].Set("unknown property");
    auto metadata_input = [&] {
        std::stringstream bytes;
        Write(bytes, 5);
        MessageStream::WriteProperties(bytes, fields, MessageStream::PropertyKeys::hashes);
        bytes << raw.substr(101);
        return bytes;
    };
    Fixture alternate;
    auto extra = metadata_input();
    check(!alternate.context.Read(extra) && extra.peek() == EOF,
          "missing major defaults to zero and unrelated metadata is consumed");
    fields[0xfd1bbf76].Set(-1);
    auto newer = metadata_input();
    check(alternate.context.Read(newer) == 2 && !alternate.context.IsLoading(),
          "signed property converts to unsigned major version");
    const auto read = target.stream.read;
    target.stream.read = [&](R record, std::istream& in) {
        check(target.context.IsLoading(), "loading spans all game and trailer records");
        read(record, in);
    };
    check(target.context.Read(data) == 0 && !target.context.IsLoading() &&
          target.game.signals != prior && target.records == source.records && data.peek() == EOF &&
          target.processor == source.processor && rng(target.gameplay) == state &&
          target.order.end()[-2] == -40 && target.order.back() == -50,
          "context resumes after final processor callback");
    const auto& restored = target.context.trailers;
    check(restored.tutorial && restored.newton && restored.comet_strike && !restored.darwin &&
          restored.civic_boosts == tail.civic_boosts && restored.dido_continents == tail.dido_continents &&
          restored.pillaged_districts == tail.pillaged_districts &&
          restored.cities_lost_in_dark_age == -2 && restored.tech_boosts_past_era == 12,
          "tutorial and achievement records populate live context");
    Fixture interrupted;
    std::istringstream truncated(raw.substr(0, raw.size() - 1));
    try {
        interrupted.context.Read(truncated);
        throw std::logic_error("accepted truncated trailer");
    } catch (const std::runtime_error&) {
        check(interrupted.context.IsLoading() && interrupted.context.trailers.tech_boosts_past_era == 12 &&
              interrupted.order.back() != -50, "failed trailer preserves applied fields and skips startup");
    }
    for (Id version : {1, 2, 3, 4}) {
        Fixture old;
        std::stringstream bytes;
        Write(bytes, version);
        if (version >= 4) Write(bytes, 7);
        if (version <= 1) bytes.put(static_cast<char>(R::legacy_configuration));
        bytes << source.stream;
        tail.WriteTutorial(bytes);
        if (version >= 3) tail.WriteAchievements(bytes);
        auto load = old.stream.read;
        old.stream.read = [&](R record, std::istream& in) {
            check(old.context.indices.GetVersion() == (version < 4 ? -1 : 7), "historical index");
            load(record, in);
        };
        check(old.context.Read(bytes) == 0 && bytes.peek() == EOF && old.context.indices.GetVersion() == 1 &&
              rng(old.gameplay) == state && old.context.trailers.tutorial &&
              old.context.trailers.newton == (version >= 3),
              "historical context alignment");
    }
}

struct ClimateFixture : Fixture {
    ResourceClimate fuel;
    GameCore::Unit::Manager units{cities};
    healing_tests::Log health;
    Test::DistrictEffects defenses;
    Components::Context components_context;
    Components::Game registry{components_context, {}};
    using Climate = GameCore::Game::Climate::Manager;
    using Events = GameCore::Game::RandomEvents;

    ClimateFixture() {
        stream_definitions(*this);
        GameCore::Definition::RepositoryTest::climate(*context.m_pkDefinitions,
            [](auto& defs, auto field, std::initializer_list<Hash> hashes) {
                for (auto hash : hashes) add_definition(defs, field, hash);
            });
        Climate::RegisterComponent(registry, "GameClimate", [&] {
            auto climate = Climate::CreateComponent(fuel);
            climate->map = &yields;
            return climate.release();
        });
        Events::RegisterComponent(registry, "RandomEvents", [&] {
            return Events::CreateComponent(*Climate::Edit(registry), builder, units, health, defenses).release();
        });
        for (auto& entry : registry.m_kComponentRegistry)
            registry.AddComponent(entry.m_kCreator(), entry.m_szID.c_str());
        game.components = &registry;
        start();
    }
};

void climate_events() {
    ClimateFixture f;
    auto& slot = *ClimateFixture::Events::Edit(f.registry);
    auto& events = slot.events;
    auto& climate = events.climate;
    auto& data = climate.EditValues();
    Weather::Context weather{events};
    climate.weather = events.weather = &weather;
    events.definitions = {
        {.type = 0, .effect_operator = RandomEvents::drought, .frequencies = {{3, 1.f}}},
        {.type = 1, .effect_operator = RandomEvents::one_off, .duration = 3},
        {.type = 2, .effect_operator = RandomEvents::storm, .unit_triggered = true, .frequencies = {{3, 1.f}}}
    };
    slot.world.enabled = true;
    slot.world.realism = 3;
    slot.world.configured_realism = 1;
    f.fuel.consumed.emplace_back(1, 2, 257, 128, 1027, 515);
    f.fuel.co2_by_usage = {5, 6, 7, 8};
    climate.SequesterCarbon(1, 79, true);
    data.this_co2[63] = 111;
    data.last_co2[5] = 222;
    data.halt_flood_fertility = true;
    data.fertility_removal_chance = 31;
    data.storms.emplace_back(2, 329, 2, 3, 4, 1, std::vector<Id>{2, 3}, std::vector<Id>{4}, "Storm");
    data.droughts.emplace_back(0, 330, 6, 334, 7, 2, std::vector<Id>{6, 7}, "Dry");
    data.one_offs.emplace_back(1, 331, 5, 3, std::vector<Id>{5}, "Old");
    data.one_offs.emplace_back(1, 332, 8, 2, std::vector<Id>{8, 9}, "Live");
    auto& row = events.history.emplace_back();
    row.type = 0;
    row.start_turn = 333;
    row.start_plot = 6;
    row.damage = {2, 3, 4};
    row.fertility_added = 5;
    row.name = "Dry";
    row.river = 1;
    row.feature = 0;
    row.volcano = 2;
    events.storms = {1, 5};
    events.droughts = {2, 6};
    events.floods = {3, 7};
    events.eruptions = {4, 8};
    events.fires = {9, 11};
    events.one_offs = {10, 12};
    std::stringstream event_bytes;
    Serialization::Write(event_bytes, slot);
    std::ostringstream expected, suffix;
    for (int word : {8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 4}) Write(expected, word);
    for (int word : {9, 10, 11, 12, 3}) Write(suffix, word);
    check(event_bytes.str().starts_with(expected.str()) && event_bytes.str().ends_with(suffix.str()),
          "raw Q8 fields straddle the history vector");
    const auto state = rng(f.gameplay);
    std::stringstream bytes;
    bytes << f.stream;
    bytes.put('!');
    climate.Reset();
    slot.Reset();
    slot.world.choices.events = {{42}};
    f.gameplay.Reseed(123);
    f.processor.turn = 1;
    // The map component has already restored these sites when Climate arrives.
    auto read = f.stream.read;
    f.stream.read = [&](R record, std::istream& in) {
        read(record, in);
        if (record != R::map) return;
        climate.ice = {{17, 1}};
        slot.world.volcanoes.normal.emplace_back(2, 15, 3);
    };
    bytes >> f.stream;
    check(climate.GetIceLossEvent(17) == 1 && slot.world.volcanoes.GetNumVolcanoes() == 1 &&
          slot.world.volcanoes.normal.front().plot == 15, "climate load preserves the map-owned records");
    check(bytes.get() == '!' && std::ranges::find(f.records, R::climate) == f.records.end() &&
          std::ranges::find(f.records, R::random_events) == f.records.end() && rng(f.gameplay) == state,
          "registered game streams consume both records once without draws");
    check(data.GetPlayerCarbonSequestered(1) == 79 && data.GetPlayerRawResourceConsumption(1, 2, false) == 4 &&
          f.fuel.consumed.at(0).turn_amount_q8 == 515 && f.fuel.co2_by_usage == std::array<int, 4>{} &&
          data.this_co2[63] == 111 && data.last_co2[5] == 222 && data.halt_flood_fertility &&
          !data.halt_storm_fertility && data.fertility_removal_chance == 31, "restored emissions and fertility");
    check(weather.HaveActiveStorm() && weather.storms.at(0).GetTurnEndPlot() == 3 &&
          weather.HaveActiveDrought() && weather.droughts.at(0).end_turn == 334 &&
          weather.active_one_offs == std::vector<Id>{1} && weather.one_offs.at(1).name == "Live" &&
          weather.one_offs.at(1).plots == std::vector<Id>{8, 9} && f.yields.climate.droughts.at(0)->active,
          "active indices follow restored turn, durations and flags");
    const auto* loaded = events.GetCurrentTurnEventAtPlot(333, 6);
    check(loaded && loaded->damage.units == 4 && loaded->name == "Dry" && loaded->river == 1 &&
          loaded->feature == 0 && loaded->volcano == 2 && loaded->fertility_added == 5 &&
          slot.world.GetRealism() == 3 && data.realism == 3 && events.triggerable.at(0).type == 2 &&
          slot.world.choices.events.at(0).type == 0 && slot.world.choices.weights.at(0).weight == 10 &&
          events.storms.percent_q8 == 0, "history, override and recompiled choices replace stale state");

    weather.SetStormInactive(GameCore::StormID{0});
    WorldEffects effects(f.game);
    slot.world.DoTurn(335, f.gameplay, effects);
    check(!weather.HaveActiveDrought() && !f.yields.climate.droughts.at(0)->active &&
          weather.active_one_offs.empty() && events.history.size() == 1 &&
          f.gameplay.seed == 0x98ec3688 && f.gameplay.calls == std::get<1>(state) + 1,
          "resumed weather expires and the restored seed selects no event in one draw");

    auto missing = event_bytes.str();
    missing.replace(44, 4, 4, char(0xfe));
    missing.replace(missing.size() - 4, 4, 4, char(0xff));
    std::istringstream unknown(missing);
    slot.world.configured_realism = 3;
    Serialization::Read(unknown, slot, f.game);
    check(events.history.at(0).type == -1 && events.history.at(0).river == 1 &&
          slot.world.realism == -1 && slot.world.GetRealism() == 3 &&
          slot.world.choices.events.empty() && events.triggerable.empty(),
          "unknown types resolve to the sentinel and compilation receives the raw override");

    auto reject = [&](std::string raw, bool climate_record) {
        std::istringstream in(raw);
        try {
            if (climate_record) Serialization::Read(in, climate, 333);
            else Serialization::Read(in, slot, f.game);
        } catch (const std::runtime_error&) { return; }
        throw std::runtime_error("invalid climate or event record accepted");
    };
    reject(std::string(4, '\0'), true);
    reject(std::string("\x1c\0\0\0\0\0\0\0\x05\0\0\0", 12), true);
    auto invalid = event_bytes.str();
    invalid.at(40) = 5;
    reject(invalid, false);
    reject(event_bytes.str().substr(0, event_bytes.str().size() - 1), false);
    check(events.storms.percent_q8 == 1 && events.fires.climate_increase_q8 == 11,
          "incomplete override leaves read fields in place without recompilation");
}

void archive_climate(std::istream& in) {
    ClimateFixture f;
    auto& slot = *ClimateFixture::Events::Edit(f.registry);
    auto& climate = slot.events.climate;
    f.game.SetCurrentGameTurn(592);
    const auto state = rng(f.gameplay);
    in.seekg(71530029);
    Serialization::Read(in, climate, 592);
    check(in.tellg() == 71552818 && f.fuel.consumed.size() == 20 && climate.GetValues().storms.size() == 95 &&
          climate.GetValues().last_co2[2] == 1216800, "captured climate record");
    Serialization::Read(in, slot, f.game);
    check(in.tellg() == 71573103 && slot.events.history.size() == 329 && slot.world.realism == -1 &&
          slot.events.history.front().current_plot == 3654 && rng(f.gameplay) == state, "captured event record");
    std::ostringstream out;
    Serialization::Write(out, climate);
    Serialization::Write(out, slot);
    in.seekg(71530029);
    std::string raw(43074, 0);
    in.read(raw.data(), raw.size());
    check(out.str() == raw, "captured climate and events bytes");
    std::cout << "Matched " << raw.size() << " climate and random event bytes.\n";
}

void terrain_climate_roundtrip() {
    using ClimateManager = GameCore::Game::Climate::Manager;
    Fixture f;
    ResourceClimate fuel;
    GameCore::Map::Terrain::Manager terrain{&f.map};
    Components::Context context;
    Components::Game registry{context, {}};
    ClimateManager::RegisterComponent(registry, "GameClimate", [&] {
        return ClimateManager::CreateComponent(fuel).release();
    });
    auto& entry = registry.m_kComponentRegistry.front();
    registry.AddComponent(entry.m_kCreator(), entry.m_szID.c_str());
    f.game.components = &registry;
    f.start();
    auto& climate = *ClimateManager::Edit(registry);
    climate.map = &f.yields;
    climate.BindTerrain(terrain);
    auto& rows = terrain.EditCoastalLowlands().EditList();
    rows = {{3, 7}};
    climate.SetFlooded(7, true);

    // Map still delegates the coastal rows. Climate owns the counter.
    auto write = f.stream.write;
    f.stream.write = [&](R record, std::ostream& out) {
        write(record, out);
        if (record == R::map) {
            Write(out, rows.front().type);
            Write(out, rows.front().plot);
            Write(out, rows.front().flooded);
        }
    };
    auto read = f.stream.read;
    f.stream.read = [&](R record, std::istream& in) {
        read(record, in);
        if (record == R::map) {
            terrain.Initialize(&f.map);
            auto& plot = terrain.EditCoastalLowlands().EditList().emplace_back();
            MessageStream::Read(in, plot.type);
            MessageStream::Read(in, plot.plot);
            MessageStream::Read(in, plot.flooded);
        }
        if (record == R::random_events)
            check(terrain.IsFlooded(7) && climate.GetValues().GetTilesFlooded() == 1,
                  "map and climate precede random events");
    };
    const auto before = rng(f.gameplay);
    std::stringstream bytes;
    bytes << f.stream;
    bytes.put('!');
    rows.clear();
    climate.Reset();
    bytes >> f.stream;
    check(bytes.get() == '!' && rng(f.gameplay) == before && rows.size() == 1 && int(rows.front().type) == 3 &&
          climate.GetTerrain().IsFlooded(7) && climate.GetValues().GetTilesFlooded() == 1 &&
          climate.GetValues().active_droughts.empty() && terrain.m_syncArchive.variables.front().value == &rows,
          "post-load rebuilt climate lists and preserved the live terrain archive");
    climate.SetFlooded(7, false);
    check(!rows.front().flooded && !climate.GetValues().GetTilesFlooded(), "post-load mutations reach both owners");
}

void npc_managers() {
    using Camps = GameCore::Barbarian::Manager;
    using Cities = GameCore::FreeCities::Manager;
    Fixture f;
    auto definitions = stream_definitions(f);
    add_definition(definitions.units, &GameCore::Definition::Unit::m_UnitTypeHash, 123);
    GameCore::Game::GreatPeople people;
    Score::Eras scores;
    TrainingDistricts districts{f.map, {}};
    TeleportOperations::World lookup{f.world, districts};
    GameCore::Game::DiplomaticRelations relations{5};
    Requirements::RelationQueries queries{relations, f.processor.turn, {}, {}};
    GameCore::Game::Capabilities::Manager caps;
    caps.Initialize(Capabilities::Rules{{History::capability}});
    f.game.capability_manager = &caps;
    VariantKeys keys;
    std::vector<NpcUnitDefinition> units;
    NpcPlayer barbarians{0, f.yields, units}, free{1, f.yields, units};
    NpcGame services;
    services.subscribe = [](auto, auto) { return NpcGame::Handle{}; };
    services.resolve_player = [&](int id) {
        check(f.game.GetPlayer(id) != nullptr, "load NPC owners after PlayerManager");
        return id == 0 ? &barbarians : &free;
    };
    barbarians.remove_tree = [](unsigned) {};
    Components::Context context;
    Components::Game registry{context, {}};
    Camps::RegisterComponent(registry, "BarbarianManager", [] { return Camps::CreateComponent().release(); });
    Cities::RegisterComponent(registry, "FreeCitiesManager", [] { return Cities::CreateComponent().release(); });
    GameCore::Game::Eras::RegisterComponent(registry, "GameEras", [&] {
        return new GameCore::Game::Eras{f.game, people, f.techs, f.culture, scores};
    });
    GameCore::Game::History::Manager::RegisterComponent(registry, "HistoryManager", [&] {
        auto& eras = *GameCore::Game::Eras::Edit(registry);
        return GameCore::Game::History::Manager::CreateComponent(eras, lookup, queries, keys).release();
    });
    GameCore::Game::Stats::RegisterComponent(registry, "GameStats", [] {
        return GameCore::Game::Stats::CreateComponent().release();
    });
    for (auto& entry : registry.m_kComponentRegistry)
        registry.AddComponent(entry.m_kCreator(), entry.m_szID.c_str());
    auto& ages = *GameCore::Game::Eras::Edit(registry);
    auto& stats = *GameCore::Game::Stats::Edit(registry);
    auto& camps = *Camps::Edit(registry);
    auto& cities = *Cities::Edit(registry);
    camps.game = cities.game = &services;
    f.game.components = &registry;
    f.config.eras = {{111, 1}, {222, 2}};
    f.start();
    ages.Reset();
    people.current_era = 1;
    auto& manager = *GameCore::Game::History::Manager::Edit(registry);
    manager.definitions[55].era_score = 3;
    GameCore::Game::History::Moment m(55, 0, PlotCoord::Default());
    manager.HandleMoment(m);
    check(m.id == 0 && m.turn == 333 && m.era == 1, "recorded before saving");
    stats.Reset();
    stats.IncrementNumUnitsConstructed(0);
    camps.player = &barbarians;
    camps.total_camps_placed = 13;
    auto& tribe = camps.tribes.emplace_back();
    tribe.player = &barbarians;
    tribe.index = 0;
    tribe.boldness = 21;
    cities.player = &free;
    auto& city = cities.cities.emplace_back();
    city.parent = &free;
    city.index = 0;
    city.buildable_units = {true};
    city.retaliation_tree = 0x410022;
    const auto before = rng(f.gameplay);
    std::stringstream bytes;
    bytes << f.stream;
    bytes.put('!');
    ages.Reset();
    manager.Reset();
    stats.Reset();
    camps.total_camps_placed = 0;
    camps.tribes.clear();
    cities.cities.clear();
    f.gameplay.Initialize(1);
    bytes >> f.stream;
    check(bytes.get() == '!' && rng(f.gameplay) == before && camps.total_camps_placed == 13 &&
          camps.current_turn == 333 && camps.tribes.at(0).boldness == 21 && camps.tribes[0].player == &barbarians &&
          cities.cities.at(0).buildable_units == std::vector<bool>{true} &&
          cities.cities.at(0).retaliation_tree == 0x410022 && cities.cities[0].parent == &free &&
          std::ranges::find(f.records, R::barbarians) == f.records.end() &&
          std::ranges::find(f.records, R::free_cities) == f.records.end(),
          "registered NPC records precede synchronized random and bypass both delegates");
    check(std::ranges::find(f.records, R::stats) == f.records.end() &&
          std::ranges::find(f.records, R::eras) == f.records.end() &&
          stats.GetNumUnitsConstructed(0) == 1 && ages.GetCurrentEra() == GameCore::EraTypes(1),
          "registered Stats and Eras restore alongside NPC unit masks");
    const auto* loaded = manager.GetMomentByID(0);
    check(std::ranges::find(f.records, R::history) == f.records.end() &&
          ages.live_history == &manager && loaded && loaded->type == 55 && loaded->era == 1 &&
          loaded->turn == 333 && loaded->era_score == 3 && scores.GetPlayerCurrentScore(0) == 3 &&
          rng(f.gameplay) == before, "history restored once inside game with no score replay");
    manager.HandleMoment(m);
    check(m.id == 1 && scores.GetPlayerCurrentScore(0) == 6 && rng(f.gameplay) == before,
          "live history resumes at restored counter");
}

void game_version_rejection() {
    Fixture f;
    f.start();
    f.stream.rules.placement_version = 1;
    const auto signals = f.game.signals;
    const auto saved = rng(f.gameplay);
    auto reject = [&](std::istream& in) {
        try {
            in >> f.stream;
            throw std::logic_error("accepted invalid Game header");
        } catch (const std::runtime_error&) {
            check(f.game.signals == signals && f.processor.turn == 333 && f.game.max_turns == 600 &&
                  f.stream.rules.placement_version == 1 && f.queue_context->PlayerDecisionReady(0) &&
                  f.steps.empty() && f.records.empty() && rng(f.gameplay) == saved,
                  "invalid Game header leaves the active game untouched");
        }
    };
    for (Id version : {-1, 0, 19, 21, 23}) {
        std::stringstream in;
        Write(in, version);
        f.stream.rules.Write(in);
        reject(in);
        check(in.tellg() == 4, "reject unsupported Game version before Rules");
    }
    std::istringstream truncated;
    reject(truncated);
}

void game_v22() {
    Fixture f;
    f.game.InitializeGame();
    f.gameplay.Initialize(933);
    f.gameplay.Get(4);
    f.pause.paused = false;
    std::stringstream in;
    auto record = [&](R r) { in.put(static_cast<char>(r)); };
    Write(in, 22);
    f.stream.rules.Write(in);
    f.processor.Write(in);
    Write(in, 5);
    Write(in, 899);
    WritePlayerID(in, 17);
    record(R::keyed_parameters);
    record(R::map);
    record(R::religion);
    f.slots.manager.Write(in, f.game);
    record(R::global_ai);
    record(R::barbarians);
    record(R::free_cities);
    const auto saved = rng(f.gameplay);
    in << f.gameplay;
    record(R::trade);
    record(R::great_people);
    record(R::quests);
    record(R::emergencies);
    record(R::climate);
    record(R::random_events);
    record(R::national_parks);
    record(R::stats);
    record(R::history);
    record(R::eras);
    record(R::archaeology);
    record(R::pairings);
    record(R::relations);
    record(R::gossip);
    record(R::names);
    record(R::congress);
    record(R::fallout);
    record(R::societies);
    record(R::heroes);
    record(R::economy);
    record(R::culture);
    record(R::techs);
    record(R::properties);
    Write(in, true);
    record(R::game_effects);
    f.deals.Write(in);
    record(R::notifications);
    record(R::summary);
    record(R::victory);

    f.gameplay.Initialize(100);
    const auto load = f.stream.read;
    f.stream.read = [&](R r, std::istream& in) {
        if (r == R::keyed_parameters) check(f.game.GetLocalPlayer() == 17 && f.game.GetLocalObserver() == 17,
                                    "saved local ID precedes map and allocated roster");
        if (r == R::barbarians) check(f.gameplay.seed == 100, "RNG not restored too early");
        if (r == R::trade) check(rng(f.gameplay) == saved, "RNG restored before trade");
        load(r, in);
    };
    in >> f.stream;
    check(in.peek() == EOF && f.game.GetCurrentGameTurn() == 5 && f.game.max_turns == 899 &&
          f.game.GetLocalPlayer() == 1000 && f.pause.paused &&
          f.stream.rules.placement_version == 1 && rng(f.gameplay) == saved,
          "Game v22 record order, local player reevaluation and pause");
}

void post_load() {
    Fixture source, f;
    source.start();
    std::stringstream in;
    in << source.stream;
    auto& owner = f.cities.players[1];
    for (Hash id : {3, 2}) owner.cities.try_emplace(id, WorkerCityID{1, id}, f.grants.State(1).religion);
    std::vector<Hash> removed;
    f.transfers.effects.signal = [&](CityTransfer::Step step, GameCore::City::Instance& city, Id) {
        if (step == CityTransfer::Step::destroying) {
            check(f.processor.players[1].alive && f.transfers.state(city).IsTransferring(),
                  "destroy cities while their owner is alive");
            removed.push_back(city.key.id);
        }
    };
    Elimination::World deaths{f.transfers, f};
    f.stream.elimination = &deaths;
    f.stream.leader_type = [](const GameCore::Player::Instance& player) { return player.id == 1 ? -1 : 4; };
    in >> f.stream;
    check(removed == std::vector<Hash>{2, 3} && owner.cities.empty(), "destroy in recycled city order");
    check(f.game.GetAlive() == std::vector<Id>{0} && !f.processor.players[1].alive &&
          f.game.GetWasEverAlive() == std::vector<Id>{4, 0, 1} && rng(f.gameplay) == rng(source.gameplay),
          "missing leader defeated before processor post-load");
}
void graph_rng() {
    Fixture source, target;
    source.start();
    source.gameplay.Initialize(2);
    Relics::Rules rules;
    Relics::Culture works{target.gameplay, rules};
    target.culture.works = &works;
    target.techs.BindGameplay(target.gameplay);
    target.techs.definitions = {{12}};
    target.culture.definitions = {{12}};
    target.techs.definitions[0].random_costs = {25, 35};
    target.culture.definitions[0].random_costs = {25, 35};
    ResearchComponents graphs{target.culture, target.techs, 0, 1};
    target.game.graphs = &graphs;
    ResearchComponents empty{source.culture, source.techs, 0, 1};
    source.game.graphs = &empty;
    source.culture.ClearCivics();
    source.techs.ClearTechs();
    target.techs.definitions[0].hash = 101;
    target.culture.definitions[0].hash = 201;

    std::stringstream bytes;
    bytes << source.stream;
    target.gameplay.Initialize(8);
    target.gameplay.Lock();
    bytes >> target.stream;
    check(target.techs.GetTechCost(0) == 35 && target.culture.GetCivicCost(0) == 25 &&
          target.gameplay.seed == 1495354192u && target.gameplay.calls == 2 &&
          !target.gameplay.resets && target.gameplay.locks == 1 && !target.map_rng.calls,
          "missing graphs draw from restored RNG, tech before culture, retaining runtime lock");
    bytes.seekg(0);
    bytes >> target.stream;
    check(target.gameplay.seed == 1495354192u && target.gameplay.calls == 2,
          "a repeated empty save replaces previously generated graphs");
    target.gameplay.Initialize(2);
    target.gameplay.Lock();
    std::stringstream populated;
    populated << target.stream;
    target.techs.ClearTechs();
    target.culture.ClearCivics();
    populated >> target.stream;
    check(target.techs.GetTechCost(0) == 35 && target.culture.GetCivicCost(0) == 25 &&
          target.gameplay.seed == 2 && !target.gameplay.calls && !target.gameplay.resets &&
          target.gameplay.locks == 1 && !target.map_rng.calls, "populated graphs have no draw");
}

// Check the prefix and the current capture's final records independently.
void archive_trailers(std::istream& in) {
    in.seekg(80653730);
    const std::string raw{std::istreambuf_iterator<char>(in), {}};
    ContextTrailers tail;
    std::istringstream input(raw);
    tail.ReadTutorial(input);
    tail.ReadAchievements(input);
    check(input.peek() == EOF && tail.last_civic_boost.size() == 64 &&
          tail.last_civic_boost.front() == 499, "captured achievement rows");
    std::ostringstream out;
    tail.WriteTutorial(out);
    tail.WriteAchievements(out);
    check(out.str() == raw, "captured context trailers");
    std::cout << "Matched " << raw.size() << " tutorial and achievement bytes.\n";
}

void summary_records() {
    Fixture f;
    using Shared = GameCore::Shared::GameSummaryRepository;
    using Fixed = GameCore::FixedPoint;
    using enum Shared::CollectionType;
    Shared shared;
    check(shared.AddDataSet(nullptr, "", "", false, DATA_TOTAL) == 0 && !shared.GetDataSetCount(),
          "missing dataset name");
    auto id = shared.AddDataSet("custom", "key", "", false, DATA_DELTA);
    check(!id && !shared.AddDataSet("custom", "other", "", true, DATA_TOTAL) &&
          shared.GetDataSetCount() == 1 && !shared.GetDataSetName(1) && !shared.HasDataSetValues(id),
          "duplicate and missing datasets");
    for (auto [player, turn, sample] : Shared::DataSet{{0, 0, 1}, {0, 2, 2}, {0, 2, -3}, {1, 1, 4}})
        check(shared.SetDataSetValue(id, player, turn, sample), "append shared sample");
    Fixed value(9);
    check(!shared.GetDataSetValue(id, 0, 1, value) && value.AsInt() == 9 &&
          shared.GetDataSetValue(id, 0, 0, value) && value.AsInt() == 1 &&
          shared.GetDataSetValue(id, 0, 3, value) && value.AsInt() == -3 &&
          shared.GetDataSetValue(id, 0, 2, value) && value.AsInt() == -3 &&
          !shared.SetDataSetValue(1, 0, 2, value) && !shared.GetDataSetValue(1, 0, 2, value) &&
          shared.SumTurnDataForPlayer(id, 0, 2).GetRaw() == 0, "reverse lookup, duplicate turns and player sum");

    // Populate nonempty fields absent from the checkpoint pair.
    std::stringstream bytes;
    auto text = [&](const char* name) { MessageStream::WriteString(bytes, name); };
    text("GAME_SUMMARY");
    Write(bytes, 3u);
    Write(bytes, 0u);
    Write(bytes, 1u);
    Write(bytes, 32u);
    Write(bytes, Shared::MomentType::CityFounded);
    Serialization::Write(bytes, Localization::Lookup("LOC_CITY"));
    Write(bytes, std::uint16_t(4));
    Write(bytes, std::uint16_t(9));
    Write(bytes, 71u);
    Write(bytes, -3);
    Write(bytes, 2);
    Write(bytes, 1u);
    for (auto field : {32u, 71u, 11u, 12u, 13u, 14u}) Write(bytes, field);
    Write(bytes, std::uint16_t(4));
    Write(bytes, true);
    text("GAME_SUMMARY");
    text("GAME_SUMMARY");
    Write(bytes, 0u);
    Write(bytes, 5u);
    Write(bytes, 1u);
    for (auto field : {"City", "Kind", "Name", "Icon"}) text(field);
    Write(bytes, 0u);
    Write(bytes, 1u);
    text("Type");
    Write(bytes, 7);
    Write(bytes, 5);
    Write(bytes, false);
    Write(bytes, 0);
    text("Value");
    text("City");
    Write(bytes, 1u);
    text("Score");
    Write(bytes, 5);
    text("City");
    Write(bytes, 1u);
    Write(bytes, 17);
    Write(bytes, -5);
    text("GAME_SUMMARY");
    GameCore::GameSummary::Repository repo;
    Serialization::IStream input{bytes, f.defs, {}};
    input >> shared >> repo;
    auto* point = repo.GetDataPoint(0);
    Shared copied_shared(shared);
    check(copied_shared.GetMomentCount() == 1, "copy includes typed moments");
    check(bytes.peek() == EOF && !shared.GetDataSetCount() && shared.GetMomentCount() == 1 &&
          point && !point->ValueNumeric && point->ValueString.matches("Value") &&
          point->ValueType.c_str() == repo.GetRulesetTypes().front().Type.c_str() &&
          repo.GetDataSet(0)->Type.c_str() == point->ValueType.c_str(), "summary replacement and string pool");
    std::ostringstream result;
    Serialization::OStream output{result, f.defs, {}};
    output << shared << repo;
    check(result.view() == bytes.view(), "nonempty summary moment, plot, rule, point and set");
    int y = 33;
    check(point->AdjustValue(-4) == -4 && point->AdjustValue(9) == 5 &&
          !repo.GetDataPoint(-1) && !repo.GetDataPoint(1) && !repo.GetDataSet(-1) &&
          !repo.GetDataSetValue(0, 8, y) && y == 33 && !repo.AdjustDataSetValue(2, 8, 3, y) && y == 33 &&
          repo.SetDataSetValue(0, 17, 2) && repo.AdjustDataSetValue(0, 6, 3) &&
          repo.AdjustDataSetValue(0, 17, -6, y) && y == -4 && repo.GetDataSet(0)->Values.front().first == 6 &&
          repo.GetDataSetValue(0, 6, y) && y == 3 && !repo.SetDataSetValue(-1, 0, 0),
          "numeric edits and sorted dataset insert, adjust and overwrite");
    check(repo.CreateObject("City", GameCore::PlayerTypes(1), "Name", {}, 7, nullptr, "") == 6 &&
          repo.FindObject(6)->Name.matches("Name") && !repo.FindObject(7), "continued object numbering");
    GameCore::GameSummary::Object copy(*repo.FindObject(6));
    GameCore::GameSummary::DataSet moved;
    GameCore::GameSummary::DataPoint assigned;
    moved = GameCore::GameSummary::DataSet(*repo.GetDataSet(0));
    assigned = GameCore::GameSummary::DataPoint(*point);
    check(copy.Id == 6 && moved.Values.size() == 2 && assigned.ValueNumeric.Get() == 5, "repository value copies");
    for (auto offset : {4u, 16u}) {
        auto corrupt = result.str();
        corrupt[offset] ^= 1;
        std::istringstream invalid(corrupt);
        Serialization::IStream bad{invalid, f.defs, {}};
        try {
            bad >> shared;
            throw std::logic_error("unsupported summary accepted");
        } catch (const std::runtime_error&) {
            check(shared.GetMomentCount() == 1, "summary header rejection precedes mutation");
        }
    }
    std::istringstream short_input(result.str().substr(0, result.view().size() - 1));
    Serialization::IStream truncated{short_input, f.defs, {}};
    try {
        truncated >> shared >> repo;
        throw std::logic_error("short summary accepted");
    } catch (const std::runtime_error&) {
        check(short_input.fail() && repo.GetDataSets().size() == 2, "summary appends before short trailer");
    }
}

void archived_summary(std::istream& in, Fixture& f) {
    constexpr std::streamoff begin = 76405580, split = 78130565, end = 80653714;
    in.clear();
    in.seekg(begin);
    GameCore::GameSummary::Instance summary(nullptr);
    Serialization::IStream input{in, f.defs, {}};
    input >> summary;
    const auto& shared = summary.GetOldRepository();
    const std::array<unsigned, 18> references{
        summary.GetDataSetCulture(), summary.GetDataSetTotalGold(), summary.GetDataSetTotalCitiesBuilt(),
        summary.GetDataSetTotalDistrictsBuilt(), summary.GetDataSetTotalWondersBuilt(),
        summary.GetDataSetTotalBuildingsBuilt(), summary.GetDataSetTotalCitiesCaptured(),
        summary.GetDataSetTotalCitiesLost(), summary.GetDataSetTotalCitiesDestroyed(),
        summary.GetDataSetTotalWarsDeclared(), summary.GetDataSetTotalWarsAgainstPlayer(),
        summary.GetDataSetTotalWarsWon(), summary.GetDataSetTotalCombats(), summary.GetDataSetTotalUnitsDestroyed(),
        summary.GetDataSetTotalPlayerUnitsDestroyed(), summary.GetDataSetTotalReligionsFounded(),
        summary.GetDataSetTotalPantheonsFounded(), summary.GetDataSetGreatPeopleEarned()};
    check(references == std::array<unsigned, 18>{3, 16, 4, 12, 17, 5, 22, 20, 2, 6, 9, 23, 7, 19, 13, 18, 21, 11},
          "checkpoint-203 dataset indices rebound by name");
    auto& repo = summary.GetRepository();
    check(in.tellg() == end && shared.GetDataSetCount() == 24 && !shared.GetMomentCount() &&
          shared.HasDataSetValues(3) && shared.GetDataSetValues(3).size() == 21703 &&
          summary.SumTurnDataForPlayer(GameCore::PlayerTypes(0), 592, summary.GetDataSetCulture()).GetRaw() == 11492409,
          "checkpoint-203 shared summary through turn 592");
    int gold = 0;
    check(repo.GetObjects().size() == 379 && repo.GetDataPoints().size() == 399 && repo.GetDataSets().size() == 1003 &&
          repo.FindObject(379)->Name.matches("LOC_RELIGION_HINDUISM") && repo.GetDataPoint(0)->ValueNumeric.Get() == 31 &&
          repo.GetDataSet(0)->Id.matches("PlayerGoldPerTurn") && repo.GetDataSetValue(0, 592, gold) && gold == 5468,
          "checkpoint-203 object, point and per-turn lookup");
    std::string raw(end - begin, 0);
    in.seekg(begin);
    in.read(raw.data(), raw.size());
    std::ostringstream out;
    Serialization::OStream output{out, f.defs, {}};
    output << summary;
    if (out.view() != raw) {
        auto diff = std::ranges::mismatch(out.view(), raw);
        throw std::runtime_error("summary mismatch at " + std::to_string(begin + (diff.in1 - out.view().begin())) +
                                 " length " + std::to_string(out.view().size()));
    }
    out.str("");
    output << shared;
    check(out.view() == std::string_view(raw).substr(4, split - begin - 4), "shared summary boundary");
    std::cout << "Matched " << raw.size() << " GameSummary bytes at " << begin << ".\n";
}

void archived_victory(std::istream& in, Fixture& f, std::streamoff offset) {
    stream_definitions(f);
    Elimination::World host{f.transfers, f};
    GameCore::Game::VictoryManager manager(host);
    in.clear();
    in.seekg(offset);
    Serialization::IStream input{in, f.defs, {}};
    input >> manager;
    check(in.tellg() == offset + 16 && manager.GetWinningTeam() == -1 &&
          manager.GetWinningVictoryType() == -1, "archived victory v3 boundary and absent winner");
    std::ostringstream out;
    Serialization::OStream output{out, f.defs, {}};
    output << manager;
    std::string raw(16, 0);
    in.seekg(offset);
    in.read(raw.data(), raw.size());
    check(raw == out.str(), "archived victory record re-encoding");
    std::cout << "Matched 16 VictoryManager bytes at " << offset << ".\n";
}

void archive(const char* path, bool current, const char* catalog = nullptr, const char* war_capture = nullptr) {
    std::ifstream in(path, std::ios::binary);
    check(bool(in), "missing archive");
    Fixture f;
    if (!current) {
        // Check VictoryManager v3 in isolation from the unsupported Game v19 envelope.
        archived_victory(in, f, 76554507);
        return;
    }
    auto& segments = f.processor.segments;
    for (Hash hash : {0x4c376b13u, 0x7bcc921du, 0x8ac162adu, 0xb52a667bu, 0x2c2337c1u, 0xd74f83e5u})
        segments.indices.emplace(hash, segments.indices.size());
    segments.disabled.resize(segments.indices.size());
    struct EndPrefix {};
    f.stream.read = [&](R r, std::istream&) {
        check(r == R::keyed_parameters, "unexpected prefix reader");
        throw EndPrefix{};
    };
    f.stream.write = [&](R r, std::ostream&) {
        check(r == R::keyed_parameters, "unexpected prefix writer");
        throw EndPrefix{};
    };
    try {
        f.context.Read(in);
        throw std::runtime_error("archive stopped before keyed_parameters");
    } catch (EndPrefix) {}
    constexpr auto size = 1876;
    check(in.tellg() == size && f.stream.rules.placement_version == 1 &&
          f.context.indices.GetVersion() == 1 && f.processor.turn == 592 && !f.game.max_turns &&
          f.processor.phase == 0 && f.processor.phase_time_limit == 345 && !f.game.GetLocalPlayer() &&
          !f.gameplay.calls && !f.map_rng.calls, "archive prefix fields and alignment");
    std::ostringstream out;
    try {
        f.context.Write(out);
    } catch (EndPrefix) {}
    in.seekg(0);
    std::string prefix(size, 0);
    in.read(prefix.data(), size);
    check(out.str() == prefix, "current context and game prefix round trip");
    archived_summary(in, f);
    archived_heroes_societies(in, f);
    archived_people_religion(in, f);
    archived_quests(in, f);
    archive_trailers(in);
    in.clear();
    archive_climate(in);
    archived_plot_records(in, f);
    archived_stats_eras(in, f);
    archived_global_ai(in, f);
    archived_relations(in, catalog, war_capture);
    archived_victory(in, f, 80653714);
    std::cout << "Matched " << size << " re-encoded archive prefix bytes.\n";
}
} // namespace

int main(int argc, char** argv) try {
    if (argc == 3 && std::string_view(argv[1]) == "--quest-archive") {
        Fixture f;
        std::ifstream in(argv[2], std::ios::binary);
        archived_quests(in, f);
        return 0;
    }
    if (argc == 4 && std::string_view(argv[1]) == "--trade-archive") {
        archived_trade(argv[2], argv[3]);
        return 0;
    }
    if (argc == 3 && std::string_view(argv[1]) == "--player-prefix") {
        player_prefix(argv[2]);
        return 0;
    }
    if (argc == 2 && std::string_view(argv[1]) == "--map-prefix") {
        map_prefix();
        return 0;
    }
    if (argc == 3 && std::string_view(argv[1]) == "--summary") {
        Fixture f;
        std::ifstream in(argv[2], std::ios::binary);
        archived_summary(in, f);
        return 0;
    }
    if (argc == 3 && std::string_view(argv[1]) == "--congress") {
        archived_congress(argv[2]);
        return 0;
    }
    if (argc == 3 && std::string_view(argv[1]) == "--economy-graphs") {
        archived_economy_graphs(argv[2]);
        return 0;
    }
    if (argc == 3 || argc == 5) {
        archive(argv[1], true, argc == 5 ? argv[3] : nullptr, argc == 5 ? argv[4] : nullptr);
        archive(argv[2], false);
        return 0;
    }
    if (argc == 2 && std::string_view(argv[1]) == "--notifications") {
        archived_notifications();
        return 0;
    }
    notification_stream();
    npc_service_registry();
    world_registry();
    appeal_record();
    diplomatic_relations();
    inventory_stream();
    stats_eras();
    heroes_societies();
    people_religion();
    quest_records();
    linked_records();
    world_reload();
    tuner_lifetime();
    context_lifetime();
    instance_lifetime();
    plot_records();
    map_reload();
    owned_command_handoff();
    district_domains(false);
    district_domains(true);
    owned_parameters();
    instance_destruction();
    analysis_lifecycle();
    lifecycle();
    rules();
    summary_records();
    victory_manager();
    player_bindings();
    handoff();
    global_ai_stream();
    index_initialization();
    metadata();
    context();
    game_version_rejection();
    game_v22();
    npc_managers();
    climate_events();
    terrain_climate_roundtrip();
    post_load();
    graph_rng();
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}

// XP2 test 0x290c000 Instance::Instance
// XP2 test 0x290c200 Instance::~Instance
// XP2 test 0x290c310 Instance::~Instance
// XP2 test 0x290c980 Instance::ValidateDatabase
// XP2 test 0x290cd40 Instance::RestoreVisualState
// XP2 test 0x290cd60 Instance::InitializeVisualState
// XP2 test 0x290d6f0 Instance::CreateCacheContext
// XP2 test 0x2cb5190 Instance::EditAchievements
