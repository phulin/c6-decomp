#pragma once

#include "Simulation/PlotYield/PropertyMap.hpp"

#include <iosfwd>

namespace Simulation::MessageStream {

// The optional host manager resolves names for option 1 and registers incoming
// names independently of the numeric key saved in the stream.
struct PropertyNames {
    std::function<std::string(std::uint32_t)> find{};
    std::function<void(const char*)> register_key{};
};
PropertyNames DefaultPropertyNames();
enum class PropertyKeys { hashes, empty_names, names };

void WriteProperties(std::ostream&, const PlotYield::PropertyMap&, PropertyKeys, const PropertyNames& = {});
void ReadProperties(std::istream&, PlotYield::PropertyMap&, const PropertyNames& = {});
void WriteProperties(std::ostream&, const Data::TypedVariantVectorMap&, PropertyKeys, const PropertyNames&);
void ReadProperties(std::istream&, Data::TypedVariantVectorMap&, const PropertyNames&);
void WriteAttributes(std::ostream&, const PlotYield::PropertyMap&, const PlotYield::PropertyMap& arrays);
void ReadAttributes(std::istream&, PlotYield::PropertyMap&, PlotYield::PropertyMap& arrays);

} // namespace Simulation::MessageStream
