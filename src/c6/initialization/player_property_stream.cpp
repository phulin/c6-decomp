#include "c6/auto_variable.hpp"
#include "c6/initialization/player_property_stream.hpp"

#include <bit>
#include <cstring>
#include <new>
#include <stdexcept>
#include <utility>

namespace c6::initialization {

// Host virtual calls in the Player body at 0x2b4f429 and 0x2b50096.
void PlayerPropertyStream::WriteProperties(std::ostream& out) const {
    message_stream::WriteProperties(out, player.GetDynamicProperties(), keys, names);
}

void PlayerPropertyStream::ReadProperties(std::istream& in) const {
    message_stream::ReadProperties(in, Edit(), names);
}

// Linux XP2 RVA 0x243b3d0
plot_yield::PropertyMap& PlayerPropertyStream::Edit() const {
    return FAutoVariable<plot_yield::PropertyMap>::Edit(player.properties, [this](auto& value) {
        if (player.dirty_properties) player.dirty_properties->insert(&value);
    });
}

// Linux XP2 RVA 0x2b491d0
void PlayerPropertyStream::Load(std::istream& in) const {
    message_stream::ReadProperties(in, player.properties, names);
}

// Linux XP2 RVA 0x2b491e0
void PlayerPropertyStream::LoadDelta(std::istream& in) const {
    Load(in);
}

// Linux XP2 RVA 0x2b491f0
void PlayerPropertyStream::DummyLoadDelta(std::istream& in) const {
    FAutoVariable<plot_yield::PropertyMap>::DummyLoadDelta([&](auto& discard) {
        message_stream::ReadProperties(in, discard);
    });
}

// Linux XP2 RVA 0x2b49240
void PlayerPropertyStream::Save(std::ostream& out) const {
    message_stream::WriteProperties(out, player.properties, message_stream::PropertyKeys::hashes);
}

// Linux XP2 RVA 0x2b49250
void PlayerPropertyStream::SaveDelta(std::ostream& out) const {
    Save(out);
}

// Linux XP2 RVA 0x2b49260
void PlayerPropertyStream::ClearDelta() const {}

// Linux XP2 RVA 0x2b49a00
void PlayerPropertyStream::Reset() const {
    player.properties.clear();
}

} // namespace c6::initialization
