#pragma once

#include "c6/plot_yield.hpp"

#include <iosfwd>

namespace c6::message_stream {

// Host serialization adapters. The city and unit writers request names,
// while plots use bare hashes. No host name registry is attached here.
enum class PropertyKeys { hashes, empty_names };

void WriteProperties(std::ostream&, const plot_yield::PropertyMap&, PropertyKeys);
void ReadProperties(std::istream&, plot_yield::PropertyMap&);
void WriteAttributes(std::ostream&, const plot_yield::PropertyMap&);
void ReadAttributes(std::istream&, plot_yield::PropertyMap&);

} // namespace c6::message_stream
