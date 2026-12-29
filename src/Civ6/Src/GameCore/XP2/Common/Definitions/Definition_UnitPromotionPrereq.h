#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitPromotion; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitPromotionPrereq; }

namespace GameCore::Definition {

class UnitPromotionPrereqCollectionBuilder {
public:
    // XP2 declaration 0x221ddb0
    static GameCore::Definition::UnitPromotionPrereq * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221de50
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221de60
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
inline void GameCore::Definition::UnitPromotionPrereq::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::UnitPromotionPrereq::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::UnitPromotionPrereq::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {
inline void UnitPromotionPrereq::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void UnitPromotionPrereq::SetPrereqUnitPromotionReference(const GameCore::Definition::UnitPromotion * prereqUnitPromotionReference) { m_PrereqUnitPromotionReference = prereqUnitPromotionReference; }
}
namespace GameCore::Definition {
inline void UnitPromotionPrereq::SetUnitPromotionReference(const GameCore::Definition::UnitPromotion * unitPromotionReference) { m_UnitPromotionReference = unitPromotionReference; }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2212070
void ResolveReferences_UnitPromotionPrereqPrereqUnitPromotionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitPromotionPrereqCollection & unitPromotionPrereq, const GameCore::Definition::UnitPromotionCollection & unitPromotionDefinitions);
// XP2 declaration 0x2212080
void ResolveReferences_UnitPromotionPrereqUnitPromotionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitPromotionPrereqCollection & unitPromotionPrereq, const GameCore::Definition::UnitPromotionCollection & unitPromotionDefinitions);

} // namespace GameCore::Definition
