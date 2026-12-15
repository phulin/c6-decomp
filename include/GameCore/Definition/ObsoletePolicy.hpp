#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class ObsoletePolicy : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_PolicyType{};
    std::optional<std::string> m_ObsoletePolicy{};
    std::optional<std::string> m_RequiresAvailableGreatPersonClass{};
    const Policy* m_ObsoletePolicyReference{};
    const Policy* m_PolicyReference{};
    const GreatPersonClass* m_RequiresAvailableGreatPersonClassReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetObsoletePolicyReference(const Policy* obsoletePolicyReference);
    void SetPolicyReference(const Policy* policyReference);
    void SetRequiresAvailableGreatPersonClassReference(const GreatPersonClass* requiresAvailableGreatPersonClassReference);

    [[nodiscard]] const char* GetObsoletePolicy() const;
    [[nodiscard]] const Policy* GetObsoletePolicyReference() const;
    [[nodiscard]] const Policy* GetPolicyReference() const;
    [[nodiscard]] const char* GetRequiresAvailableGreatPersonClass() const;
    [[nodiscard]] const GreatPersonClass* GetRequiresAvailableGreatPersonClassReference() const;

    void SetObsoletePolicy(const char * obsoletePolicy);
    void SetPolicyType(const char * policyType);
    void SetRequiresAvailableGreatPersonClass(const char * requiresAvailableGreatPersonClass);
    ObsoletePolicy();
    ~ObsoletePolicy() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
