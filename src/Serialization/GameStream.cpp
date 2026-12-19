#include "GameCore/Analysis/Manager.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "Serialization/CongressStream.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "Serialization/TradeGraphStream.hpp"
#include "Serialization/GameEconomyResearchStream.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "Serialization/ClimateStream.hpp"
#include "Serialization/GameQuestStream.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Game/RandomEvents/Damage.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "Serialization/PlayerManagerStream.hpp"
#include "Serialization/PlayerID.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "Serialization/GameStream.hpp"
#include "Serialization/ObjectStream.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "Serialization/GameSummaryStream.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "Serialization/GameLinkedStream.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "Serialization/GlobalAiStream.hpp"
#include "GameCore/Game/Instance.hpp"
#include "Serialization/GamePeopleReligionStream.hpp"
#include "Serialization/GameDiplomaticRelationsStream.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Game/Religion.hpp"
#include "Serialization/MapStream.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "Serialization/NpcStream.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "Simulation/Components/Game.hpp"
#include "Simulation/TurnEffects.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"

#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/Player/Elimination.hpp"
#include "GameCore/Game/History/Stream.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "Serialization/GamePlotStream.hpp"
#include "Serialization/GameStatsErasStream.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "Serialization/GameHeroesSocietiesStream.hpp"
#include "GameCore/Map/Instance.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/PropertyStream.hpp"
#include "Serialization/StringStream.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/YieldMonitor/Instance.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Interfaces/Functions.hpp"
#include "GameCore/Types/Functions.hpp"

#include <algorithm>
#include <deque>
#include <stdexcept>

