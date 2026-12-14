#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GovernmentSlot : public IProperties {
public:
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

public:
    // XP2 declaration 0x21faf30
    void SetGovernmentSlotType(const char * governmentSlotType);
    // XP2 declaration 0x21faf70
    void SetName(const char * name);
    // XP2 declaration 0x2236350
    static void Construct();
    // XP2 declaration 0x22363b0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22363c0
    void SetIsAllowsAnyPolicy(bool allowsAnyPolicy);
    // XP2 declaration 0x227c600
    // XP2 declaration 0x227c630
    void Destruct();
    // XP2 declaration 0x2294ee0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22d3030
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c430
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x29c6000
    const char * GetName() const;
};
}
