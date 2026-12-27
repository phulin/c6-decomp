#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/GovernorPromotionReferenceCollection.hpp"
#include "GameCore/Definition/GovernorReferenceCollection.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class GovernorPromotion final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GovernorPromotionTypeHash;
    int32 m_Column;
    int32 m_Level;
    ::String::Basic m_Description;
    ::String::Basic m_GovernorPromotionType;
    ::String::Basic m_Name;
    bool m_BaseAbility : 1;
    GameCore::Definition::GovernorReferenceCollection m_GovernorCollection;
    GameCore::Definition::GovernorPromotionReferenceCollection m_PrereqGovernorPromotions;
public:
    // XP2 declaration 0x2236cd0
    GovernorPromotion() = default;
    // XP2 declaration 0x227c900
    // XP2 declaration 0x227c950
    virtual ~GovernorPromotion();
    GovernorPromotion(const GameCore::Definition::GovernorPromotion &);
    GovernorPromotion(GameCore::Definition::GovernorPromotion &&);
    GameCore::Definition::GovernorPromotion & operator=(const GameCore::Definition::GovernorPromotion &);
    GameCore::Definition::GovernorPromotion & operator=(GameCore::Definition::GovernorPromotion &&);
    // XP2 declaration 0x2294fd0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2236d60
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2119360
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d5bd0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21195c0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c600
    const char * GetTypeName() const;
    // XP2 declaration 0x2b0d850
    bool IsBaseAbility() const;
    // XP2 declaration 0x2236d70
    void SetIsBaseAbility(bool baseAbility);
    int32 GetColumn() const;
    // XP2 declaration 0x2236d80
    void SetColumn(int32 column);
    const char * GetDescription() const;
    // XP2 declaration 0x21fb940
    void SetDescription(const char * description);
    // XP2 declaration 0x2104380
    const char * GetGovernorPromotionType() const;
    // XP2 declaration 0x2dcec20
    uint32 GetGovernorPromotionTypeHash() const;
    // XP2 declaration 0x21fb960
    void SetGovernorPromotionType(const char * governorPromotionType);
    // XP2 declaration 0x21d5d10
    int32 GetLevel() const;
    // XP2 declaration 0x2236d90
    void SetLevel(int32 level);
    // XP2 declaration 0x295d3e0
    const char * GetName() const;
    // XP2 declaration 0x21fb9a0
    void SetName(const char * name);
    // XP2 declaration 0x21d5cd0
    const GameCore::Definition::GovernorReferenceCollection & GetGovernorCollection() const;
    // XP2 declaration 0x2295920
    void SetGovernorCollection(GameCore::Definition::GovernorReferenceCollection && governorCollection);
    // XP2 declaration 0x2b0d910
    const GameCore::Definition::GovernorPromotionReferenceCollection & GetPrereqGovernorPromotions() const;
    // XP2 declaration 0x22959e0
    void SetPrereqGovernorPromotions(GameCore::Definition::GovernorPromotionReferenceCollection && prereqGovernorPromotions);
    // XP2 declaration 0x231c5d0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
