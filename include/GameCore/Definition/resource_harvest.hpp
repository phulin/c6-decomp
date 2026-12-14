#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Resource_Harvest : public IProperties {
public:
    std::optional<std::string> m_PrereqTech{};
    std::string m_ResourceType{};
    std::string m_YieldType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x231f910
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x226c9e0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22fe7f0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x226c9f0
    void SetAmount(std::int32_t amount) { m_Amount = amount; }
    // Linux XP2 RVA 0x2320540
    void SetPrereqTechReference(const Technology* prereqTechReference) { m_PrereqTechReference = prereqTechReference; }
    // Linux XP2 RVA 0x21d6810
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }
    // Linux XP2 RVA 0x2320570
    void SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    const Technology* m_PrereqTechReference{};

    // Linux XP2 RVA 0x26d1530
    [[nodiscard]] const Technology* GetPrereqTechReference() const { return m_PrereqTechReference; }

    std::uint32_t m_YieldTypeHash{};
    std::int32_t m_Amount{};

    // Linux XP2 RVA 0x21d6800
    [[nodiscard]] std::int32_t GetAmount() const { return m_Amount; }
    // Linux XP2 RVA 0x2bcd370
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const { return m_YieldTypeHash; }

    void SetPrereqTech(const char * prereqTech);
    void SetResourceType(const char * resourceType);
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x226c960
    static void Construct();
    // XP2 declaration 0x227fe40
    // XP2 declaration 0x227fe80
    void Destruct();
    // XP2 declaration 0x231dec0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
