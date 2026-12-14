#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Improvement_YieldsOutsideTerritory : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_ImprovementTypeHash{};
    std::string m_ImprovementType{};

    // Linux XP2 RVA 0x223d8f0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22e1740
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22e1c70
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ImprovementTypeHash; }

    // Linux XP2 RVA 0x289c440
    [[nodiscard]] std::uint32_t GetImprovementTypeHash() const { return m_ImprovementTypeHash; }

    void SetImprovementType(const char * improvementType);
    Improvement_YieldsOutsideTerritory();
    ~Improvement_YieldsOutsideTerritory() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
