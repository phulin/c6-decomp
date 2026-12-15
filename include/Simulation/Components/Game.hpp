#pragma once

#include "GameCore/Game/Instance.hpp"
#include "Simulation/Components/Map.hpp"
#include "Simulation/Components/PlayerManager.hpp"

#include <functional>
#include <memory>
#include <string_view>
#include <vector>

namespace GameCore { class Random; }
namespace GameCore::Map { struct Instance; }
namespace Simulation::Wonders { struct World; }
namespace GameCore::Configuration::Game { struct Instance; }
namespace Simulation::Initialization { struct Effects; struct GameState; }
namespace GameCore::Rules { struct Manager; }

namespace Simulation::Components {

struct Context;

enum class Group { rule, service };
using Resolve = std::function<Factory(Group, std::string_view)>;

struct Game : GameCore::Game::Instance {
    // The two-argument form supports registries with externally managed gameplay.
    Game(Context&, Resolve);
    Game(Context&, Resolve, GameCore::Configuration::Game::Instance&, GameCore::Random& map_random, Initialization::Effects&);
    ~Game() override;
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;
    Context& parent;
    Resolve resolve;
    std::function<MapFactory(std::string_view)> resolve_map;
    std::unique_ptr<Initialization::GameState> state;
    std::function<GameCore::Game::CreateComponentFunc(std::string_view)> resolve_game;
    Hash free_cities_index = UINT32_MAX, free_cities_hash = 0;
    Hash stats_index = UINT32_MAX, stats_hash = 0;
    Hash barbarian_index = UINT32_MAX, barbarian_hash = 0;
    Hash pairing_index = UINT32_MAX, pairing_hash = 0;
    Hash unit_commands_index = UINT32_MAX, unit_commands_hash = 0;
    Hash unit_operations_index = UINT32_MAX, unit_operations_hash = 0;
    Hash unit_upgrade_index = UINT32_MAX, unit_upgrade_hash = 0;
    Hash unit_manager_index = UINT32_MAX, unit_manager_hash = 0;
    Hash national_parks_index = UINT32_MAX, national_parks_hash = 0;
    Hash archaeology_index = UINT32_MAX, archaeology_hash = 0;
    Hash great_people_index = UINT32_MAX, great_people_hash = 0;
    Hash climate_index = UINT32_MAX, climate_hash = 0;
    Hash events_index = UINT32_MAX, events_hash = 0;
    Hash culture_index = UINT32_MAX, culture_hash = 0;
    Hash boost_index = UINT32_MAX, boost_hash = 0;
    Hash techs_index = UINT32_MAX, techs_hash = 0;
    Hash gossip_index = UINT32_MAX, gossip_hash = 0;
    Hash relations_index = UINT32_MAX, relations_hash = 0;
    Hash history_index = UINT32_MAX, history_hash = 0;
    Hash city_operations_index = UINT32_MAX, city_operations_hash = 0;
    Hash notifications_index = UINT32_MAX, notifications_hash = 0;
    Hash city_commands_index = UINT32_MAX, city_commands_hash = 0;
    Hash fallout_index = UINT32_MAX, fallout_hash = 0;
    Hash society_index = UINT32_MAX, society_hash = 0;
    Hash trade_index = UINT32_MAX, trade_hash = 0;
    Hash religion_index = UINT32_MAX, religion_hash = 0;
    Hash quests_index = UINT32_MAX, quests_hash = 0;
    Hash eras_index = UINT32_MAX, eras_hash = 0;
    Hash emergency_index = UINT32_MAX, emergency_hash = 0;
    Hash congress_index = UINT32_MAX, congress_hash = 0;
    Hash heroes_index = UINT32_MAX, heroes_hash = 0;
    Hash behavior_tree_factory_index = UINT32_MAX;
    Hash economic_index = UINT32_MAX, economic_hash = 0;
    std::unique_ptr<GameCore::Rules::Manager> rules;
    PlayerSlot players;
    std::unique_ptr<PlayerManager> base_player_manager;
    std::unique_ptr<Map> map;
    // The registry and the live map both belong to this game.
    std::unique_ptr<GameCore::Map::Instance> m_pkMap;
    GameCore::Map::Instance& BindMap(GameCore::Map::IInstance&, const Wonders::World&);
    std::unique_ptr<Component> parameters_service, global_ai_service, victory, analysis, summary;

    Hash name_manager_index = UINT32_MAX, name_manager_hash = 0;

    static bool IsInstanced(const Initialization::Initializer&);
    static const Game& Get(const Initialization::Initializer&);
    static Game& Edit(Initialization::Initializer&);
    [[nodiscard]] Component& EditAnalysisManager();
    [[nodiscard]] Context& EditParent();
    [[nodiscard]] const Context& GetParent() const;
    virtual void RegisterComponents();
    virtual PlayerManager& CreatePlayerManager();
    [[nodiscard]] PlayerManager* ActiveManager() const;
    virtual std::unique_ptr<Map> CreateMap();
    virtual void CreateComponents();
};

} // namespace Simulation::Components
