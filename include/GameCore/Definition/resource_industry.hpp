#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class ResourceIndustry : public IProperties {
public:
    std::optional<std::string> m_ResourceEffectTExt{};

    // Linux XP2 RVA 0x2d987a0
    [[nodiscard]] const char* GetResourceEffectTExt() const { return m_ResourceEffectTExt ? m_ResourceEffectTExt->c_str() : nullptr; }

    std::uint32_t m_ResourceTypeHash{};

    // Linux XP2 RVA 0x2300770
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ResourceTypeHash; }

public:
    // XP2 declaration 0x2215760
    void SetResourceEffect(const char * resourceEffect);
    // XP2 declaration 0x22157c0
    void SetResourceEffectTExt(const char * resourceEffectTExt);
    // XP2 declaration 0x2215820
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x226c420
    static void Construct();
    // XP2 declaration 0x226c4a0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227fd20
    // XP2 declaration 0x227fd60
    void Destruct();
    // XP2 declaration 0x2300240
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e040
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231e070
    const char * GetTypeName() const;
};
}
