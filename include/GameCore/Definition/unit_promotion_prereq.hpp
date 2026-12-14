#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class UnitPromotionPrereq : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_PrereqUnitPromotion{};
    std::string m_UnitPromotion{};
    const UnitPromotion* m_PrereqUnitPromotionReference{};
    const UnitPromotion* m_UnitPromotionReference{};

    // Linux XP2 RVA 0x2324f90
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2276820
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2315f30
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2325660
    void SetPrereqUnitPromotionReference(const UnitPromotion* prereqUnitPromotionReference) { m_PrereqUnitPromotionReference = prereqUnitPromotionReference; }
    // Linux XP2 RVA 0x2325690
    void SetUnitPromotionReference(const UnitPromotion* unitPromotionReference) { m_UnitPromotionReference = unitPromotionReference; }

    // Linux XP2 RVA 0x2c190e0
    [[nodiscard]] const UnitPromotion* GetPrereqUnitPromotionReference() const { return m_PrereqUnitPromotionReference; }

    void SetPrereqUnitPromotion(const char * prereqUnitPromotion);
    void SetUnitPromotion(const char * unitPromotion);
    UnitPromotionPrereq();
    ~UnitPromotionPrereq() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
