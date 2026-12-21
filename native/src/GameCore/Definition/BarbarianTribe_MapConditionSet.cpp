#include "String/BasicT.inl"
#include "GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2222bd0
void GameCore::Definition::BarbarianTribe_MapConditionSet::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2222be0
void GameCore::Definition::BarbarianTribe_MapConditionSet::SetPriority(int32 priority) {
    this->m_Priority = priority;
}

// Linux XP2 RVA 0x2283c90
int32 GameCore::Definition::BarbarianTribe_MapConditionSet::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22acf20
void GameCore::Definition::BarbarianTribe_MapConditionSet::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22ad450
uint32 GameCore::Definition::BarbarianTribe_MapConditionSet::GetTypeHash() const {
    return m_MapConditionSetTypeHash;
}

// Linux XP2 RVA 0x263cfd0
uint32 GameCore::Definition::BarbarianTribe_MapConditionSet::GetTribeTypeHash() const {
    return m_TribeTypeHash;
}

// Linux XP2 RVA 0x263cfe0
int32 GameCore::Definition::BarbarianTribe_MapConditionSet::GetPriority() const {
    return m_Priority;
}

// Linux XP2 RVA 0x263d020
uint32 GameCore::Definition::BarbarianTribe_MapConditionSet::GetMapConditionSetTypeHash() const {
    return m_MapConditionSetTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eab00
void BarbarianTribe_MapConditionSet::SetMapConditionSetType(const char * mapConditionSetType) {
    if (mapConditionSetType) {
        m_MapConditionSetType = mapConditionSetType;
        m_MapConditionSetTypeHash = GameCore::Utilities::MakeHash(mapConditionSetType);
    } else {
        m_MapConditionSetType.Empty();
        m_MapConditionSetTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21eab40
void BarbarianTribe_MapConditionSet::SetTest(const char * test) {
    if (test) {
        m_Test = test;
        m_TestHash = GameCore::Utilities::MakeHash(test);
    } else {
        m_Test.Empty();
        m_TestHash = 0;
    }
}

// Linux XP2 RVA 0x21eab80
void BarbarianTribe_MapConditionSet::SetTribeType(const char * tribeType) {
    if (tribeType) {
        m_TribeType = tribeType;
        m_TribeTypeHash = GameCore::Utilities::MakeHash(tribeType);
    } else {
        m_TribeType.Empty();
        m_TribeTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2283cf0
void BarbarianTribe_MapConditionSet::SetTribeTypeReference(const GameCore::Definition::BarbarianTribe * tribeTypeReference) { m_TribeTypeReference = tribeTypeReference; }

// Linux XP2 RVA 0x231ad80
void BarbarianTribe_MapConditionSet::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231adb0
const char * BarbarianTribe_MapConditionSet::GetTypeName() const {
    return m_MapConditionSetType.c_str();
}

// Linux XP2 RVA 0x2222b50
BarbarianTribe_MapConditionSet::BarbarianTribe_MapConditionSet() = default;

// Linux XP2 RVA 0x2278a70
// Linux XP2 RVA 0x2278ab0
BarbarianTribe_MapConditionSet::~BarbarianTribe_MapConditionSet() = default;

} // namespace GameCore::Definition
