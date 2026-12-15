#include "GameCore/Definition/GoodyHutSubType.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fa260
void GoodyHutSubType::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21fa2c0
void GoodyHutSubType::SetGoodyHut(const char* goodyHut) {
    m_GoodyHut = goodyHut ? goodyHut : "";
}

// Linux XP2 RVA 0x21fa2e0
void GoodyHutSubType::SetModifierID(const char* modifierID) {
    m_ModifierID = modifierID ? modifierID : "";
}

// Linux XP2 RVA 0x21fa300
void GoodyHutSubType::SetSubTypeGoodyHut(const char* subTypeGoodyHut) {
    m_SubTypeGoodyHut = subTypeGoodyHut ? subTypeGoodyHut : "";
    m_SubTypeGoodyHutHash = subTypeGoodyHut ? GameCore::Utilities::MakeHash(subTypeGoodyHut) : 0;
}

// Linux XP2 RVA 0x2235a70
GoodyHutSubType::GoodyHutSubType() = default;

// Linux XP2 RVA 0x227c3b0
// Linux XP2 RVA 0x227c3f0
GoodyHutSubType::~GoodyHutSubType() = default;

// Linux XP2 RVA 0x231c200
void GoodyHutSubType::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c230
const char* GoodyHutSubType::GetTypeName() const {
    return m_SubTypeGoodyHut.c_str();
}

// Linux XP2 RVA 0x2b07dd0
const char* GoodyHutSubType::GetDescription() const {
    return m_Description ? m_Description->c_str() : nullptr;
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22946c0
    [[nodiscard]] std::int32_t GoodyHutSubType::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2235b00
    void GoodyHutSubType::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22cfc40
    void GoodyHutSubType::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2235b10
    void GoodyHutSubType::SetIsExperience(bool experience) { m_Experience = experience; }

    // Linux XP2 RVA 0x2235b20
    void GoodyHutSubType::SetHeal(std::int32_t heal) { m_Heal = heal; }

    // Linux XP2 RVA 0x2235b30
    void GoodyHutSubType::SetIsMinOneCity(bool minOneCity) { m_MinOneCity = minOneCity; }

    // Linux XP2 RVA 0x2235b40
    void GoodyHutSubType::SetIsRelic(bool relic) { m_Relic = relic; }

    // Linux XP2 RVA 0x2235b50
    void GoodyHutSubType::SetIsRequiresUnit(bool requiresUnit) { m_RequiresUnit = requiresUnit; }

    // Linux XP2 RVA 0x2235b60
    void GoodyHutSubType::SetIsTrader(bool trader) { m_Trader = trader; }

    // Linux XP2 RVA 0x2235b70
    void GoodyHutSubType::SetTurn(std::int32_t turn) { m_Turn = turn; }

    // Linux XP2 RVA 0x2235b80
    void GoodyHutSubType::SetIsUpgradeUnit(bool upgradeUnit) { m_UpgradeUnit = upgradeUnit; }

    // Linux XP2 RVA 0x2235b90
    void GoodyHutSubType::SetWeight(std::int32_t weight) { m_Weight = weight; }

    // Linux XP2 RVA 0x29eb680
    [[nodiscard]] const char* GoodyHutSubType::GetGoodyHut() const { return m_GoodyHut.c_str(); }

    // Linux XP2 RVA 0x242f9a0
    [[nodiscard]] const char* GoodyHutSubType::GetSubTypeGoodyHut() const { return m_SubTypeGoodyHut.c_str(); }

    // Linux XP2 RVA 0x2b07ba0
    [[nodiscard]] bool GoodyHutSubType::IsExperience() const { return m_Experience; }

    // Linux XP2 RVA 0x2b07b80
    [[nodiscard]] bool GoodyHutSubType::IsMinOneCity() const { return m_MinOneCity; }

    // Linux XP2 RVA 0x2b07bc0
    [[nodiscard]] bool GoodyHutSubType::IsRelic() const { return m_Relic; }

    // Linux XP2 RVA 0x2b07c80
    [[nodiscard]] bool GoodyHutSubType::IsRequiresUnit() const { return m_RequiresUnit; }

    // Linux XP2 RVA 0x2b07bd0
    [[nodiscard]] bool GoodyHutSubType::IsTrader() const { return m_Trader; }

    // Linux XP2 RVA 0x2b07b90
    [[nodiscard]] bool GoodyHutSubType::IsUpgradeUnit() const { return m_UpgradeUnit; }

    // Linux XP2 RVA 0x2b07c90
    [[nodiscard]] std::uint32_t GoodyHutSubType::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2b07bb0
    [[nodiscard]] std::int32_t GoodyHutSubType::GetHeal() const { return m_Heal; }

    // Linux XP2 RVA 0x2b07c50
    [[nodiscard]] std::uint32_t GoodyHutSubType::GetSubTypeGoodyHutHash() const { return m_SubTypeGoodyHutHash; }

    // Linux XP2 RVA 0x2b07b70
    [[nodiscard]] std::int32_t GoodyHutSubType::GetTurn() const { return m_Turn; }

    // Linux XP2 RVA 0x22d0170
    [[nodiscard]] std::uint32_t GoodyHutSubType::GetTypeHash() const { return m_SubTypeGoodyHutHash; }

    // Linux XP2 RVA 0x2b07a70
    [[nodiscard]] std::int32_t GoodyHutSubType::GetWeight() const { return m_Weight; }

}
