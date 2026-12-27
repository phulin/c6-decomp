// Overload resolution instantiates the promise pair parameter types.
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "Serialization/Functions.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.inl"
#include "FixedPointT.inl"
#include "au/Serialization/FixedPoint.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2c9afe0
OStream& operator<<(OStream& out, const GameCore::FixedPoint& value) {
    out << value.GetRaw();
    return out;
}

// Linux XP2 RVA 0x2c9b010
IStream& operator>>(IStream& in, GameCore::FixedPoint& value) {
    int raw;
    in >> raw;
    value.SetRaw(raw);
    return in;
}

} // namespace Serialization
