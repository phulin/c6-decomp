#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class ScoringCategory : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CategoryTypeHash{};

    // Linux XP2 RVA 0x2320b40
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x226dd10
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2302bf0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2303120
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_CategoryTypeHash; }
    // Linux XP2 RVA 0x226dd20
    void SetMultiplier(float multiplier) { m_Multiplier = multiplier; }
    // Linux XP2 RVA 0x2320e20
    void SetScoringLineItemCollection(ScoringLineItemReferenceCollection&& scoringLineItemCollection) { m_ScoringLineItemCollection = std::move(scoringLineItemCollection); }

    float m_Multiplier{};
    std::string m_CategoryType{};
    DefinitionReferenceCollection<ScoringLineItem> m_ScoringLineItemCollection{};

    // Linux XP2 RVA 0x2b7c560
    [[nodiscard]] const char* GetCategoryType() const { return m_CategoryType.c_str(); }
    // Linux XP2 RVA 0x2b7c580
    [[nodiscard]] float GetMultiplier() const { return m_Multiplier; }
    // Linux XP2 RVA 0x2b7c590
    [[nodiscard]] const DefinitionReferenceCollection<ScoringLineItem>& GetScoringLineItemCollection() const { return m_ScoringLineItemCollection; }

    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2b7c570
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }

    // XP2 declaration 0x2217160
    void SetCategoryType(const char * categoryType);
    // XP2 declaration 0x22171a0
    void SetName(const char * name);
    // XP2 declaration 0x226dca0
    static void Construct();
    // XP2 declaration 0x2280230
    // XP2 declaration 0x2280270
    void Destruct();
    // XP2 declaration 0x231e250
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231e280
    const char * GetTypeName() const;
};
}
