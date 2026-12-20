#pragma once

#include "GameCore/Game/Instance.hpp"

namespace GameCore::Game {

struct Instance::ComponentEntry {
    ComponentEntry();
    ~ComponentEntry();
    ComponentEntry(ComponentEntry&&);
    ComponentEntry(const ComponentEntry&);

    unsigned int m_uiID;
    String::BasicA m_szID;
    CreateComponentFunc m_kCreator;
};

} // namespace GameCore::Game
