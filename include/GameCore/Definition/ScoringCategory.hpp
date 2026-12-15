#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class ScoringCategory : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_CategoryTypeHash{};
    float m_Multiplier{};
    std::string m_CategoryType{};
    std::string m_Name{};
    DefinitionReferenceCollection<ScoringLineItem> m_ScoringLineItemCollection{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    void SetMultiplier(float multiplier);
    void SetScoringLineItemCollection(ScoringLineItemReferenceCollection&& scoringLineItemCollection);

    [[nodiscard]] const char* GetCategoryType() const;
    [[nodiscard]] float GetMultiplier() const;
    [[nodiscard]] const DefinitionReferenceCollection<ScoringLineItem>& GetScoringLineItemCollection() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;

    void SetCategoryType(const char * categoryType);
    void SetName(const char * name);
    ScoringCategory();
    ~ScoringCategory() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