namespace Simulation::Initialization {

// Linux XP2 RVA 0x2824810
void UninitializeAutoplay(GameCore::Game::Autoplay::Manager&) {}

// Linux XP2 RVA 0x2a0b2d0
void UninitializeProcessor(GameCore::Phase::Processor& processor) {
    UninitializeAutoplay(processor.autoplay);
}

// Linux XP2 RVA 0x2660fd0
void GameStream::Uninitialize() {
    if (!game.initialized) return;
    using enum RestoreStep;
    game.uninitializing = true;
    game.initialized = false;
    game.SetCurrentGameTurn(1);
    game.processor.auto_player_game = true;
    if (game.components) game.components->UninitializeComponents();
    else run(uninitialize_components);
    run(unsubscribe_lua);
    auto* state = OwnedState(game);
    if (state) {
        state->map_initialized.Unsubscribe();
        state->yield_monitor.reset();
    } else run(unsubscribe_map);
    if (game.components && game.components->HasGlobalAi()) game.components->GetGlobalAi().Uninitialize();
    else game.effects.Run(Step::uninitialize_global_ai);
    if (game.victory) game.victory->Uninitialize();
    else run(uninitialize_victory);
    if (game.components && game.components->analysis) game.components->EditAnalysisManager().Uninitialize();
    else run(uninitialize_analysis);
    if (state) state->DestroyEffects();
    else {
        game.game_effects = nullptr;
        run(destroy_effects);
    }
    if (game.components && game.components->HasGameSummary()) game.components->EditGameSummary().Uninitialize();
    if (game.components && game.components->summary) game.components->summary->Uninitialize();
    else run(uninitialize_summary);
    deals.Uninitialize();
    if (auto* setup = game.diplomacy_setup)
        setup->sessions.Uninitialize(setup->registry, game.game_attached ? &setup->turns : nullptr);
    else run(uninitialize_diplomacy);
    UninitializeProcessor(game.processor);
    if (game.messages) game.messages->Uninitialize();
    else run(uninitialize_messages);
    run(uninitialize_operations);
    run(uninitialize_combat);
    run(uninitialize_trade_movement);
    run(uninitialize_formation_movement);
    game.UninitializePlayerManager();
    if (game.map_instance) game.map_instance->Uninitialize();
    else run(uninitialize_map);
    if (!game.components) run(uninitialize_rules);
    else if (game.components->rules) game.components->rules->Uninitialize();
    game.signals.reset();
    if (state) state->keyed_parameters.clear();
    else run(clear_keyed_parameters);
    game.uninitializing = false;
    game.game_state_locks = 0;
}

// Linux XP2 RVA 0x2660fb0
void GameStream::Reset() {
    if (game.initialized) Uninitialize();
    // The simulator reuses the registry. River::Manager::Read appends
    // instances and its Initialize only binds the parent (0x2de6420).
    if (game.map_instance && game.components)
        if (auto* rivers = GameCore::Map::River::Manager::Edit(*game.components)) rivers->Reset();
    rules.placement_version = 0;
    if (auto* state = OwnedState(game); state && object_stream) {
        if (state->effect_objects && state->effect_objects != &object_stream->objects)
            throw std::logic_error("object stream must bind the active game owners");
        state->effect_objects = &object_stream->objects;
    }
    game.InitializeGame();
}

namespace {

const GameCore::AI::ValueManager& trade_definitions(const GameStream& stream) {
    if (stream.map_stream) return stream.map_stream->map.build.yields.defs;
    if (const auto* economy = GameCore::Game::Economic::Manager::Get(*stream.game.components); economy && economy->world)
        return economy->world->yields.defs;
    // A detached game may still have a registered, empty trade graph.
    static const GameCore::AI::ValueManager empty{};
    return empty;
}

std::vector<Hash> trade_yields(const GameCore::AI::ValueManager& definitions) {
    std::vector<Hash> keys;
    for (const auto& yield : definitions.yields) keys.push_back(yield.hash);
    return keys;
}

const Modifiers::Events::ObjectStream* live_objects(const GameStream& stream) {
    if (auto* state = OwnedState(stream.game))
        if (auto* objects = state->ObjectStream(stream.players)) return objects;
    return stream.object_stream;
}

GameEffects::Instance* live_effects(const GameStream& stream) {
    if (auto* state = OwnedState(stream.game)) return state->effects.get();
    auto* system = stream.game.GetGameEffects();
    auto* effects = system ? system->GetLibrary().m_GameEffects : nullptr;
    if (!effects && stream.object_stream)
        throw std::logic_error("missing GameEffects instance");
    return effects;
}

const Map::Stream* live_map(const GameStream& stream, const GameCore::Map::Instance* world) {
    if (!world && !stream.map_stream) return nullptr;
    if (!stream.map_stream || &stream.map_stream->map != world)
        throw std::logic_error("map stream must bind the active game map");
    return stream.map_stream;
}

constexpr Id game_version = 22;
using R = GameRecord;
constexpr GameRecord after_random[] = {
    R::trade, R::great_people, R::quests, R::emergencies, R::climate, R::random_events,
    R::national_parks, R::stats, R::history, R::eras, R::archaeology, R::pairings,
    R::relations, R::gossip, R::names, R::congress, R::fallout, R::societies,
    R::heroes, R::economy, R::culture, R::techs
};

} // namespace

// Linux XP2 RVA 0x2bef160
void RuleStream::WritePlacement(std::ostream& out) {
    MessageStream::Write(out, GameCore::Rules::Placement::Instance::ID);
    MessageStream::Write(out, 1u);
}

// Linux XP2 RVA 0x2bef150
void RuleStream::ReadPlacement(std::istream& in, Hash& version) {
    MessageStream::Read(in, version);
}

// Linux XP2 RVA 0x2bec510
void RuleStream::Write(std::ostream& out) const {
    MessageStream::Write(out, 1u);
    MessageStream::Write(out, 1u);
    WritePlacement(out);
}

// Linux XP2 RVA 0x2bec460
void RuleStream::Read(std::istream& in, Components::Game* game) {
    auto* placement = game && game->rules ? GameCore::Rules::Placement::Instance::Get(*game->rules) : nullptr;
    auto& target = placement ? placement->last_read_version : placement_version;
    Hash version, key;
    MessageStream::Read(in, version);
    if (version == 1) {
        Hash ignored;
        MessageStream::Read(in, ignored);
        MessageStream::Read(in, key);
        if (key == GameCore::Rules::Placement::Instance::ID) ReadPlacement(in, target);
        return;
    }
    do {
        MessageStream::Read(in, key);
        if (key == GameCore::Rules::Placement::Instance::ID) ReadPlacement(in, target);
        else if (read_legacy_rule) read_legacy_rule(key, in);
    } while (key);
}

namespace {
GameCore::AI::GlobalAi* activeGlobalAi(const GameStream& stream) {
    auto* context = GameCore::Context::Globals::GetContext();
    auto* active = GameCore::Context::Globals::GetGame();
    if (!context || &context->GetStream().game != &stream.game || !active || !active->HasGlobalAi())
        return nullptr;
    return &active->GetGlobalAi();
}
} // namespace

// Linux XP2 RVA 0x2d7a7c0
std::ostream& operator<<(std::ostream& out, const GameStream& stream) {
    using enum GameRecord;
    const auto& game = stream.game;
    auto save = [&](GameRecord record) {
        if (record == relations && game.components) {
            if (const auto* live = GameCore::Game::DiplomaticRelations::Get(*game.components)) {
                Serialization::OStream bytes{out, {}, {}};
                bytes << *live;
                return;
            }
        }
        if (record == religion && game.components) {
            if (auto* live = GameCore::Game::Religion::Get(*game.components)) {
                out << *live;
                return;
            }
        }
        if (record == trade && game.components) {
            if (auto* live = GameCore::Trade::Manager::Get(*game.components)) {
                const auto& definitions = trade_definitions(stream);
                const auto yields = trade_yields(definitions);
                Serialization::OStream bytes{out, definitions, yields};
                bytes << *live;
                return;
            }
        }
        if (record == great_people && game.components) {
            if (auto* live = GameCore::Game::GreatPeople::Get(*game.components)) {
                out << *live;
                return;
            }
        }
        if (record == quests && game.components) {
            if (auto* live = GameCore::Quests::Manager::Get(*game.components)) {
                Serialization::OStream bytes{out, {}, {}};
                bytes << *live;
                return;
            }
        }
        if (record == emergencies && game.components) {
            if (auto* live = GameCore::Emergency::Manager::Get(*game.components)) {
                Serialization::OStream bytes{out, {}, {}};
                bytes << *live;
                return;
            }
        }
        if (record == pairings && game.components) {
            if (auto* live = GameCore::ObjectPairing::Manager::Get(*game.components)) {
                Serialization::OStream bytes{out, {}, {}};
                bytes << *live;
                return;
            }
        }
        if (record == gossip && game.components) {
            if (auto* live = GameCore::Game::Gossip::Manager::Get(*game.components)) {
                Serialization::OStream bytes{out, {}, {}};
                bytes << *live;
                return;
            }
        }
        if (record == names && game.components) {
            if (auto* live = GameCore::Game::NameManager::Get(*game.components)) {
                Serialization::OStream bytes{out, {}, {}};
                bytes << *live;
                return;
            }
        }
        if (record == congress && game.components) {
            if (auto* live = GameCore::Congress::Manager::Get(*game.components)) {
                Serialization::OStream bytes{out, {}, {}};
                bytes << *live;
                return;
            }
        }
        if (record == societies && game.components) {
            if (auto* live = GameCore::Game::SecretSocietyManager::Get(*game.components)) {
                Serialization::OStream bytes{out, {}, {}};
                bytes << *live;
                return;
            }
        }
        if (record == heroes && game.components) {
            if (auto* live = dynamic_cast<const GameCore::Game::HeroesManager*>(
                    game.components->GetComponentByIndex(game.components->heroes_index))) {
                Serialization::OStream bytes{out, {}, {}};
                bytes << *live;
                return;
            }
        }
        if (record == economy) {
            auto* live = game.components ? GameCore::Game::Economic::Manager::Get(*game.components) : nullptr;
            if (live && !live->world) throw std::logic_error("missing economic world");
            if (live) {
                Serialization::OStream bytes{out, live->world->yields.defs, {}};
                bytes << *live;
                return;
            }
        }
        if (record == culture) {
            auto* live = game.components ? GameCore::Game::Culture::Get(*game.components) : nullptr;
            if (!live && game.graphs) live = &game.graphs->culture;
            if (live) {
                Serialization::OStream bytes{out, {}, {}};
                bytes << *live;
                return;
            }
        }
        if (record == techs) {
            auto* live = game.components ? GameCore::Game::Techs::Get(*game.components) : nullptr;
            if (!live && game.graphs) live = &game.graphs->techs;
            if (live) {
                Serialization::OStream bytes{out, {}, {}};
                bytes << *live;
                return;
            }
        }
        if (record == barbarians && game.components) {
            if (const auto* manager = GameCore::Barbarian::Manager::Get(*game.components)) {
                Serialization::OStream bytes{out, {}, {}};
                bytes << *manager;
                return;
            }
        }
        if (record == free_cities && game.components) {
            if (const auto* manager = GameCore::FreeCities::Manager::Get(*game.components)) {
                Serialization::OStream bytes{out, {}, {}};
                bytes << *manager;
                return;
            }
        }
        if (game.components) {
            if (record == climate) {
                if (auto* live = GameCore::Game::Climate::Manager::Get(*game.components)) {
                    Serialization::Write(out, *live);
                    return;
                }
            } else if (record == random_events) {
                if (auto* live = GameCore::Game::RandomEvents::Get(*game.components)) {
                    Serialization::Write(out, *live);
                    return;
                }
            } else if (record == stats) {
                if (const auto* live = GameCore::Game::Stats::Get(*game.components)) {
                    out << *live;
                    return;
                }
            } else if (record == history) {
                if (const auto* live = GameCore::Game::History::Manager::Get(*game.components)) {
                    out << *live;
                    return;
                }
            } else if (record == eras) {
                if (const auto* live = GameCore::Game::Eras::Get(*game.components)) {
                    out << *live;
                    return;
                }
            } else if (record == national_parks) {
                if (auto* live = GameCore::Game::NationalParks::Get(*game.components)) {
                    Serialization::OStream bytes{out, {}, {}};
                    bytes << *live;
                    return;
                }
            } else if (record == archaeology) {
                if (auto* live = GameCore::Game::Archaeology::Get(*game.components)) {
                    Serialization::OStream bytes{out, {}, {}};
                    bytes << *live;
                    return;
                }
            } else if (record == fallout) {
                if (auto* live = GameCore::Game::Fallout::Manager::Get(*game.components)) {
                    Serialization::OStream bytes{out, {}, {}};
                    bytes << *live;
                    return;
                }
            }
        }
        stream.write(record, out);
    };
    MessageStream::Write(out, game_version);
    stream.rules.Write(out);
    game.processor.Write(out, stream.turns.world);
    MessageStream::Write(out, game.GetCurrentGameTurn());
    MessageStream::Write(out, game.GetMaxGameTurns());
    WritePlayerID(out, game.GetLocalPlayer());
    if (const auto* state = OwnedState(stream.game)) {
        const auto& parameters = state->keyed_parameters;
        MessageStream::WriteAttributes(out, parameters.scalars, parameters.arrays);
    } else save(keyed_parameters);
    if (const auto* world = live_map(stream, game.GetMap())) out << *world;
    else save(map);
    save(religion);
    if (stream.players) stream.players->Write(out, game);
    else game.WritePlayerManager(out, [](auto&, const auto&) {
        throw std::logic_error("missing player stream");
    });
    if (const auto* ai = activeGlobalAi(stream)) {
        Serialization::OStream bytes{out, {}, {}};
        bytes << *ai;
    } else save(global_ai);
    save(barbarians);
    save(free_cities);
    out << game.gameplay;
    for (auto record : after_random) save(record);
    if (OwnedState(stream.game))
        MessageStream::WriteProperties(out, game.GetDynamicProperties(), MessageStream::PropertyKeys::names,
                                       MessageStream::DefaultPropertyNames());
    else save(properties);
    MessageStream::Write(out, stream.pause.paused);
    if (const auto* effects = live_effects(stream)) {
        Serialization::OStream bytes{.bytes=out, .definitions={}, .yields={}, .objects=live_objects(stream)};
        bytes << *effects;
    } else save(game_effects);
    stream.deals.Write(out);
    auto* notices = game.components ? GameCore::Reporting::Notification::Manager::Edit(*game.components) : nullptr;
    if (notices) {
        Serialization::OStream bytes{out, {}, {}};
        notices->Write(bytes);
    } else save(notifications);
    if (game.components && game.components->HasGameSummary()) {
        Serialization::OStream bytes{out, {}, {}};
        bytes << game.components->GetGameSummary();
    } else save(summary);
    if (game.victory) {
        Serialization::OStream bytes{out, {}, {}};
        bytes << *game.victory;
    } else save(victory);
    return out;
}

void RestorePlots(GameStream& stream) {
    auto& game = stream.game;
    auto* map = game.EditMap();
    if (!map) {
        // Detached serializers delegate the complete map record to their host.
        stream.run(RestoreStep::plot_yields);
        stream.run(RestoreStep::valid_domains);
        stream.run(RestoreStep::district_domains);
        stream.run(RestoreStep::yield_monitor);
        return;
    }

    const auto& land = map->GetTerrainBuilder().land;
    auto& cities = land.builder.game;
    auto& rules = land.builder.yields;
    map->GetCityPlots().RestorePlotYieldData();
    cities.RestoreValidDomainData();

    const auto& districts = GameCore::Definitions::GetDistrictDefinitions();
    const auto& extensions = GameCore::Definitions::GetDistrict_XP2Definitions();
    const auto building_extension = [](Id wonder) {
        const auto* base = GameCore::Definitions::GetBuildingDefinitions().Find(Hash(wonder));
        if (!base) throw std::logic_error("missing restored wonder definition");
        return GameCore::Definitions::GetBuilding_XP2Definitions().Find(base->GetBuildingTypeHash());
    };
    const auto count = map->GetPlotCount();
    for (Hash i = 0; i < count; ++i) {
        const auto* plot = map->EditPlot(i);
        if (!plot) continue;
        const auto& state = rules.plots.at(i);
        const auto type = state.GetDistrictType();
        if (type == -1 || !state.IsDistrictComplete()) continue;
        const auto* district = districts.At(type);
        if (!district) throw std::logic_error("missing restored district definition");
        const auto* extension = extensions.Find(district->GetDistrictTypeHash());
        auto navigable = [&] {
            cities.EditCityAttributes(*plot).SetDomainValid(1, true);
            land.MarkAdjacentCitiesNavigable(*plot);
        };
        auto& tile = cities.plots.at(i);
        if (extension && extension->IsCanal() && tile.HasCityAttributes() && state.IsDistrictComplete())
            navigable();

        const auto wonder = state.GetWonderType();
        if (district->IsInternalOnly() && wonder != -1) {
            const auto* row = building_extension(wonder);
            if (row && row->IsCanalWonder()) navigable();
        }
        if (district->IsInternalOnly() && rules.IsWonderComplete(state)) {
            const auto* row = building_extension(state.GetWonderType());
            if (row && row->IsBridge() && tile.HasCityAttributes()) tile.SetDomainValid(4, true);
        }
    }

    auto* state = OwnedState(game);
    auto* trade = game.components ? GameCore::Trade::Manager::Edit(*game.components) : nullptr;
    if (!state || !trade) throw std::logic_error("yield monitor requires game and trade owners");
    state->yield_monitor = std::make_unique<YieldMonitor::Context>(
        GameCore::YieldMonitor::Instance{rules, *trade, state->processor});
    YieldMonitor::EditInstance(*state->yield_monitor).Initialize();
}

namespace {
void post_load(GameStream& stream) {
    auto& game = stream.game;
    game.InitializeLocalPlayer();
    RestorePlots(stream);
    auto* tech = game.components ? GameCore::Game::Techs::Edit(*game.components) : nullptr;
    if (!tech && game.graphs) tech = &game.graphs->techs;
    if (tech) tech->InitializePostLoad();
    else stream.run(RestoreStep::techs);
    auto* culture = game.components ? GameCore::Game::Culture::Edit(*game.components) : nullptr;
    if (!culture && game.graphs) culture = &game.graphs->culture;
    if (culture) culture->InitializePostLoad();
    else stream.run(RestoreStep::culture);
    auto* heroes = game.components ? GameCore::Game::HeroesManager::Edit(*game.components) : nullptr;
    if (heroes) heroes->InitializePostLoad();
    else stream.run(RestoreStep::heroes);
    if (game.components && game.components->analysis && tech && culture) {
        auto& analysis = game.components->EditAnalysisManager();
        analysis.Bind(*tech, *culture, &game);
        analysis.InitializePostLoad();
    } else stream.run(RestoreStep::analysis);
    for (auto id : game.GetWasEverAlive()) game.GetPlayer(id)->InitializePostLoad();
    if (game.components) game.components->rules->InitializePostLoad();
    else stream.run(RestoreStep::rules);
    auto* camps = game.components ? GameCore::Barbarian::Manager::Edit(*game.components) : nullptr;
    if (camps) camps->InitializePostLoad();
    else stream.run(RestoreStep::barbarians);
    game.InitializeVictoryConditions();

    // Defeats can rebuild the living list. Retain the original traversal order.
    const auto living = game.GetAlive();
    for (Id id : living) {
        auto& player = *game.GetPlayer(id);
        if (stream.leader_type(player) != -1) continue;
        if (!stream.elimination || !player.EditCities())
            throw std::logic_error("missing leader requires defeat and city managers");
        auto& cities = *player.EditCities();
        for (auto it = cities.Begin(); it != cities.End();) {
            auto* city = &(it++)->second;
            stream.elimination->transfers.Destroy(city, true);
        }
        stream.elimination->PlayerDefeated(id, id, -1);
    }
    if (auto* ai = activeGlobalAi(stream)) ai->InitializePostLoad();
    else stream.run(RestoreStep::global_ai);
    game.processor.InitializePostLoad(game.config, stream.turns);
}
} // namespace

// Linux XP2 RVA 0x2d7aaa0
std::istream& operator>>(std::istream& in, GameStream& stream) {
    using enum GameRecord;
    auto& game = stream.game;
    auto load = [&](GameRecord record) {
        if (record == relations && game.components) {
            if (auto* live = GameCore::Game::DiplomaticRelations::Edit(*game.components)) {
                Serialization::IStream bytes{in, {}, {}};
                bytes >> *live;
                return;
            }
        }
        if (record == religion && game.components) {
            if (auto* live = GameCore::Game::Religion::Edit(*game.components)) {
                in >> *live;
                return;
            }
        }
        if (record == trade && game.components) {
            if (auto* live = GameCore::Trade::Manager::Edit(*game.components)) {
                const auto& definitions = trade_definitions(stream);
                const auto yields = trade_yields(definitions);
                Serialization::IStream bytes{in, definitions, yields};
                bytes >> *live;
                return;
            }
        }
        if (record == great_people && game.components) {
            if (auto* live = GameCore::Game::GreatPeople::Edit(*game.components)) {
                in >> *live;
                return;
            }
        }
        if (record == quests && game.components) {
            if (auto* live = GameCore::Quests::Manager::Edit(*game.components)) {
                Serialization::IStream bytes{in, {}, {}};
                bytes >> *live;
                return;
            }
        }
        if (record == emergencies && game.components) {
            if (auto* live = GameCore::Emergency::Manager::Edit(*game.components)) {
                Serialization::IStream bytes{in, {}, {}};
                bytes >> *live;
                return;
            }
        }
        if (record == pairings && game.components) {
            if (auto* live = GameCore::ObjectPairing::Manager::Edit(*game.components)) {
                Serialization::IStream bytes{in, {}, {}};
                bytes >> *live;
                return;
            }
        }
        if (record == gossip && game.components) {
            if (auto* live = GameCore::Game::Gossip::Manager::Edit(*game.components)) {
                Serialization::IStream bytes{in, {}, {}};
                bytes >> *live;
                return;
            }
        }
        if (record == names && game.components) {
            if (auto* live = GameCore::Game::NameManager::Edit(*game.components)) {
                Serialization::IStream bytes{in, {}, {}};
                bytes >> *live;
                return;
            }
        }
        if (record == congress && game.components) {
            if (auto* live = GameCore::Congress::Manager::Edit(*game.components)) {
                Serialization::IStream bytes{in, {}, {}};
                bytes >> *live;
                return;
            }
        }
        if (record == societies && game.components) {
            if (auto* live = GameCore::Game::SecretSocietyManager::Edit(*game.components)) {
                Serialization::IStream bytes{in, {}, {}};
                bytes >> *live;
                return;
            }
        }
        if (record == heroes && game.components) {
            if (auto* live = GameCore::Game::HeroesManager::Edit(*game.components)) {
                Serialization::IStream bytes{in, {}, {}};
                bytes >> *live;
                return;
            }
        }
        if (record == economy) {
            auto* live = game.components ? GameCore::Game::Economic::Manager::Edit(*game.components) : nullptr;
            if (live && !live->world) throw std::logic_error("missing economic world");
            if (live) {
                Serialization::IStream bytes{in, live->world->yields.defs, {}};
                bytes >> *live;
                return;
            }
        }
        if (record == culture) {
            auto* live = game.components ? GameCore::Game::Culture::Edit(*game.components) : nullptr;
            if (!live && game.graphs) live = &game.graphs->culture;
            if (live) {
                Serialization::IStream bytes{in, {}, {}};
                bytes >> *live;
                return;
            }
        }
        if (record == techs) {
            auto* live = game.components ? GameCore::Game::Techs::Edit(*game.components) : nullptr;
            if (!live && game.graphs) live = &game.graphs->techs;
            if (live) {
                Serialization::IStream bytes{in, {}, {}};
                bytes >> *live;
                return;
            }
        }
        if (record == barbarians && game.components) {
            if (auto* manager = GameCore::Barbarian::Manager::Edit(*game.components)) {
                manager->current_turn = game.GetCurrentGameTurn();
                Serialization::IStream bytes{in, {}, {}};
                bytes >> *manager;
                return;
            }
        }
        if (record == free_cities && game.components) {
            if (auto* manager = GameCore::FreeCities::Manager::Edit(*game.components)) {
                Serialization::IStream bytes{in, {}, {}};
                bytes >> *manager;
                return;
            }
        }
        if (game.components) {
            if (record == climate) {
                if (auto* live = GameCore::Game::Climate::Manager::Edit(*game.components)) {
                    Serialization::Read(in, *live, game.GetCurrentGameTurn());
                    return;
                }
            } else if (record == random_events) {
                if (auto* live = GameCore::Game::RandomEvents::Edit(*game.components)) {
                    Serialization::Read(in, *live, game);
                    return;
                }
            } else if (record == stats) {
                if (auto* live = GameCore::Game::Stats::Edit(*game.components)) {
                    in >> *live;
                    return;
                }
            } else if (record == history) {
                if (auto* live = GameCore::Game::History::Manager::Edit(*game.components)) {
                    in >> *live;
                    return;
                }
            } else if (record == eras) {
                if (auto* live = GameCore::Game::Eras::Edit(*game.components)) {
                    in >> *live;
                    return;
                }
            } else if (record == national_parks) {
                if (auto* live = GameCore::Game::NationalParks::Edit(*game.components)) {
                    Serialization::IStream bytes{in, {}, {}};
                    bytes >> *live;
                    return;
                }
            } else if (record == archaeology) {
                if (auto* live = GameCore::Game::Archaeology::Edit(*game.components)) {
                    Serialization::IStream bytes{in, {}, {}};
                    bytes >> *live;
                    return;
                }
            } else if (record == fallout) {
                if (auto* live = GameCore::Game::Fallout::Manager::Edit(*game.components)) {
                    Serialization::IStream bytes{in, {}, {}};
                    bytes >> *live;
                    if (auto* state = OwnedState(game)) state->world.fallout = live;
                    return;
                }
            }
        }
        stream.read(record, in);
    };
    Id version, local;
    MessageStream::Read(in, version);
    if (version != game_version) throw std::runtime_error("expected XP2 game version 22");
    stream.Reset();
    stream.rules.Read(in, game.components);
    game.processor.Read(in, game.config, stream.turns.world);
    MessageStream::Read(in, game.processor.turn);
    MessageStream::Read(in, game.max_turns);
    ReadPlayerID(in, local);
    game.SetLocalPlayer(local);
    if (auto* state = OwnedState(game)) {
        auto& parameters = state->keyed_parameters;
        MessageStream::ReadAttributes(in, parameters.scalars, parameters.arrays);
    } else load(keyed_parameters);
    if (const auto* world = live_map(stream, game.EditMap())) in >> *world;
    else load(map);
    load(religion);
    if (stream.players) stream.players->Read(in, game);
    else game.ReadPlayerManager(in, [](auto&, auto&) {
        throw std::logic_error("missing player stream");
    });
    if (auto* live = game.EditMap()) live->EditPlayerVisibility().RecalculateOutgoingVisibility();
    else if (game.visibility) game.visibility->RecalculateOutgoingVisibility();
    else stream.run(RestoreStep::outgoing_visibility);
    if (auto* ai = activeGlobalAi(stream)) {
        Serialization::IStream bytes{in, {}, {}};
        bytes >> *ai;
    } else load(global_ai);
    load(barbarians);
    load(free_cities);
    in >> EditGameplay(game);
    for (auto record : after_random) load(record);
    if (OwnedState(game))
        MessageStream::ReadProperties(in, game.EditDynamicProperties(), MessageStream::DefaultPropertyNames());
    else load(properties);
    MessageStream::Read(in, stream.pause.paused);
    stream.turns.WaitForJobs();
    if (auto* effects = live_effects(stream)) {
        Serialization::IStream bytes{.bytes=in, .definitions={}, .yields={}, .objects=live_objects(stream)};
        bytes >> *effects;
    } else load(game_effects);
    stream.deals.Read(in);
    auto* notices = game.components ? GameCore::Reporting::Notification::Manager::Edit(*game.components) : nullptr;
    if (notices) {
        Serialization::IStream bytes{in, {}, {}};
        notices->Read(bytes);
    } else load(notifications);
    if (game.components && game.components->HasGameSummary()) {
        Serialization::IStream bytes{in, {}, {}};
        bytes >> game.components->EditGameSummary();
    } else load(summary);
    if (game.victory) {
        Serialization::IStream bytes{in, {}, {}};
        bytes >> *game.victory;
    } else load(victory);
    post_load(stream);
    return in;
}

namespace {
PlotYield::YieldTypes ResolveYields(auto index) {
    PlotYield::YieldTypes types;
    types.faith = index(PlotYield::faith);
    types.culture = index(PlotYield::culture);
    types.food = index(PlotYield::food);
    types.gold = index(PlotYield::gold);
    types.production = index(PlotYield::production);
    types.science = index(PlotYield::science);
    return types;
}
} // namespace

// Linux XP2 RVA 0x2d341d0
void IndexSerializer::Initialize() {
    version = 1;
    yield_types = ResolveYields([](Hash type) {
        return static_cast<Id>(GameCore::Types::GetIndex(static_cast<GameCore::YieldTypes>(type)));
    });
    yield_count = GameCore::Definitions::GetYieldDefinitions().GetCount();
}

// Standalone plot simulations can also supply their own ordered yield rows.
void IndexSerializer::Initialize(GameCore::AI::ValueManager& defs) {
    version = 1;
    auto index = [&](Hash type) -> Id {
        const auto row = std::ranges::find(defs.yields, type, &PlotYield::Yield::hash);
        return row == defs.yields.end() ? -1 : static_cast<Id>(row - defs.yields.begin());
    };
    defs.types = yield_types = ResolveYields(index);
    yield_count = static_cast<Id>(defs.yields.size());
}

// Linux XP2 RVA 0x2d34270
void IndexSerializer::InitializePostLoad() { version = 1; }

// Linux XP2 RVA 0x2d34280
void IndexSerializer::SaveVersion(std::ostream& out) const { MessageStream::Write(out, Id{1}); }

// Linux XP2 RVA 0x2d34290
void IndexSerializer::LoadVersion(std::istream& in) { MessageStream::Read(in, version); }

// Linux XP2 RVA 0x2d342a0
void IndexSerializer::SetNoVersion() { version = -1; }

// Linux XP2 RVA 0x2d342b0
Id IndexSerializer::GetVersion() const { return version; }

using GameCore::Context::Globals;

}

