#include "String/BasicT.inl"
#include "GameCore/Definition/BoostName.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x1fccba0
int32 GameCore::Definition::BoostName::GetBoostValue() const {
    return m_BoostValue;
}

// Linux XP2 RVA 0x2224620
void GameCore::Definition::BoostName::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2224630
void GameCore::Definition::BoostName::SetBoostValue(int32 boostValue) {
    this->m_BoostValue = boostValue;
}

// Linux XP2 RVA 0x2284330
int32 GameCore::Definition::BoostName::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22b01c0
void GameCore::Definition::BoostName::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22b06e0
uint32 GameCore::Definition::BoostName::GetTypeHash() const {
    return m_BoostTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ec570
void BoostName::SetBoostType(const char * boostType) {
    if (boostType) {
        m_BoostType = boostType;
        m_BoostTypeHash = GameCore::Utilities::MakeHash(boostType);
    } else {
        m_BoostType.Empty();
        m_BoostTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231af60
void BoostName::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231af90
const char * BoostName::GetTypeName() const {
    return m_BoostType.c_str();
}

// Linux XP2 RVA 0x22245e0
BoostName::BoostName() = default;

// Linux XP2 RVA 0x2278e40
// Linux XP2 RVA 0x2278e70
BoostName::~BoostName() = default;

} // namespace GameCore::Definition
