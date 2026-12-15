#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Improvement_YieldsOutsideTerritory : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_ImprovementTypeHash{};
    std::string m_ImprovementType{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    [[nodiscard]] std::uint32_t GetImprovementTypeHash() const;

    void SetImprovementType(const char * improvementType);
    Improvement_YieldsOutsideTerritory();
    ~Improvement_YieldsOutsideTerritory() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
