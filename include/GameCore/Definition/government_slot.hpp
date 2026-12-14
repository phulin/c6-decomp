#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GovernmentSlot : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};

    // Linux XP2 RVA 0x2294ee0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22363b0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22d3030
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22363c0
    void SetIsAllowsAnyPolicy(bool allowsAnyPolicy) { m_AllowsAnyPolicy = allowsAnyPolicy; }

    std::string m_GovernmentSlotType{};
    bool m_AllowsAnyPolicy{};

    // Linux XP2 RVA 0x20e2de0
    [[nodiscard]] const char* GetTypeName() const { return m_GovernmentSlotType.c_str(); }
    // Linux XP2 RVA 0x203b490
    [[nodiscard]] bool IsAllowsAnyPolicy() const { return m_AllowsAnyPolicy; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GovernmentSlotTypeHash{};

    // Linux XP2 RVA 0x2036810
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x203c3e0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GovernmentSlotTypeHash; }

    // XP2 declaration 0x21faf30
    void SetGovernmentSlotType(const char * governmentSlotType);
    // XP2 declaration 0x21faf70
    void SetName(const char * name);
    // XP2 declaration 0x2236350
    static void Construct();
    // XP2 declaration 0x227c600
    // XP2 declaration 0x227c630
    void Destruct();
    // XP2 declaration 0x231c430
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x29c6000
    const char * GetName() const;
};
}
