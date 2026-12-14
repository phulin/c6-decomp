#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Feature_Remove : public IProperties {
public:
    std::string m_FeatureType{};
    std::string m_YieldType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const Feature* m_FeatureReference{};

    // Linux XP2 RVA 0x2292e60
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2234ba0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22cbf20
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2234bb0
    void SetYield(std::int32_t yield) { m_Yield = yield; }
    // Linux XP2 RVA 0x22939c0
    void SetFeatureReference(const Feature* featureReference) { m_FeatureReference = featureReference; }
    // Linux XP2 RVA 0x22939f0
    void SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x21d67b0
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    std::int32_t m_Yield{};

    // Linux XP2 RVA 0x21d67c0
    [[nodiscard]] std::int32_t GetYield() const { return m_Yield; }

    void SetFeatureType(const char * featureType);
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2234b40
    static void Construct();
    // XP2 declaration 0x227bf50
    // XP2 declaration 0x227bf80
    void Destruct();
    // XP2 declaration 0x231bfa0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
