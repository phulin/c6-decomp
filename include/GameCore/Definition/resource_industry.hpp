#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class ResourceIndustry : public IProperties {
public:
    std::optional<std::string> m_ResourceEffect{};
    std::string m_ResourceType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x226c4a0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2300240
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    std::optional<std::string> m_ResourceEffectTExt{};

    // Linux XP2 RVA 0x2d987a0
    [[nodiscard]] const char* GetResourceEffectTExt() const { return m_ResourceEffectTExt ? m_ResourceEffectTExt->c_str() : nullptr; }

    std::uint32_t m_ResourceTypeHash{};

    // Linux XP2 RVA 0x2300770
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ResourceTypeHash; }

    void SetResourceEffect(const char * resourceEffect);
    void SetResourceEffectTExt(const char * resourceEffectTExt);
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x226c420
    static void Construct();
    // XP2 declaration 0x227fd20
    // XP2 declaration 0x227fd60
    void Destruct();
    // XP2 declaration 0x231e040
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
