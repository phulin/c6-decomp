#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class UnitPromotionPrereq : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x221dd70
    void SetPrereqUnitPromotion(const char * prereqUnitPromotion);
    // XP2 declaration 0x221dd90
    void SetUnitPromotion(const char * unitPromotion);
    // XP2 declaration 0x22767c0
    UnitPromotionPrereq();
    // XP2 declaration 0x2276820
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2281940
    // XP2 declaration 0x2281970
    virtual ~UnitPromotionPrereq();
    // XP2 declaration 0x2315f30
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231f170
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x2324f90
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2325660
    void SetPrereqUnitPromotionReference(const GameCore::Definition::UnitPromotion * prereqUnitPromotionReference);
    // XP2 declaration 0x2325690
    void SetUnitPromotionReference(const GameCore::Definition::UnitPromotion * unitPromotionReference);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_PrereqUnitPromotion;  // 0x18
    String::Basic m_UnitPromotion;  // 0x20
    const GameCore::Definition::UnitPromotion * m_PrereqUnitPromotionReference;  // 0x28
    const GameCore::Definition::UnitPromotion * m_UnitPromotionReference;  // 0x30
};

} // namespace xp2::GameCore::Definition
