#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GreatWork_YieldChange : public IProperties {
public:
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x2059300
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x20592f0
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }

public:
    // XP2 declaration 0x21fe280
    void SetGreatWorkType(const char * greatWorkType);
    // XP2 declaration 0x21fe2a0
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2239640
    static void Construct();
    // XP2 declaration 0x22396a0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22396b0
    void SetYieldChange(int32_t yieldChange);
    // XP2 declaration 0x227d090
    // XP2 declaration 0x227d0c0
    void Destruct();
    // XP2 declaration 0x22965a0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2296a30
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x22da3b0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c850
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
