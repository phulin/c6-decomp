#pragma once

#include "c6/plot_yield/plot_yield.hpp"

#include <iosfwd>

namespace c6::message_stream {

// The optional host manager resolves names for option 1 and registers incoming
// names independently of the numeric key saved in the stream.
struct PropertyNames {
    std::function<std::string(std::uint32_t)> find{};
    std::function<void(const char*)> register_key{};
};
enum class PropertyKeys { hashes, empty_names, names };

void WriteProperties(std::ostream&, const plot_yield::PropertyMap&, PropertyKeys, const PropertyNames& = {});
void ReadProperties(std::istream&, plot_yield::PropertyMap&, const PropertyNames& = {});
void WriteAttributes(std::ostream&, const plot_yield::PropertyMap&, const plot_yield::PropertyMap& arrays);
void ReadAttributes(std::istream&, plot_yield::PropertyMap&, plot_yield::PropertyMap& arrays);

} // namespace c6::message_stream
