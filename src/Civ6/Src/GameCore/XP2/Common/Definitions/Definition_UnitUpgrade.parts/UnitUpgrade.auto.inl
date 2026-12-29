#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitUpgrade.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::UnitUpgrade::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::UnitUpgrade::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::UnitUpgrade::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
namespace GameCore::Definition {
inline const GameCore::Definition::Unit * UnitUpgrade::GetUnitReference() const { return m_UnitReference; }
}
namespace GameCore::Definition {
inline void UnitUpgrade::SetUnit(const char * unit) {
    if (unit) {
        m_Unit = unit;
        m_UnitHash = GameCore::Utilities::MakeHash(unit);
    } else {
        m_Unit.Empty();
        m_UnitHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void UnitUpgrade::SetUpgradeUnit(const char * upgradeUnit) {
    if (upgradeUnit) {
        m_UpgradeUnit = upgradeUnit;
    } else {
        m_UpgradeUnit.Empty();
    }
}
}
namespace GameCore::Definition {
inline void UnitUpgrade::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void UnitUpgrade::SetUnitReference(const GameCore::Definition::Unit * unitReference) { m_UnitReference = unitReference; }
}
namespace GameCore::Definition {
inline void UnitUpgrade::SetUpgradeUnitReference(const GameCore::Definition::Unit * upgradeUnitReference) { m_UpgradeUnitReference = upgradeUnitReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Unit * UnitUpgrade::GetUpgradeUnitReference() const { return m_UpgradeUnitReference; }
}
namespace GameCore::Definition {
}
