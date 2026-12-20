#include "GameCore/Utilities/WeightedVectorStream.hpp"

namespace Serialization {

// Linux XP2 RVA 0x2c9aba0
OStream& operator<<(OStream& out, const GameCore::PlayerTypes& player) {
    return out << static_cast<int>(player);
}

// Linux XP2 RVA 0x2c9abd0
IStream& operator>>(IStream& in, GameCore::PlayerTypes& player) {
    int word{};
    in >> word;
    player = static_cast<GameCore::PlayerTypes>(word);
    return in;
}

} // namespace Serialization

namespace GameCore::Utilities {

// Linux XP2 RVA 0x282a330
Serialization::OStream& operator<<(Serialization::OStream& out,
                                   const WeightedVector<PlayerTypes, 1>::WeightedElement& row) {
    row.Write(out);
    return out;
}

// Linux XP2 RVA 0x282b770
Serialization::IStream& operator>>(Serialization::IStream& in,
                                   WeightedVector<PlayerTypes, 1>::WeightedElement& row) {
    row.Read(in);
    return in;
}

} // namespace GameCore::Utilities
