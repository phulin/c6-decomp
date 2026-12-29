#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GovernorPromotion; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class GovernorPromotionModifier final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_GovernorPromotionType;
    ::String::Basic m_ModifierId;
    const GameCore::Definition::GovernorPromotion * m_GovernorPromotionReference;
public:
    // XP2 declaration 0x2237180
    GovernorPromotionModifier() = default;
    // XP2 declaration 0x227c9f0
    // XP2 declaration 0x227ca20
    GovernorPromotionModifier(const GameCore::Definition::GovernorPromotionModifier &);
    GovernorPromotionModifier(GameCore::Definition::GovernorPromotionModifier &&);
    GameCore::Definition::GovernorPromotionModifier & operator=(const GameCore::Definition::GovernorPromotionModifier &);
    GameCore::Definition::GovernorPromotionModifier & operator=(GameCore::Definition::GovernorPromotionModifier &&);
    // XP2 declaration 0x2295a80
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22371e0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d6bf0
    void SetCollectionIndex(uint32 index);
    const char * GetGovernorPromotionType() const;
    // XP2 declaration 0x21fbcd0
    void SetGovernorPromotionType(const char * governorPromotionType);
    // XP2 declaration 0x242fa90
    const char * GetModifierId() const;
    // XP2 declaration 0x21fbcf0
    void SetModifierId(const char * modifierId);
    // XP2 declaration 0x242fa80
    const GameCore::Definition::GovernorPromotion * GetGovernorPromotionReference() const;
    // XP2 declaration 0x2295aa0
    void SetGovernorPromotionReference(const GameCore::Definition::GovernorPromotion * governorPromotionReference);
    // XP2 declaration 0x231c650
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GovernorPromotionModifier; }

namespace GameCore::Definition {

class GovernorPromotionModifierCollectionBuilder {
public:
    // XP2 declaration 0x21fbd10
    static GameCore::Definition::GovernorPromotionModifier * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fbdb0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fbdc0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
