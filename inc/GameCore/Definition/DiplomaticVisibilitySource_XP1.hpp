#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Trait; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class DiplomaticVisibilitySource_XP1 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_VisibilitySourceTypeHash;
    ::String::Basic m_VisibilitySourceType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_TradePostTrait;
    const GameCore::Definition::Trait * m_TradePostTraitReference;
public:
    // XP2 declaration 0x222e000
    DiplomaticVisibilitySource_XP1() = default;
    // XP2 declaration 0x227ab60
    // XP2 declaration 0x227ab90
    virtual ~DiplomaticVisibilitySource_XP1();
    DiplomaticVisibilitySource_XP1(const GameCore::Definition::DiplomaticVisibilitySource_XP1 &);
    DiplomaticVisibilitySource_XP1(GameCore::Definition::DiplomaticVisibilitySource_XP1 &&);
    GameCore::Definition::DiplomaticVisibilitySource_XP1 & operator=(const GameCore::Definition::DiplomaticVisibilitySource_XP1 &);
    GameCore::Definition::DiplomaticVisibilitySource_XP1 & operator=(GameCore::Definition::DiplomaticVisibilitySource_XP1 &&);
    // XP2 declaration 0x228cd90
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x222e060
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c1b30
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21b7320
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b9e0
    const char * GetTypeName() const;
    const char * GetTradePostTrait() const;
    // XP2 declaration 0x21f4420
    void SetTradePostTrait(const char * tradePostTrait);
    const char * GetVisibilitySourceType() const;
    uint32 GetVisibilitySourceTypeHash() const;
    // XP2 declaration 0x21f4480
    void SetVisibilitySourceType(const char * visibilitySourceType);
    // XP2 declaration 0x21b6f90
    const GameCore::Definition::Trait * GetTradePostTraitReference() const;
    // XP2 declaration 0x228cdb0
    void SetTradePostTraitReference(const GameCore::Definition::Trait * tradePostTraitReference);
    // XP2 declaration 0x231b9b0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
