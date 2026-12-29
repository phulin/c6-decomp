#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation_XP2.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::UnitOperation_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::UnitOperation_XP2::SetCO2Production(int32 cO2Production) {
    this->m_CO2Production = cO2Production;
}
inline void GameCore::Definition::UnitOperation_XP2::SetIsIsDisabled(bool isDisabled) {
    this->m_IsDisabled = isDisabled;
}
inline void GameCore::Definition::UnitOperation_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::UnitOperation_XP2::GetTypeHash() const {
    return m_OperationTypeHash;
}
inline uint32 GameCore::Definition::UnitOperation_XP2::GetOperationTypeHash() const {
    return m_OperationTypeHash;
}
inline bool GameCore::Definition::UnitOperation_XP2::IsIsDisabled() const {
    return m_IsDisabled;
}
namespace GameCore::Definition {
inline void UnitOperation_XP2::SetOperationType(const char * operationType) {
    if (operationType) {
        m_OperationType = operationType;
        m_OperationTypeHash = GameCore::Utilities::MakeHash(operationType);
    } else {
        m_OperationType.Empty();
        m_OperationTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void UnitOperation_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
