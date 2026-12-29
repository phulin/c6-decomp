#pragma once
#include "Reconstruction/inc/GameCore/WorldBuilder/City/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
namespace GameCore::WorldBuilder::City {
inline bool ApplyDistrictAttribute(Database::IDatabaseQuery1* pQuery, GameCore::District::Instance*) {
    pQuery->GetText(1);
    return true;
}
}
