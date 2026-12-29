#pragma once

#include "Civ6/Src/GameCore/Shared/WorldBuilder_City_Manager.h"
namespace GameCore::WorldBuilder::City {
inline uint CommandCreate::GetType() const {
    return 0x390f11b4;
}
}

namespace GameCore::WorldBuilder::City {
inline uint CommandRemove::GetType() const {
    return 0xde59ec7f;
}
}

namespace GameCore::WorldBuilder::City {
inline uint CommandSetPlotOwner::GetType() const {
    return 0xd148249e;
}
}

namespace GameCore::WorldBuilder::City {
inline uint CommandCreateBuilding::GetType() const {
    return 0x5d2ccbe4;
}
}

namespace GameCore::WorldBuilder::City {
inline uint CommandRemoveBuilding::GetType() const {
    return 0x3f6a3bb9;
}
}

namespace GameCore::WorldBuilder::City {
inline uint CommandCreateDistrict::GetType() const {
    return 0x8d82feb7;
}
}

namespace GameCore::WorldBuilder::City {
inline uint CommandRemoveDistrict::GetType() const {
    return 0xefc40eea;
}
}

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
namespace GameCore::WorldBuilder::City {
inline Manager::ValueHandlerMap* Manager::GetValueHandlerMap(GameCore::Player::ComponentID::Type eComponentType) {
    switch (static_cast<int>(eComponentType)) {
    case 2: return &m_kCityValueHandlers;
    case 3: return &m_kDistrictValueHandlers;
    default: return nullptr;
    }
}
}
