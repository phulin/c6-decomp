#include "GameCore/Definition/Map_XP2.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22025b0
void Map_XP2::SetMapSizeType(const char* mapSizeType) {
    m_MapSizeType = mapSizeType ? mapSizeType : "";
    m_MapSizeTypeHash = mapSizeType ? GameCore::Utilities::MakeHash(mapSizeType) : 0;
}

// Linux XP2 RVA 0x223ec10
Map_XP2::Map_XP2() = default;

// Linux XP2 RVA 0x227dee0
// Linux XP2 RVA 0x227df10
Map_XP2::~Map_XP2() = default;

// Linux XP2 RVA 0x231ce40
void Map_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ce70
const char* Map_XP2::GetTypeName() const {
    return m_MapSizeType.c_str();
}

} // namespace GameCore::Definition
