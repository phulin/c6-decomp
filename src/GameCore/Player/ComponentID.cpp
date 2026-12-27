#include "GameCore/Player/ComponentIDInvalid.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/ComponentIDNotEqual.inl"
#include "GameCore/Player/ComponentIDEquality.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "AutoVariableString.hpp"
#include "au/GameCore/Player/ComponentID.cpp.h"

#include <cstring>

namespace GameCore::Player {













} // namespace GameCore::Player

namespace GameCore::Player {





} // namespace GameCore::Player

// Linux XP2 RVA 0x2d555a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::ComponentID & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
