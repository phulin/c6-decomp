#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GovernorPromotionPrereq; }

namespace GameCore::Definition {

class GovernorPromotionPrereqCollectionBuilder {
public:
    // XP2 declaration 0x21fbe20
    static GameCore::Definition::GovernorPromotionPrereq * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fbec0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fbed0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::GovernorPromotionPrereq::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GovernorPromotionPrereq::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void GovernorPromotionPrereq::SetGovernorPromotionType(const char * governorPromotionType) {
    if (governorPromotionType) {
        m_GovernorPromotionType = governorPromotionType;
    } else {
        m_GovernorPromotionType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GovernorPromotionPrereq::SetPrereqGovernorPromotion(const char * prereqGovernorPromotion) {
    if (prereqGovernorPromotion) {
        m_PrereqGovernorPromotion = prereqGovernorPromotion;
    } else {
        m_PrereqGovernorPromotion.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GovernorPromotionPrereq::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline const char * GovernorPromotionPrereqCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernorPromotionPrereqs";
}
}
namespace GameCore::Definition {
inline const char * GovernorPromotionPrereqCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GovernorPromotionType, PrereqGovernorPromotion FROM GovernorPromotionPrereqs ORDER BY "
           "rowid";
}
}
