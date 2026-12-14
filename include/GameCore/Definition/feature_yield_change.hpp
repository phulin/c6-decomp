#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Feature_YieldChange : public IProperties {
public:
    std::string m_FeatureType{};
    std::string m_YieldType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x2293650
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2234f30
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22cd270
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2234f40
    void SetYieldChange(std::int32_t yieldChange) { m_YieldChange = yieldChange; }
    // Linux XP2 RVA 0x21d6760
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }
    // Linux XP2 RVA 0x2293a40
    void SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    std::uint32_t m_FeatureTypeHash{};
    std::uint32_t m_YieldTypeHash{};
    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x2bf6a40
    [[nodiscard]] std::uint32_t GetFeatureTypeHash() const { return m_FeatureTypeHash; }
    // Linux XP2 RVA 0x21d6750
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }
    // Linux XP2 RVA 0x2bf6a50
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const { return m_YieldTypeHash; }

    void SetFeatureType(const char * featureType);
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2234ed0
    static void Construct();
    // XP2 declaration 0x227c040
    // XP2 declaration 0x227c070
    void Destruct();
    // XP2 declaration 0x231c070
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
