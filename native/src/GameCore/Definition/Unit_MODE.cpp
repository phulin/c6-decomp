#include "String/BasicT.inl"
#include "GameCore/Definition/Unit_MODE.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x21d64a0
int32 GameCore::Definition::Unit_MODE::GetActionCharges() const {
    return m_ActionCharges;
}

// Linux XP2 RVA 0x21d7440
uint32 GameCore::Definition::Unit_MODE::GetTypeHash() const {
    return m_UnitTypeHash;
}

// Linux XP2 RVA 0x2277270
void GameCore::Definition::Unit_MODE::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2277280
void GameCore::Definition::Unit_MODE::SetActionCharges(int32 actionCharges) {
    this->m_ActionCharges = actionCharges;
}

// Linux XP2 RVA 0x23101f0
void GameCore::Definition::Unit_MODE::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e490
void Unit_MODE::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231ed20
void Unit_MODE::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ed50
const char * Unit_MODE::GetTypeName() const {
    return m_UnitType.c_str();
}

// Linux XP2 RVA 0x2277230
Unit_MODE::Unit_MODE() = default;

// Linux XP2 RVA 0x2281ae0
// Linux XP2 RVA 0x2281b10
Unit_MODE::~Unit_MODE() = default;

} // namespace GameCore::Definition
