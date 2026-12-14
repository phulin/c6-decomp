#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class UnitPromotionClass : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2110820
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x221dc40
    void SetName(const char * name);
    // XP2 declaration 0x221dc60
    void SetPromotionClassType(const char * promotionClassType);
    // XP2 declaration 0x22764e0
    UnitPromotionClass();
    // XP2 declaration 0x2276550
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22818b0
    // XP2 declaration 0x22818f0
    virtual ~UnitPromotionClass();
    // XP2 declaration 0x2315740
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231f120
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2325570
    void SetPromotionCollection(GameCore::Definition::UnitPromotionReferenceCollection && promotionCollection);
    // XP2 declaration 0x2325630
    void SetUnitCollection(GameCore::Definition::UnitReferenceCollection && unitCollection);
    // XP2 declaration 0x295e360
    const char * GetName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_PromotionClassTypeHash;  // 0x18
    String::Basic m_PromotionClassType;  // 0x20
    String::Basic m_Name;  // 0x28
    GameCore::Definition::UnitPromotionReferenceCollection m_PromotionCollection;  // 0x30
    GameCore::Definition::UnitReferenceCollection m_UnitCollection;  // 0x48
};

} // namespace xp2::GameCore::Definition
