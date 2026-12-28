#pragma once
#include "GameCore/Map/Route/Portal/AreaInstance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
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
