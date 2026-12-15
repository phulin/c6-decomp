#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GovernmentTier : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_TierTypeHash{};
    std::int32_t m_Sorting{};
    std::string m_TierType{};
    DefinitionReferenceCollection<Government> m_GovernmentsOfTier{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetSorting(std::int32_t sorting);
    void SetGovernmentsOfTier(GovernmentReferenceCollection&& governmentsOfTier);

    [[nodiscard]] const DefinitionReferenceCollection<Government>& GetGovernmentsOfTier() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::int32_t GetSorting() const;
    [[nodiscard]] std::uint32_t GetTierTypeHash() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetTierType(const char * tierType);
    GovernmentTier();
    ~GovernmentTier() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
