#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Government_XP2 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GovernmentTypeHash{};
    std::int32_t m_Favor{};
    std::string m_GovernmentType{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetFavor(std::int32_t favor);

    [[nodiscard]] std::int32_t GetFavor() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetGovernmentType(const char * governmentType);
    Government_XP2();
    ~Government_XP2() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
