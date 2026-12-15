#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Policy_XP1 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_PolicyTypeHash{};
    std::string m_PolicyType{};
    std::optional<std::string> m_MaximumGameEra{};
    std::optional<std::string> m_MinimumGameEra{};
    bool m_RequiresDarkAge{};
    bool m_RequiresGoldenAge{};
    const Era* m_MaximumGameEraReference{};
    const Era* m_MinimumGameEraReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsRequiresDarkAge(bool requiresDarkAge);
    void SetIsRequiresGoldenAge(bool requiresGoldenAge);
    void SetMaximumGameEraReference(const Era* maximumGameEraReference);
    void SetMinimumGameEraReference(const Era* minimumGameEraReference);

    [[nodiscard]] const char* GetMaximumGameEra() const;
    [[nodiscard]] const Era* GetMaximumGameEraReference() const;
    [[nodiscard]] const char* GetMinimumGameEra() const;
    [[nodiscard]] const Era* GetMinimumGameEraReference() const;
    [[nodiscard]] bool IsRequiresDarkAge() const;
    [[nodiscard]] bool IsRequiresGoldenAge() const;

    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetMaximumGameEra(const char * maximumGameEra);
    void SetMinimumGameEra(const char * minimumGameEra);
    void SetPolicyType(const char * policyType);
    Policy_XP1();
    ~Policy_XP1() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
