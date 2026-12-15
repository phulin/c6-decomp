#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22078c0
void PseudoYield::SetPseudoYieldType(const char* pseudoYieldType) {
    m_PseudoYieldType = pseudoYieldType ? pseudoYieldType : "";
    m_PseudoYieldTypeHash = pseudoYieldType ? GameCore::Utilities::MakeHash(pseudoYieldType) : 0;
}

// Linux XP2 RVA 0x22441b0
PseudoYield::PseudoYield() = default;

// Linux XP2 RVA 0x227f000
// Linux XP2 RVA 0x227f030
PseudoYield::~PseudoYield() = default;

// Linux XP2 RVA 0x231d7e0
void PseudoYield::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d810
const char* PseudoYield::GetTypeName() const {
    return m_PseudoYieldType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x210f090
    [[nodiscard]] std::int32_t PseudoYield::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22441f0
    void PseudoYield::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22f5130
    void PseudoYield::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x206f390
    [[nodiscard]] float PseudoYield::GetDefaultValue() const { return m_DefaultValue; }

    // Linux XP2 RVA 0x2244200
    void PseudoYield::SetDefaultValue(float defaultValue) { m_DefaultValue = defaultValue; }

    // Linux XP2 RVA 0x1fe4ca0
    [[nodiscard]] std::uint32_t PseudoYield::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x1ff8340
    [[nodiscard]] std::uint32_t PseudoYield::GetTypeHash() const { return m_PseudoYieldTypeHash; }

}
