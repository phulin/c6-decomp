#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class ResourceIndustry : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_ResourceTypeHash{};
    std::string m_ResourceType{};
    std::optional<std::string> m_ResourceEffect{};
    std::optional<std::string> m_ResourceEffectTExt{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);

    [[nodiscard]] const char* GetResourceEffectTExt() const;

    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetResourceEffect(const char * resourceEffect);
    void SetResourceEffectTExt(const char * resourceEffectTExt);
    void SetResourceType(const char * resourceType);
    ResourceIndustry();
    ~ResourceIndustry() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
