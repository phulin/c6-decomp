#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Era; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class GovernorPromotionCondition final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GovernorPromotionTypeHash;
    ::String::Basic m_GovernorPromotionType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_EarliestGameEra;
    bool m_HiddenWithoutPrereqs : 1;
    const GameCore::Definition::Era * m_EarliestGameEraReference;
public:
    // XP2 declaration 0x2237000
    GovernorPromotionCondition() = default;
    // XP2 declaration 0x227c9a0
    // XP2 declaration 0x227c9d0
    GovernorPromotionCondition(const GameCore::Definition::GovernorPromotionCondition &);
    GovernorPromotionCondition(GameCore::Definition::GovernorPromotionCondition &&);
    GameCore::Definition::GovernorPromotionCondition & operator=(const GameCore::Definition::GovernorPromotionCondition &);
    GameCore::Definition::GovernorPromotionCondition & operator=(GameCore::Definition::GovernorPromotionCondition &&);
    // XP2 declaration 0x2295a20
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2237060
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d63e0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22d6910
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c640
    const char * GetTypeName() const;
    const char * GetEarliestGameEra() const;
    // XP2 declaration 0x21fbb20
    void SetEarliestGameEra(const char * earliestGameEra);
    const char * GetGovernorPromotionType() const;
    // XP2 declaration 0x2b0d940
    uint32 GetGovernorPromotionTypeHash() const;
    // XP2 declaration 0x21fbb80
    void SetGovernorPromotionType(const char * governorPromotionType);
    bool IsHiddenWithoutPrereqs() const;
    // XP2 declaration 0x2237070
    void SetIsHiddenWithoutPrereqs(bool hiddenWithoutPrereqs);
    // XP2 declaration 0x2b0d950
    const GameCore::Definition::Era * GetEarliestGameEraReference() const;
    // XP2 declaration 0x2295a40
    void SetEarliestGameEraReference(const GameCore::Definition::Era * earliestGameEraReference);
    // XP2 declaration 0x231c610
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GovernorPromotionCondition; }

namespace GameCore::Definition {

class GovernorPromotionConditionCollectionBuilder {
public:
    // XP2 declaration 0x21fbbc0
    static GameCore::Definition::GovernorPromotionCondition * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fbca0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fbcb0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::GovernorPromotionCondition::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GovernorPromotionCondition::SetIsHiddenWithoutPrereqs(bool hiddenWithoutPrereqs) {
    this->m_HiddenWithoutPrereqs = hiddenWithoutPrereqs;
}
inline int32 GameCore::Definition::GovernorPromotionCondition::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::GovernorPromotionCondition::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::GovernorPromotionCondition::GetTypeHash() const {
    return m_GovernorPromotionTypeHash;
}
inline uint32 GameCore::Definition::GovernorPromotionCondition::GetGovernorPromotionTypeHash() const {
    return m_GovernorPromotionTypeHash;
}

namespace GameCore::Definition {
inline void GovernorPromotionCondition::SetEarliestGameEraReference(const GameCore::Definition::Era * earliestGameEraReference) { m_EarliestGameEraReference = earliestGameEraReference; }
}
namespace GameCore::Definition {
inline void GovernorPromotionCondition::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Era * GovernorPromotionCondition::GetEarliestGameEraReference() const { return m_EarliestGameEraReference; }
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231c640
inline const char * GovernorPromotionCondition::GetTypeName() const {
    return m_GovernorPromotionType.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21fbcc0
void ResolveReferences_GovernorPromotionConditionEarliestGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernorPromotionConditionCollection & governorPromotionCondition, const GameCore::Definition::EraCollection & eraDefinitions);

} // namespace GameCore::Definition
