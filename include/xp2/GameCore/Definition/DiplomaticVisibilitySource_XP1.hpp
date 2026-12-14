#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticVisibilitySource_XP1 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f4420
    void SetTradePostTrait(const char * tradePostTrait);
    // XP2 declaration 0x21f4480
    void SetVisibilitySourceType(const char * visibilitySourceType);
    // XP2 declaration 0x222e000
    DiplomaticVisibilitySource_XP1();
    // XP2 declaration 0x222e060
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227ab60
    // XP2 declaration 0x227ab90
    virtual ~DiplomaticVisibilitySource_XP1();
    // XP2 declaration 0x228cd90
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x228cdb0
    void SetTradePostTraitReference(const GameCore::Definition::Trait * tradePostTraitReference);
    // XP2 declaration 0x22c1b30
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b9b0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b9e0
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_VisibilitySourceTypeHash;  // 0x18
    String::Basic m_VisibilitySourceType;  // 0x20
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_TradePostTrait;  // 0x28
    const GameCore::Definition::Trait * m_TradePostTraitReference;  // 0x38
};

} // namespace xp2::GameCore::Definition
