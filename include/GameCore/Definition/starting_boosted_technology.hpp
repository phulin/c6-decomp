#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class StartingBoostedTechnology : public IProperties {
public:
    std::string m_Era{};
    std::string m_Technology{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const Era* m_EraReference{};

    // Linux XP2 RVA 0x22921f0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x226f3b0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2307930
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2321170
    void SetEraReference(const Era* eraReference) { m_EraReference = eraReference; }
    // Linux XP2 RVA 0x23211a0
    void SetTechnologyReference(const Technology* technologyReference) { m_TechnologyReference = technologyReference; }

    const Technology* m_TechnologyReference{};

    // Linux XP2 RVA 0x2b2c580
    [[nodiscard]] const Technology* GetTechnologyReference() const { return m_TechnologyReference; }

    void SetEra(const char * era);
    void SetTechnology(const char * technology);
    // XP2 declaration 0x226f350
    static void Construct();
    // XP2 declaration 0x2280680
    // XP2 declaration 0x22806b0
    void Destruct();
    // XP2 declaration 0x231e650
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
