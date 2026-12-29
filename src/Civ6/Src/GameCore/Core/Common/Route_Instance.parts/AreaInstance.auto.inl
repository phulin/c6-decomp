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
namespace GameCore::Map::Route::Portal {
inline bool AreaInstance::LinksArea(const GameCore::Map::Area::Instance* area) const {
    for (const auto* linked : m_kAreas) {
        if (linked == area) return true;
    }
    return false;
}
}
namespace GameCore::Map::Route::Portal {
inline bool AreaInstance::LinksAnyArea(const AreaArray& other) const {
    for (const auto* area : m_kAreas) {
        for (const auto* candidate : other) {
            if (area == candidate) return true;
        }
    }
    return false;
}
}
namespace GameCore::Map::Route::Portal {
inline void AreaInstance::AddArea(const GameCore::Map::Area::Instance* area) {
    AreaArray::base_type& areas = m_kAreas;
    areas.push_back(area);
}
}
