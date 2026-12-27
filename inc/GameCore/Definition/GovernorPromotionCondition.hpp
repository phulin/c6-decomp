#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Era; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~GovernorPromotionCondition();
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
