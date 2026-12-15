#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

namespace GameCore::Definition {
class Policy_GovernmentExclusive_XP2 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::optional<std::string> m_GovernmentType{};
    std::optional<std::string> m_PolicyType{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);

    [[nodiscard]] const char* GetGovernmentType() const;
    [[nodiscard]] const char* GetPolicyType() const;

    void SetGovernmentType(const char * governmentType);
    void SetPolicyType(const char * policyType);
    Policy_GovernmentExclusive_XP2();
    ~Policy_GovernmentExclusive_XP2() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
