#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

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

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetPrereqUnitPromotionReference(const UnitPromotion* prereqUnitPromotionReference);
    void SetUnitPromotionReference(const UnitPromotion* unitPromotionReference);

    [[nodiscard]] const UnitPromotion* GetPrereqUnitPromotionReference() const;

    void SetPrereqUnitPromotion(const char * prereqUnitPromotion);
    void SetUnitPromotion(const char * unitPromotion);
    UnitPromotionPrereq();
    ~UnitPromotionPrereq() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
