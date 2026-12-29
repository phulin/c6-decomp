#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "au/GameCore/AI/CityReligionAnalysis.cpp.h"

namespace GameCore::AI {

} // namespace GameCore::AI

// Linux XP2 RVA 0x2171ff0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CityReligionAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
