#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Map_GreatPersonClass.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Map.hpp"

// Linux XP2 RVA 0x223e9f0
void GameCore::Definition::Map_GreatPersonClass::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2299950
int32 GameCore::Definition::Map_GreatPersonClass::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22e4900
void GameCore::Definition::Map_GreatPersonClass::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2202420
void Map_GreatPersonClass::SetGreatPersonClassType(const char * greatPersonClassType) {
    if (greatPersonClassType) {
        m_GreatPersonClassType = greatPersonClassType;
    } else {
        m_GreatPersonClassType.Empty();
    }
}

// Linux XP2 RVA 0x2202440
void Map_GreatPersonClass::SetMapSizeType(const char * mapSizeType) {
    if (mapSizeType) {
        m_MapSizeType = mapSizeType;
    } else {
        m_MapSizeType.Empty();
    }
}

// Linux XP2 RVA 0x2299c70
void Map_GreatPersonClass::SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference) { m_GreatPersonClassReference = greatPersonClassReference; }

// Linux XP2 RVA 0x2299cf0
void Map_GreatPersonClass::SetMapSizeReference(const GameCore::Definition::Map * mapSizeReference) { m_MapSizeReference = mapSizeReference; }

// Linux XP2 RVA 0x231ce10
void Map_GreatPersonClass::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x29d4170
const GameCore::Definition::GreatPersonClass * Map_GreatPersonClass::GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }

// Linux XP2 RVA 0x223e990
Map_GreatPersonClass::Map_GreatPersonClass() = default;

// Linux XP2 RVA 0x227de90
// Linux XP2 RVA 0x227dec0
Map_GreatPersonClass::~Map_GreatPersonClass() = default;

// Linux XP2 RVA 0x29d4150
GameCore::Optional<int> Map_GreatPersonClass::GetMaxWorldInstances() const {
    return m_MaxWorldInstances;
}

// Linux XP2 RVA 0x223ea00
void Map_GreatPersonClass::SetMaxWorldInstances(const GameCore::Optional<int> & maxWorldInstances) {
    m_MaxWorldInstances = maxWorldInstances;
}

} // namespace GameCore::Definition
