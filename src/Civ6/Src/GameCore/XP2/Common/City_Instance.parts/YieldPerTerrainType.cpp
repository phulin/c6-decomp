#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "au/GameCore/City/YieldPerTerrainType.cpp.h"

namespace GameCore::City {

} // namespace GameCore::City

// Linux XP2 RVA 0x2899380
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::YieldPerTerrainType & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
