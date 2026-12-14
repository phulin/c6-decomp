#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Feature_AdjacentYield : public IProperties {
public:
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x2bf6ac0
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x2bf6ad0
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }

public:
    // XP2 declaration 0x21f9220
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x21f9240
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2234970
    static void Construct();
    // XP2 declaration 0x22349d0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22349e0
    void SetYieldChange(int32_t yieldChange);
    // XP2 declaration 0x227beb0
    // XP2 declaration 0x227bee0
    void Destruct();
    // XP2 declaration 0x2292ae0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2293970
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x22cb3f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231bf30
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
