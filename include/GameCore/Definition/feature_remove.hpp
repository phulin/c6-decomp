#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Feature_Remove : public IProperties {
public:
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x21d67b0
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    std::int32_t m_Yield{};

    // Linux XP2 RVA 0x21d67c0
    [[nodiscard]] std::int32_t GetYield() const { return m_Yield; }

public:
    // XP2 declaration 0x21f9430
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x21f9450
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2234b40
    static void Construct();
    // XP2 declaration 0x2234ba0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2234bb0
    void SetYield(int32_t yield);
    // XP2 declaration 0x227bf50
    // XP2 declaration 0x227bf80
    void Destruct();
    // XP2 declaration 0x2292e60
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22939c0
    void SetFeatureReference(const GameCore::Definition::Feature * featureReference);
    // XP2 declaration 0x22939f0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x22cbf20
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231bfa0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
