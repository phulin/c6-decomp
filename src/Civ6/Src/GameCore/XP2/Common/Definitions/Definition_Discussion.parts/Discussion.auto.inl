#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::Discussion::GetTypeHash() const {
    return m_DiscussionTypeHash;
}
inline int32 GameCore::Definition::Discussion::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Discussion::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Discussion::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Discussion::GetEmergencyTypeHash() const {
    return m_EmergencyTypeHash;
}

namespace GameCore::Definition {
inline void Discussion::SetEmergencyReference(const GameCore::Definition::EmergencyAlliance * emergencyReference) { m_EmergencyReference = emergencyReference; }
}
namespace GameCore::Definition {
inline void Discussion::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Discussion::GetTypeName() const {
    return m_DiscussionType.c_str();
}
}
namespace GameCore::Definition {
inline const char * Discussion::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline const char * Discussion::GetEmergencyType() const { return m_EmergencyType.IsValid() ? m_EmergencyType.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * Discussion::GetDiscussionType() const {
    return m_DiscussionType.c_str();
}
}
namespace GameCore::Definition {
inline const CongressAiChangeReferenceCollection & Discussion::GetAiChangeCollectionReference() const {
    return m_AiChangeCollectionReference;
}
}
namespace GameCore::Definition {
inline void Discussion::SetAiChangeCollectionReference(CongressAiChangeReferenceCollection && aiChangeCollectionReference) {
    m_AiChangeCollectionReference = std::move(aiChangeCollectionReference);
}
}
