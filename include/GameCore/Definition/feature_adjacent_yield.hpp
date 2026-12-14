#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Feature_AdjacentYield : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_YieldChange{};
    std::string m_FeatureType{};
    std::string m_YieldType{};
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x2292ae0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22349d0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22cb3f0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22349e0
    void SetYieldChange(std::int32_t yieldChange) { m_YieldChange = yieldChange; }
    // Linux XP2 RVA 0x2293970
    void SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    // Linux XP2 RVA 0x2bf6ac0
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    // Linux XP2 RVA 0x2bf6ad0
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }

    void SetFeatureType(const char * featureType);
    void SetYieldType(const char * yieldType);
    Feature_AdjacentYield();
    ~Feature_AdjacentYield() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
