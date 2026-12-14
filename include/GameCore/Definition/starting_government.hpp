#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class StartingGovernment : public IProperties {
public:
    std::string m_Era{};
    std::string m_Government{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const Era* m_EraReference{};

    // Linux XP2 RVA 0x2291e70
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x226fd40
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2308230
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x226fd50
    void SetIsChange(bool change) { m_Change = change; }
    // Linux XP2 RVA 0x23212f0
    void SetEraReference(const Era* eraReference) { m_EraReference = eraReference; }
    // Linux XP2 RVA 0x2321320
    void SetGovernmentReference(const Government* governmentReference) { m_GovernmentReference = governmentReference; }

    bool m_Change{};
    const Government* m_GovernmentReference{};

    // Linux XP2 RVA 0x2b2c4a0
    [[nodiscard]] const Government* GetGovernmentReference() const { return m_GovernmentReference; }
    // Linux XP2 RVA 0x2b2c4b0
    [[nodiscard]] bool IsChange() const { return m_Change; }

    void SetEra(const char * era);
    void SetGovernment(const char * government);
    // XP2 declaration 0x226fce0
    static void Construct();
    // XP2 declaration 0x2280780
    // XP2 declaration 0x22807b0
    void Destruct();
    // XP2 declaration 0x231e6e0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
