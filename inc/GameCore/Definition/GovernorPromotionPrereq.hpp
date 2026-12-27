#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class GovernorPromotionPrereq final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_GovernorPromotionType;
    ::String::Basic m_PrereqGovernorPromotion;
public:
    // XP2 declaration 0x22372f0
    GovernorPromotionPrereq() = default;
    // XP2 declaration 0x227ca40
    // XP2 declaration 0x227ca70
    virtual ~GovernorPromotionPrereq();
    GovernorPromotionPrereq(const GameCore::Definition::GovernorPromotionPrereq &);
    GovernorPromotionPrereq(GameCore::Definition::GovernorPromotionPrereq &&);
    GameCore::Definition::GovernorPromotionPrereq & operator=(const GameCore::Definition::GovernorPromotionPrereq &);
    GameCore::Definition::GovernorPromotionPrereq & operator=(GameCore::Definition::GovernorPromotionPrereq &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2237350
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d6ef0
    void SetCollectionIndex(uint32 index);
    const char * GetGovernorPromotionType() const;
    // XP2 declaration 0x21fbde0
    void SetGovernorPromotionType(const char * governorPromotionType);
    const char * GetPrereqGovernorPromotion() const;
    // XP2 declaration 0x21fbe00
    void SetPrereqGovernorPromotion(const char * prereqGovernorPromotion);
    // XP2 declaration 0x231c680
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
