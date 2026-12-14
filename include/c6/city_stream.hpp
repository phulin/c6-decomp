#pragma once

#include "c6/city_transfer/city_transfer.hpp"
#include "c6/production_stream.hpp"
#include "c6/message_stream/property_stream.hpp"
#include "c6/tourism/tourism.hpp"

namespace c6 {

// Bind the same transfer and Great Work state used by the game's city manager.
// The record must have a live CityYields and the saved owner's religion view.
struct CityStream {
    using Id = std::int32_t;
    using Hashes = std::span<const std::uint32_t>;
    struct State {
        found_city::Record& record;
        city_transfer::State& transfer;
        relics::Buildings& works;
    };

    ProductionStream production;
    Hashes yields, terrains, resources;
    Hashes improvements{}, religions{}, eras{}, person_classes{}, happiness{}, loyalty{};
    std::span<const UnitBuildingPrerequisite> prerequisites{};
    // Attributes precede districts. Typed properties follow power.
    enum class MapKind { attributes, properties };
    std::function<void(std::ostream&, MapKind, const found_city::Record&)> write_map{};
    std::function<void(std::istream&, MapKind, found_city::Record&)> read_map{};
    message_stream::PropertyNames property_names{};

    std::ostream& Write(std::ostream&, const State&) const;
    std::istream& Read(std::istream&, State&) const;
    void LoadArchive(std::istream&, State&) const;
    void ResetCache(CityYields&) const;
    std::ostream& WriteCulture(std::ostream&, const State&) const;
    std::istream& ReadCulture(std::istream&, State&) const;
    std::ostream& WriteGrowth(std::ostream&, const State&) const;
    std::istream& ReadGrowth(std::istream&, State&) const;
    std::ostream& WriteResources(std::ostream&, const found_city::Record&) const;
    std::istream& ReadResources(std::istream&, found_city::Record&) const;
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
    std::ostream& Write(std::ostream&, const plot_yield::DynamicAdjacencyBonus&) const;
    std::istream& Read(std::istream&, plot_yield::DynamicAdjacencyBonus&) const;
    std::ostream& Write(std::ostream&, const TerrainYield&) const;
    std::istream& Read(std::istream&, TerrainYield&) const;
    std::ostream& Write(std::ostream&, const HappinessYield&) const;
    std::istream& Read(std::istream&, HappinessYield&) const;
    std::ostream& Write(std::ostream&, const plot_yield::TerrainModifier&) const;
    std::istream& Read(std::istream&, plot_yield::TerrainModifier&) const;
    std::ostream& Write(std::ostream&, const plot_yield::CityState::ValidTerrain&) const;
    std::istream& Read(std::istream&, plot_yield::CityState::ValidTerrain&) const;
    std::ostream& Write(std::ostream&, const plot_yield::TerrainClassModifier&) const;
    std::istream& Read(std::istream&, plot_yield::TerrainClassModifier&) const;
    std::ostream& Write(std::ostream&, const found_city::CityDistricts&) const;
    std::istream& Read(std::istream&, found_city::CityDistricts&) const;
    std::ostream& Write(std::ostream&, const CityCitizens&) const;
    std::istream& Read(std::istream&, CityCitizens&) const;
    void LoadCitizens(std::istream&, CityCitizens&) const;
    std::istream& ReadCitizens(std::istream&, found_city::Record&) const;
    void DiscardCitizensDelta(std::istream&) const;
    std::ostream& Write(std::ostream&, const tourism::Modifier&) const;
    std::istream& Read(std::istream&, tourism::Modifier&) const;
    std::ostream& Write(std::ostream&, const CityCulture::GreatWorkYield&) const;
    std::istream& Read(std::istream&, CityCulture::GreatWorkYield&) const;
    std::ostream& Write(std::ostream&, const CityGold&) const;
    std::istream& Read(std::istream&, CityGold&) const;
    std::ostream& Write(std::ostream&, const religion::ReligionInCity&) const;
    std::istream& Read(std::istream&, religion::ReligionInCity&) const;
    std::ostream& Write(std::ostream&, const religion::CityReligion&) const;
    std::istream& Read(std::istream&, religion::CityReligion&) const;
    std::ostream& Write(std::ostream&, const relics::Slot&) const;
    std::istream& Read(std::istream&, relics::Slot&) const;
    std::ostream& Write(std::ostream&, const FeatureAdjustment&) const;
    std::istream& Read(std::istream&, FeatureAdjustment&) const;
    std::ostream& Write(std::ostream&, const CityCombat&) const;
    std::istream& Read(std::istream&, CityCombat&) const;
    std::ostream& Write(std::ostream&, const trade::CityTrade&) const;
    std::istream& Read(std::istream&, trade::CityTrade&) const;
    std::ostream& Write(std::ostream&, const identity::Presence&) const;
    std::istream& Read(std::istream&, identity::Presence&) const;
    std::ostream& Write(std::ostream&, const identity::CulturalIdentity&) const;
    std::istream& Read(std::istream&, identity::CulturalIdentity&) const;
    std::ostream& Write(std::ostream&, const FreePowerSource&) const;
    std::istream& Read(std::istream&, FreePowerSource&) const;
    std::ostream& Write(std::ostream&, const TemporaryPowerSource&) const;
    std::istream& Read(std::istream&, TemporaryPowerSource&) const;
    std::ostream& Write(std::ostream&, const RequiredPowerSource&) const;
    std::istream& Read(std::istream&, RequiredPowerSource&) const;
    std::ostream& Write(std::ostream&, const GeneratedPowerSource&) const;
    std::istream& Read(std::istream&, GeneratedPowerSource&) const;
    std::ostream& Write(std::ostream&, const CityPower&) const;
    std::istream& Read(std::istream&, CityPower&) const;
};

} // namespace c6
