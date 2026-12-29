#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Discussion; }
namespace GameCore::Definition { class PseudoYield; }
namespace GameCore::Definition { class Resolution; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class CongressAiChange final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_Value;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_DiscussionType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PseudoYieldType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ResolutionType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_YieldType;
    const GameCore::Definition::Discussion * m_DiscussionReference;
    const GameCore::Definition::PseudoYield * m_PseudoYieldReference;
    const GameCore::Definition::Resolution * m_ResolutionReference;
    const GameCore::Definition::Yield * m_YieldReference;
public:
    // XP2 declaration 0x222af80
    CongressAiChange() = default;
    // XP2 declaration 0x227a370
    // XP2 declaration 0x227a3b0
    CongressAiChange(const GameCore::Definition::CongressAiChange &);
    CongressAiChange(GameCore::Definition::CongressAiChange &&);
    GameCore::Definition::CongressAiChange & operator=(const GameCore::Definition::CongressAiChange &);
    GameCore::Definition::CongressAiChange & operator=(GameCore::Definition::CongressAiChange &&);
    // XP2 declaration 0x228bb10
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x222b010
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ba470
    void SetCollectionIndex(uint32 index);
    const char * GetDiscussionType() const;
    // XP2 declaration 0x21f0b90
    void SetDiscussionType(const char * discussionType);
    const char * GetPseudoYieldType() const;
    // XP2 declaration 0x21f0bf0
    void SetPseudoYieldType(const char * pseudoYieldType);
    const char * GetResolutionType() const;
    // XP2 declaration 0x21f0c50
    void SetResolutionType(const char * resolutionType);
    // XP2 declaration 0x203bbe0
    int32 GetValue() const;
    // XP2 declaration 0x222b020
    void SetValue(int32 value);
    const char * GetYieldType() const;
    // XP2 declaration 0x21f0cb0
    void SetYieldType(const char * yieldType);
    const GameCore::Definition::Discussion * GetDiscussionReference() const;
    // XP2 declaration 0x228bb30
    void SetDiscussionReference(const GameCore::Definition::Discussion * discussionReference);
    // XP2 declaration 0x203bbd0
    const GameCore::Definition::PseudoYield * GetPseudoYieldReference() const;
    // XP2 declaration 0x228bb60
    void SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference);
    const GameCore::Definition::Resolution * GetResolutionReference() const;
    // XP2 declaration 0x228bb90
    void SetResolutionReference(const GameCore::Definition::Resolution * resolutionReference);
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x228bbc0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231b540
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CongressAiChange; }

namespace GameCore::Definition {

class CongressAiChangeCollectionBuilder {
public:
    // XP2 declaration 0x21f0d10
    static GameCore::Definition::CongressAiChange * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f0e90
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f0ea0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline int32 GameCore::Definition::CongressAiChange::GetValue() const {
    return m_Value;
}
inline void GameCore::Definition::CongressAiChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::CongressAiChange::SetValue(int32 value) {
    this->m_Value = value;
}
inline int32 GameCore::Definition::CongressAiChange::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::CongressAiChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const GameCore::Definition::PseudoYield * CongressAiChange::GetPseudoYieldReference() const { return m_PseudoYieldReference; }
}
namespace GameCore::Definition {
inline void CongressAiChange::SetDiscussionReference(const GameCore::Definition::Discussion * discussionReference) { m_DiscussionReference = discussionReference; }
}
namespace GameCore::Definition {
inline void CongressAiChange::SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference) { m_PseudoYieldReference = pseudoYieldReference; }
}
namespace GameCore::Definition {
inline void CongressAiChange::SetResolutionReference(const GameCore::Definition::Resolution * resolutionReference) { m_ResolutionReference = resolutionReference; }
}
namespace GameCore::Definition {
inline void CongressAiChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}
namespace GameCore::Definition {
inline void CongressAiChange::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21f0eb0
void ResolveReferences_CongressAiChangeDiscussionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CongressAiChangeCollection & congressAiChange, const GameCore::Definition::DiscussionCollection & discussionDefinitions);
// XP2 declaration 0x21f0ec0
void ResolveReferences_CongressAiChangePseudoYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CongressAiChangeCollection & congressAiChange, const GameCore::Definition::PseudoYieldCollection & pseudoYieldDefinitions);
// XP2 declaration 0x21f0ed0
void ResolveReferences_CongressAiChangeResolutionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CongressAiChangeCollection & congressAiChange, const GameCore::Definition::ResolutionCollection & resolutionDefinitions);
// XP2 declaration 0x21f0ee0
void ResolveReferences_CongressAiChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CongressAiChangeCollection & congressAiChange, const GameCore::Definition::YieldCollection & yieldDefinitions);

} // namespace GameCore::Definition
