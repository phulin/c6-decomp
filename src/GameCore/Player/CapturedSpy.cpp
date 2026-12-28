#include "Types/Vector.inl"
#include "GameCore/Player/CapturedSpy.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/Player/CapturedSpy.cpp.h"

namespace GameCore::Player {





} // namespace GameCore::Player

// Linux XP2 RVA 0x2af3cf0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CapturedSpy & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
