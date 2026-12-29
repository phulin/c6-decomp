#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/GreatWorkListIndex.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4fff0
OStream& operator<<(OStream& stream, const GameCore::GreatWorkListIndex& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d50020
IStream& operator>>(IStream& stream, GameCore::GreatWorkListIndex& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::GreatWorkListIndex>(raw);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/GreatWorkObjectTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4ff90
OStream& operator<<(OStream& stream, const GameCore::GreatWorkObjectTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4ffc0
IStream& operator>>(IStream& stream, GameCore::GreatWorkObjectTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::GreatWorkObjectTypes>(raw);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/GreatWorkSlotTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4ff30
OStream& operator<<(OStream& stream, const GameCore::GreatWorkSlotTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4ff60
IStream& operator>>(IStream& stream, GameCore::GreatWorkSlotTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::GreatWorkSlotTypes>(raw);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/HiddenVisibilityTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4fe70
OStream& operator<<(OStream& stream, const GameCore::HiddenVisibilityTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fea0
IStream& operator>>(IStream& stream, GameCore::HiddenVisibilityTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::HiddenVisibilityTypes>(raw);
    return stream;
}

} // namespace Serialization
