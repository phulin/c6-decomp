#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/DiplomaticVisibilitySource_XP1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x21b7320
uint32 GameCore::Definition::DiplomaticVisibilitySource_XP1::GetTypeHash() const {
    return m_VisibilitySourceTypeHash;
}

// Linux XP2 RVA 0x222e060
void GameCore::Definition::DiplomaticVisibilitySource_XP1::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x228cd90
int32 GameCore::Definition::DiplomaticVisibilitySource_XP1::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22c1b30
void GameCore::Definition::DiplomaticVisibilitySource_XP1::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21b6f90
const GameCore::Definition::Trait * DiplomaticVisibilitySource_XP1::GetTradePostTraitReference() const { return m_TradePostTraitReference; }

// Linux XP2 RVA 0x21f4420
void DiplomaticVisibilitySource_XP1::SetTradePostTrait(const char * tradePostTrait) {
    if (tradePostTrait) m_TradePostTrait = tradePostTrait;
    else m_TradePostTrait.Clear();
}

// Linux XP2 RVA 0x21f4480
void DiplomaticVisibilitySource_XP1::SetVisibilitySourceType(const char * visibilitySourceType) {
    if (visibilitySourceType) {
        m_VisibilitySourceType = visibilitySourceType;
        m_VisibilitySourceTypeHash = GameCore::Utilities::MakeHash(visibilitySourceType);
    } else {
        m_VisibilitySourceType.Empty();
        m_VisibilitySourceTypeHash = 0;
    }
}

// Linux XP2 RVA 0x228cdb0
void DiplomaticVisibilitySource_XP1::SetTradePostTraitReference(const GameCore::Definition::Trait * tradePostTraitReference) { m_TradePostTraitReference = tradePostTraitReference; }

// Linux XP2 RVA 0x231b9b0
void DiplomaticVisibilitySource_XP1::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b9e0
const char * DiplomaticVisibilitySource_XP1::GetTypeName() const {
    return m_VisibilitySourceType.c_str();
}

// Linux XP2 RVA 0x222e000
DiplomaticVisibilitySource_XP1::DiplomaticVisibilitySource_XP1() = default;

// Linux XP2 RVA 0x227ab60
// Linux XP2 RVA 0x227ab90
DiplomaticVisibilitySource_XP1::~DiplomaticVisibilitySource_XP1() = default;

} // namespace GameCore::Definition
