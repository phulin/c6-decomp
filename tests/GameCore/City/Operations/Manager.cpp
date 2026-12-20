#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/Interfaces/Functions.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "Data/TypedVariant.hpp"

#include <stdexcept>
#include <utility>
#include <vector>

namespace GameCore::City::Operations { struct Request {}; }

namespace {
struct RecordingEngine final : GameCore::Interfaces::IEngineUtility1, private GameCore::Context::Globals {
    IEngineUtility1* previous_engine = ms_pkEngineUtility;
    GameCore::Game::Instance* previous_game = ms_pkCurrentGame;
    struct Sent {
        unsigned int event;
        int data1;
        int data2;
        bool has_id;
    };
    std::vector<Sent> events;

    explicit RecordingEngine(GameCore::Game::Instance* game) {
        ms_pkEngineUtility = this;
        ms_pkCurrentGame = game;
    }
    ~RecordingEngine() {
        ms_pkEngineUtility = previous_engine;
        ms_pkCurrentGame = previous_game;
    }

    int SendEvent(unsigned int event, const Data::TypedVariantMap& map) override {
        const auto* d1 = map.FindVariant(0xd6fcf3e4);
        const auto* d2 = map.FindVariant(0xa1fbc372);
        events.push_back({event, d1 ? d1->AsInt() : -1, d2 ? d2->AsInt() : -1,
                          map.FindVariant(0x23739f42) != nullptr});
        return 0;
    }
    bool HasGameCoreLock() override { return true; }
    void ReleaseGameCoreLock() override {}
    void GetGameCoreLock() override {}
    void SendCacheEvent(unsigned, GameCore::Events::CacheEventStreamID) override {}
    void BeginEventBlock(unsigned) override {}
    void EndEventBlock(unsigned) override {}
};
} // namespace

void city_operation_base_handler_tests() {
    const auto check = [](bool ok, const char* what) {
        if (!ok) throw std::runtime_error(what);
    };
    struct MinimalInitEffects final : Simulation::Initialization::Effects {
        void Run(Simulation::Initialization::Step, Simulation::Initialization::Id,
                 Simulation::Initialization::Id) override {}
        bool AIActive() const override { return false; }
        std::uint32_t ComponentCount() const override { return 0; }
        Simulation::Initialization::Id EngineLocalPlayer() const override { return 0; }
        Simulation::Initialization::Id HistoricalAgenda(Simulation::Initialization::Id) const override { return -1; }
        void SelectRandomAgendas(const Simulation::Initialization::RandomAgenda&,
                                 Simulation::Initialization::Id) override {}
        Simulation::Initialization::Script ResolveScriptPath() override {
            return Simulation::Initialization::Script::lua;
        }
        bool GenerateRandomMap() override { return true; }
        bool AssignStartingPositions() override { return false; }
        void ReportError(Simulation::Initialization::Error, Simulation::Initialization::Hash) override {}
    };
    Simulation::Components::Context context;
    GameCore::Configuration::Game::Instance config;
    GameCore::Random map_rng;
    MinimalInitEffects init_effects;
    GameCore::XP2::Game::Instance game{context, {}, config, map_rng, init_effects};
    game.state->game.SetLocalPlayer(2);
    RecordingEngine engine(&game);

    GameCore::Player::Religion religion;
    GameCore::City::Instance city({2, 11}, religion);
    city.SetComponentID(2, 11);
    struct Handler final : GameCore::City::Operations::BaseHandler {
        bool& released;
        explicit Handler(bool& flag) : BaseHandler(7), released(flag) {}
        ~Handler() override { released = true; }
    };
    bool released = false;
    std::unique_ptr<GameCore::City::Operations::BaseHandler> derived = std::make_unique<Handler>(released);
    derived.reset();
    check(released, "derived operation releases through the base interface");
    GameCore::City::Operations::BaseHandler handler{0x12345678u};
    const GameCore::City::Operations::Request request{};

    handler.Start(nullptr, request);
    check(engine.events.empty(), "null city does not send operation event");

    handler.Start(&city, request);
    check(engine.events.size() == 1 && engine.events[0].event == 0xee1daddc &&
          engine.events[0].data1 == 0x12345678 && engine.events[0].data2 == 0 &&
          engine.events[0].has_id, "local city operation start sends event");

    engine.events.clear();
    game.state->game.SetLocalPlayer(1);
    handler.Start(&city, request);
    check(engine.events.empty(), "non-local city operation start stays silent");
}
