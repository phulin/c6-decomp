#pragma once

#include "c6/initialization/initialization.hpp"
#include "c6/message_stream/property_stream.hpp"

namespace c6::initialization {

struct PlayerPropertyStream {
    Player& player;
    message_stream::PropertyNames names{};
    message_stream::PropertyKeys keys = message_stream::PropertyKeys::names;

    // The player body requests individual names. Its archive variable uses
    // the host stream operators instead, with options zero.
    void WriteProperties(std::ostream&) const;
    void ReadProperties(std::istream&) const;
    plot_yield::PropertyMap& Edit() const;
    void Load(std::istream&) const;
    void LoadDelta(std::istream&) const;
    void DummyLoadDelta(std::istream&) const;
    void Save(std::ostream&) const;
    void SaveDelta(std::ostream&) const;
    void ClearDelta() const;
    void Reset() const;
};

} // namespace c6::initialization
