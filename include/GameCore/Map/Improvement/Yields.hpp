#pragma once

#include "GameCore/AdjacencyBonusTypes.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "Simulation/PlotYield/CityState.hpp"
#include "Simulation/PlotYield/Climate.hpp"
#include "Simulation/PlotYield/FeatureManager.hpp"
#include "Simulation/PlotYield/Player.hpp"
#include "Simulation/PlotYield/Plot.hpp"
#include "Simulation/PlotYield/PlotInput.hpp"
#include <functional>
#include <span>
#include <vector>

namespace GameCore::AI { struct ValueManager; }
namespace GameCore::Game { struct Techs; struct Culture; }
namespace GameCore::Map::Player::Visibility { struct Manager; }
namespace Simulation::PlotYield { struct Adjacency; struct GreatPeople; struct PlotEffects; }

namespace GameCore::Map::Improvement {

struct Yields {
    Yields(const GameCore::Map::IInstance& map, const GameCore::AI::ValueManager& defs);

    const GameCore::Map::IInstance& map;
    const GameCore::AI::ValueManager& defs;
    std::vector<Simulation::PlotYield::Plot> plots; // Parallel to Map, in plot index order.
    Simulation::PlotYield::FeatureManager features{};
    Simulation::PlotYield::Climate climate{};
    Simulation::PlotYield::Players players{};
    // Live content layers take precedence over isolated Player::revealed inputs.
    const GameCore::Map::Player::Visibility::Manager* visibility = nullptr;
    [[nodiscard]] Simulation::PlotYield::Index ReadRevealedResource(Simulation::PlotYield::Index player, Simulation::PlotYield::Index plot) const;
    std::vector<Simulation::PlotYield::CityState> cities{};
    const GameCore::Game::Techs* techs = nullptr;
    const GameCore::Game::Culture* culture = nullptr;
    const Simulation::PlotYield::GreatPeople* great_people = nullptr; // Null if no game.
    const Simulation::PlotYield::PlotEffects* effects = nullptr; // Null if no game or effects manager.
    Simulation::PlotYield::Index local_observer = -1;
    std::function<Simulation::PlotYield::Index(const GameCore::Map::IInstance::Plot&)> unowned_appeal{};

    [[nodiscard]] Simulation::PlotYield::Index GetYield(Simulation::PlotYield::PlotInput input, Simulation::PlotYield::Index yield, Simulation::PlotYield::Index player,
        bool natural_only = false) const;
    [[nodiscard]] Simulation::PlotYield::Index GetPlotYield(const GameCore::Map::IInstance::Plot& plot, Simulation::PlotYield::Index yield, Simulation::PlotYield::Index player,
        bool natural_only) const;
    [[nodiscard]] Simulation::PlotYield::Index GetPlotYield(const GameCore::Map::IInstance::Plot& plot, Simulation::PlotYield::Index yield) const;
    [[nodiscard]] Simulation::PlotYield::Index GetAppeal(const GameCore::Map::IInstance::Plot& plot) const;
    [[nodiscard]] bool IsWonderComplete(const Simulation::PlotYield::Plot& plot) const;
    [[nodiscard]] Simulation::PlotYield::Index GetBuildingsAtLocation(const GameCore::City::Buildings& buildings,
        Simulation::PlotYield::Index plot, std::vector<Simulation::PlotYield::Index>& result) const;
    [[nodiscard]] bool IsResourceVisible(const Simulation::PlotYield::Player& player, Simulation::PlotYield::Index resource) const;
    [[nodiscard]] Simulation::PlotYield::Index GetPlayerVisibleResource(const Simulation::PlotYield::Player& player, Simulation::PlotYield::Index resource) const;
    [[nodiscard]] Simulation::PlotYield::Index GetVisibleResource(const Simulation::PlotYield::Player& player, Simulation::PlotYield::Index resource) const;
    [[nodiscard]] Simulation::PlotYield::Index GetVisibleResource(Simulation::PlotYield::Index player, Simulation::PlotYield::Index resource) const;
    [[nodiscard]] Simulation::PlotYield::Index CalculateYieldChangePerEarnedGreatPersonClassOnResource(
        Simulation::PlotYield::Index player, Simulation::PlotYield::Index yield, Simulation::PlotYield::Index resource) const;
    [[nodiscard]] Simulation::PlotYield::Index GetNumDifferentTerrainTypesForCities(Simulation::PlotYield::Index player) const;
    [[nodiscard]] bool HasDroughtPrevention(const Simulation::PlotYield::CityState& city) const;

