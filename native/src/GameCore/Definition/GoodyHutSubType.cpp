#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/GoodyHutSubType.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2235b00
void GameCore::Definition::GoodyHutSubType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2235b10
void GameCore::Definition::GoodyHutSubType::SetIsExperience(bool experience) {
    this->m_Experience = experience;
}

// Linux XP2 RVA 0x2235b20
void GameCore::Definition::GoodyHutSubType::SetHeal(int32 heal) {
    this->m_Heal = heal;
}

// Linux XP2 RVA 0x2235b30
void GameCore::Definition::GoodyHutSubType::SetIsMinOneCity(bool minOneCity) {
    this->m_MinOneCity = minOneCity;
}

// Linux XP2 RVA 0x2235b40
void GameCore::Definition::GoodyHutSubType::SetIsRelic(bool relic) {
    this->m_Relic = relic;
}

// Linux XP2 RVA 0x2235b50
void GameCore::Definition::GoodyHutSubType::SetIsRequiresUnit(bool requiresUnit) {
    this->m_RequiresUnit = requiresUnit;
}

// Linux XP2 RVA 0x2235b60
void GameCore::Definition::GoodyHutSubType::SetIsTrader(bool trader) {
    this->m_Trader = trader;
}

// Linux XP2 RVA 0x2235b70
void GameCore::Definition::GoodyHutSubType::SetTurn(int32 turn) {
    this->m_Turn = turn;
}

// Linux XP2 RVA 0x2235b80
void GameCore::Definition::GoodyHutSubType::SetIsUpgradeUnit(bool upgradeUnit) {
    this->m_UpgradeUnit = upgradeUnit;
}

// Linux XP2 RVA 0x2235b90
void GameCore::Definition::GoodyHutSubType::SetWeight(int32 weight) {
    this->m_Weight = weight;
}

// Linux XP2 RVA 0x22946c0
int32 GameCore::Definition::GoodyHutSubType::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22cfc40
void GameCore::Definition::GoodyHutSubType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22d0170
uint32 GameCore::Definition::GoodyHutSubType::GetTypeHash() const {
    return m_SubTypeGoodyHutHash;
}

// Linux XP2 RVA 0x2b07a70
int32 GameCore::Definition::GoodyHutSubType::GetWeight() const {
    return m_Weight;
}

// Linux XP2 RVA 0x2b07b70
int32 GameCore::Definition::GoodyHutSubType::GetTurn() const {
    return m_Turn;
}

// Linux XP2 RVA 0x2b07b80
bool GameCore::Definition::GoodyHutSubType::IsMinOneCity() const {
    return m_MinOneCity;
}

// Linux XP2 RVA 0x2b07b90
bool GameCore::Definition::GoodyHutSubType::IsUpgradeUnit() const {
    return m_UpgradeUnit;
}

// Linux XP2 RVA 0x2b07ba0
bool GameCore::Definition::GoodyHutSubType::IsExperience() const {
    return m_Experience;
}

// Linux XP2 RVA 0x2b07bb0
int32 GameCore::Definition::GoodyHutSubType::GetHeal() const {
    return m_Heal;
}

// Linux XP2 RVA 0x2b07bc0
bool GameCore::Definition::GoodyHutSubType::IsRelic() const {
    return m_Relic;
}

// Linux XP2 RVA 0x2b07bd0
bool GameCore::Definition::GoodyHutSubType::IsTrader() const {
    return m_Trader;
}

// Linux XP2 RVA 0x2b07c50
uint32 GameCore::Definition::GoodyHutSubType::GetSubTypeGoodyHutHash() const {
    return m_SubTypeGoodyHutHash;
}

// Linux XP2 RVA 0x2b07c80
bool GameCore::Definition::GoodyHutSubType::IsRequiresUnit() const {
    return m_RequiresUnit;
}

// Linux XP2 RVA 0x2b07c90
uint32 GameCore::Definition::GoodyHutSubType::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fa260
void GoodyHutSubType::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21fa2c0
void GoodyHutSubType::SetGoodyHut(const char * goodyHut) {
    if (goodyHut) {
        m_GoodyHut = goodyHut;
    } else {
        m_GoodyHut.Empty();
    }
}

// Linux XP2 RVA 0x21fa2e0
void GoodyHutSubType::SetModifierID(const char * modifierID) {
    if (modifierID) {
        m_ModifierID = modifierID;
    } else {
        m_ModifierID.Empty();
    }
}

// Linux XP2 RVA 0x21fa300
void GoodyHutSubType::SetSubTypeGoodyHut(const char * subTypeGoodyHut) {
    if (subTypeGoodyHut) {
        m_SubTypeGoodyHut = subTypeGoodyHut;
        m_SubTypeGoodyHutHash = GameCore::Utilities::MakeHash(subTypeGoodyHut);
    } else {
        m_SubTypeGoodyHut.Empty();
        m_SubTypeGoodyHutHash = 0;
    }
}

// Linux XP2 RVA 0x231c200
void GoodyHutSubType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c230
const char * GoodyHutSubType::GetTypeName() const {
    return m_SubTypeGoodyHut.c_str();
}

// Linux XP2 RVA 0x242f9a0
const char * GoodyHutSubType::GetSubTypeGoodyHut() const { return m_SubTypeGoodyHut.c_str(); }

// Linux XP2 RVA 0x29eb680
const char * GoodyHutSubType::GetGoodyHut() const { return m_GoodyHut.c_str(); }

// Linux XP2 RVA 0x2b07dd0
const char * GoodyHutSubType::GetDescription() const {
    return m_Description.IsValid() ? m_Description.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2235a70
GoodyHutSubType::GoodyHutSubType() = default;

// Linux XP2 RVA 0x227c3b0
// Linux XP2 RVA 0x227c3f0
GoodyHutSubType::~GoodyHutSubType() = default;

} // namespace GameCore::Definition
