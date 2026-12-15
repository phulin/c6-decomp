#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Resource_Condition : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_ResourceTypeHash{};
    std::string m_ResourceType{};
    bool m_UnlocksFromEffect{};
    const Resource* m_ResourceReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    void SetIsUnlocksFromEffect(bool unlocksFromEffect);
    void SetResourceReference(const Resource* resourceReference);

    [[nodiscard]] bool IsUnlocksFromEffect() const;

    [[nodiscard]] std::uint32_t GetResourceTypeHash() const;

    void SetResourceType(const char * resourceType);
    Resource_Condition();
    ~Resource_Condition() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
