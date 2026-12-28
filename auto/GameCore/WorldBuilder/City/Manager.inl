#pragma once
#include "GameCore/WorldBuilder/City/Manager.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
namespace GameCore::WorldBuilder::City {
inline Manager::ValueHandlerMap* Manager::GetValueHandlerMap(GameCore::Player::ComponentID::Type eComponentType) {
    switch (static_cast<int>(eComponentType)) {
    case 2: return &m_kCityValueHandlers;
    case 3: return &m_kDistrictValueHandlers;
    default: return nullptr;
    }
}
}
