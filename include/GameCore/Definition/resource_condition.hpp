#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Resource_Condition : public IProperties {
public:
    bool m_UnlocksFromEffect{};

    // Linux XP2 RVA 0x2b74850
    [[nodiscard]] bool IsUnlocksFromEffect() const { return m_UnlocksFromEffect; }

    std::uint32_t m_ResourceTypeHash{};

    // Linux XP2 RVA 0x2b74840
    [[nodiscard]] std::uint32_t GetResourceTypeHash() const { return m_ResourceTypeHash; }

public:
    // XP2 declaration 0x2215980
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x226c4b0
    static void Construct();
    // XP2 declaration 0x226c4f0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226c500
    void SetIsUnlocksFromEffect(bool unlocksFromEffect);
    // XP2 declaration 0x227fd80
    // XP2 declaration 0x227fdb0
    void Destruct();
    // XP2 declaration 0x22fd4c0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22fd9f0
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231ddd0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231de00
    const char * GetTypeName() const;
    // XP2 declaration 0x2320480
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x23204a0
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
};
}
