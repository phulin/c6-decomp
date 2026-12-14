#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Feature_YieldChange : public IProperties {
public:
    std::uint32_t m_FeatureTypeHash{};
    std::uint32_t m_YieldTypeHash{};
    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x2bf6a40
    [[nodiscard]] std::uint32_t GetFeatureTypeHash() const { return m_FeatureTypeHash; }
    // Linux XP2 RVA 0x21d6750
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }
    // Linux XP2 RVA 0x2bf6a50
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const { return m_YieldTypeHash; }

public:
    // XP2 declaration 0x21d6760
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x21f9800
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x21f9840
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2234ed0
    static void Construct();
    // XP2 declaration 0x2234f30
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2234f40
    void SetYieldChange(int32_t yieldChange);
    // XP2 declaration 0x227c040
    // XP2 declaration 0x227c070
    void Destruct();
    // XP2 declaration 0x2293650
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2293a40
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x22cd270
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c070
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
