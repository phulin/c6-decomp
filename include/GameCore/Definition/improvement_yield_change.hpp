#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Improvement_YieldChange : public IProperties {
public:
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x21d5db0
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x21d5da0
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }

public:
    // XP2 declaration 0x2201050
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x2201070
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x223d630
    static void Construct();
    // XP2 declaration 0x223d690
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x223d6a0
    void SetYieldChange(int32_t yieldChange);
    // XP2 declaration 0x227da20
    // XP2 declaration 0x227da50
    void Destruct();
    // XP2 declaration 0x22986d0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2299000
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x2299030
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x22e1420
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231cbf0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
