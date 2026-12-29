#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/PromiseTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d50170
OStream& operator<<(OStream& stream, const GameCore::PromiseTypes& value) {
    const unsigned int raw = static_cast<unsigned int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d501a0
IStream& operator>>(IStream& stream, GameCore::PromiseTypes& value) {
    unsigned int raw;
    stream >> raw;
    value = static_cast<GameCore::PromiseTypes>(raw);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/UnitAITypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4fc30
OStream& operator<<(OStream& stream, const GameCore::UnitAITypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fc60
IStream& operator>>(IStream& stream, GameCore::UnitAITypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::UnitAITypes>(raw);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/UnitActivityTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4fdb0
OStream& operator<<(OStream& stream, const GameCore::UnitActivityTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fde0
IStream& operator>>(IStream& stream, GameCore::UnitActivityTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::UnitActivityTypes>(raw);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/UnitAutomateTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4fe10
OStream& operator<<(OStream& stream, const GameCore::UnitAutomateTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fe40
IStream& operator>>(IStream& stream, GameCore::UnitAutomateTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::UnitAutomateTypes>(raw);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/UnitOperationDirective.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4fed0
OStream& operator<<(OStream& stream, const GameCore::UnitOperationDirective& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4ff00
IStream& operator>>(IStream& stream, GameCore::UnitOperationDirective& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::UnitOperationDirective>(raw);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/YieldTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4fb70
OStream& operator<<(OStream& stream, const GameCore::YieldTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fba0
IStream& operator>>(IStream& stream, GameCore::YieldTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::YieldTypes>(raw);
    return stream;
}

} // namespace Serialization
