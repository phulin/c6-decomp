#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class ResourceCorporation : public GameCore::Definition::IProperties {
public:
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetResourceEffect(const char * resourceEffect);
    void SetResourceEffectTExt(const char * resourceEffectTExt);
    void SetResourceType(const char * resourceType);
    ResourceCorporation();
    virtual ~ResourceCorporation();
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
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
