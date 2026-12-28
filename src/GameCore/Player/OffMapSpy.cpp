#include "AutoVariableString.hpp"
#include "GameCore/Player/OffMapSpy.hpp"
#include "Types/Vector.inl"
#include "au/GameCore/Player/OffMapSpy.cpp.h"

namespace GameCore::Player {



} // namespace GameCore::Player

// Linux XP2 RVA 0x2af3d40
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::OffMapSpy & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
