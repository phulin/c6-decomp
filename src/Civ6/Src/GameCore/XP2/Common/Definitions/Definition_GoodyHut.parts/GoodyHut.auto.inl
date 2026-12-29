#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::GoodyHut::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GoodyHut::SetIsShowMoment(bool showMoment) {
    this->m_ShowMoment = showMoment;
}
inline void GameCore::Definition::GoodyHut::SetWeight(int32 weight) {
    this->m_Weight = weight;
}
inline int32 GameCore::Definition::GoodyHut::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::GoodyHut::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::GoodyHut::GetTypeHash() const {
    return m_GoodyHutTypeHash;
}
inline bool GameCore::Definition::GoodyHut::IsShowMoment() const {
    return m_ShowMoment;
}
inline uint32 GameCore::Definition::GoodyHut::GetCollectionIndex() const {
    return m_CollectionIndex;
}
namespace GameCore::Definition {
inline void GoodyHut::SetGoodyHutType(const char * goodyHutType) {
    if (goodyHutType) {
        m_GoodyHutType = goodyHutType;
        m_GoodyHutTypeHash = GameCore::Utilities::MakeHash(goodyHutType);
    } else {
        m_GoodyHutType.Empty();
        m_GoodyHutTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void GoodyHut::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
    } else {
        m_ImprovementType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GoodyHut::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) { m_ImprovementReference = improvementReference; }
}
namespace GameCore::Definition {
inline void GoodyHut::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * GoodyHut::GetTypeName() const {
    return m_GoodyHutType.c_str();
}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline void GoodyHut::SetSubTypeGoodyHutCollection(GoodyHutSubTypeReferenceCollection && subTypeGoodyHutCollection) {
    m_SubTypeGoodyHutCollection = std::move(subTypeGoodyHutCollection);
}
}
