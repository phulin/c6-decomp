#pragma once

#include "GameCore/Player/Religion.hpp"
#include "EffectOwnerFixture.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameEffects/Collections/Trade.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "Serialization/ObjectStream.hpp"
#include "Serialization/Stream.hpp"

namespace {
// The owner manifest projects the keys required by the captured objects.
// Only the component identities and definition hashes come from the capture.
struct EffectPoolFixture : Fixture {
    using Codec = ev::ObjectStream;
    using Key = std::pair<int, unsigned>;
    Simulation::Map::LiveCityMap grid{106, 66, true, false};
    GameCore::Map::Improvement::Yields plots{grid, defs};
    std::map<Key, DistrictConstruction::Placed> districts;
    std::map<int, GameCore::Player::Religion> faiths;
    std::map<int, GameCore::Player::Governors> governors;
    ev::Objects objects{cities, plots, [this](ev::Component key) {
        const auto it = districts.find({int(key.GetOwner()), key.GetID()});
        return it == districts.end() ? nullptr : &it->second.instance;
    }};
    GameCore::Trade::Manager trade{grid};
    Modifiers::Collections::Roster roster;
    Congress::EmergencyStore store;
    GameCore::Game::DiplomaticRelations diplomacy{64};
    Modifiers::Collections::DiplomaticRoster groups{roster, store, diplomacy};
    Modifiers::Collections::TradeRoster routes{groups, trade};
    GameCore::City::CManager city_manager{mapInstance};
    Codec::Alliances alliances;
    Codec::Emergencies emergencies;
    Codec::Beliefs beliefs;
    Codec::Religions religions;
    UnitOperations::Improvements improvements{build};
    Codec codec{objects, &alliances, &emergencies, &beliefs, &religions, &improvements,
                &store, &city_manager, &routes, [this](int owner) { return &governors.at(owner); }};
    GameEffects::Instance effects{objects.pool};

    void bind(std::istream& input) {
        ev::BindRouteObjects(objects, routes, trade);
        game.lists.ever_alive.clear();
        std::string kind;
        unsigned route_id = 0;
        while (input >> kind && kind != "END") {
            unsigned index;
            input >> index;
            using namespace GameCore::Definition;
            if (kind == "Alliance") {
                auto row = std::make_unique<Alliance>();
                row->m_AllianceTypeHash = index;
                row->SetCollectionIndex(alliances.size());
                alliances.push_back(std::move(row));
            } else if (kind == "Emergency") {
                auto row = std::make_unique<EmergencyAlliance>();
                row->m_EmergencyTypeHash = index;
                row->SetCollectionIndex(emergencies.size());
                emergencies.push_back(std::move(row));
            } else if (kind == "Belief") {
                auto row = std::make_unique<Belief>();
                row->m_BeliefTypeHash = index;
                row->SetCollectionIndex(beliefs.size());
                beliefs.push_back(std::move(row));
            } else if (kind == "Religion") {
                auto row = std::make_unique<GameCore::Definition::Religion>();
                row->m_ReligionTypeHash = index;
                row->SetCollectionIndex(religions.size());
                religions.push_back(std::move(row));
            } else if (kind == "Improvement") {
                defs.improvements.emplace_back().hash = index;
            } else {
                const int owner = int(index);
                if (kind == "Player") {
                    processor.players[owner].valid = true;
                    game.players[owner].id = owner;
                    game.player_to_index[owner] = int(game.lists.ever_alive.size());
                    game.lists.ever_alive.push_back(owner);
                    config.slots[owner].team = owner;
                    continue;
                }
                unsigned id;
                input >> id;
                if (kind == "Governor") {
                    auto& manager = governors[owner];
                    manager.player.id = owner;
                    auto* governor = manager.instances.AddAt(id);
                    governor->owner = owner;
                    governor->id = id;
                } else if (kind == "Unit") {
                    grants.State(owner).units.try_emplace(id, owner, 3, id);
                } else if (kind == "City") {
                    auto& religion = faiths.try_emplace(owner, owner).first->second;
                    cities.players[owner].cities.try_emplace(id, WorkerCityID{owner, id}, religion);
                } else if (kind == "District") {
                    const auto& plot = *grid.GetPlot(int(districts.size()));
                    plots.plots.at(plot.index).owner = owner;
                    auto& work = districts.try_emplace(Key{owner, id}, plots, plot, 0).first->second.work;
                    work.SetLocation(grid, plot.location.x, plot.location.y);
                    work.id = id;
                } else if (kind == "TradeRoute") {
                    Trade::CityID from{owner, id}, to{};
                    input >> to.owner >> to.id;
                    GameCore::Trade::Route route;
                    route.Initialize(++route_id, 12, {}, from, to, 6);
                    trade.graph.AddPath(from, to, {0, 1});
                    trade.graph.AddRoute(from, to, route);
                } else throw std::runtime_error("unknown effect owner");
            }
        }
        check(kind == "END" && input.get() == '\n', "effect owner manifest");
    }
};
} // namespace