    [[nodiscard]] const Simulation::PlotYield::CityState* FindCity(Simulation::PlotYield::Index player, Simulation::PlotYield::Hash id) const;

    // District overloads use whole units. Planning changes only affect the dynamic
    // adjacent-district bonus in GetPlayerDistrictYieldFrom.
    [[nodiscard]] Simulation::PlotYield::Index GetDistrictYieldFrom(Simulation::PlotYield::Index district, Simulation::PlotYield::Index yield, const GameCore::Map::IInstance::Plot* plot,
        std::span<const Simulation::PlotYield::MapChange> changes = {}) const;
    [[nodiscard]] Simulation::PlotYield::Index GetDistrictYieldFrom(Simulation::PlotYield::Index district, Simulation::PlotYield::Index yield, Simulation::PlotCoord location,
        std::span<const Simulation::PlotYield::MapChange> changes = {}) const;
    [[nodiscard]] Simulation::PlotYield::Index GetPlayerDistrictYieldFrom(Simulation::PlotYield::Index player, Simulation::PlotYield::Hash city, Simulation::PlotYield::Index district,
        Simulation::PlotYield::Index yield, const GameCore::Map::IInstance::Plot* plot, std::span<const Simulation::PlotYield::MapChange> changes = {}) const;
    [[nodiscard]] Simulation::PlotYield::Index GetYieldFromTerrain(Simulation::PlotYield::Index terrain, Simulation::PlotYield::Index amount, const GameCore::Map::IInstance::Plot& plot) const;
    [[nodiscard]] Simulation::PlotYield::Index GetYieldFromFeature(Simulation::PlotYield::Index feature, Simulation::PlotYield::Index amount, const GameCore::Map::IInstance::Plot& plot) const;
    [[nodiscard]] Simulation::PlotYield::Index GetYieldFromImprovement(Simulation::PlotYield::Index improvement, Simulation::PlotYield::Index amount,
        const GameCore::Map::IInstance::Plot& plot) const;
    [[nodiscard]] Simulation::PlotYield::Index GetYieldFromAdjacentDistrict(Simulation::PlotYield::Index amount, const GameCore::Map::IInstance::Plot* plot,
        std::span<const Simulation::PlotYield::MapChange> changes = {}) const;
    void AccumulateAdjacentDistrict(Simulation::PlotYield::Index player, Simulation::PlotYield::Index amount, const GameCore::Map::IInstance::Plot& neighbor,
        std::span<const Simulation::PlotYield::MapChange> changes, Simulation::PlotYield::Index& total) const;

