#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/ScoringLineItemReferenceCollection.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class ScoringCategory final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_CategoryTypeHash;
    float m_Multiplier;
    ::String::Basic m_CategoryType;
    ::String::Basic m_Name;
    GameCore::Definition::ScoringLineItemReferenceCollection m_ScoringLineItemCollection;
public:
    // XP2 declaration 0x226dca0
    ScoringCategory() = default;
    // XP2 declaration 0x2280230
    // XP2 declaration 0x2280270
    virtual ~ScoringCategory();
    ScoringCategory(const GameCore::Definition::ScoringCategory &);
    ScoringCategory(GameCore::Definition::ScoringCategory &&);
    GameCore::Definition::ScoringCategory & operator=(const GameCore::Definition::ScoringCategory &);
    GameCore::Definition::ScoringCategory & operator=(GameCore::Definition::ScoringCategory &&);
    // XP2 declaration 0x2320b40
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226dd10
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2b7c570
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2302bf0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2303120
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e280
    const char * GetTypeName() const;
    // XP2 declaration 0x2b7c560
    const char * GetCategoryType() const;
    uint32 GetCategoryTypeHash() const;
    // XP2 declaration 0x2217160
    void SetCategoryType(const char * categoryType);
    // XP2 declaration 0x2b7c580
    float GetMultiplier() const;
    // XP2 declaration 0x226dd20
    void SetMultiplier(float multiplier);
    const char * GetName() const;
    // XP2 declaration 0x22171a0
    void SetName(const char * name);
    // XP2 declaration 0x2b7c590
    const GameCore::Definition::ScoringLineItemReferenceCollection & GetScoringLineItemCollection() const;
    // XP2 declaration 0x2320e20
    void SetScoringLineItemCollection(GameCore::Definition::ScoringLineItemReferenceCollection && scoringLineItemCollection);
    // XP2 declaration 0x231e250
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
