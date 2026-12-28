#include "FixedPointT.inl"
#include "AutoVariableString.hpp"
#include "GameCore/City/PlayerIdentityPresence.hpp"
#include "au/GameCore/City/PlayerIdentityPresence.cpp.h"

namespace GameCore::City {



} // namespace GameCore::City

// Linux XP2 RVA 0x2877f80
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::PlayerIdentityPresence & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
