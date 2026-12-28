#pragma once
#include "GameCore/City/PlayerIdentityPresence.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::City {
inline AutoVariableString PlayerIdentityPresence::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("ePlayer=%i, xIdentityTotal=%d, bRejectedCity=%d",
        ePlayer, xIdentityTotal.AsFloat(), bRejectedCity);
    return text;
}
}
