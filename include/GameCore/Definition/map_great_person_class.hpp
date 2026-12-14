#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Map_GreatPersonClass : public IProperties {
public:
    std::string m_GreatPersonClassType{};
    std::string m_MapSizeType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const Map* m_MapSizeReference{};

    // Linux XP2 RVA 0x2299950
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x223e9f0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22e4900
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x223ea00
    void SetMaxWorldInstances(const std::optional<std::int32_t>& maxWorldInstances) { m_MaxWorldInstances = maxWorldInstances; }
    // Linux XP2 RVA 0x2299c70
    void SetGreatPersonClassReference(const GreatPersonClass* greatPersonClassReference) { m_GreatPersonClassReference = greatPersonClassReference; }
    // Linux XP2 RVA 0x2299cf0
    void SetMapSizeReference(const Map* mapSizeReference) { m_MapSizeReference = mapSizeReference; }

    std::optional<std::int32_t> m_MaxWorldInstances{};
    const GreatPersonClass* m_GreatPersonClassReference{};

    // Linux XP2 RVA 0x29d4170
    [[nodiscard]] const GreatPersonClass* GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }
    // Linux XP2 RVA 0x29d4150
    [[nodiscard]] std::optional<std::int32_t> GetMaxWorldInstances() const { return m_MaxWorldInstances; }

    void SetGreatPersonClassType(const char * greatPersonClassType);
    void SetMapSizeType(const char * mapSizeType);
    // XP2 declaration 0x223e990
    static void Construct();
    // XP2 declaration 0x227de90
    // XP2 declaration 0x227dec0
    void Destruct();
    // XP2 declaration 0x231ce10
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
