#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Improvement_InvalidAdjacentFeature : public IProperties {
public:
    std::string m_FeatureType{};
    std::string m_ImprovementType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const Improvement* m_ImprovementReference{};

    // Linux XP2 RVA 0x2297430
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x223be40
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22de690
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2298b50
    void SetFeatureReference(const Feature* featureReference) { m_FeatureReference = featureReference; }
    // Linux XP2 RVA 0x2298b80
    void SetImprovementReference(const Improvement* improvementReference) { m_ImprovementReference = improvementReference; }

    const Feature* m_FeatureReference{};

    // Linux XP2 RVA 0x2a3e4a0
    [[nodiscard]] const Feature* GetFeatureReference() const { return m_FeatureReference; }

    void SetFeatureType(const char * featureType);
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x223bde0
    static void Construct();
    // XP2 declaration 0x227d6d0
    // XP2 declaration 0x227d700
    void Destruct();
    // XP2 declaration 0x231ca80
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
