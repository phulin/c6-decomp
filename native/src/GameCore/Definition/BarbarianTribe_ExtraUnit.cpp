#include "String/BasicT.inl"
#include "GameCore/Definition/BarbarianTribe_ExtraUnit.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2222970
void GameCore::Definition::BarbarianTribe_ExtraUnit::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2222980
void GameCore::Definition::BarbarianTribe_ExtraUnit::SetNumber(int32 number) {
    this->m_Number = number;
}

// Linux XP2 RVA 0x22ac900
void GameCore::Definition::BarbarianTribe_ExtraUnit::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x28298b0
uint32 GameCore::Definition::BarbarianTribe_ExtraUnit::GetTribeTypeHash() const {
    return m_TribeTypeHash;
}

// Linux XP2 RVA 0x28298e0
int32 GameCore::Definition::BarbarianTribe_ExtraUnit::GetNumber() const {
    return m_Number;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ea630
void BarbarianTribe_ExtraUnit::SetTribeType(const char * tribeType) {
    if (tribeType) {
        m_TribeType = tribeType;
        m_TribeTypeHash = GameCore::Utilities::MakeHash(tribeType);
    } else {
        m_TribeType.Empty();
        m_TribeTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ea670
void BarbarianTribe_ExtraUnit::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231ad60
void BarbarianTribe_ExtraUnit::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x28298d0
const char * BarbarianTribe_ExtraUnit::GetUnitType() const { return m_UnitType.c_str(); }

// Linux XP2 RVA 0x2222910
BarbarianTribe_ExtraUnit::BarbarianTribe_ExtraUnit() = default;

// Linux XP2 RVA 0x22789c0
// Linux XP2 RVA 0x22789f0
BarbarianTribe_ExtraUnit::~BarbarianTribe_ExtraUnit() = default;

} // namespace GameCore::Definition
