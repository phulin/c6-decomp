#pragma once
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::City {
inline AutoVariableString PlayerIdentityPresence::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("ePlayer=%i, xIdentityTotal=%d, bRejectedCity=%d",
        ePlayer, xIdentityTotal.AsFloat(), bRejectedCity);
    return text;
}
}
