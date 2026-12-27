#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class GovernorPromotionSet final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_GovernorPromotion;
    ::String::Basic m_GovernorType;
public:
    // XP2 declaration 0x2237360
    GovernorPromotionSet() = default;
    // XP2 declaration 0x227ca90
    // XP2 declaration 0x227cac0
    virtual ~GovernorPromotionSet();
    GovernorPromotionSet(const GameCore::Definition::GovernorPromotionSet &);
    GovernorPromotionSet(GameCore::Definition::GovernorPromotionSet &&);
    GameCore::Definition::GovernorPromotionSet & operator=(const GameCore::Definition::GovernorPromotionSet &);
    GameCore::Definition::GovernorPromotionSet & operator=(GameCore::Definition::GovernorPromotionSet &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22373c0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d71f0
    void SetCollectionIndex(uint32 index);
    const char * GetGovernorPromotion() const;
    // XP2 declaration 0x21fbee0
    void SetGovernorPromotion(const char * governorPromotion);
    const char * GetGovernorType() const;
    // XP2 declaration 0x21fbf00
    void SetGovernorType(const char * governorType);
    // XP2 declaration 0x231c6b0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