    [[nodiscard]] bool IsBonusValid(Simulation::PlotYield::Index player, const Simulation::PlotYield::Adjacency* row) const;
    [[nodiscard]] Simulation::PlotYield::Index GetPlayerYieldFrom(Simulation::PlotYield::Index player, const Simulation::PlotYield::Adjacency* row, Simulation::PlotYield::Index yield,
        const GameCore::Map::IInstance::Plot* plot, std::span<const Simulation::PlotYield::MapChange> changes = {},
        std::vector<Simulation::PlotYield::Index>* tiles = nullptr) const;
    // The three bonus helpers return signed Q8. Composition returns whole units.
    [[nodiscard]] Simulation::PlotYield::Index GetPlayerBonusTechYieldFrom(Simulation::PlotYield::Index player, Simulation::PlotYield::Index improvement, Simulation::PlotYield::Index yield) const;
    [[nodiscard]] Simulation::PlotYield::Index GetPlayerBonusCivicYieldFrom(Simulation::PlotYield::Index player, Simulation::PlotYield::Index improvement, Simulation::PlotYield::Index yield) const;
    [[nodiscard]] Simulation::PlotYield::Index GetPlayerBonusYieldFromModifiers(Simulation::PlotYield::Index improvement,
        const GameCore::Map::IInstance::Plot& plot, Simulation::PlotYield::Index yield) const;
    [[nodiscard]] Simulation::PlotYield::Index GetPlayerYieldFrom(Simulation::PlotYield::Index player, Simulation::PlotYield::Index improvement, Simulation::PlotYield::Index yield,
        const GameCore::Map::IInstance::Plot* plot, std::vector<Simulation::PlotYield::Contribution>* contributions = nullptr) const;
    [[nodiscard]] Simulation::PlotYield::Index GetYieldFrom(Simulation::PlotYield::Index improvement, Simulation::PlotYield::Index yield, const GameCore::Map::IInstance::Plot* plot,
        std::vector<Simulation::PlotYield::Contribution>* contributions = nullptr) const;

private:
    [[nodiscard]] const Simulation::PlotYield::CityState* owning_city(const Simulation::PlotYield::Plot& plot) const;
    [[nodiscard]] const Simulation::PlotYield::Player& player_at(Simulation::PlotYield::Index player) const;
    [[nodiscard]] bool has_tech(const Simulation::PlotYield::Player& player, Simulation::PlotYield::Index tech) const;
    [[nodiscard]] bool has_civic(const Simulation::PlotYield::Player& player, Simulation::PlotYield::Index civic) const;

public:
    using PlotIndexArray = std::vector<int>;
    struct YieldContributions;
    [[nodiscard]] Simulation::PlotYield::Index GetDistrictYieldFrom(Simulation::PlotYield::Index district, Simulation::PlotYield::Index yield, Simulation::PlotYield::Index x, Simulation::PlotYield::Index y,
        std::span<const Simulation::PlotYield::MapChange> changes = {}) const;
    [[nodiscard]] Simulation::PlotYield::Index GetYieldFrom(Simulation::PlotYield::Index improvement, Simulation::PlotYield::Index yield, Simulation::PlotYield::Index x, Simulation::PlotYield::Index y) const;
    [[nodiscard]] Simulation::PlotYield::Index GetYieldFrom(Simulation::PlotYield::Index improvement, Simulation::PlotYield::Index yield, Simulation::PlotCoord location) const;
    [[nodiscard]] GameCore::AdjacencyBonusTypes GetAdjacencyBonusType(Simulation::PlotYield::Index player, Simulation::PlotYield::Hash city,
        Simulation::PlotYield::Index district, const GameCore::Map::Plot::Instance& neighbor, Simulation::PlotYield::Index direction, Simulation::PlotYield::Index& subtype) const;
    // XP2 declaration 0x2a409a0
    String::Basic GetAdjacencyBonusTooltip(GameCore::PlayerTypes ePlayer, GameCore::IDType cityID, GameCore::DistrictTypes district, const GameCore::Map::Plot::Instance * plot, GameCore::YieldTypes eYield) const;
};

struct Yields::YieldContributions {
    // XP2 declaration 0x2a412e0
    YieldContributions();
    // XP2 declaration 0x2a412f0
    ~YieldContributions();
    // XP2 declaration 0x2a41530
    YieldContributions(Yields::YieldContributions &&);
    unsigned int uiAdjacencyYieldChangeType;  // 0x0
    PlotIndexArray kPlots;  // 0x8
};

} // namespace GameCore::Map::Improvement
