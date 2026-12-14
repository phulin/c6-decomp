#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Resource_Harvest : public IProperties {
public:
    const Technology* m_PrereqTechReference{};

    // Linux XP2 RVA 0x26d1530
    [[nodiscard]] const Technology* GetPrereqTechReference() const { return m_PrereqTechReference; }

    std::uint32_t m_YieldTypeHash{};
    std::int32_t m_Amount{};

    // Linux XP2 RVA 0x21d6800
    [[nodiscard]] std::int32_t GetAmount() const { return m_Amount; }
    // Linux XP2 RVA 0x2bcd370
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const { return m_YieldTypeHash; }

public:
    // XP2 declaration 0x21d6810
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x2215dc0
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x2215e20
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x2215e40
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x226c960
    static void Construct();
    // XP2 declaration 0x226c9e0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226c9f0
    void SetAmount(int32_t amount);
    // XP2 declaration 0x227fe40
    // XP2 declaration 0x227fe80
    void Destruct();
    // XP2 declaration 0x22fe7f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231dec0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x231f910
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2320540
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x2320570
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
};
}
