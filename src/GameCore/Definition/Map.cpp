#include "GameCore/Definition/Map.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201e50
void Map::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x2201eb0
void Map::SetMapSizeType(const char* mapSizeType) {
    m_MapSizeType = mapSizeType ? mapSizeType : "";
    m_MapSizeTypeHash = mapSizeType ? GameCore::Utilities::MakeHash(mapSizeType) : 0;
}

// Linux XP2 RVA 0x2201ef0
void Map::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x223e600
Map::Map() = default;

// Linux XP2 RVA 0x227dda0
// Linux XP2 RVA 0x227dde0
Map::~Map() = default;

// Linux XP2 RVA 0x231cdd0
void Map::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ce00
const char* Map::GetTypeName() const {
    return m_MapSizeType.c_str();
}

// Linux XP2 RVA 0x2907330
const char* Map::GetMapSizeType() const {
    return m_MapSizeType.c_str();
}

// Linux XP2 RVA 0x295bce0
const char* Map::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
