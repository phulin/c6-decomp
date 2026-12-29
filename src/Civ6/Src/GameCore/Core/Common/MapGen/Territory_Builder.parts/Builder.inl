#pragma once

#include "Civ6/Src/GameCore/Core/Common/MapGen/Territory_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d1bf30
inline GameCore::Map::Instance & Builder::EditParent() {
    return *static_cast<Map::Instance*>(m_pkParent);
}

} // namespace GameCore::Map::Territory
