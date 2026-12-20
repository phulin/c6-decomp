#pragma once

#include "Simulation/CityYieldEffects.hpp"
#include "Simulation/PlotYield/TerrainModifier.hpp"
#include "Simulation/PlotYield/CityState.hpp"
#include "GameCore/City/Transfer.hpp"
#include "Serialization/BuildQueueStream.hpp"
#include "Serialization/PropertyStream.hpp"
#include "GameCore/City/Turn.hpp"

namespace Simulation::FoundCity { struct CityDistricts; }
namespace Simulation {

// Bind the same transfer and Great Work state used by the game's city manager.
// The record must have a live CityYields and the saved owner's religion view.
struct CityStream {
    using Id = std::int32_t;
    using Hashes = std::span<const std::uint32_t>;
    struct State {
        GameCore::City::Instance& record;
        CityTransfer::State& transfer;
        Relics::Buildings& works;
    };

    ProductionStream production;
    Hashes yields, terrains, resources;
    Hashes improvements{}, religions{}, eras{}, person_classes{}, happiness{}, loyalty{};
    std::span<const UnitBuildingPrerequisite> prerequisites{};
    // Attributes precede districts. Typed properties follow power.
    enum class MapKind { attributes, properties };
    std::function<void(std::ostream&, MapKind, const GameCore::City::Instance&)> write_map{};
    std::function<void(std::istream&, MapKind, GameCore::City::Instance&)> read_map{};
    MessageStream::PropertyNames property_names{};

    std::ostream& Write(std::ostream&, const State&) const;
    std::istream& Read(std::istream&, State&) const;
    void LoadArchive(std::istream&, State&) const;
    void ResetCache(CityYields&) const;
    std::ostream& WriteCulture(std::ostream&, const State&) const;
    std::istream& ReadCulture(std::istream&, State&) const;
    std::ostream& WriteGrowth(std::ostream&, const State&) const;
    std::istream& ReadGrowth(std::istream&, State&) const;
    std::ostream& WriteResources(std::ostream&, const GameCore::City::Instance&) const;
    std::istream& ReadResources(std::istream&, GameCore::City::Instance&) const;
    std::ostream& Write(std::ostream&, const std::string&) const;
    std::istream& Read(std::istream&, std::string&) const;
    std::ostream& Write(std::ostream&, const SavedText&, unsigned depth = 0) const;
    std::istream& Read(std::istream&, SavedText&, unsigned depth = 0) const;
    std::ostream& Write(std::ostream&, const BuildingName&) const;
    std::istream& Read(std::istream&, BuildingName&) const;
    std::ostream& Write(std::ostream&, const std::vector<BuildingName>&) const;
    std::istream& Read(std::istream&, std::vector<BuildingName>&) const;
    std::ostream& WriteBuildings(std::ostream&, const State&) const;
    std::istream& ReadBuildings(std::istream&, State&) const;
    std::ostream& Write(std::ostream&, const GameCore::City::DynamicAdjacencyBonus&) const;
    std::istream& Read(std::istream&, GameCore::City::DynamicAdjacencyBonus&) const;
    std::ostream& Write(std::ostream&, const GameCore::City::YieldPerTerrainType&) const;
    std::istream& Read(std::istream&, GameCore::City::YieldPerTerrainType&) const;
    std::ostream& Write(std::ostream&, const HappinessYield&) const;
    std::istream& Read(std::istream&, HappinessYield&) const;
    std::ostream& Write(std::ostream&, const PlotYield::TerrainModifier&) const;
    std::istream& Read(std::istream&, PlotYield::TerrainModifier&) const;
    std::ostream& Write(std::ostream&, const PlotYield::CityState::ValidTerrain&) const;
    std::istream& Read(std::istream&, PlotYield::CityState::ValidTerrain&) const;
    std::ostream& Write(std::ostream&, const PlotYield::TerrainClassModifier&) const;
    std::istream& Read(std::istream&, PlotYield::TerrainClassModifier&) const;
    std::ostream& Write(std::ostream&, const FoundCity::CityDistricts&) const;
    std::istream& Read(std::istream&, FoundCity::CityDistricts&) const;
    std::ostream& Write(std::ostream&, const GameCore::City::Citizens&) const;
    std::istream& Read(std::istream&, GameCore::City::Citizens&) const;
    void LoadCitizens(std::istream&, GameCore::City::Citizens&) const;
    std::istream& ReadCitizens(std::istream&, GameCore::City::Instance&) const;
    void DiscardCitizensDelta(std::istream&) const;
    std::ostream& Write(std::ostream&, const Tourism::Modifier&) const;
    std::istream& Read(std::istream&, Tourism::Modifier&) const;
    std::ostream& Write(std::ostream&, const GameCore::City::Culture::GreatWorkYield&) const;
    std::istream& Read(std::istream&, GameCore::City::Culture::GreatWorkYield&) const;
    std::ostream& Write(std::ostream&, const GameCore::City::Gold&) const;
    std::istream& Read(std::istream&, GameCore::City::Gold&) const;
    std::ostream& Write(std::ostream&, const GameCore::City::ReligionInCity&) const;
    std::istream& Read(std::istream&, GameCore::City::ReligionInCity&) const;
    std::ostream& Write(std::ostream&, const GameCore::City::Religion&) const;
    std::istream& Read(std::istream&, GameCore::City::Religion&) const;
    std::ostream& Write(std::ostream&, const Relics::Slot&) const;
    std::istream& Read(std::istream&, Relics::Slot&) const;
    std::ostream& Write(std::ostream&, const FeatureAdjustment&) const;
    std::istream& Read(std::istream&, FeatureAdjustment&) const;
    std::ostream& Write(std::ostream&, const GameCore::City::Combat&) const;
    std::istream& Read(std::istream&, GameCore::City::Combat&) const;
    std::ostream& Write(std::ostream&, const GameCore::City::Trade&) const;
    std::istream& Read(std::istream&, GameCore::City::Trade&) const;
    std::ostream& Write(std::ostream&, const GameCore::City::PlayerIdentityPresence&) const;
    std::istream& Read(std::istream&, GameCore::City::PlayerIdentityPresence&) const;
    std::ostream& Write(std::ostream&, const GameCore::City::CulturalIdentity&) const;
    std::istream& Read(std::istream&, GameCore::City::CulturalIdentity&) const;
    std::ostream& Write(std::ostream&, const GameCore::City::FreePowerSource&) const;
    std::istream& Read(std::istream&, GameCore::City::FreePowerSource&) const;
    std::ostream& Write(std::ostream&, const GameCore::City::TemporaryPowerSource&) const;
    std::istream& Read(std::istream&, GameCore::City::TemporaryPowerSource&) const;
    std::ostream& Write(std::ostream&, const GameCore::City::RequiredPowerSource&) const;
    std::istream& Read(std::istream&, GameCore::City::RequiredPowerSource&) const;
    std::ostream& Write(std::ostream&, const GameCore::City::GeneratedPowerSource&) const;
    std::istream& Read(std::istream&, GameCore::City::GeneratedPowerSource&) const;
    std::ostream& Write(std::ostream&, const GameCore::City::Power&) const;
    std::istream& Read(std::istream&, GameCore::City::Power&) const;
};

} // namespace Simulation
