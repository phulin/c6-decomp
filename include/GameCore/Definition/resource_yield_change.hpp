#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Resource_YieldChange : public IProperties {
public:
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x21d6860
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x21d6850
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }

public:
    // XP2 declaration 0x2216720
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x2216740
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x226cf90
    static void Construct();
    // XP2 declaration 0x226cff0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226d000
    void SetYieldChange(int32_t yieldChange);
    // XP2 declaration 0x227ff80
    // XP2 declaration 0x227ffb0
    void Destruct();
    // XP2 declaration 0x22ff6f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231dfb0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x2320190
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x23205d0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
};
}
