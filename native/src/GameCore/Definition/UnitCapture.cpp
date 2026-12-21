#include "String/BasicT.inl"
#include "GameCore/Definition/UnitCapture.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Unit.hpp"

// Linux XP2 RVA 0x22756e0
void GameCore::Definition::UnitCapture::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2313380
void GameCore::Definition::UnitCapture::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2324030
int32 GameCore::Definition::UnitCapture::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d65e0
const GameCore::Definition::Unit * UnitCapture::GetBecomeUnitReference() const { return m_BecomeUnitReference; }

// Linux XP2 RVA 0x221c7f0
void UnitCapture::SetBecomesUnitType(const char * becomesUnitType) {
    if (becomesUnitType) {
        m_BecomesUnitType = becomesUnitType;
    } else {
        m_BecomesUnitType.Empty();
    }
}

// Linux XP2 RVA 0x221c810
void UnitCapture::SetCapturedUnitType(const char * capturedUnitType) {
    if (capturedUnitType) {
        m_CapturedUnitType = capturedUnitType;
    } else {
        m_CapturedUnitType.Empty();
    }
}

// Linux XP2 RVA 0x231ef80
void UnitCapture::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2324dd0
void UnitCapture::SetBecomeUnitReference(const GameCore::Definition::Unit * becomeUnitReference) { m_BecomeUnitReference = becomeUnitReference; }

// Linux XP2 RVA 0x2275680
UnitCapture::UnitCapture() = default;

// Linux XP2 RVA 0x22815d0
// Linux XP2 RVA 0x2281600
UnitCapture::~UnitCapture() = default;

} // namespace GameCore::Definition