namespace GameCore::Context {

Instance::Instance() = default;

Instance::Instance(Simulation::Initialization::GameStream& source) : host(&source) {
    m_pkCapabilities.reset();
}

Simulation::Initialization::GameStream& Instance::GetStream() const {
    if (game_stream) return *game_stream;
    if (!host) throw std::logic_error("context has no game bindings");
    return *host;
}

void Instance::DetachCapabilities() {
    if (!host) return;
    auto& bound = host->game.capability_manager;
    if (m_pkCapabilities && bound == m_pkCapabilities.get()) bound = previous_capabilities;
    previous_capabilities = nullptr;
}

Instance::~Instance() {
    if (m_pkGame) ReleaseGame(true);
    m_pkScriptingManager.reset();
    DetachCapabilities();
    if (Globals::ms_pkCurrentContext == this) {
        Globals::ms_pkCurrentContext = nullptr;
        Globals::ms_pkConfiguration = nullptr;
    }
}

// Linux XP2 RVA 0x290bbe0
bool Instance::IsLoading() const { return loading; }

// Linux XP2 RVA 0x290d7f0
void Instance::SetLoadingState(bool value) { loading = value; }

// Linux XP2 RVA 0x290caa0
void Instance::InitializeExistingGame() {
    auto& stream = GetStream();
    if (scripting) {
        GetScripting().StartupGame();
        stream.run(Simulation::Initialization::RestoreStep::startup_scripts);
        GetScripting().LoadGameplayScripts();
        if (!Globals::GetScriptSystem())
            stream.game.effects.Run(Simulation::Initialization::Step::load_gameplay_scripts);
    }
    if (achievements) stream.run(Simulation::Initialization::RestoreStep::startup_achievements);
    if (stream.game.IsInstanced()) stream.run(Simulation::Initialization::RestoreStep::startup_summary);
}

} // namespace GameCore::Context

namespace Simulation::Initialization {

namespace {
constexpr Hash major_key = 0xfd1bbf76, minor_key = 0x4e33fe49, guid_key = 0xf4e540d8;

// XP2 emits the keys in minor, GUID, major order.
void write_metadata(std::ostream& out, const Metadata& data) {
    using MessageStream::Write;
    Write(out, 3u);
    auto scalar = [&](Hash key, Hash value) {
        Write(out, key);
        Write(out, 3u);
        Write(out, 0u);
        Write(out, 0u);
        Write(out, value);
    };
    scalar(minor_key, data.minor);
    Write(out, guid_key);
    Write(out, 5u);
    const Hash size = static_cast<Hash>(data.guid.size() + 1);
    Write(out, 0x21000000u | size);
    Write(out, 1u);
    out.write(data.guid.c_str(), size);
    scalar(major_key, data.major);
}

Metadata read_metadata(std::istream& in) {
    PlotYield::PropertyMap fields;
    MessageStream::ReadProperties(in, fields);
    Metadata data;
    if (auto it = fields.find(major_key); it != fields.end()) data.major = it->second.AsUnsigned();
    if (auto it = fields.find(minor_key); it != fields.end()) data.minor = it->second.AsUnsigned();
    if (auto it = fields.find(guid_key); it != fields.end())
        if (const char* guid = it->second.AsString()) data.guid = guid;
    return data;
}

// Linux Civ6 VA 0x3c3c68f and 0x3c3c3fb
// Platform::StringToGUID. Parse each field separately.
// A bad field clears the entire GUID. The last byte can end after one digit.
using GuidFields = std::array<Hash, 11>;
GuidFields parse_guid(std::string_view text) {
    GuidFields fields{};
    for (std::size_t i = 0; i < fields.size(); ++i) {
        const auto start = text.find_first_not_of(" {-");
        if (start == text.npos) return {};
        text.remove_prefix(start);
        const int width = i == 0 ? 8 : i < 3 ? 4 : 2;
        for (int n = 0; n < width && !text.empty(); ++n) {
            const char digit = text.front();
            Hash value;
            if (digit >= '0' && digit <= '9') value = digit - '0';
            else if (digit >= 'a' && digit <= 'f') value = digit - 'a' + 10;
            else if (digit >= 'A' && digit <= 'F') value = digit - 'A' + 10;
            else return {};
            fields[i] = (fields[i] << 4) | value;
            text.remove_prefix(1);
        }
    }
    return fields;
}

const std::string achievement_marker = "CONTEXT_ACHIEVEMENTS";
} // namespace

}

namespace GameCore::Context {

// Linux XP2 RVA 0x290bde0
Simulation::Initialization::Metadata Instance::MakeMetaData() const {
    return {1, 0, "347AB2C4-678F-4AE1-BCC5-211FB7A53AB2"};
}

// Linux XP2 RVA 0x290bf00
Simulation::Initialization::Id Instance::ReadMetaData(const Simulation::Initialization::Metadata& data) const {
    const auto current = MakeMetaData();
    if (data.major > current.major) return 2;
    const auto guid = Simulation::Initialization::parse_guid(data.guid.c_str());
    return guid == Simulation::Initialization::GuidFields{} || guid == Simulation::Initialization::parse_guid(current.guid) ? 0 : 2;
}

} // namespace GameCore::Context

namespace Simulation::Initialization {

// Linux XP2 RVA 0x2c11de0
std::ostream& ContextTrailers::WriteTutorial(std::ostream& out) const {
    return MessageStream::Write(out, tutorial);
}

// Linux XP2 RVA 0x2c11df0
std::istream& ContextTrailers::ReadTutorial(std::istream& in) {
    return MessageStream::Read(in, tutorial);
}

// Linux XP2 RVA 0x28ec5d0
std::ostream& ContextTrailers::WriteAchievements(std::ostream& out) const {
    using MessageStream::Write;
    const auto vector = [&](const auto& rows) {
        Write(out, Hash(rows.size()));
        for (auto value : rows) Write(out, value);
    };
    MessageStream::WriteString(out, achievement_marker);
    Write(out, Id{17});
    vector(last_civic_boost);
    vector(last_tech_boost);
    vector(civic_boosts);
    vector(tech_boosts);
    vector(formal_war);
    vector(surprise_war);
    vector(emergencies);
    vector(golden_ages);
    vector(golden_age_era);
    Write(out, darwin);
    Write(out, newton);
    vector(dido_continents);
    vector(units_trained);
    vector(cities_conquered);
    vector(carbon_recaptures);
    vector(nobel_bits);
    Write(out, Hash(pillaged_districts.size()));
    for (const auto& [key, count] : pillaged_districts) {
        Write(out, key);
        Write(out, count);
    }
    vector(plague_doctors);
    Write(out, comet_strike);
    Write(out, cities_lost_in_dark_age);
    Write(out, tech_boosts_past_era);
    return MessageStream::WriteString(out, achievement_marker);
}

// Linux XP2 RVA 0x28ec790
std::istream& ContextTrailers::ReadAchievements(std::istream& in) {
    using MessageStream::Read;
    const auto vector = [&](auto& rows) {
        Hash count;
        Read(in, count);
        rows.clear();
        for (; count; --count) Read(in, rows.emplace_back());
    };
    // The native reader consumes the two marker strings without comparing them.
    std::string marker;
    MessageStream::ReadString(in, marker);
    Id version;
    Read(in, version);
    if (version != 17) throw std::runtime_error("expected XP2 achievements version 17");
    vector(last_civic_boost);
    vector(last_tech_boost);
    vector(civic_boosts);
    vector(tech_boosts);
    vector(formal_war);
    vector(surprise_war);
    vector(emergencies);
    vector(golden_ages);
    vector(golden_age_era);
    Read(in, darwin);
    Read(in, newton);
    vector(dido_continents);
    vector(units_trained);
    vector(cities_conquered);
    vector(carbon_recaptures);
    vector(nobel_bits);
    Hash count;
    Read(in, count);
    pillaged_districts.clear();
    for (; count; --count) {
        GameCore::Player::ComponentID key;
        Hash value;
        Read(in, key);
        Read(in, value);
        pillaged_districts.emplace(key, value);
    }
    vector(plague_doctors);
    Read(in, comet_strike);
    Read(in, cities_lost_in_dark_age);
    Read(in, tech_boosts_past_era);
    return MessageStream::ReadString(in, marker);
}

}

