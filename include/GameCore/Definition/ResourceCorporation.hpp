#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class ResourceCorporation : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x226c410
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22ffa10
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22fff40
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ResourceTypeHash; }

    // XP2 declaration 0x2215540
    void SetResourceEffect(const char * resourceEffect);
    // XP2 declaration 0x22155a0
    void SetResourceEffectTExt(const char * resourceEffectTExt);
    // XP2 declaration 0x2215600
    void SetResourceType(const char * resourceType);
    ResourceCorporation();
    virtual ~ResourceCorporation();
    // XP2 declaration 0x231dfe0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231e010
    const char * GetTypeName() const;
    // XP2 declaration 0x2d98840
    const char * GetResourceEffectTExt() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_ResourceTypeHash;  // 0x18
    std::string m_ResourceType;  // 0x20
    std::optional<std::string> m_ResourceEffect;  // 0x28
    std::optional<std::string> m_ResourceEffectTExt;  // 0x38
};

} // namespace GameCore::Definition
