#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Improvement_ValidResource : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_ImprovementType{};
    std::string m_ResourceType{};
    bool m_MustRemoveFeature{};
    const Improvement* m_ImprovementReference{};
    const Resource* m_ResourceReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsMustRemoveFeature(bool mustRemoveFeature);
    void SetImprovementReference(const Improvement* improvementReference);
    void SetResourceReference(const Resource* resourceReference);

    [[nodiscard]] const Improvement* GetImprovementReference() const;
    [[nodiscard]] const Resource* GetResourceReference() const;
    [[nodiscard]] bool IsMustRemoveFeature() const;

    void SetImprovementType(const char * improvementType);
    void SetResourceType(const char * resourceType);
    Improvement_ValidResource();
    ~Improvement_ValidResource() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
