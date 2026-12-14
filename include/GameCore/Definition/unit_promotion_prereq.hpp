#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class UnitPromotionPrereq : public IProperties {
public:
    const UnitPromotion* m_PrereqUnitPromotionReference{};

    // Linux XP2 RVA 0x2c190e0
    [[nodiscard]] const UnitPromotion* GetPrereqUnitPromotionReference() const { return m_PrereqUnitPromotionReference; }

public:
    // XP2 declaration 0x221dd70
    void SetPrereqUnitPromotion(const char * prereqUnitPromotion);
    // XP2 declaration 0x221dd90
    void SetUnitPromotion(const char * unitPromotion);
    // XP2 declaration 0x22767c0
    static void Construct();
    // XP2 declaration 0x2276820
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2281940
    // XP2 declaration 0x2281970
    void Destruct();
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
};
}
