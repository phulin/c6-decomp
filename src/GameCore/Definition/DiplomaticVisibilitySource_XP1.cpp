#include "GameCore/Definition/DiplomaticVisibilitySource_XP1.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f4420
void DiplomaticVisibilitySource_XP1::SetTradePostTrait(const char* tradePostTrait) {
    if (tradePostTrait) m_TradePostTrait = tradePostTrait;
    else m_TradePostTrait.reset();
}

// Linux XP2 RVA 0x21f4480
void DiplomaticVisibilitySource_XP1::SetVisibilitySourceType(const char* visibilitySourceType) {
    m_VisibilitySourceType = visibilitySourceType ? visibilitySourceType : "";
    m_VisibilitySourceTypeHash = visibilitySourceType ? GameCore::Utilities::MakeHash(visibilitySourceType) : 0;
}

// Linux XP2 RVA 0x222e000
DiplomaticVisibilitySource_XP1::DiplomaticVisibilitySource_XP1() = default;

// Linux XP2 RVA 0x227ab60
// Linux XP2 RVA 0x227ab90
DiplomaticVisibilitySource_XP1::~DiplomaticVisibilitySource_XP1() = default;

// Linux XP2 RVA 0x231b9b0
void DiplomaticVisibilitySource_XP1::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b9e0
const char* DiplomaticVisibilitySource_XP1::GetTypeName() const {
    return m_VisibilitySourceType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x228cd90
    [[nodiscard]] std::int32_t DiplomaticVisibilitySource_XP1::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x222e060
    void DiplomaticVisibilitySource_XP1::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22c1b30
    void DiplomaticVisibilitySource_XP1::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x228cdb0
    void DiplomaticVisibilitySource_XP1::SetTradePostTraitReference(const Trait* tradePostTraitReference) { m_TradePostTraitReference = tradePostTraitReference; }

    // Linux XP2 RVA 0x21b6f90
    [[nodiscard]] const Trait* DiplomaticVisibilitySource_XP1::GetTradePostTraitReference() const { return m_TradePostTraitReference; }

    // Linux XP2 RVA 0x21b7320
    [[nodiscard]] std::uint32_t DiplomaticVisibilitySource_XP1::GetTypeHash() const { return m_VisibilitySourceTypeHash; }

}
