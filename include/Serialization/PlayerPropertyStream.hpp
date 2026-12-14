#pragma once

#include "GameCore/Game/Initialization.hpp"
#include "Serialization/PropertyStream.hpp"

namespace Simulation::Initialization {

struct PlayerPropertyStream {
    GameCore::Player::Instance& player;
    MessageStream::PropertyNames names{};
    MessageStream::PropertyKeys keys = MessageStream::PropertyKeys::names;

    // The player body requests individual names. Its archive variable uses
    // the host stream operators instead, with options zero.
    void WriteProperties(std::ostream&) const;
    void ReadProperties(std::istream&) const;
    PlotYield::PropertyMap& Edit() const;
    void Load(std::istream&) const;
    void LoadDelta(std::istream&) const;
    void DummyLoadDelta(std::istream&) const;
    void Save(std::ostream&) const;
    void SaveDelta(std::ostream&) const;
    void ClearDelta() const;
    void Reset() const;
};

} // namespace Simulation::Initialization
