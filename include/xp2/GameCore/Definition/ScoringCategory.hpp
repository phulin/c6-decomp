#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class ScoringCategory : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2217160
    void SetCategoryType(const char * categoryType);
    // XP2 declaration 0x22171a0
    void SetName(const char * name);
    // XP2 declaration 0x226dca0
    ScoringCategory();
    // XP2 declaration 0x226dd10
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226dd20
    void SetMultiplier(float multiplier);
    // XP2 declaration 0x2280230
    // XP2 declaration 0x2280270
    virtual ~ScoringCategory();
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
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_CategoryTypeHash;  // 0x18
    float m_Multiplier;  // 0x1c
    String::Basic m_CategoryType;  // 0x20
    String::Basic m_Name;  // 0x28
    GameCore::Definition::ScoringLineItemReferenceCollection m_ScoringLineItemCollection;  // 0x30
};

} // namespace xp2::GameCore::Definition
