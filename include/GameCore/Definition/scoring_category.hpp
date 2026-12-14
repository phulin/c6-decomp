#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class ScoringCategory : public IProperties {
public:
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

public:
    // XP2 declaration 0x2217160
    void SetCategoryType(const char * categoryType);
    // XP2 declaration 0x22171a0
    void SetName(const char * name);
    // XP2 declaration 0x226dca0
    static void Construct();
    // XP2 declaration 0x226dd10
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226dd20
    void SetMultiplier(float multiplier);
    // XP2 declaration 0x2280230
    // XP2 declaration 0x2280270
    void Destruct();
    // XP2 declaration 0x2302bf0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x2303120
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231e250
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231e280
    const char * GetTypeName() const;
    // XP2 declaration 0x2320b40
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2320e20
    void SetScoringLineItemCollection(GameCore::Definition::ScoringLineItemReferenceCollection && scoringLineItemCollection);
};
}
