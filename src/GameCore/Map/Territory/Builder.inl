#pragma once

#include "GameCore/Map/Territory/Builder.hpp"
#include "GameCore/Map/Instance.hpp"

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d1bf30
inline GameCore::Map::Instance & Builder::EditParent() {
    return *static_cast<Map::Instance*>(m_pkParent);
}

} // namespace GameCore::Map::Territory
