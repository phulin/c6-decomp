#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/BeliefYieldTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4fbd0
OStream& operator<<(OStream& stream, const GameCore::BeliefYieldTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fc00
IStream& operator>>(IStream& stream, GameCore::BeliefYieldTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::BeliefYieldTypes>(raw);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/CityOperationTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d50050
OStream& operator<<(OStream& stream, const GameCore::CityOperationTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d50080
IStream& operator>>(IStream& stream, GameCore::CityOperationTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::CityOperationTypes>(raw);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/CityTransferTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4fd50
OStream& operator<<(OStream& stream, const GameCore::CityTransferTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fd80
IStream& operator>>(IStream& stream, GameCore::CityTransferTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::CityTransferTypes>(raw);
    return stream;
}

} // namespace Serialization
