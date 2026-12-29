#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "au/GameCore/City/TemporaryPowerSourceText.cpp.h"

namespace GameCore::City {

} // namespace GameCore::City

// Linux XP2 RVA 0x28bfb40
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::TemporaryPowerSource & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
