#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Discussion; }
namespace GameCore::Definition { class PseudoYield; }
namespace GameCore::Definition { class Resolution; }
namespace GameCore::Definition { class Yield; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~CongressAiChange();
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
