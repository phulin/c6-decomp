#pragma once
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
namespace GameCore::Map {
inline const GameCore::Map::Route::Portal::AreaInstance::AreaArray & Route::Portal::AreaInstance::GetAreas() const {
    return m_kAreas;
}
}
