#include "GameCore/Definition/map_great_person_class.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2202420
void Map_GreatPersonClass::SetGreatPersonClassType(const char* greatPersonClassType) {
    m_GreatPersonClassType = greatPersonClassType ? greatPersonClassType : "";
}

// Linux XP2 RVA 0x2202440
void Map_GreatPersonClass::SetMapSizeType(const char* mapSizeType) {
    m_MapSizeType = mapSizeType ? mapSizeType : "";
}

// Linux XP2 RVA 0x223e990
Map_GreatPersonClass::Map_GreatPersonClass() = default;

// Linux XP2 RVA 0x227de90
// Linux XP2 RVA 0x227dec0
Map_GreatPersonClass::~Map_GreatPersonClass() = default;

// Linux XP2 RVA 0x231ce10
void Map_GreatPersonClass::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
