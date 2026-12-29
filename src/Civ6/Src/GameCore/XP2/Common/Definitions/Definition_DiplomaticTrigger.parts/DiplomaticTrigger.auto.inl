#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTrigger.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::DiplomaticTrigger::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline void GameCore::Definition::DiplomaticTrigger::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::DiplomaticTrigger::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::DiplomaticTrigger::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::DiplomaticTrigger::GetTypeHash() const {
    return m_TriggerTypeHash;
}
namespace GameCore::Definition {
inline void DiplomaticTrigger::SetTriggerType(const char * triggerType) {
    if (triggerType) {
        m_TriggerType = triggerType;
        m_TriggerTypeHash = GameCore::Utilities::MakeHash(triggerType);
    } else {
        m_TriggerType.Empty();
        m_TriggerTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void DiplomaticTrigger::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline const DiplomaticStateReferenceCollection & DiplomaticTrigger::GetRequiredStateCollection() const {
    return m_RequiredStateCollection;
}
}
namespace GameCore::Definition {
inline void DiplomaticTrigger::SetRequiredStateCollection(DiplomaticStateReferenceCollection && requiredStateCollection) {
    m_RequiredStateCollection = std::move(requiredStateCollection);
}
}