namespace GameCore::Context {

// Linux XP2 RVA 0x290bbf0
Simulation::Initialization::Id Instance::Write(std::ostream& out) const {
    Simulation::MessageStream::Write(out, Simulation::Initialization::Id{5});
    Simulation::Initialization::write_metadata(out, MakeMetaData());
    indices.SaveVersion(out);
    out << GetStream();
    trailers.WriteTutorial(out);
    trailers.WriteAchievements(out);
    return 0;
}

// Linux XP2 RVA 0x290bca0
Simulation::Initialization::Id Instance::Read(std::istream& in) {
    SetLoadingState(true);
    Simulation::Initialization::Id version;
    Simulation::MessageStream::Read(in, version);
    Simulation::Initialization::Id result = 2;
    if (version <= 5) {
        const Simulation::Initialization::Metadata metadata = version == 5 ? Simulation::Initialization::read_metadata(in) : Simulation::Initialization::Metadata{};
        result = ReadMetaData(metadata);
        if (!result) {
            if (version >= 4) indices.LoadVersion(in);
            else indices.SetNoVersion();
            if (version <= 1) GetStream().read(Simulation::Initialization::GameRecord::legacy_configuration, in);
            in >> GetStream();
            trailers.ReadTutorial(in);
            if (version >= 3) trailers.ReadAchievements(in);
            InitializeExistingGame();
            indices.InitializePostLoad();
        }
    }
    SetLoadingState(false);
    return result;
}

// Linux XP2 RVA 0x24264d0
const GameCore::Configuration::Game::Instance & Instance::GetConfiguration() {
    return GetStream().game.config;
}

// Linux XP2 RVA 0x263d890
GameCore::Configuration::Game::Instance & Instance::EditConfiguration() {
    return GetStream().game.config;
}

// Linux XP2 RVA 0x27226b0
const GameCore::Game::Instance * Instance::GetGame() const {
    return m_pkGame.get();
}

// Linux XP2 RVA 0x2906890
GameCore::Game::Instance * Instance::GetGame() {
    return m_pkGame.get();
}

// XP2 pending 0x290c000
void Instance::Construct() {
    /* XP2 assembly
    0x290c000: push   rbp
    0x290c001: push   r15
    0x290c003: push   r14
    0x290c005: push   r13
    0x290c007: push   r12
    0x290c009: push   rbx
    0x290c00a: sub    rsp,0x18
    0x290c00e: mov    rbx,rdi
    0x290c011: mov    rax,QWORD PTR [rip+0x11fbee0]        # 3b07ef8 <vtable for GameCore::Context::Instance+0x442a0>
    0x290c018: add    rax,0x10
    0x290c01c: mov    QWORD PTR [rbx],rax
    0x290c01f: mov    BYTE PTR [rbx+0x8],0x0
    0x290c023: lea    rax,[rbx+0x10]
    0x290c027: mov    QWORD PTR [rsp+0x10],rax
    0x290c02c: lea    r15,[rbx+0x50]
    0x290c030: xorps  xmm0,xmm0
    0x290c033: movups XMMWORD PTR [rbx+0x40],xmm0
    0x290c037: movups XMMWORD PTR [rbx+0x30],xmm0
    0x290c03b: movups XMMWORD PTR [rbx+0x20],xmm0
    0x290c03f: movups XMMWORD PTR [rbx+0x10],xmm0
    0x290c043: mov    rdi,r15
    0x290c046: call   1e65d40 <eastl::list<GameCore::Reflection::ReflectionGroup, eastl::allocator>::list()@plt>
    0x290c04b: mov    DWORD PTR [rbx+0x68],0x0
    0x290c052: mov    r12,rbx
    0x290c055: sub    r12,0xffffffffffffff80
    0x290c059: mov    rdi,r12
    0x290c05c: call   1e85ca0 <GameCore::Reflection::ReflectionWriterManager::ReflectionWriterManager()@plt>
    0x290c061: lea    r13,[rbx+0xd40]
    0x290c068: mov    rdi,r13
    0x290c06b: call   1e256b0 <GameCore::Configuration::Game::Instance::Instance()@plt>
    0x290c070: mov    QWORD PTR [rbx+0x19d8],0x0
    0x290c07b: lea    rbp,[rbx+0x19e0]
    0x290c082: mov    rdi,rbp
    0x290c085: call   1ea35b0 <GameCore::Tuner::Manager::Manager()@plt>
    0x290c08a: xorps  xmm0,xmm0
    0x290c08d: movaps XMMWORD PTR [rbx+0x1a20],xmm0
    0x290c094: mov    BYTE PTR [rbx+0x1a30],0x0
    0x290c09b: mov    edi,0x6b8
    0x290c0a0: call   1e72570 <operator new(unsigned long)@plt>
    0x290c0a5: mov    r14,rax
    0x290c0a8: mov    rdi,r14
    0x290c0ab: mov    rsi,rbx
    0x290c0ae: call   1e3a5a0 <GameCore::Context::Achievements::Achievements(GameCore::Context::Instance*)@plt>
    0x290c0b3: mov    rax,QWORD PTR [rsp+0x10]
    0x290c0b8: mov    rbx,QWORD PTR [rax]
    0x290c0bb: mov    QWORD PTR [rax],r14
    0x290c0be: test   rbx,rbx
    0x290c0c1: je     290c0e1
    0x290c0c3: mov    rdi,rbx
    0x290c0c6: call   1e0a310 <GameCore::Context::Achievements::~Achievements()@plt>
    0x290c0cb: mov    rdi,rbx
    0x290c0ce: add    rsp,0x18
    0x290c0d2: pop    rbx
    0x290c0d3: pop    r12
    0x290c0d5: pop    r13
    0x290c0d7: pop    r14
    0x290c0d9: pop    r15
    0x290c0db: pop    rbp
    0x290c0dc: jmp    1e79f60 <operator delete(void*)@plt>
    0x290c0e1: add    rsp,0x18
    0x290c0e5: pop    rbx
    0x290c0e6: pop    r12
    0x290c0e8: pop    r13
    0x290c0ea: pop    r14
    0x290c0ec: pop    r15
    0x290c0ee: pop    rbp
    0x290c0ef: ret
    0x290c0f0: mov    QWORD PTR [rsp+0x8],rax
    0x290c0f5: mov    rdi,r14
    0x290c0f8: call   1e79f60 <operator delete(void*)@plt>
    0x290c0fd: jmp    290c104
    0x290c0ff: mov    QWORD PTR [rsp+0x8],rax
    0x290c104: mov    rdi,rbp
    0x290c107: call   1f9ef50 <GameCore::Tuner::Manager::~Manager()@plt>
    0x290c10c: jmp    290c113
    0x290c10e: mov    QWORD PTR [rsp+0x8],rax
    0x290c113: mov    rdi,r13
    0x290c116: call   1e59420 <GameCore::Configuration::Game::Instance::~Instance()@plt>
    0x290c11b: jmp    290c122
    0x290c11d: mov    QWORD PTR [rsp+0x8],rax
    0x290c122: mov    rdi,r12
    0x290c125: call   1f6a450 <GameCore::Reflection::ReflectionWriterManager::~ReflectionWriterManager()@plt>
    0x290c12a: jmp    290c131
    0x290c12c: mov    QWORD PTR [rsp+0x8],rax
    0x290c131: mov    rdi,r15
    0x290c134: call   1e90560 <eastl::ListBase<GameCore::Reflection::ReflectionGroup, eastl::allocator>::~ListBase()@plt>
    0x290c139: mov    rbp,QWORD PTR [rbx+0x40]
    0x290c13d: mov    QWORD PTR [rbx+0x40],0x0
    0x290c145: test   rbp,rbp
    0x290c148: je     290c15a
    0x290c14a: mov    rdi,rbp
    0x290c14d: call   1e02490 <GameCore::Tag::Repository::~Repository()@plt>
    0x290c152: mov    rdi,rbp
    0x290c155: call   1e79f60 <operator delete(void*)@plt>
    0x290c15a: mov    rbp,QWORD PTR [rbx+0x38]
    0x290c15e: mov    QWORD PTR [rbx+0x38],0x0
    0x290c166: test   rbp,rbp
    0x290c169: je     290c17b
    0x290c16b: mov    rdi,rbp
    0x290c16e: call   1fb8a10 <GameCore::Game::Capabilities::Manager::~Manager()@plt>
    0x290c173: mov    rdi,rbp
    0x290c176: call   1e79f60 <operator delete(void*)@plt>
    0x290c17b: mov    rbp,QWORD PTR [rbx+0x30]
    0x290c17f: mov    QWORD PTR [rbx+0x30],0x0
    0x290c187: test   rbp,rbp
    0x290c18a: je     290c19c
    0x290c18c: mov    rdi,rbp
    0x290c18f: call   1e86290 <GameCore::Definition::Repository::~Repository()@plt>
    0x290c194: mov    rdi,rbp
    0x290c197: call   1e79f60 <operator delete(void*)@plt>
    0x290c19c: mov    rdi,QWORD PTR [rbx+0x20]
    0x290c1a0: mov    QWORD PTR [rbx+0x20],0x0
    0x290c1a8: test   rdi,rdi
    0x290c1ab: je     290c1b2
    0x290c1ad: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x290c1b2: mov    rdi,QWORD PTR [rbx+0x18]
    0x290c1b6: mov    QWORD PTR [rbx+0x18],0x0
    0x290c1be: test   rdi,rdi
    0x290c1c1: je     290c1c8
    0x290c1c3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x290c1c8: mov    rax,QWORD PTR [rsp+0x10]
    0x290c1cd: mov    rbx,QWORD PTR [rax]
    0x290c1d0: mov    QWORD PTR [rax],0x0
    0x290c1d7: test   rbx,rbx
    0x290c1da: je     290c1ec
    0x290c1dc: mov    rdi,rbx
    0x290c1df: call   1e0a310 <GameCore::Context::Achievements::~Achievements()@plt>
    0x290c1e4: mov    rdi,rbx
    0x290c1e7: call   1e79f60 <operator delete(void*)@plt>
    0x290c1ec: mov    rdi,QWORD PTR [rsp+0x8]
    0x290c1f1: call   1f76d40 <_Unwind_Resume@plt>
    0x290c1f6: mov    QWORD PTR [rsp+0x8],rax
    0x290c1fb: jmp    290c139
    */
    ::xp2::unimplemented(0x290c000);
}

// XP2 pending 0x290c200
// XP2 pending 0x290c310
void Instance::Destruct() {
    /* XP2 assembly
    0x290c200: push   r14
    0x290c202: push   rbx
    0x290c203: push   rax
    0x290c204: mov    rbx,rdi
    0x290c207: mov    rax,QWORD PTR [rip+0x11fbcea]        # 3b07ef8 <vtable for GameCore::Context::Instance+0x442a0>
    0x290c20e: add    rax,0x10
    0x290c212: mov    QWORD PTR [rbx],rax
    0x290c215: lea    rdi,[rbx+0x19e0]
    0x290c21c: call   1f9ef50 <GameCore::Tuner::Manager::~Manager()@plt>
    0x290c221: lea    rdi,[rbx+0xd40]
    0x290c228: call   1e59420 <GameCore::Configuration::Game::Instance::~Instance()@plt>
    0x290c22d: mov    rdi,rbx
    0x290c230: sub    rdi,0xffffffffffffff80
    0x290c234: call   1f6a450 <GameCore::Reflection::ReflectionWriterManager::~ReflectionWriterManager()@plt>
    0x290c239: lea    rdi,[rbx+0x50]
    0x290c23d: call   1e90560 <eastl::ListBase<GameCore::Reflection::ReflectionGroup, eastl::allocator>::~ListBase()@plt>
    0x290c242: mov    r14,QWORD PTR [rbx+0x40]
    0x290c246: mov    QWORD PTR [rbx+0x40],0x0
    0x290c24e: test   r14,r14
    0x290c251: je     290c263
    0x290c253: mov    rdi,r14
    0x290c256: call   1e02490 <GameCore::Tag::Repository::~Repository()@plt>
    0x290c25b: mov    rdi,r14
    0x290c25e: call   1e79f60 <operator delete(void*)@plt>
    0x290c263: mov    r14,QWORD PTR [rbx+0x38]
    0x290c267: mov    QWORD PTR [rbx+0x38],0x0
    0x290c26f: test   r14,r14
    0x290c272: je     290c284
    0x290c274: mov    rdi,r14
    0x290c277: call   1fb8a10 <GameCore::Game::Capabilities::Manager::~Manager()@plt>
    0x290c27c: mov    rdi,r14
    0x290c27f: call   1e79f60 <operator delete(void*)@plt>
    0x290c284: mov    r14,QWORD PTR [rbx+0x30]
    0x290c288: mov    QWORD PTR [rbx+0x30],0x0
    0x290c290: test   r14,r14
    0x290c293: je     290c2a5
    0x290c295: mov    rdi,r14
    0x290c298: call   1e86290 <GameCore::Definition::Repository::~Repository()@plt>
    0x290c29d: mov    rdi,r14
    0x290c2a0: call   1e79f60 <operator delete(void*)@plt>
    0x290c2a5: mov    rdi,QWORD PTR [rbx+0x20]
    0x290c2a9: mov    QWORD PTR [rbx+0x20],0x0
    0x290c2b1: test   rdi,rdi
    0x290c2b4: je     290c2bb
    0x290c2b6: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x290c2bb: mov    rdi,QWORD PTR [rbx+0x18]
    0x290c2bf: mov    QWORD PTR [rbx+0x18],0x0
    0x290c2c7: test   rdi,rdi
    0x290c2ca: je     290c2d1
    0x290c2cc: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x290c2d1: mov    r14,QWORD PTR [rbx+0x10]
    0x290c2d5: mov    QWORD PTR [rbx+0x10],0x0
    0x290c2dd: test   r14,r14
    0x290c2e0: je     290c2f9
    0x290c2e2: mov    rdi,r14
    0x290c2e5: call   1e0a310 <GameCore::Context::Achievements::~Achievements()@plt>
    0x290c2ea: mov    rdi,r14
    0x290c2ed: add    rsp,0x8
    0x290c2f1: pop    rbx
    0x290c2f2: pop    r14
    0x290c2f4: jmp    1e79f60 <operator delete(void*)@plt>
    0x290c2f9: add    rsp,0x8
    0x290c2fd: pop    rbx
    0x290c2fe: pop    r14
    0x290c300: ret
    */
    /* XP2 assembly
    0x290c310: ud2
    */
    ::xp2::unimplemented(0x290c200);
}

// Linux XP2 RVA 0x290c320
bool Instance::Initialize(Connection configuration, Connection gameplay) {
    /* XP2 assembly
    0x290c320: push   r15
    0x290c322: push   r14
    0x290c324: push   rbx
    0x290c325: mov    rbx,rdi
    0x290c328: cmp    BYTE PTR [rbx+0x8],0x0
    0x290c32c: jne    290c439
    0x290c332: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x290c337: test   rax,rax
    0x290c33a: je     290c35a
    0x290c33c: mov    r9,QWORD PTR [rax]
    0x290c33f: lea    rdx,[rip+0x622d9a]        # 2f2f0e0 <typeinfo name for GameCore::Context::Instance+0x20>
    0x290c346: mov    esi,0x2a318542
    0x290c34b: mov    ecx,0x5
    0x290c350: xor    r8d,r8d
    0x290c353: mov    rdi,rax
    0x290c356: call   QWORD PTR [r9+0x40]
    0x290c35a: mov    rax,QWORD PTR [rip+0x11fa327]        # 3b06688 <GameCore::Context::Globals::ms_pkCurrentContext-0xfeb18>
    0x290c361: mov    QWORD PTR [rax],rbx
    0x290c364: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x290c369: mov    rcx,QWORD PTR [rax]
    0x290c36c: mov    rdi,rax
    0x290c36f: call   QWORD PTR [rcx+0x140]
    0x290c375: mov    r14,rax
    0x290c378: mov    edi,0x10
    0x290c37d: call   1e72570 <operator new(unsigned long)@plt>
    0x290c382: mov    r15,rax
    0x290c385: lea    rsi,[rip+0x676c29]        # 2f82fb5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x6b5>
    0x290c38c: mov    rdi,r15
    0x290c38f: call   1ed2910 <GameCore::DatabaseLogger::DatabaseLogger(char const*)@plt>
    0x290c394: mov    esi,0x41
    0x290c399: mov    rdi,r14
    0x290c39c: mov    rdx,r15
    0x290c39f: call   1fb6330 <Database::CreateConnection(char const*, int, Database::IDatabaseLogger*)@plt>
    0x290c3a4: mov    rdi,QWORD PTR [rbx+0x18]
    0x290c3a8: mov    QWORD PTR [rbx+0x18],rax
    0x290c3ac: test   rdi,rdi
    0x290c3af: je     290c3b6
    0x290c3b1: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x290c3b6: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x290c3bb: mov    rcx,QWORD PTR [rax]
    0x290c3be: mov    rdi,rax
    0x290c3c1: call   QWORD PTR [rcx+0x138]
    0x290c3c7: mov    r14,rax
    0x290c3ca: mov    edi,0x10
    0x290c3cf: call   1e72570 <operator new(unsigned long)@plt>
    0x290c3d4: mov    r15,rax
    0x290c3d7: lea    rsi,[rip+0x622d36]        # 2f2f114 <typeinfo name for GameCore::Context::Instance+0x54>
    0x290c3de: mov    rdi,r15
    0x290c3e1: call   1ed2910 <GameCore::DatabaseLogger::DatabaseLogger(char const*)@plt>
    0x290c3e6: mov    esi,0x41
    0x290c3eb: mov    rdi,r14
    0x290c3ee: mov    rdx,r15
    0x290c3f1: call   1fb6330 <Database::CreateConnection(char const*, int, Database::IDatabaseLogger*)@plt>
    0x290c3f6: mov    rdi,QWORD PTR [rbx+0x20]
    0x290c3fa: mov    QWORD PTR [rbx+0x20],rax
    0x290c3fe: test   rdi,rdi
    0x290c401: je     290c408
    0x290c403: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x290c408: mov    rdi,rbx
    0x290c40b: call   1f000b0 <GameCore::Context::Instance::EditConfiguration()@plt>
    0x290c410: mov    rcx,QWORD PTR [rip+0x11fadf9]        # 3b07210 <GameCore::Context::Globals::ms_pkConfiguration-0xfdfc0>
    0x290c417: mov    QWORD PTR [rcx],rax
    0x290c41a: mov    rax,QWORD PTR [rbx]
    0x290c41d: mov    rdi,rbx
    0x290c420: call   QWORD PTR [rax+0xb0]
    0x290c426: mov    QWORD PTR [rbx+0x1a18],rax
    0x290c42d: mov    rdi,rax
    0x290c430: call   1e79570 <GameCore::Scripting::Manager::Initialize()@plt>
    0x290c435: mov    BYTE PTR [rbx+0x8],0x1
    0x290c439: mov    al,0x1
    0x290c43b: pop    rbx
    0x290c43c: pop    r14
    0x290c43e: pop    r15
    0x290c440: ret
    0x290c441: jmp    290c443
    0x290c443: mov    rbx,rax
    0x290c446: mov    rdi,r15
    0x290c449: call   1e79f60 <operator delete(void*)@plt>
    0x290c44e: mov    rdi,rbx
    0x290c451: call   1f76d40 <_Unwind_Resume@plt>
    */
    if (!m_Initialized) {
        if (auto* logging = Globals::GetLogging())
            logging->SetLogFileName(0x2a318542, L"GameCore.log", 5, nullptr);
        Globals::ms_pkCurrentContext = this;
        m_pConfigurationDatabase = std::move(configuration);
        m_pGameplayDatabase = std::move(gameplay);
        Globals::ms_pkConfiguration = &EditConfiguration();
        if (scripting) GetScripting().Initialize();
        m_Initialized = true;
    }
    return true;
}

// Linux XP2 RVA 0x290c460
void Instance::Uninitialize() {
    /* XP2 assembly
    0x290c460: push   r14
    0x290c462: push   rbx
    0x290c463: push   rax
    0x290c464: mov    rbx,rdi
    0x290c467: cmp    BYTE PTR [rbx+0x8],0x0
    0x290c46b: je     290c5c1
    0x290c471: mov    BYTE PTR [rbx+0x8],0x0
    0x290c475: mov    rdi,QWORD PTR [rbx+0x1a28]
    0x290c47c: test   rdi,rdi
    0x290c47f: je     290c487
    0x290c481: mov    rax,QWORD PTR [rdi]
    0x290c484: call   QWORD PTR [rax+0x8]
    0x290c487: mov    QWORD PTR [rbx+0x1a28],0x0
    0x290c492: mov    rdi,rbx
    0x290c495: call   1f05240 <GameCore::Context::Instance::GetTuner()@plt>
    0x290c49a: mov    rdi,rax
    0x290c49d: call   1f42d50 <GameCore::Tuner::Manager::Uninitialize()@plt>
    0x290c4a2: mov    rdi,QWORD PTR [rbx+0x1a20]
    0x290c4a9: test   rdi,rdi
    0x290c4ac: je     290c4cf
    0x290c4ae: call   1f164d0 <GameCore::WorldBuilder::Manager::Uninitialize()@plt>
    0x290c4b3: mov    r14,QWORD PTR [rbx+0x1a20]
    0x290c4ba: test   r14,r14
    0x290c4bd: je     290c4cf
    0x290c4bf: mov    rdi,r14
    0x290c4c2: call   1f4cd60 <GameCore::WorldBuilder::Manager::~Manager()@plt>
    0x290c4c7: mov    rdi,r14
    0x290c4ca: call   1e79f60 <operator delete(void*)@plt>
    0x290c4cf: mov    QWORD PTR [rbx+0x1a20],0x0
    0x290c4da: mov    r14,QWORD PTR [rbx+0x19d8]
    0x290c4e1: test   r14,r14
    0x290c4e4: je     290c4f6
    0x290c4e6: mov    rdi,r14
    0x290c4e9: call   1e25df0 <GameCore::Tutorial::Instance::~Instance()@plt>
    0x290c4ee: mov    rdi,r14
    0x290c4f1: call   1e79f60 <operator delete(void*)@plt>
    0x290c4f6: mov    QWORD PTR [rbx+0x19d8],0x0
    0x290c501: xor    edi,edi
    0x290c503: call   1e21c50 <GameCore::Rules::Manager::Set(GameCore::Rules::Manager*)@plt>
    0x290c508: mov    rdi,QWORD PTR [rbx+0x28]
    0x290c50c: test   rdi,rdi
    0x290c50f: je     290c53a
    0x290c511: call   1e80250 <GameCore::Game::Instance::IsInitialized() const@plt>
    0x290c516: test   al,al
    0x290c518: je     290c523
    0x290c51a: mov    rdi,QWORD PTR [rbx+0x28]
    0x290c51e: call   1f87810 <GameCore::Game::Instance::Uninitialize()@plt>
    0x290c523: mov    rdi,QWORD PTR [rbx+0x28]
    0x290c527: test   rdi,rdi
    0x290c52a: je     290c532
    0x290c52c: mov    rax,QWORD PTR [rdi]
    0x290c52f: call   QWORD PTR [rax+0x8]
    0x290c532: mov    QWORD PTR [rbx+0x28],0x0
    0x290c53a: mov    rax,QWORD PTR [rip+0x12029d7]        # 3b0ef18 <GameCore::Context::Globals::ms_pkCurrentGame-0xf6290>
    0x290c541: mov    QWORD PTR [rax],0x0
    0x290c548: mov    rax,QWORD PTR [rip+0x1214a79]        # 3b20fc8 <GameCore::Context::Globals::ms_pkParameters-0xe41e8>
    0x290c54f: mov    QWORD PTR [rax],0x0
    0x290c556: mov    r14,QWORD PTR [rbx+0x1a18]
    0x290c55d: test   r14,r14
    0x290c560: je     290c572
    0x290c562: mov    rdi,r14
    0x290c565: call   1efb100 <GameCore::Scripting::Manager::~Manager()@plt>
    0x290c56a: mov    rdi,r14
    0x290c56d: call   1e79f60 <operator delete(void*)@plt>
    0x290c572: mov    QWORD PTR [rbx+0x1a18],0x0
    0x290c57d: mov    rdi,QWORD PTR [rbx+0x20]
    0x290c581: mov    QWORD PTR [rbx+0x20],0x0
    0x290c589: test   rdi,rdi
    0x290c58c: je     290c593
    0x290c58e: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x290c593: mov    rdi,QWORD PTR [rbx+0x18]
    0x290c597: mov    QWORD PTR [rbx+0x18],0x0
    0x290c59f: test   rdi,rdi
    0x290c5a2: je     290c5a9
    0x290c5a4: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x290c5a9: call   1e39e90 <GameCore::Context::Instance::UnRegisterAutoArchiveTypes()@plt>
    0x290c5ae: call   1f09300 <FAutoArchive_ShutdownClassNameMap()@plt>
    0x290c5b3: xor    edi,edi
    0x290c5b5: add    rsp,0x8
    0x290c5b9: pop    rbx
    0x290c5ba: pop    r14
    0x290c5bc: jmp    1eddc90 <GameCore::Context::Globals::SetEngineUtility(GameCore::Interfaces::IEngineUtility1*)@plt>
    0x290c5c1: add    rsp,0x8
    0x290c5c5: pop    rbx
    0x290c5c6: pop    r14
    0x290c5c8: ret
    */
    if (!m_Initialized) return;
    m_Initialized = false;
    ReleaseGame(true);
    m_pkScriptingManager.reset();
    m_pGameplayDatabase.reset();
    m_pConfigurationDatabase.reset();
}

// XP2 pending 0x290c5d0
void Instance::UnRegisterAutoArchiveTypes() {
    /* XP2 assembly
    0x290c5d0: push   r15
    0x290c5d2: push   r14
    0x290c5d4: push   r12
    0x290c5d6: push   rbx
    0x290c5d7: sub    rsp,0x148
    0x290c5de: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x290c5e3: mov    r14,rax
    0x290c5e6: test   r14,r14
    0x290c5e9: je     290c875
    0x290c5ef: mov    rax,QWORD PTR [r14]
    0x290c5f2: mov    rdi,r14
    0x290c5f5: call   QWORD PTR [rax+0x110]
    0x290c5fb: mov    rbx,rax
    0x290c5fe: mov    rax,QWORD PTR [rbx]
    0x290c601: mov    r12,QWORD PTR [rax+0x8]
    0x290c605: lea    rsi,[rip+0x66476b]        # 2f70d77 <typeinfo name for FAutoVariable<bool, GameCore::Unit::CInstance>+0x47>
    0x290c60c: lea    r15,[rsp+0x128]
    0x290c614: mov    rdi,r15
    0x290c617: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x290c61c: mov    rdi,rbx
    0x290c61f: mov    rsi,r15
    0x290c622: call   r12
    0x290c625: lea    rdi,[rsp+0x128]
    0x290c62d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x290c632: mov    rax,QWORD PTR [r14]
    0x290c635: mov    rdi,r14
    0x290c638: call   QWORD PTR [rax+0x110]
    0x290c63e: mov    rbx,rax
    0x290c641: mov    rax,QWORD PTR [rbx]
    0x290c644: mov    r12,QWORD PTR [rax+0x8]
    0x290c648: lea    rsi,[rip+0x5f81e1]        # 2f04830 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x2f0>
    0x290c64f: lea    r15,[rsp+0x108]
    0x290c657: mov    rdi,r15
    0x290c65a: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x290c65f: mov    rdi,rbx
    0x290c662: mov    rsi,r15
    0x290c665: call   r12
    0x290c668: lea    rdi,[rsp+0x108]
    0x290c670: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x290c675: mov    rax,QWORD PTR [r14]
    0x290c678: mov    rdi,r14
    0x290c67b: call   QWORD PTR [rax+0x110]
    0x290c681: mov    rbx,rax
    0x290c684: mov    rax,QWORD PTR [rbx]
    0x290c687: mov    r12,QWORD PTR [rax+0x8]
    0x290c68b: lea    rsi,[rip+0x622af6]        # 2f2f188 <typeinfo name for GameCore::Context::Instance+0xc8>
    0x290c692: lea    r15,[rsp+0xe8]
    0x290c69a: mov    rdi,r15
    0x290c69d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x290c6a2: mov    rdi,rbx
    0x290c6a5: mov    rsi,r15
    0x290c6a8: call   r12
    0x290c6ab: lea    rdi,[rsp+0xe8]
    0x290c6b3: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x290c6b8: mov    rax,QWORD PTR [r14]
    0x290c6bb: mov    rdi,r14
    0x290c6be: call   QWORD PTR [rax+0x110]
    0x290c6c4: mov    rbx,rax
    0x290c6c7: mov    rax,QWORD PTR [rbx]
    0x290c6ca: mov    r12,QWORD PTR [rax+0x8]
    0x290c6ce: lea    rsi,[rip+0x622ac2]        # 2f2f197 <typeinfo name for GameCore::Context::Instance+0xd7>
    0x290c6d5: lea    r15,[rsp+0xc8]
    0x290c6dd: mov    rdi,r15
    0x290c6e0: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x290c6e5: mov    rdi,rbx
    0x290c6e8: mov    rsi,r15
    0x290c6eb: call   r12
    0x290c6ee: lea    rdi,[rsp+0xc8]
    0x290c6f6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x290c6fb: mov    rax,QWORD PTR [r14]
    0x290c6fe: mov    rdi,r14
    0x290c701: call   QWORD PTR [rax+0x110]
    0x290c707: mov    rbx,rax
    0x290c70a: mov    rax,QWORD PTR [rbx]
    0x290c70d: mov    r12,QWORD PTR [rax+0x8]
    0x290c711: lea    rsi,[rip+0x4f2593]        # 2dfecab <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>+0x6b>
    0x290c718: lea    r15,[rsp+0xa8]
    0x290c720: mov    rdi,r15
    0x290c723: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x290c728: mov    rdi,rbx
    0x290c72b: mov    rsi,r15
    0x290c72e: call   r12
    0x290c731: lea    rdi,[rsp+0xa8]
    0x290c739: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x290c73e: mov    rax,QWORD PTR [r14]
    0x290c741: mov    rdi,r14
    0x290c744: call   QWORD PTR [rax+0x110]
    0x290c74a: mov    rbx,rax
    0x290c74d: mov    rax,QWORD PTR [rbx]
    0x290c750: mov    r12,QWORD PTR [rax+0x8]
    0x290c754: lea    rsi,[rip+0x622a48]        # 2f2f1a3 <typeinfo name for GameCore::Context::Instance+0xe3>
    0x290c75b: lea    r15,[rsp+0x88]
    0x290c763: mov    rdi,r15
    0x290c766: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x290c76b: mov    rdi,rbx
    0x290c76e: mov    rsi,r15
    0x290c771: call   r12
    0x290c774: lea    rdi,[rsp+0x88]
    0x290c77c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x290c781: mov    rax,QWORD PTR [r14]
    0x290c784: mov    rdi,r14
    0x290c787: call   QWORD PTR [rax+0x110]
    0x290c78d: mov    rbx,rax
    0x290c790: mov    rax,QWORD PTR [rbx]
    0x290c793: mov    r12,QWORD PTR [rax+0x8]
    0x290c797: lea    rsi,[rip+0x4f0082]        # 2dfc820 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x50>
    0x290c79e: lea    r15,[rsp+0x68]
    0x290c7a3: mov    rdi,r15
    0x290c7a6: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x290c7ab: mov    rdi,rbx
    0x290c7ae: mov    rsi,r15
    0x290c7b1: call   r12
    0x290c7b4: lea    rdi,[rsp+0x68]
    0x290c7b9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x290c7be: mov    rax,QWORD PTR [r14]
    0x290c7c1: mov    rdi,r14
    0x290c7c4: call   QWORD PTR [rax+0x110]
    0x290c7ca: mov    rbx,rax
    0x290c7cd: mov    rax,QWORD PTR [rbx]
    0x290c7d0: mov    r12,QWORD PTR [rax+0x8]
    0x290c7d4: lea    rsi,[rip+0x5f75b0]        # 2f03d8b <typeinfo name for GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks+0x3b>
    0x290c7db: lea    r15,[rsp+0x48]
    0x290c7e0: mov    rdi,r15
    0x290c7e3: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x290c7e8: mov    rdi,rbx
    0x290c7eb: mov    rsi,r15
    0x290c7ee: call   r12
    0x290c7f1: lea    rdi,[rsp+0x48]
    0x290c7f6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x290c7fb: mov    rax,QWORD PTR [r14]
    0x290c7fe: mov    rdi,r14
    0x290c801: call   QWORD PTR [rax+0x110]
    0x290c807: mov    rbx,rax
    0x290c80a: mov    rax,QWORD PTR [rbx]
    0x290c80d: mov    r12,QWORD PTR [rax+0x8]
    0x290c811: lea    rsi,[rip+0x51fff9]        # 2e2c811 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x3b1>
    0x290c818: lea    r15,[rsp+0x28]
    0x290c81d: mov    rdi,r15
    0x290c820: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x290c825: mov    rdi,rbx
    0x290c828: mov    rsi,r15
    0x290c82b: call   r12
    0x290c82e: lea    rdi,[rsp+0x28]
    0x290c833: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x290c838: mov    rax,QWORD PTR [r14]
    0x290c83b: mov    rdi,r14
    0x290c83e: call   QWORD PTR [rax+0x110]
    0x290c844: mov    rbx,rax
    0x290c847: mov    rax,QWORD PTR [rbx]
    0x290c84a: mov    r15,QWORD PTR [rax+0x8]
    0x290c84e: lea    rsi,[rip+0x5899da]        # 2e9622f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xaff>
    0x290c855: lea    r14,[rsp+0x8]
    0x290c85a: mov    rdi,r14
    0x290c85d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x290c862: mov    rdi,rbx
    0x290c865: mov    rsi,r14
    0x290c868: call   r15
    0x290c86b: lea    rdi,[rsp+0x8]
    0x290c870: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x290c875: add    rsp,0x148
    0x290c87c: pop    rbx
    0x290c87d: pop    r12
    0x290c87f: pop    r14
    0x290c881: pop    r15
    0x290c883: ret
    0x290c884: mov    rbx,rax
    0x290c887: lea    rdi,[rsp+0x8]
    0x290c88c: jmp    290c8f8
    0x290c88e: mov    rbx,rax
    0x290c891: lea    rdi,[rsp+0x28]
    0x290c896: jmp    290c8f8
    0x290c898: mov    rbx,rax
    0x290c89b: lea    rdi,[rsp+0x48]
    0x290c8a0: jmp    290c8f8
    0x290c8a2: mov    rbx,rax
    0x290c8a5: lea    rdi,[rsp+0x68]
    0x290c8aa: jmp    290c8f8
    0x290c8ac: mov    rbx,rax
    0x290c8af: lea    rdi,[rsp+0x88]
    0x290c8b7: jmp    290c8f8
    0x290c8b9: mov    rbx,rax
    0x290c8bc: lea    rdi,[rsp+0xa8]
    0x290c8c4: jmp    290c8f8
    0x290c8c6: mov    rbx,rax
    0x290c8c9: lea    rdi,[rsp+0xc8]
    0x290c8d1: jmp    290c8f8
    0x290c8d3: mov    rbx,rax
    0x290c8d6: lea    rdi,[rsp+0xe8]
    0x290c8de: jmp    290c8f8
    0x290c8e0: mov    rbx,rax
    0x290c8e3: lea    rdi,[rsp+0x108]
    0x290c8eb: jmp    290c8f8
    0x290c8ed: mov    rbx,rax
    0x290c8f0: lea    rdi,[rsp+0x128]
    0x290c8f8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x290c8fd: mov    rdi,rbx
    0x290c900: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x290c5d0);
}

// Linux XP2 RVA 0x290c910
bool Instance::IsInitialized() const {
    return m_Initialized;
}

// Linux XP2 RVA 0x290c920
Database::IDatabaseConnection1 * Instance::GetConfigurationDatabase() {
    return m_pConfigurationDatabase.get();
}

// Linux XP2 RVA 0x290c930
Database::IDatabaseConnection1 * Instance::GetGameplayDatabase() {
    return m_pGameplayDatabase.get();
}

// XP2 pending 0x290c940
bool Instance::InitializeDatabase(Database::IDatabaseConnection1 * db) const {
    /* XP2 assembly
    0x290c940: push   rbx
    0x290c941: sub    rsp,0x20
    0x290c945: mov    rbx,rsp
    0x290c948: mov    rdi,rbx
    0x290c94b: call   1f49fd0 <GameEffects::DatabaseWriter::DatabaseWriter(Database::IDatabaseConnection1*)@plt>
    0x290c950: mov    rdi,rbx
    0x290c953: call   1e4ba40 <GameEffects::DatabaseWriter::Write()@plt>
    0x290c958: mov    rdi,rsp
    0x290c95b: call   1f3d4e0 <GameEffects::DatabaseWriter::~DatabaseWriter()@plt>
    0x290c960: mov    al,0x1
    0x290c962: add    rsp,0x20
    0x290c966: pop    rbx
    0x290c967: ret
    0x290c968: mov    rbx,rax
    0x290c96b: mov    rdi,rsp
    0x290c96e: call   1f3d4e0 <GameEffects::DatabaseWriter::~DatabaseWriter()@plt>
    0x290c973: mov    rdi,rbx
    0x290c976: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x290c940);
}

// XP2 pending 0x290c980
bool Instance::ValidateDatabase(Database::IDatabaseConnection1 * db) const {
    /* XP2 assembly
    0x290c980: push   rax
    0x290c981: mov    rdi,rsp
    0x290c984: call   1e0eda0 <GameplayDatabase_t::GameplayDatabase_t(Database::IDatabaseConnection1*)@plt>
    0x290c989: mov    rdi,QWORD PTR [rsp]
    0x290c98d: call   290c9a0 <bool Testing::RunTests<GameplayDatabase_t>(GameplayDatabase_t, bool)>
    0x290c992: pop    rcx
    0x290c993: ret
    */
    ::xp2::unimplemented(0x290c980);
}

// Linux XP2 RVA 0x290c9b0
const GameCore::Definition::Repository * Instance::GetDefinitions() const {
    return m_pkDefinitions.get();
}

// Linux XP2 RVA 0x290c9c0
const GameCore::Game::Capabilities::Manager * Instance::GetCapabilities() const {
    return m_pkCapabilities.get();
}

// Linux XP2 RVA 0x290c9d0
GameCore::Game::Capabilities::Manager * Instance::EditCapabilities() {
    return m_pkCapabilities.get();
}

// Linux XP2 RVA 0x290c9e0
const GameCore::Tag::Repository * Instance::GetTags() const {
    return m_pkTags.get();
}

// Linux XP2 RVA 0x290c9f0
void Instance::SetConfiguration(const ::Data::TypedVariantMap & kSourceConfig) {
    auto& config = EditConfiguration();
    config = kSourceConfig;
    for (unsigned i = 0; i < 64; ++i) (void)config.GetPlayerConfiguration(i);
}

// Linux XP2 RVA 0x290ca30
bool Instance::InitializeNewGame(const ::Data::TypedVariantMap * pkSourceConfig, GameCore::Interfaces::IErrorResults1 * pkResults) {
    /* XP2 assembly
    0x290ca30: push   rbp
    0x290ca31: push   r14
    0x290ca33: push   rbx
    0x290ca34: mov    r14,rdx
    0x290ca37: mov    rbx,rdi
    0x290ca3a: test   rsi,rsi
    0x290ca3d: je     290ca47
    0x290ca3f: mov    rdi,rbx
    0x290ca42: call   1f3b1a0 <GameCore::Context::Instance::SetConfiguration(Data::TypedVariantMap const&)@plt>
    0x290ca47: mov    rdi,QWORD PTR [rbx+0x1a18]
    0x290ca4e: test   rdi,rdi
    0x290ca51: je     290ca58
    0x290ca53: call   1f2ac40 <GameCore::Scripting::Manager::StartupGame()@plt>
    0x290ca58: mov    rdi,QWORD PTR [rbx+0x28]
    0x290ca5c: lea    rsi,[rbx+0xd40]
    0x290ca63: mov    rdx,r14
    0x290ca66: call   1e1cf70 <GameCore::Game::Initializer::InitializeNewGame(GameCore::Game::Instance*, GameCore::Configuration::Game::Instance&, GameCore::Interfaces::IErrorResults1*)@plt>
    0x290ca6b: mov    ebp,eax
    0x290ca6d: test   bpl,bpl
    0x290ca70: je     290ca91
    0x290ca72: mov    rdi,QWORD PTR [rbx+0x10]
    0x290ca76: test   rdi,rdi
    0x290ca79: je     290ca80
    0x290ca7b: call   1e468a0 <GameCore::Context::Achievements::StartupGame()@plt>
    0x290ca80: mov    rdi,QWORD PTR [rbx+0x1a20]
    0x290ca87: test   rdi,rdi
    0x290ca8a: je     290ca91
    0x290ca8c: call   1f2b0a0 <GameCore::WorldBuilder::Manager::StartupGame()@plt>
    0x290ca91: mov    eax,ebp
    0x290ca93: pop    rbx
    0x290ca94: pop    r14
    0x290ca96: pop    rbp
    0x290ca97: ret
    */
    (void)pkResults; // The initializer reports errors through the host.
    if (!m_pkGame) return false;
    if (pkSourceConfig) SetConfiguration(*pkSourceConfig);
    auto& stream = GetStream();
    using Simulation::Initialization::RestoreStep;
    if (scripting) {
        GetScripting().StartupGame();
        if (stream.run) stream.run(RestoreStep::startup_scripts);
    }
    if (!stream.game.InitializeNewGame()) return false;
    if (achievements && stream.run) stream.run(RestoreStep::startup_achievements);
    return true;
}

// XP2 pending 0x290cd10
GameCore::WorldBuilder::Manager & Instance::GetWorldBuilder() {
    /* XP2 assembly
    0x290cd10: push   rbx
    0x290cd11: mov    rbx,rdi
    0x290cd14: cmp    QWORD PTR [rbx+0x1a20],0x0
    0x290cd1c: jne    290cd31
    0x290cd1e: mov    rax,QWORD PTR [rbx]
    0x290cd21: mov    rdi,rbx
    0x290cd24: call   QWORD PTR [rax+0xb8]
    0x290cd2a: mov    QWORD PTR [rbx+0x1a20],rax
    0x290cd31: mov    rax,QWORD PTR [rbx+0x1a20]
    0x290cd38: pop    rbx
    0x290cd39: ret
    */
    ::xp2::unimplemented(0x290cd10);
}

// XP2 pending 0x290cd40
bool Instance::RestoreVisualState() {
    /* XP2 assembly
    0x290cd40: mov    rdi,QWORD PTR [rdi+0x28]
    0x290cd44: test   rdi,rdi
    0x290cd47: je     290cd4e
    0x290cd49: jmp    1f1b490 <GameCore::Game::Instance::RestoreVisualState()@plt>
    0x290cd4e: xor    eax,eax
    0x290cd50: ret
    */
    ::xp2::unimplemented(0x290cd40);
}

// XP2 pending 0x290cd60
bool Instance::InitializeVisualState() {
    /* XP2 assembly
    0x290cd60: mov    rdi,QWORD PTR [rdi+0x28]
    0x290cd64: test   rdi,rdi
    0x290cd67: je     290cd6e
    0x290cd69: jmp    1eaab00 <GameCore::Game::Instance::InitializeVisualState()@plt>
    0x290cd6e: xor    eax,eax
    0x290cd70: ret
    */
    ::xp2::unimplemented(0x290cd60);
}

} // namespace GameCore::Context

