#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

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

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetCivicReference(const Civic* civicReference);
    void SetEraReference(const Era* eraReference);

    [[nodiscard]] const Civic* GetCivicReference() const;

    void SetCivic(const char * civic);
    void SetEra(const char * era);
    StartingBoostedCivic();
    ~StartingBoostedCivic() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
