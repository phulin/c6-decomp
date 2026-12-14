#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class StartingCivic : public IProperties {
public:
    std::string m_Civic{};
    std::string m_Era{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const Era* m_EraReference{};

    // Linux XP2 RVA 0x22892e0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x226fad0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2307f30
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2321290
    void SetCivicReference(const Civic* civicReference) { m_CivicReference = civicReference; }
    // Linux XP2 RVA 0x23212c0
    void SetEraReference(const Era* eraReference) { m_EraReference = eraReference; }

    const Civic* m_CivicReference{};

    // Linux XP2 RVA 0x2b2c4f0
    [[nodiscard]] const Civic* GetCivicReference() const { return m_CivicReference; }

    void SetCivic(const char * civic);
    void SetEra(const char * era);
    // XP2 declaration 0x226fa70
    static void Construct();
    // XP2 declaration 0x2280730
    // XP2 declaration 0x2280760
    void Destruct();
    // XP2 declaration 0x231e6b0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