namespace Simulation::Initialization {

namespace {
using Query = std::unique_ptr<Database::IDatabaseQuery1>;

Capabilities::Rules ReadCapabilities(Database::IDatabaseConnection1& db) {
    Query count(db.Query("SELECT Count(*) FROM GameCapabilities", -1));
    Query rows(db.Query("SELECT T.Hash FROM GameCapabilities GC INNER JOIN Types T on GC.GameCapability = T.Type", -1));
    Capabilities::Rules rules;
    rules.rows_available = bool(rows);
    if (count && rows && count->Step()) {
        rules.count = count->GetInt(0);
        while (rows->Step()) rules.hashes.push_back(static_cast<Hash>(rows->GetInt(0)));
    } else {
        rules.count.reset();
    }
    return rules;
}

GameCore::Tag::Repository ReadTags(Database::IDatabaseConnection1& db) {
    std::vector<GameCore::Tag::Repository::TypeRow> types;
    std::vector<std::string> vocabularies;
    std::vector<GameCore::Tag::Repository::TagRow> tags;
    std::vector<GameCore::Tag::Repository::Link> links;
    if (Query count{db.Query("select count(*), count(distinct Type) from TypeTags", -1)}; count && count->Step()) {
        links.reserve(count->GetInt(0));
        types.reserve(count->GetInt(1));
    }
    if (Query rows{db.Query("select distinct TypeTags.Type, Types.Hash, Types.Kind from TypeTags inner join Types "
                            "on TypeTags.Type = Types.Type order by TypeTags.Type", -1)}) {
        while (rows->Step()) {
            const auto* type = rows->GetText(0);
            const auto hash = static_cast<Hash>(rows->GetInt(1));
            const auto* kind = rows->GetText(2);
            if (type && kind) types.push_back({type, hash, kind});
        }
    }
    if (Query count{db.Query("SELECT count(*) from Vocabularies", -1)}; count && count->Step())
        vocabularies.reserve(count->GetInt(0));
    if (Query rows{db.Query("SELECT Vocabulary from Vocabularies order by Vocabulary", -1)}) {
        while (rows->Step())
            if (const auto* vocabulary = rows->GetText(0)) vocabularies.emplace_back(vocabulary);
    }
    // The resolved-row API borrows strings. SQLite column text expires on Step.
    std::deque<std::string> strings;
    auto save = [&](const char* text) { return text ? strings.emplace_back(text).c_str() : nullptr; };
    if (Query count{db.Query("SELECT count(*) from Tags", -1)}; count && count->Step())
        tags.reserve(count->GetInt(0));
    if (Query rows{db.Query("SELECT Tag, Vocabulary from Tags order by Tag", -1)}) {
        while (rows->Step()) tags.push_back({save(rows->GetText(0)), save(rows->GetText(1))});
    }
    if (Query rows{db.Query("SELECT Type, Tag from TypeTags", -1)}) {
        while (rows->Step()) links.push_back({save(rows->GetText(0)), save(rows->GetText(1))});
    }
    return GameCore::Tag::Repository::Construct(types, vocabularies, tags, links);
}
} // namespace

}

