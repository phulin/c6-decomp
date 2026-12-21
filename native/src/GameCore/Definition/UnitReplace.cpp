#include "String/BasicT.inl"
#include "GameCore/Definition/UnitReplace.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2276a90
void GameCore::Definition::UnitReplace::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2316250
void GameCore::Definition::UnitReplace::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2316780
uint32 GameCore::Definition::UnitReplace::GetTypeHash() const {
    return m_CivUniqueUnitTypeHash;
}

// Linux XP2 RVA 0x23245c0
int32 GameCore::Definition::UnitReplace::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x221de70
void UnitReplace::SetCivUniqueUnitType(const char * civUniqueUnitType) {
    if (civUniqueUnitType) {
        m_CivUniqueUnitType = civUniqueUnitType;
        m_CivUniqueUnitTypeHash = GameCore::Utilities::MakeHash(civUniqueUnitType);
    } else {
        m_CivUniqueUnitType.Empty();
        m_CivUniqueUnitTypeHash = 0;
    }
}

// Linux XP2 RVA 0x221deb0
void UnitReplace::SetReplacesUnitType(const char * replacesUnitType) {
    if (replacesUnitType) {
        m_ReplacesUnitType = replacesUnitType;
    } else {
        m_ReplacesUnitType.Empty();
    }
}

// Linux XP2 RVA 0x231f1a0
void UnitReplace::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231f1d0
const char * UnitReplace::GetTypeName() const {
    return m_CivUniqueUnitType.c_str();
}

// Linux XP2 RVA 0x23256c0
void UnitReplace::SetBaseUnitReference(const GameCore::Definition::Unit * baseUnitReference) { m_BaseUnitReference = baseUnitReference; }

// Linux XP2 RVA 0x23256f0
void UnitReplace::SetReplacementUnitReference(const GameCore::Definition::Unit * replacementUnitReference) { m_ReplacementUnitReference = replacementUnitReference; }

// Linux XP2 RVA 0x26aeb80
const GameCore::Definition::Unit * UnitReplace::GetReplacementUnitReference() const { return m_ReplacementUnitReference; }

// Linux XP2 RVA 0x294d1f0
const GameCore::Definition::Unit * UnitReplace::GetBaseUnitReference() const { return m_BaseUnitReference; }

// Linux XP2 RVA 0x2276a30
UnitReplace::UnitReplace() = default;

// Linux XP2 RVA 0x2281990
// Linux XP2 RVA 0x22819c0
UnitReplace::~UnitReplace() = default;

} // namespace GameCore::Definition
