#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class StartingBoostedCivic : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_Civic{};
    std::string m_Era{};
    const Civic* m_CivicReference{};
    const Era* m_EraReference{};

    // Linux XP2 RVA 0x2291740
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x226f140
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2307630
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2321110
    void SetCivicReference(const Civic* civicReference) { m_CivicReference = civicReference; }
    // Linux XP2 RVA 0x2321140
    void SetEraReference(const Era* eraReference) { m_EraReference = eraReference; }

    // Linux XP2 RVA 0x2b2c540
    [[nodiscard]] const Civic* GetCivicReference() const { return m_CivicReference; }

    void SetCivic(const char * civic);
    void SetEra(const char * era);
    StartingBoostedCivic();
    ~StartingBoostedCivic() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
