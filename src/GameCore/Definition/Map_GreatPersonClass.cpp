#include "GameCore/Definition/Map_GreatPersonClass.hpp"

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


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2299950
    [[nodiscard]] std::int32_t Map_GreatPersonClass::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x223e9f0
    void Map_GreatPersonClass::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22e4900
    void Map_GreatPersonClass::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x223ea00
    void Map_GreatPersonClass::SetMaxWorldInstances(const std::optional<std::int32_t>& maxWorldInstances) { m_MaxWorldInstances = maxWorldInstances; }

    // Linux XP2 RVA 0x2299c70
    void Map_GreatPersonClass::SetGreatPersonClassReference(const GreatPersonClass* greatPersonClassReference) { m_GreatPersonClassReference = greatPersonClassReference; }

    // Linux XP2 RVA 0x2299cf0
    void Map_GreatPersonClass::SetMapSizeReference(const Map* mapSizeReference) { m_MapSizeReference = mapSizeReference; }

    // Linux XP2 RVA 0x29d4170
    [[nodiscard]] const GreatPersonClass* Map_GreatPersonClass::GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }

    // Linux XP2 RVA 0x29d4150
    [[nodiscard]] std::optional<std::int32_t> Map_GreatPersonClass::GetMaxWorldInstances() const { return m_MaxWorldInstances; }

}
