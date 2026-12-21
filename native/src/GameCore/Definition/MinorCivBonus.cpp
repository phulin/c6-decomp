#include "String/BasicT.inl"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x20e95c0
uint32 GameCore::Definition::MinorCivBonus::GetTypeHash() const {
    return m_MinorCivBonusTypeHash;
}

// Linux XP2 RVA 0x20e9ef0
uint32 GameCore::Definition::MinorCivBonus::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x223ed20
void GameCore::Definition::MinorCivBonus::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22e5c80
void GameCore::Definition::MinorCivBonus::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2c607a0
uint32 GameCore::Definition::MinorCivBonus::GetMinorCivBonusTypeHash() const {
    return m_MinorCivBonusTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2202740
void MinorCivBonus::SetMinorCivBonusType(const char * minorCivBonusType) {
    if (minorCivBonusType) {
        m_MinorCivBonusType = minorCivBonusType;
        m_MinorCivBonusTypeHash = GameCore::Utilities::MakeHash(minorCivBonusType);
    } else {
        m_MinorCivBonusType.Empty();
        m_MinorCivBonusTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2202780
void MinorCivBonus::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x231cf00
void MinorCivBonus::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231cf30
const char * MinorCivBonus::GetTypeName() const { return m_MinorCivBonusType.c_str(); }

// Linux XP2 RVA 0x295e370
const char * MinorCivBonus::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x2c606f0
const char * MinorCivBonus::GetMinorCivBonusType() const { return m_MinorCivBonusType.c_str(); }

// Linux XP2 RVA 0x223ecc0
MinorCivBonus::MinorCivBonus() = default;

// Linux XP2 RVA 0x227df30
// Linux XP2 RVA 0x227df60
MinorCivBonus::~MinorCivBonus() = default;

} // namespace GameCore::Definition
