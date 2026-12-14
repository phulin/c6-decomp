#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class NamedSeaCivilization : public IProperties {
public:
    std::string m_NamedSeaType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x229a4d0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2240b80
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22ece50
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x229a540
    void SetNamedSeaReference(const NamedSea* namedSeaReference) { m_NamedSeaReference = namedSeaReference; }

    std::string m_CivilizationType{};
    const NamedSea* m_NamedSeaReference{};

    // Linux XP2 RVA 0x2df2f50
    [[nodiscard]] const char* GetCivilizationType() const { return m_CivilizationType.c_str(); }
    // Linux XP2 RVA 0x2df2f60
    [[nodiscard]] const NamedSea* GetNamedSeaReference() const { return m_NamedSeaReference; }

    void SetCivilizationType(const char * civilizationType);
    void SetNamedSeaType(const char * namedSeaType);
    // XP2 declaration 0x2240b20
    static void Construct();
    // XP2 declaration 0x227e5f0
    // XP2 declaration 0x227e620
    void Destruct();
    // XP2 declaration 0x231d2c0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
