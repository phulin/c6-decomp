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

namespace c6::plot_yield {

// Linux XP2 RVA 0x243c600
void Property::ClearValue() {
    bits = 0;
    flags = element_size = 0;
    entries.reset();
    bytes.clear();
}

// Linux XP2 RVA 0x206fd70
void Property::SetValue(Index value) {
    const auto high = bits & 0xffffffff00000000ULL;
    ClearValue();
    bits = high | Hash(value);
}

// Linux XP2 RVA 0x28ec5b0
void Property::SetValue(Hash value) {
    const auto high = bits & 0xffffffff00000000ULL;
    ClearValue();
    bits = high | value;
}

// Linux XP2 RVA 0x28ec590
void Property::Set(Hash value) {
    type = 3;
    modifiers = 0;
    SetValue(value);
}

// Linux XP2 RVA 0x28ec5c0
void Property::SetValue(float value) {
    const auto high = bits & 0xffffffff00000000ULL;
    ClearValue();
    bits = high | std::bit_cast<Hash>(value);
}

// Linux XP2 RVA 0x28ec5a0
void Property::Set(float value) {
    type = 4;
    modifiers = 0;
    SetValue(value);
}

// Linux XP2 RVA 0x2d40380
void Property::SetValue(bool value) {
    const auto high = bits & ~std::uint64_t{0xff};
    ClearValue();
    bits = high | value;
}

// Linux XP2 RVA 0x2d40370
void Property::Set(bool value) {
    type = 1;
    modifiers = 0;
    SetValue(value);
}

// Linux XP2 RVA 0x2d4cf20
void Property::SetValue(std::int64_t value) {
    ClearValue();
    flags = 0x80000000;
    bits = std::uint64_t(value);
}

// Linux XP2 RVA 0x2d4cee0
void Property::Set(std::int64_t value) {
    type = 20;
    modifiers = 0;
    SetValue(value);
}

// Linux XP2 RVA 0x2d4cf40
void Property::SetValue(std::uint64_t value) {
    ClearValue();
    flags = 0x80000000;
    bits = value;
}

// Linux XP2 RVA 0x2d4cef0
void Property::Set(std::uint64_t value) {
    type = 21;
    modifiers = 0;
    SetValue(value);
}

// Linux XP2 RVA 0x2702f20
Hash Property::ValueCount() const { return flags & 0xffffff; }

// Linux XP2 RVA 0x2702d30
Hash Property::GetElementCount() const { return ValueCount(); }

// Linux XP2 RVA 0x2b59b70
Hash Property::ValueSize() const { return element_size; }

// Linux XP2 RVA 0x2b59620
Hash Property::GetElementSize() const { return ValueSize(); }

// Linux XP2 RVA 0x2d4d020
void Property::SetFlags(Hash options) {
    flags |= options & 0xff000000;
}

// The simulator owns a copy of the buffer. Reject counts overlapping the flags.
// Linux XP2 RVA 0x2d4d000
void Property::SetValue(Hash width, Hash count, std::string data, Hash options) {
    if (count > 0xffffff || std::uint64_t(width) * count != data.size())
        throw std::invalid_argument("invalid property buffer");
    ClearValue();
    element_size = width;
    flags = count;
    bytes = std::move(data);
    SetFlags(options | 0x20000000);
}

// Linux XP2 RVA 0x2d4cf60
void Property::SetValue(const char* value, Hash options) {
    if (!value || (flags & 0x01000000) || !*value) return;
    const auto count = std::strlen(value) + 1;
    if (count > 0xffffff) throw std::invalid_argument("property string too long");
    try {
        SetValue(1, Hash(count), std::string(value, count), options | 0x01000000);
    } catch (const std::bad_alloc&) {
        // The native buffer allocation failed. Preserve the prior value.
    }
}

// Linux XP2 RVA 0x2d4cf00
void Property::Set(const char* value) {
    type = 5;
    modifiers = 0;
    SetValue(value, 0);
}

// Linux XP2 RVA 0x26adbe0
const char* Property::AsString() const {
    return (flags & 0x20000000) && type == 5 ? bytes.c_str() : nullptr;
}

} // namespace c6::plot_yield
