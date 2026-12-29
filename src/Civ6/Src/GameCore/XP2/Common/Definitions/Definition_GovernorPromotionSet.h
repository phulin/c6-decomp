#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GovernorPromotionSet; }

namespace GameCore::Definition {

class GovernorPromotionSetCollectionBuilder {
public:
    // XP2 declaration 0x21fbf20
    static GameCore::Definition::GovernorPromotionSet * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fbfc0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fbfd0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::GovernorPromotionSet::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GovernorPromotionSet::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void GovernorPromotionSet::SetGovernorPromotion(const char * governorPromotion) {
    if (governorPromotion) {
        m_GovernorPromotion = governorPromotion;
    } else {
        m_GovernorPromotion.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GovernorPromotionSet::SetGovernorType(const char * governorType) {
    if (governorType) {
        m_GovernorType = governorType;
    } else {
        m_GovernorType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GovernorPromotionSet::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline const char * GovernorPromotionSetCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernorPromotionSets";
}
}
namespace GameCore::Definition {
inline const char * GovernorPromotionSetCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GovernorPromotion, GovernorType FROM GovernorPromotionSets ORDER BY rowid";
}
}
