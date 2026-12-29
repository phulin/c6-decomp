#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline int32 GameCore::Definition::BoostHandler::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline uint32 GameCore::Definition::BoostHandler::GetOperationNameHash() const {
    return m_OperationNameHash;
}
inline uint32 GameCore::Definition::BoostHandler::GetUniquenessTagHash() const {
    return m_UniquenessTagHash;
}
inline uint32 GameCore::Definition::BoostHandler::GetWinnowFunctionHash() const {
    return m_WinnowFunctionHash;
}
inline void GameCore::Definition::BoostHandler::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::BoostHandler::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const GameCore::Definition::BoostName * BoostHandler::GetBoostTypeReference() const { return m_BoostTypeReference; }
}
namespace GameCore::Definition {
inline const char * BoostHandler::GetBehaviorTree() const {
    return m_BehaviorTree.IsValid() ? m_BehaviorTree.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline void BoostHandler::SetTechBoostType(const char * techBoostType) {
    if (techBoostType) {
        m_TechBoostType = techBoostType;
    } else {
        m_TechBoostType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void BoostHandler::SetBoostTypeReference(const GameCore::Definition::BoostName * boostTypeReference) { m_BoostTypeReference = boostTypeReference; }
}
namespace GameCore::Definition {
inline void BoostHandler::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
