#include "FixedPointT.inl"
#include "AutoVariableString.hpp"
#include "GameCore/City/PlayerIdentityPresence.hpp"
#include "au/GameCore/City/PlayerIdentityPresence.cpp.h"

namespace GameCore::City {

// Linux XP2 RVA 0x28793f0
AutoVariableString PlayerIdentityPresence::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("ePlayer=%i, xIdentityTotal=%d, bRejectedCity=%d",
        ePlayer, xIdentityTotal.AsFloat(), bRejectedCity);
    return text;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x2877f80
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::PlayerIdentityPresence & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
