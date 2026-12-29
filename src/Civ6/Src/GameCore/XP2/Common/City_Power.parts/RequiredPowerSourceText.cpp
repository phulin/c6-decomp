#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "au/GameCore/City/RequiredPowerSourceText.cpp.h"

namespace GameCore::City {

} // namespace GameCore::City

// Linux XP2 RVA 0x28bfb90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::RequiredPowerSource & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
