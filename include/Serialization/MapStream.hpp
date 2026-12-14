#pragma once

#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Map/Instance.hpp"
#include "Serialization/ResourceStream.hpp"

namespace c6::map {

// Bind the same instance and definitions throughout the load. The seven
// manager calls use the current cursor, with no additional length prefix.
struct Stream {
    Instance& map;
    std::span<const Hash> sizes{}, continents{};
    city_operations::Types<ProductionKind::building> buildings{};
    enum class Section { visibility, areas, landmasses, regions, feature_layouts, units, components };
    std::function<bool(Section, const Instance&, std::ostream&)> write_section{};
    std::function<bool(Section, Instance&, std::istream&)> read_section{};

    void WriteSize(std::ostream&, Hash) const;
    Hash ReadSize(std::istream&) const;
    void WriteTerrain(std::ostream&, Id) const;
    Id ReadTerrain(std::istream&) const;
    void WriteFeature(std::ostream&, Id) const;
    Id ReadFeature(std::istream&) const;
    void WriteContinentType(std::ostream&, Id) const;
    Id ReadContinentType(std::istream&) const;

    std::ostream& WriteContinent(std::ostream&, const terrain::Continent&) const;
    std::istream& ReadContinent(std::istream&, terrain::Continent&) const;
    bool WriteAttributes(std::ostream&, const found_city::Plot&, const plot_yield::Plot&) const;
    bool ReadAttributes(std::istream&, found_city::Plot&, plot_yield::Plot&, Id version) const;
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

} // namespace c6::map
