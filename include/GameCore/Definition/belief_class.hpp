#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {
class BeliefClass : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x22840f0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2223120
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2179680
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22af090
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22af5c0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_BeliefClassTypeHash; }
    // Linux XP2 RVA 0x2223130
    void SetAdoptionOrder(std::int32_t adoptionOrder) { m_AdoptionOrder = adoptionOrder; }
    // Linux XP2 RVA 0x2a17d70
    [[nodiscard]] std::int32_t GetMaxInReligion() const { return m_MaxInReligion; }
    // Linux XP2 RVA 0x2223140
    void SetMaxInReligion(std::int32_t maxInReligion) { m_MaxInReligion = maxInReligion; }

    // XP2 declaration 0x21eb1b0
    void SetBeliefClassType(const char * beliefClassType);
    // XP2 declaration 0x21eb1f0
    void SetName(const char * name);
    BeliefClass();
    virtual ~BeliefClass();
    // XP2 declaration 0x231aed0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231af00
    const char * GetTypeName() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_BeliefClassTypeHash;  // 0x18
    std::int32_t m_AdoptionOrder;  // 0x1c
    std::int32_t m_MaxInReligion;  // 0x20
    std::string m_BeliefClassType;  // 0x28
    std::string m_Name;  // 0x30
};
}
