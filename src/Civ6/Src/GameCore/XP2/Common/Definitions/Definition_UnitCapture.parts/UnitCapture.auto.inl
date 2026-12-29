#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCapture.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::UnitCapture::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::UnitCapture::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::UnitCapture::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
namespace GameCore::Definition {
inline const GameCore::Definition::Unit * UnitCapture::GetBecomeUnitReference() const { return m_BecomeUnitReference; }
}
namespace GameCore::Definition {
inline void UnitCapture::SetBecomesUnitType(const char * becomesUnitType) {
    if (becomesUnitType) {
        m_BecomesUnitType = becomesUnitType;
    } else {
        m_BecomesUnitType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void UnitCapture::SetCapturedUnitType(const char * capturedUnitType) {
    if (capturedUnitType) {
        m_CapturedUnitType = capturedUnitType;
    } else {
        m_CapturedUnitType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void UnitCapture::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void UnitCapture::SetBecomeUnitReference(const GameCore::Definition::Unit * becomeUnitReference) { m_BecomeUnitReference = becomeUnitReference; }
}
namespace GameCore::Definition {
}
