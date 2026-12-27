#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitPromotion; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class UnitPromotionPrereq final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_PrereqUnitPromotion;
    ::String::Basic m_UnitPromotion;
    const GameCore::Definition::UnitPromotion * m_PrereqUnitPromotionReference;
    const GameCore::Definition::UnitPromotion * m_UnitPromotionReference;
public:
    // XP2 declaration 0x22767c0
    UnitPromotionPrereq() = default;
    // XP2 declaration 0x2281940
    // XP2 declaration 0x2281970
    virtual ~UnitPromotionPrereq();
    UnitPromotionPrereq(const GameCore::Definition::UnitPromotionPrereq &);
    UnitPromotionPrereq(GameCore::Definition::UnitPromotionPrereq &&);
    GameCore::Definition::UnitPromotionPrereq & operator=(const GameCore::Definition::UnitPromotionPrereq &);
    GameCore::Definition::UnitPromotionPrereq & operator=(GameCore::Definition::UnitPromotionPrereq &&);
    // XP2 declaration 0x2324f90
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2276820
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2315f30
    void SetCollectionIndex(uint32 index);
    const char * GetPrereqUnitPromotion() const;
    // XP2 declaration 0x221dd70
    void SetPrereqUnitPromotion(const char * prereqUnitPromotion);
    const char * GetUnitPromotion() const;
    // XP2 declaration 0x221dd90
    void SetUnitPromotion(const char * unitPromotion);
    // XP2 declaration 0x2c190e0
    const GameCore::Definition::UnitPromotion * GetPrereqUnitPromotionReference() const { return m_PrereqUnitPromotionReference; }
    // XP2 declaration 0x2325660
    void SetPrereqUnitPromotionReference(const GameCore::Definition::UnitPromotion * prereqUnitPromotionReference);
    const GameCore::Definition::UnitPromotion * GetUnitPromotionReference() const;
    // XP2 declaration 0x2325690
    void SetUnitPromotionReference(const GameCore::Definition::UnitPromotion * unitPromotionReference);
    // XP2 declaration 0x231f170
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
