#pragma once

#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Map/Instance.hpp"
#include "Serialization/ResourceStream.hpp"
#include "Serialization/TradeGraphStream.hpp"

namespace Simulation::Map {

// Bind the same instance and definitions throughout the load. The three
// manager calls use the current cursor, with no additional length prefix.
struct Stream {
    GameCore::Map::Instance& map;
    std::span<const Hash> sizes{}, continents{};
    CityOperations::Types<ProductionKind::building> buildings{};
    enum class Section { visibility, units, components };
    std::function<bool(Section, const GameCore::Map::Instance&, std::ostream&)> write_section{};
    std::function<bool(Section, GameCore::Map::Instance&, std::istream&)> read_section{};

    void WriteSize(std::ostream&, Hash) const;
    Hash ReadSize(std::istream&) const;
    void WriteTerrain(std::ostream&, Id) const;
    Id ReadTerrain(std::istream&) const;
    void WriteFeature(std::ostream&, Id) const;
    Id ReadFeature(std::istream&) const;
    void WriteContinentType(std::ostream&, Id) const;
    Id ReadContinentType(std::istream&) const;

    std::ostream& WriteContinent(std::ostream&, const GameCore::Map::Continent::Instance&) const;
    std::istream& ReadContinent(std::istream&, GameCore::Map::Continent::Instance&) const;
    bool WriteAttributes(std::ostream&, const GameCore::Map::Plot::CityAttributes&, const PlotYield::Plot&) const;
    bool ReadAttributes(std::istream&, GameCore::Map::Plot::CityAttributes&, PlotYield::Plot&, Id version) const;
    bool WritePlot(std::ostream&, Id index) const;
    bool ReadPlot(std::istream&, Id index, Id version) const;
    std::ostream& WritePlots(std::ostream&) const;
    std::istream& ReadPlots(std::istream&) const;
    bool Write(std::ostream&) const;
    bool Read(std::istream&) const;
};

struct PlotRecord {
    const Stream& stream;
    Id index;
};

std::ostream& operator<<(std::ostream&, PlotRecord);
std::istream& operator>>(std::istream&, PlotRecord);
std::ostream& operator<<(std::ostream&, const Stream&);
std::istream& operator>>(std::istream&, const Stream&);

} // namespace Simulation::Map

namespace Serialization {

OStream& operator<<(OStream&, const GameCore::Map::Area::Container&);
IStream& operator>>(IStream&, GameCore::Map::Area::Container&);
OStream& operator<<(OStream&, const GameCore::Map::Area::Instance&);
OStream& operator<<(OStream&, const GameCore::Map::Landmass::Container&);
IStream& operator>>(IStream&, GameCore::Map::Landmass::Container&);
OStream& operator<<(OStream&, const GameCore::Map::Landmass::Instance&);
IStream& operator>>(IStream&, GameCore::Map::Landmass::Instance&);
OStream& operator<<(OStream&, const GameCore::Map::Region::Container&);
IStream& operator>>(IStream&, GameCore::Map::Region::Container&);
OStream& operator<<(OStream&, const GameCore::Map::Region::Instance&);
IStream& operator>>(IStream&, GameCore::Map::Region::Instance&);
OStream& operator<<(OStream&, const GameCore::Map::Region::Chokepoint&);
IStream& operator>>(IStream&, GameCore::Map::Region::Chokepoint&);
OStream& operator<<(OStream&, const GameCore::Map::FeatureLayout&);
IStream& operator>>(IStream&, GameCore::Map::FeatureLayout&);
OStream& operator<<(OStream&, const GameCore::Map::FeaturePlots&);
IStream& operator>>(IStream&, GameCore::Map::FeaturePlots&);

} // namespace Serialization
