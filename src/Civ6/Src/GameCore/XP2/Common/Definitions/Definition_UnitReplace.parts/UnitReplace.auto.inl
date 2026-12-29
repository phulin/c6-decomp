#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::UnitReplace::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::UnitReplace::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::UnitReplace::GetTypeHash() const {
    return m_CivUniqueUnitTypeHash;
}
inline int32 GameCore::Definition::UnitReplace::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
namespace GameCore::Definition {
inline void UnitReplace::SetCivUniqueUnitType(const char * civUniqueUnitType) {
    if (civUniqueUnitType) {
        m_CivUniqueUnitType = civUniqueUnitType;
        m_CivUniqueUnitTypeHash = GameCore::Utilities::MakeHash(civUniqueUnitType);
    } else {
        m_CivUniqueUnitType.Empty();
        m_CivUniqueUnitTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void UnitReplace::SetReplacesUnitType(const char * replacesUnitType) {
    if (replacesUnitType) {
        m_ReplacesUnitType = replacesUnitType;
    } else {
        m_ReplacesUnitType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void UnitReplace::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline void UnitReplace::SetBaseUnitReference(const GameCore::Definition::Unit * baseUnitReference) { m_BaseUnitReference = baseUnitReference; }
}
namespace GameCore::Definition {
inline void UnitReplace::SetReplacementUnitReference(const GameCore::Definition::Unit * replacementUnitReference) { m_ReplacementUnitReference = replacementUnitReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Unit * UnitReplace::GetReplacementUnitReference() const { return m_ReplacementUnitReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Unit * UnitReplace::GetBaseUnitReference() const { return m_BaseUnitReference; }
}
namespace GameCore::Definition {
}
