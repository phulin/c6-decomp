#pragma once

#include "GameCore/Reporting/Notification/Manager.hpp"

#include <istream>
#include <ostream>
#include <stdexcept>
#include <type_traits>

namespace Simulation::MessageStream {

// Linux little-endian fields in ordinary message bodies. Strings, arrays,
// object tables and the transport envelope are separate.
template<class T>
concept Scalar = (std::is_integral_v<T> || std::is_enum_v<T>) && sizeof(T) <= 4;

template<Scalar T>
std::ostream& Write(std::ostream& output, T value) {
    auto bits = static_cast<std::uint32_t>(value);
    for (std::size_t i = 0; i < sizeof(T); ++i) {
        output.put(static_cast<char>(bits));
        bits >>= 8;
    }
    if (!output) throw std::runtime_error("message write failed");
    return output;
}

template<Scalar T>
std::istream& Read(std::istream& input, T& value) {
    std::uint32_t bits = 0;
    for (std::size_t i = 0; i < sizeof(T); ++i) {
        const auto byte = input.get();
        if (!input) throw std::runtime_error("short message body");
        bits |= static_cast<std::uint32_t>(byte) << (8 * i);
    }
    value = static_cast<T>(bits);
    return input;
}

// Linux XP2 RVA 0x2c9ac60
inline std::ostream& Write(std::ostream& output, const GameCore::Player::ComponentID& component) {
    Write(output, component.owner);
    Write(output, component.type);
    return Write(output, component.id);
}

// Linux XP2 RVA 0x2c9acc0
inline std::istream& Read(std::istream& input, GameCore::Player::ComponentID& component) {
    GameCore::Player::ComponentID next;
    Read(input, next.owner);
    Read(input, next.type);
    Read(input, next.id);
    component = next;
    return input;
}

// Linux XP2 RVA 0x2c9af20
inline std::ostream& Write(std::ostream& output, const PlotCoord& plot) {
    Write(output, plot.x);
    return Write(output, plot.y);
}

// Linux XP2 RVA 0x2c9af50
inline std::istream& Read(std::istream& input, PlotCoord& plot) {
    Read(input, plot.x);
    return Read(input, plot.y);
}

// A caller has already selected the incoming message class before SetFromBuffer.
template<class Codec, class Message>
// Linux XP2 RVA 0x2d20ec0
void PutInBuffer(std::ostream& out, const Codec& codec, const Message& message) {
    Write(out, message.type);
    codec.PutInBufferBody(out, message);
}

template<class Codec, class Message>
// Linux XP2 RVA 0x2d20ef0
void SetFromBuffer(std::istream& in, const Codec& codec, Message& message) {
    std::uint32_t type;
    Read(in, type);
    codec.SetFromBufferBody(in, message);
}

} // namespace Simulation::MessageStream
