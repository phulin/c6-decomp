#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NodeDefinition.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::NodeDefinition::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::NodeDefinition::SetNodeId(int32 nodeId) {
    this->m_NodeId = nodeId;
}
inline void GameCore::Definition::NodeDefinition::SetShapeId(int32 shapeId) {
    this->m_ShapeId = shapeId;
}
inline void GameCore::Definition::NodeDefinition::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::NodeDefinition::GetTypeHash() const {
    return m_NodeTypeHash;
}
inline uint32 GameCore::Definition::NodeDefinition::GetCollectionIndex() const {
    return m_CollectionIndex;
}
namespace GameCore::Definition {
inline void NodeDefinition::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NodeDefinition::SetNodeType(const char * nodeType) {
    if (nodeType) {
        m_NodeType = nodeType;
        m_NodeTypeHash = GameCore::Utilities::MakeHash(nodeType);
    } else {
        m_NodeType.Empty();
        m_NodeTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void NodeDefinition::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * NodeDefinition::GetTypeName() const {
    return m_NodeType.c_str();
}
}
namespace GameCore::Definition {
inline const char * NodeDefinition::GetNodeType() const {
    return m_NodeType.c_str();
}
}
namespace GameCore::Definition {
}