namespace GameCore::Context {

// Linux XP2 RVA 0x290cda0
void Instance::StartupGame() {
    /* XP2 assembly
    0x290cda0: push   rbp
    0x290cda1: push   r15
    0x290cda3: push   r14
    0x290cda5: push   rbx
    0x290cda6: push   rax
    0x290cda7: mov    rbx,rdi
    0x290cdaa: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x290cdaf: mov    r14d,eax
    0x290cdb2: lea    rdx,[rip+0x622382]        # 2f2f13b <typeinfo name for GameCore::Context::Instance+0x7b>
    0x290cdb9: mov    edi,0x2e80
    0x290cdbe: mov    ecx,0x20c
    0x290cdc3: mov    r8d,0x33
    0x290cdc9: xor    r9d,r9d
    0x290cdcc: mov    esi,r14d
    0x290cdcf: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x290cdd4: mov    r15,rax
    0x290cdd7: mov    rdi,r15
    0x290cdda: call   1f19770 <GameCore::Definition::Repository::Repository()@plt>
    0x290cddf: mov    rbp,QWORD PTR [rbx+0x30]
    0x290cde3: mov    QWORD PTR [rbx+0x30],r15
    0x290cde7: test   rbp,rbp
    0x290cdea: je     290cdfc
    0x290cdec: mov    rdi,rbp
    0x290cdef: call   1e86290 <GameCore::Definition::Repository::~Repository()@plt>
    0x290cdf4: mov    rdi,rbp
    0x290cdf7: call   1e79f60 <operator delete(void*)@plt>
    0x290cdfc: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x290ce01: mov    r14d,eax
    0x290ce04: lea    rdx,[rip+0x622330]        # 2f2f13b <typeinfo name for GameCore::Context::Instance+0x7b>
    0x290ce0b: mov    edi,0x30
    0x290ce10: mov    ecx,0x20d
    0x290ce15: mov    r8d,0x33
    0x290ce1b: xor    r9d,r9d
    0x290ce1e: mov    esi,r14d
    0x290ce21: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x290ce26: mov    r15,rax
    0x290ce29: mov    rsi,QWORD PTR [rbx+0x20]
    0x290ce2d: mov    rdi,r15
    0x290ce30: call   1fb30e0 <GameCore::Game::Capabilities::Manager::Manager(Database::IDatabaseConnection1*)@plt>
    0x290ce35: mov    rbp,QWORD PTR [rbx+0x38]
    0x290ce39: mov    QWORD PTR [rbx+0x38],r15
    0x290ce3d: test   rbp,rbp
    0x290ce40: je     290ce52
    0x290ce42: mov    rdi,rbp
    0x290ce45: call   1fb8a10 <GameCore::Game::Capabilities::Manager::~Manager()@plt>
    0x290ce4a: mov    rdi,rbp
    0x290ce4d: call   1e79f60 <operator delete(void*)@plt>
    0x290ce52: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x290ce57: mov    r14d,eax
    0x290ce5a: lea    rdx,[rip+0x6222da]        # 2f2f13b <typeinfo name for GameCore::Context::Instance+0x7b>
    0x290ce61: mov    edi,0x90
    0x290ce66: mov    ecx,0x20e
    0x290ce6b: mov    r8d,0x33
    0x290ce71: xor    r9d,r9d
    0x290ce74: mov    esi,r14d
    0x290ce77: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x290ce7c: mov    r15,rax
    0x290ce7f: mov    rsi,QWORD PTR [rbx+0x20]
    0x290ce83: mov    rdi,r15
    0x290ce86: call   1fb5ea0 <GameCore::Tag::Repository::Repository(Database::IDatabaseConnection1*)@plt>
    0x290ce8b: mov    rbp,QWORD PTR [rbx+0x40]
    0x290ce8f: mov    QWORD PTR [rbx+0x40],r15
    0x290ce93: test   rbp,rbp
    0x290ce96: je     290cea8
    0x290ce98: mov    rdi,rbp
    0x290ce9b: call   1e02490 <GameCore::Tag::Repository::~Repository()@plt>
    0x290cea0: mov    rdi,rbp
    0x290cea3: call   1e79f60 <operator delete(void*)@plt>
    0x290cea8: mov    rsi,QWORD PTR [rbx+0x20]
    0x290ceac: mov    rdi,QWORD PTR [rbx+0x30]
    0x290ceb0: call   1f3ef60 <GameCore::Definition::Repository::Initialize(Database::IDatabaseConnection1*)@plt>
    0x290ceb5: call   1ea5290 <GameCore::IndexSerializer::Initialize()@plt>
    0x290ceba: cmp    QWORD PTR [rbx+0x28],0x0
    0x290cebf: je     290cecc
    0x290cec1: add    rsp,0x8
    0x290cec5: pop    rbx
    0x290cec6: pop    r14
    0x290cec8: pop    r15
    0x290ceca: pop    rbp
    0x290cecb: ret
    0x290cecc: mov    rax,QWORD PTR [rbx]
    0x290cecf: mov    rdi,rbx
    0x290ced2: call   QWORD PTR [rax+0xa0]
    0x290ced8: mov    QWORD PTR [rbx+0x28],rax
    0x290cedc: mov    rcx,QWORD PTR [rip+0x1202035]        # 3b0ef18 <GameCore::Context::Globals::ms_pkCurrentGame-0xf6290>
    0x290cee3: mov    QWORD PTR [rcx],rax
    0x290cee6: call   1f032f0 <GameCore::Rules::Manager::Create()@plt>
    0x290ceeb: mov    rdi,QWORD PTR [rbx+0x28]
    0x290ceef: mov    rax,QWORD PTR [rdi]
    0x290cef2: call   QWORD PTR [rax+0x20]
    0x290cef5: mov    rdi,QWORD PTR [rbx+0x28]
    0x290cef9: mov    rax,QWORD PTR [rdi]
    0x290cefc: call   QWORD PTR [rax+0x28]
    0x290ceff: mov    rdi,QWORD PTR [rbx+0x28]
    0x290cf03: call   1e364d0 <GameCore::Game::Instance::GetParameters()@plt>
    0x290cf08: mov    rcx,QWORD PTR [rip+0x12140b9]        # 3b20fc8 <GameCore::Context::Globals::ms_pkParameters-0xe41e8>
    0x290cf0f: mov    QWORD PTR [rcx],rax
    0x290cf12: mov    rdi,rbx
    0x290cf15: call   1f7a5c0 <GameCore::Context::Instance::GetWorldBuilder()@plt>
    0x290cf1a: mov    rdi,rax
    0x290cf1d: call   1f59420 <GameCore::WorldBuilder::Manager::Initialize()@plt>
    0x290cf22: call   1e3fa30 <GameCore::Context::Instance::RegisterAutoArchiveTypes()@plt>
    0x290cf27: mov    rax,QWORD PTR [rbx]
    0x290cf2a: mov    rdi,rbx
    0x290cf2d: call   QWORD PTR [rax+0xa8]
    0x290cf33: mov    QWORD PTR [rbx+0x19d8],rax
    0x290cf3a: mov    rax,QWORD PTR [rbx]
    0x290cf3d: mov    rdi,rbx
    0x290cf40: call   QWORD PTR [rax+0xc0]
    0x290cf46: mov    QWORD PTR [rbx+0x1a28],rax
    0x290cf4d: mov    rcx,QWORD PTR [rax]
    0x290cf50: mov    rdi,rax
    0x290cf53: mov    rsi,rbx
    0x290cf56: call   QWORD PTR [rcx+0x10]
    0x290cf59: mov    rdi,rbx
    0x290cf5c: call   1f05240 <GameCore::Context::Instance::GetTuner()@plt>
    0x290cf61: mov    rdi,rax
    0x290cf64: add    rsp,0x8
    0x290cf68: pop    rbx
    0x290cf69: pop    r14
    0x290cf6b: pop    r15
    0x290cf6d: pop    rbp
    0x290cf6e: jmp    1f79230 <GameCore::Tuner::Manager::Initialize()@plt>
    0x290cf73: mov    rbx,rax
    0x290cf76: lea    rdx,[rip+0x6221be]        # 2f2f13b <typeinfo name for GameCore::Context::Instance+0x7b>
    0x290cf7d: mov    ecx,0x20e
    0x290cf82: jmp    290cfa4
    0x290cf84: mov    rbx,rax
    0x290cf87: lea    rdx,[rip+0x6221ad]        # 2f2f13b <typeinfo name for GameCore::Context::Instance+0x7b>
    0x290cf8e: mov    ecx,0x20d
    0x290cf93: jmp    290cfa4
    0x290cf95: mov    rbx,rax
    0x290cf98: lea    rdx,[rip+0x62219c]        # 2f2f13b <typeinfo name for GameCore::Context::Instance+0x7b>
    0x290cf9f: mov    ecx,0x20c
    0x290cfa4: mov    r8d,0x33
    0x290cfaa: xor    r9d,r9d
    0x290cfad: mov    rdi,r15
    0x290cfb0: mov    esi,r14d
    0x290cfb3: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x290cfb8: mov    rdi,rbx
    0x290cfbb: call   1f76d40 <_Unwind_Resume@plt>
    */
    LoadCatalogs();
    if (m_pkGame) return;

    m_pkGame.reset(CreateGame());
    Globals::ms_pkCurrentGame = m_pkGame.get();
    try {
        auto& owner = *m_pkGame->components;
        auto& state = *owner.state;
        auto& game = state.game;
        if (!game.map) game.map = host->game.map;
        if (!game.messages) game.messages = host->game.messages;
        // Copy the host's stream services, never its roster, RNG or map owner.
        // Bind a live map catalog to GetStream() after each new map is created.
        game_stream.emplace(game, host->turns, state.pause, host->deals,
                            host->players, host->write, host->read,
                            host->run, host->leader_type);
        GameCore::Rules::Manager::Create(owner);
        owner.RegisterComponents();
        owner.CreateComponents();
        Globals::ms_pkParameters = &owner.GetParameters();
    } catch (...) {
        ReleaseGame(false);
        throw;
    }
}

void Instance::LoadCatalogs() {
    auto* db = m_pGameplayDatabase.get();
    if (!db) throw std::logic_error("game catalogs require a gameplay database");
    m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto rules = Simulation::Initialization::ReadCapabilities(*db);
    auto manager = std::make_unique<GameCore::Game::Capabilities::Manager>(&rules);
    auto& bound = host->game.capability_manager;
    if (!m_pkCapabilities) previous_capabilities = bound;
    if (bound) manager->engine = bound->engine;
    bound = manager.get();
    if (game_stream) game_stream->game.capability_manager = manager.get();
    m_pkCapabilities = std::move(manager);
    m_pkTags = std::make_unique<GameCore::Tag::Repository>(Simulation::Initialization::ReadTags(*db));
    m_pkDefinitions->Initialize(db);
    indices.Initialize();
}

// XP2 pending 0x290cfc0
void Instance::RegisterAutoArchiveTypes() {
    /* XP2 assembly
    0x290cfc0: push   r15
    0x290cfc2: push   r14
    0x290cfc4: push   r12
    0x290cfc6: push   rbx
    0x290cfc7: sub    rsp,0x148
    0x290cfce: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x290cfd3: mov    r14,rax
    0x290cfd6: test   r14,r14
    0x290cfd9: je     290d2e7
    0x290cfdf: mov    rax,QWORD PTR [r14]
    0x290cfe2: mov    rdi,r14
    0x290cfe5: call   QWORD PTR [rax+0x110]
    0x290cfeb: mov    rbx,rax
    0x290cfee: mov    rax,QWORD PTR [rbx]
    0x290cff1: mov    r12,QWORD PTR [rax]
    0x290cff4: lea    rsi,[rip+0x663d7c]        # 2f70d77 <typeinfo name for FAutoVariable<bool, GameCore::Unit::CInstance>+0x47>
    0x290cffb: lea    r15,[rsp+0x128]
    0x290d003: mov    rdi,r15
    0x290d006: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x290d00b: mov    rdx,QWORD PTR [rip+0x120794e]        # 3b14960 <GameCore::Unit::Manager::CreateUnit(FAutoArchiveHeader&, Serialization::IStream&)+0x1464bd0>
    0x290d012: mov    rcx,QWORD PTR [rip+0x11fe527]        # 3b0b540 <GameCore::Unit::Manager::DestroyUnit(FAutoArchiveHeader&)+0x145b720>
    0x290d019: mov    rdi,rbx
    0x290d01c: mov    rsi,r15
    0x290d01f: call   r12
    0x290d022: lea    rdi,[rsp+0x128]
    0x290d02a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x290d02f: mov    rax,QWORD PTR [r14]
    0x290d032: mov    rdi,r14
    0x290d035: call   QWORD PTR [rax+0x110]
    0x290d03b: mov    rbx,rax
    0x290d03e: mov    rax,QWORD PTR [rbx]
    0x290d041: mov    r12,QWORD PTR [rax]
    0x290d044: lea    rsi,[rip+0x5f77e5]        # 2f04830 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x2f0>
    0x290d04b: lea    r15,[rsp+0x108]
    0x290d053: mov    rdi,r15
    0x290d056: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x290d05b: mov    rdx,QWORD PTR [rip+0x120334e]        # 3b103b0 <GameCore::Unit::Manager::CreateFormation(FAutoArchiveHeader&, Serialization::IStream&)+0x1460530>
    0x290d062: mov    rcx,QWORD PTR [rip+0x1207027]        # 3b14090 <GameCore::Unit::Manager::DestroyFormation(FAutoArchiveHeader&)+0x1464180>
    0x290d069: mov    rdi,rbx
    0x290d06c: mov    rsi,r15
    0x290d06f: call   r12
    0x290d072: lea    rdi,[rsp+0x108]
    0x290d07a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x290d07f: mov    rax,QWORD PTR [r14]
    0x290d082: mov    rdi,r14
    0x290d085: call   QWORD PTR [rax+0x110]
    0x290d08b: mov    rbx,rax
    0x290d08e: mov    rax,QWORD PTR [rbx]
    0x290d091: mov    r12,QWORD PTR [rax]
    0x290d094: lea    rsi,[rip+0x6220ed]        # 2f2f188 <typeinfo name for GameCore::Context::Instance+0xc8>
    0x290d09b: lea    r15,[rsp+0xe8]
    0x290d0a3: mov    rdi,r15
    0x290d0a6: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x290d0ab: mov    rdx,QWORD PTR [rip+0x120d026]        # 3b1a0d8 <GameCore::City::Manager::CreateCity(FAutoArchiveHeader&, Serialization::IStream&)+0x125dc68>
    0x290d0b2: mov    rcx,QWORD PTR [rip+0x120020f]        # 3b0d2c8 <GameCore::City::Manager::DestroyCity(FAutoArchiveHeader&)+0x1250dc8>
    0x290d0b9: mov    rdi,rbx
    0x290d0bc: mov    rsi,r15
    0x290d0bf: call   r12
    0x290d0c2: lea    rdi,[rsp+0xe8]
    0x290d0ca: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x290d0cf: mov    rax,QWORD PTR [r14]
    0x290d0d2: mov    rdi,r14
    0x290d0d5: call   QWORD PTR [rax+0x110]
    0x290d0db: mov    rbx,rax
    0x290d0de: mov    rax,QWORD PTR [rbx]
    0x290d0e1: mov    r12,QWORD PTR [rax]
    0x290d0e4: lea    rsi,[rip+0x6220ac]        # 2f2f197 <typeinfo name for GameCore::Context::Instance+0xd7>
    0x290d0eb: lea    r15,[rsp+0xc8]
    0x290d0f3: mov    rdi,r15
    0x290d0f6: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x290d0fb: mov    rdx,QWORD PTR [rip+0x11fbd96]        # 3b08e98 <GameCore::Trade::Manager::CreateEdge(FAutoArchiveHeader&, Serialization::IStream&)+0xefcf78>
    0x290d102: mov    rcx,QWORD PTR [rip+0x12028af]        # 3b0f9b8 <GameCore::Trade::Manager::DestroyEdge(FAutoArchiveHeader&)+0xf03a68>
    0x290d109: mov    rdi,rbx
    0x290d10c: mov    rsi,r15
    0x290d10f: call   r12
    0x290d112: lea    rdi,[rsp+0xc8]
    0x290d11a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x290d11f: mov    rax,QWORD PTR [r14]
    0x290d122: mov    rdi,r14
    0x290d125: call   QWORD PTR [rax+0x110]
    0x290d12b: mov    rbx,rax
    0x290d12e: mov    rax,QWORD PTR [rbx]
    0x290d131: mov    r12,QWORD PTR [rax]
    0x290d134: lea    rsi,[rip+0x4f1b70]        # 2dfecab <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>+0x6b>
    0x290d13b: lea    r15,[rsp+0xa8]
    0x290d143: mov    rdi,r15
    0x290d146: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x290d14b: mov    rdx,QWORD PTR [rip+0x11fc176]        # 3b092c8 <GameCore::AI::Control::Factory::CreateContract(FAutoArchiveHeader&, Serialization::IStream&)+0x1aec6c8>
    0x290d152: mov    rcx,QWORD PTR [rip+0x12017df]        # 3b0e938 <GameCore::AI::Control::Factory::DestroyContract(FAutoArchiveHeader&)+0x1af1c88>
    0x290d159: mov    rdi,rbx
    0x290d15c: mov    rsi,r15
    0x290d15f: call   r12
    0x290d162: lea    rdi,[rsp+0xa8]
    0x290d16a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x290d16f: mov    rax,QWORD PTR [r14]
    0x290d172: mov    rdi,r14
    0x290d175: call   QWORD PTR [rax+0x110]
    0x290d17b: mov    rbx,rax
    0x290d17e: mov    rax,QWORD PTR [rbx]
    0x290d181: mov    r12,QWORD PTR [rax]
    0x290d184: lea    rsi,[rip+0x622018]        # 2f2f1a3 <typeinfo name for GameCore::Context::Instance+0xe3>
    0x290d18b: lea    r15,[rsp+0x88]
    0x290d193: mov    rdi,r15
    0x290d196: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x290d19b: mov    rdx,QWORD PTR [rip+0x1213ea6]        # 3b21048 <GameCore::City::Manager::CreateDistrict(FAutoArchiveHeader&, Serialization::IStream&)+0x1264a48>
    0x290d1a2: mov    rcx,QWORD PTR [rip+0x121052f]        # 3b1d6d8 <GameCore::City::Manager::DestroyDistrict(FAutoArchiveHeader&)+0x1261048>
    0x290d1a9: mov    rdi,rbx
    0x290d1ac: mov    rsi,r15
    0x290d1af: call   r12
    0x290d1b2: lea    rdi,[rsp+0x88]
    0x290d1ba: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x290d1bf: mov    rax,QWORD PTR [r14]
    0x290d1c2: mov    rdi,r14
    0x290d1c5: call   QWORD PTR [rax+0x110]
    0x290d1cb: mov    rbx,rax
    0x290d1ce: mov    rax,QWORD PTR [rbx]
    0x290d1d1: mov    r12,QWORD PTR [rax]
    0x290d1d4: lea    rsi,[rip+0x4ef645]        # 2dfc820 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x50>
    0x290d1db: lea    r15,[rsp+0x68]
    0x290d1e0: mov    rdi,r15
    0x290d1e3: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x290d1e8: mov    rdx,QWORD PTR [rip+0x12046e9]        # 3b118d8 <GameCore::AI::CityManager::CreateCityBuildAi(FAutoArchiveHeader&, Serialization::IStream&)+0x1b418a8>
    0x290d1ef: mov    rcx,QWORD PTR [rip+0x11ffce2]        # 3b0ced8 <GameCore::AI::CityManager::DestroyCityBuildAi(FAutoArchiveHeader&)+0x1b3ce18>
    0x290d1f6: mov    rdi,rbx
    0x290d1f9: mov    rsi,r15
    0x290d1fc: call   r12
    0x290d1ff: lea    rdi,[rsp+0x68]
    0x290d204: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x290d209: mov    rax,QWORD PTR [r14]
    0x290d20c: mov    rdi,r14
    0x290d20f: call   QWORD PTR [rax+0x110]
    0x290d215: mov    rbx,rax
    0x290d218: mov    rax,QWORD PTR [rbx]
    0x290d21b: mov    r12,QWORD PTR [rax]
    0x290d21e: lea    rsi,[rip+0x5f6b66]        # 2f03d8b <typeinfo name for GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks+0x3b>
    0x290d225: lea    r15,[rsp+0x48]
    0x290d22a: mov    rdi,r15
    0x290d22d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x290d232: mov    rdx,QWORD PTR [rip+0x11fae07]        # 3b08040 <GameCore::AI::BehaviorTree::Manager::CreateBehaviorTree(FAutoArchiveHeader&, Serialization::IStream&)+0x1423350>
    0x290d239: mov    rcx,QWORD PTR [rip+0x120a128]        # 3b17368 <GameCore::AI::BehaviorTree::Manager::DestroyBehaviorTree(FAutoArchiveHeader&)+0x14325d8>
    0x290d240: mov    rdi,rbx
    0x290d243: mov    rsi,r15
    0x290d246: call   r12
    0x290d249: lea    rdi,[rsp+0x48]
    0x290d24e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x290d253: mov    rax,QWORD PTR [r14]
    0x290d256: mov    rdi,r14
    0x290d259: call   QWORD PTR [rax+0x110]
    0x290d25f: mov    rbx,rax
    0x290d262: mov    rax,QWORD PTR [rbx]
    0x290d265: mov    r12,QWORD PTR [rax]
    0x290d268: lea    rsi,[rip+0x51f5a2]        # 2e2c811 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x3b1>
    0x290d26f: lea    r15,[rsp+0x28]
    0x290d274: mov    rdi,r15
    0x290d277: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x290d27c: mov    rdx,QWORD PTR [rip+0x11f906d]        # 3b062f0 <GameCore::AI::Military::CreateOperation(FAutoArchiveHeader&, Serialization::IStream&)+0x19b9180>
    0x290d283: mov    rcx,QWORD PTR [rip+0x11fb2d6]        # 3b08560 <GameCore::AI::Military::DestroyOperation(FAutoArchiveHeader&)+0x19bb360>
    0x290d28a: mov    rdi,rbx
    0x290d28d: mov    rsi,r15
    0x290d290: call   r12
    0x290d293: lea    rdi,[rsp+0x28]
    0x290d298: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x290d29d: mov    rax,QWORD PTR [r14]
    0x290d2a0: mov    rdi,r14
    0x290d2a3: call   QWORD PTR [rax+0x110]
    0x290d2a9: mov    rbx,rax
    0x290d2ac: mov    rax,QWORD PTR [rbx]
    0x290d2af: mov    r15,QWORD PTR [rax]
    0x290d2b2: lea    rsi,[rip+0x588f76]        # 2e9622f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xaff>
    0x290d2b9: lea    r14,[rsp+0x8]
    0x290d2be: mov    rdi,r14
    0x290d2c1: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x290d2c6: mov    rdx,QWORD PTR [rip+0x120f873]        # 3b1cb40 <GameEffects::ModifierSystem::CreateDynamicModifier(FAutoArchiveHeader&, Serialization::IStream&)+0x17ecb70>
    0x290d2cd: mov    rcx,QWORD PTR [rip+0x11fc95c]        # 3b09c30 <GameEffects::ModifierSystem::DestroyDynamicModifier(FAutoArchiveHeader&)+0x17d9590>
    0x290d2d4: mov    rdi,rbx
    0x290d2d7: mov    rsi,r14
    0x290d2da: call   r15
    0x290d2dd: lea    rdi,[rsp+0x8]
    0x290d2e2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x290d2e7: add    rsp,0x148
    0x290d2ee: pop    rbx
    0x290d2ef: pop    r12
    0x290d2f1: pop    r14
    0x290d2f3: pop    r15
    0x290d2f5: ret
    0x290d2f6: mov    rbx,rax
    0x290d2f9: lea    rdi,[rsp+0x8]
    0x290d2fe: jmp    290d36a
    0x290d300: mov    rbx,rax
    0x290d303: lea    rdi,[rsp+0x28]
    0x290d308: jmp    290d36a
    0x290d30a: mov    rbx,rax
    0x290d30d: lea    rdi,[rsp+0x48]
    0x290d312: jmp    290d36a
    0x290d314: mov    rbx,rax
    0x290d317: lea    rdi,[rsp+0x68]
    0x290d31c: jmp    290d36a
    0x290d31e: mov    rbx,rax
    0x290d321: lea    rdi,[rsp+0x88]
    0x290d329: jmp    290d36a
    0x290d32b: mov    rbx,rax
    0x290d32e: lea    rdi,[rsp+0xa8]
    0x290d336: jmp    290d36a
    0x290d338: mov    rbx,rax
    0x290d33b: lea    rdi,[rsp+0xc8]
    0x290d343: jmp    290d36a
    0x290d345: mov    rbx,rax
    0x290d348: lea    rdi,[rsp+0xe8]
    0x290d350: jmp    290d36a
    0x290d352: mov    rbx,rax
    0x290d355: lea    rdi,[rsp+0x108]
    0x290d35d: jmp    290d36a
    0x290d35f: mov    rbx,rax
    0x290d362: lea    rdi,[rsp+0x128]
    0x290d36a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x290d36f: mov    rdi,rbx
    0x290d372: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x290cfc0);
}

void Instance::ReleaseGame(bool release_rules_first) {
    if (m_pkGame) {
        auto& owner = *m_pkGame->components;
        if (release_rules_first) GameCore::Rules::Manager::Set(owner, nullptr);
        if (game_stream) game_stream->Uninitialize();
        if (!release_rules_first) GameCore::Rules::Manager::Set(owner, nullptr);
        m_pkGame.reset();
        game_stream.reset();
    }
    Globals::ms_pkCurrentGame = nullptr;
    Globals::ms_pkParameters = nullptr;
}

// Linux XP2 RVA 0x290d380
void Instance::ShutdownGame() {
    /* XP2 assembly
    0x290d380: push   r14
    0x290d382: push   rbx
    0x290d383: push   rax
    0x290d384: mov    rbx,rdi
    0x290d387: call   1f05240 <GameCore::Context::Instance::GetTuner()@plt>
    0x290d38c: mov    rdi,rax
    0x290d38f: call   1f42d50 <GameCore::Tuner::Manager::Uninitialize()@plt>
    0x290d394: mov    rdi,QWORD PTR [rbx+0x10]
    0x290d398: test   rdi,rdi
    0x290d39b: je     290d3a2
    0x290d39d: call   1e64240 <GameCore::Context::Achievements::ShutdownGame()@plt>
    0x290d3a2: mov    rdi,QWORD PTR [rbx+0x1a20]
    0x290d3a9: test   rdi,rdi
    0x290d3ac: je     290d3b3
    0x290d3ae: call   1e2b320 <GameCore::WorldBuilder::Manager::ShutdownGame()@plt>
    0x290d3b3: mov    rdi,QWORD PTR [rbx+0x1a18]
    0x290d3ba: test   rdi,rdi
    0x290d3bd: je     290d3c4
    0x290d3bf: call   1e1fb30 <GameCore::Scripting::Manager::ShutdownGame()@plt>
    0x290d3c4: cmp    QWORD PTR [rbx+0x28],0x0
    0x290d3c9: je     290d3e1
    0x290d3cb: call   1ef1c50 <GameCore::Cache::Context::EditGame()@plt>
    0x290d3d0: mov    rdi,rax
    0x290d3d3: call   1e10330 <GameCore::Cache::Game::Instance::Uninitialize()@plt>
    0x290d3d8: mov    rdi,QWORD PTR [rbx+0x28]
    0x290d3dc: call   1f87810 <GameCore::Game::Instance::Uninitialize()@plt>
    0x290d3e1: mov    rdi,QWORD PTR [rbx+0x1a28]
    0x290d3e8: test   rdi,rdi
    0x290d3eb: je     290d3f3
    0x290d3ed: mov    rax,QWORD PTR [rdi]
    0x290d3f0: call   QWORD PTR [rax+0x8]
    0x290d3f3: mov    QWORD PTR [rbx+0x1a28],0x0
    0x290d3fe: mov    rdi,QWORD PTR [rbx+0x1a20]
    0x290d405: test   rdi,rdi
    0x290d408: je     290d42b
    0x290d40a: call   1f164d0 <GameCore::WorldBuilder::Manager::Uninitialize()@plt>
    0x290d40f: mov    r14,QWORD PTR [rbx+0x1a20]
    0x290d416: test   r14,r14
    0x290d419: je     290d42b
    0x290d41b: mov    rdi,r14
    0x290d41e: call   1f4cd60 <GameCore::WorldBuilder::Manager::~Manager()@plt>
    0x290d423: mov    rdi,r14
    0x290d426: call   1e79f60 <operator delete(void*)@plt>
    0x290d42b: mov    QWORD PTR [rbx+0x1a20],0x0
    0x290d436: mov    r14,QWORD PTR [rbx+0x19d8]
    0x290d43d: test   r14,r14
    0x290d440: je     290d452
    0x290d442: mov    rdi,r14
    0x290d445: call   1e25df0 <GameCore::Tutorial::Instance::~Instance()@plt>
    0x290d44a: mov    rdi,r14
    0x290d44d: call   1e79f60 <operator delete(void*)@plt>
    0x290d452: mov    QWORD PTR [rbx+0x19d8],0x0
    0x290d45d: xor    edi,edi
    0x290d45f: call   1e21c50 <GameCore::Rules::Manager::Set(GameCore::Rules::Manager*)@plt>
    0x290d464: mov    rdi,QWORD PTR [rbx+0x28]
    0x290d468: test   rdi,rdi
    0x290d46b: je     290d473
    0x290d46d: mov    rax,QWORD PTR [rdi]
    0x290d470: call   QWORD PTR [rax+0x8]
    0x290d473: mov    QWORD PTR [rbx+0x28],0x0
    0x290d47b: mov    rax,QWORD PTR [rip+0x1201a96]        # 3b0ef18 <GameCore::Context::Globals::ms_pkCurrentGame-0xf6290>
    0x290d482: mov    QWORD PTR [rax],0x0
    0x290d489: mov    rax,QWORD PTR [rip+0x1213b38]        # 3b20fc8 <GameCore::Context::Globals::ms_pkParameters-0xe41e8>
    0x290d490: mov    QWORD PTR [rax],0x0
    0x290d497: mov    r14,QWORD PTR [rbx+0x30]
    0x290d49b: mov    QWORD PTR [rbx+0x30],0x0
    0x290d4a3: test   r14,r14
    0x290d4a6: je     290d4b8
    0x290d4a8: mov    rdi,r14
    0x290d4ab: call   1e86290 <GameCore::Definition::Repository::~Repository()@plt>
    0x290d4b0: mov    rdi,r14
    0x290d4b3: call   1e79f60 <operator delete(void*)@plt>
    0x290d4b8: mov    r14,QWORD PTR [rbx+0x38]
    0x290d4bc: mov    QWORD PTR [rbx+0x38],0x0
    0x290d4c4: test   r14,r14
    0x290d4c7: je     290d4d9
    0x290d4c9: mov    rdi,r14
    0x290d4cc: call   1fb8a10 <GameCore::Game::Capabilities::Manager::~Manager()@plt>
    0x290d4d1: mov    rdi,r14
    0x290d4d4: call   1e79f60 <operator delete(void*)@plt>
    0x290d4d9: mov    r14,QWORD PTR [rbx+0x40]
    0x290d4dd: mov    QWORD PTR [rbx+0x40],0x0
    0x290d4e5: test   r14,r14
    0x290d4e8: je     290d4fa
    0x290d4ea: mov    rdi,r14
    0x290d4ed: call   1e02490 <GameCore::Tag::Repository::~Repository()@plt>
    0x290d4f2: mov    rdi,r14
    0x290d4f5: call   1e79f60 <operator delete(void*)@plt>
    0x290d4fa: add    rsp,0x8
    0x290d4fe: pop    rbx
    0x290d4ff: pop    r14
    0x290d501: jmp    1f09300 <FAutoArchive_ShutdownClassNameMap()@plt>
    */
    if (m_pkScriptingManager) m_pkScriptingManager->ShutdownGame();
    ReleaseGame(false);
    m_pkDefinitions.reset();
    DetachCapabilities();
    m_pkCapabilities.reset();
    m_pkTags.reset();
}

// Linux XP2 RVA 0x290d510
GameCore::Game::Instance * Instance::CreateGame() {
    auto& source = GetStream().game;
    return new Simulation::Components::Game(*this, {}, source.config, source.map_random, source.effects);
}

// XP2 pending 0x290d590
GameCore::Tutorial::Instance * Instance::CreateTutorial() {
    /* XP2 assembly
    0x290d590: push   rbp
    0x290d591: push   r14
    0x290d593: push   rbx
    0x290d594: mov    rbp,rdi
    0x290d597: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x290d59c: mov    r14d,eax
    0x290d59f: lea    rdx,[rip+0x621b95]        # 2f2f13b <typeinfo name for GameCore::Context::Instance+0x7b>
    0x290d5a6: mov    edi,0x1
    0x290d5ab: mov    ecx,0x271
    0x290d5b0: mov    r8d,0x33
    0x290d5b6: xor    r9d,r9d
    0x290d5b9: mov    esi,r14d
    0x290d5bc: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x290d5c1: mov    rbx,rax
    0x290d5c4: mov    rdi,rbx
    0x290d5c7: mov    rsi,rbp
    0x290d5ca: call   1f3f540 <GameCore::Tutorial::Instance::Instance(GameCore::Context::Instance*)@plt>
    0x290d5cf: mov    rax,rbx
    0x290d5d2: pop    rbx
    0x290d5d3: pop    r14
    0x290d5d5: pop    rbp
    0x290d5d6: ret
    0x290d5d7: mov    rbp,rax
    0x290d5da: lea    rdx,[rip+0x621b5a]        # 2f2f13b <typeinfo name for GameCore::Context::Instance+0x7b>
    0x290d5e1: mov    ecx,0x271
    0x290d5e6: mov    r8d,0x33
    0x290d5ec: xor    r9d,r9d
    0x290d5ef: mov    rdi,rbx
    0x290d5f2: mov    esi,r14d
    0x290d5f5: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x290d5fa: mov    rdi,rbp
    0x290d5fd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x290d590);
}

// Linux XP2 RVA 0x290d610
GameCore::Scripting::Manager* Instance::CreateScriptingManager() {
    return new GameCore::Scripting::Manager;
}

// XP2 pending 0x290d680
GameCore::WorldBuilder::Manager * Instance::CreateWorldBuilderManager() {
    /* XP2 assembly
    0x290d680: push   rbp
    0x290d681: push   r14
    0x290d683: push   rbx
    0x290d684: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x290d689: mov    ebp,eax
    0x290d68b: lea    rdx,[rip+0x621aa9]        # 2f2f13b <typeinfo name for GameCore::Context::Instance+0x7b>
    0x290d692: mov    edi,0x2e8
    0x290d697: mov    ecx,0x27d
    0x290d69c: mov    r8d,0x33
    0x290d6a2: xor    r9d,r9d
    0x290d6a5: mov    esi,ebp
    0x290d6a7: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x290d6ac: mov    rbx,rax
    0x290d6af: mov    rdi,rbx
    0x290d6b2: call   1f14ee0 <GameCore::WorldBuilder::Manager::Manager()@plt>
    0x290d6b7: mov    rax,rbx
    0x290d6ba: pop    rbx
    0x290d6bb: pop    r14
    0x290d6bd: pop    rbp
    0x290d6be: ret
    0x290d6bf: mov    r14,rax
    0x290d6c2: lea    rdx,[rip+0x621a72]        # 2f2f13b <typeinfo name for GameCore::Context::Instance+0x7b>
    0x290d6c9: mov    ecx,0x27d
    0x290d6ce: mov    r8d,0x33
    0x290d6d4: xor    r9d,r9d
    0x290d6d7: mov    rdi,rbx
    0x290d6da: mov    esi,ebp
    0x290d6dc: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x290d6e1: mov    rdi,r14
    0x290d6e4: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x290d680);
}

// XP2 pending 0x290d6f0
GameCore::Cache::Context::Instance * Instance::CreateCacheContext() {
    /* XP2 assembly
    0x290d6f0: push   rbp
    0x290d6f1: push   r14
    0x290d6f3: push   rbx
    0x290d6f4: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x290d6f9: mov    ebp,eax
    0x290d6fb: lea    rdx,[rip+0x621a39]        # 2f2f13b <typeinfo name for GameCore::Context::Instance+0x7b>
    0x290d702: mov    edi,0x10
    0x290d707: mov    ecx,0x283
    0x290d70c: mov    r8d,0x33
    0x290d712: xor    r9d,r9d
    0x290d715: mov    esi,ebp
    0x290d717: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x290d71c: mov    rbx,rax
    0x290d71f: mov    rdi,rbx
    0x290d722: call   1dfee10 <GameCore::Cache::Context::Instance::Instance()@plt>
    0x290d727: mov    rax,rbx
    0x290d72a: pop    rbx
    0x290d72b: pop    r14
    0x290d72d: pop    rbp
    0x290d72e: ret
    0x290d72f: mov    r14,rax
    0x290d732: lea    rdx,[rip+0x621a02]        # 2f2f13b <typeinfo name for GameCore::Context::Instance+0x7b>
    0x290d739: mov    ecx,0x283
    0x290d73e: mov    r8d,0x33
    0x290d744: xor    r9d,r9d
    0x290d747: mov    rdi,rbx
    0x290d74a: mov    esi,ebp
    0x290d74c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x290d751: mov    rdi,r14
    0x290d754: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x290d6f0);
}

// XP2 pending 0x290d880
GameCore::Tuner::Manager & Instance::GetTuner() {
    /* XP2 assembly
    0x290d880: lea    rax,[rdi+0x19e0]
    0x290d887: ret
    */
    ::xp2::unimplemented(0x290d880);
}

// XP2 pending 0x2cb5190
GameCore::Context::Achievements * Instance::EditAchievements() {
    /* XP2 assembly
    0x2cb5190: mov    rax,QWORD PTR [rdi+0x10]
    0x2cb5194: ret
    */
    ::xp2::unimplemented(0x2cb5190);
}

// Linux XP2 RVA 0x2d4d8b0
GameCore::Scripting::Manager& Instance::GetScripting() {
    // Standalone streams may skip Context::Initialize.
    if (!m_pkScriptingManager) m_pkScriptingManager.reset(CreateScriptingManager());
    return *m_pkScriptingManager;
}

// XP2 pending 0x2da4dd0
GameCore::Tutorial::Instance * Instance::GetTutorial() {
    /* XP2 assembly
    0x2da4dd0: mov    rax,QWORD PTR [rdi+0x19d8]
    0x2da4dd7: ret
    */
    ::xp2::unimplemented(0x2da4dd0);
}

} // namespace GameCore::Context

namespace Simulation::Initialization {

bool ContextTrailers::ComponentOrder::operator()(GameCore::Player::ComponentID a, GameCore::Player::ComponentID b) const { return a.GetBits() < b.GetBits(); }

} // namespace Simulation::Initialization
