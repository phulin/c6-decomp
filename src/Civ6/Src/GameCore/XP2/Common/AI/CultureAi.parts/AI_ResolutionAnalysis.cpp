#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionBestOption.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameCore/AI/ResolutionAnalysis.cpp.h"

#include <algorithm>

// Linux XP2 RVA 0x202a650
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::ResolutionAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
