#include "String/BasicT.inl"
#include "GameCore/Definition/NodeDefinition.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/NodeDefinition.cpp.h"













namespace GameCore::Definition {



// Linux XP2 RVA 0x2204790
void NodeDefinition::SetNodeType(const char * nodeType) {
    if (nodeType) {
        m_NodeType = nodeType;
        m_NodeTypeHash = GameCore::Utilities::MakeHash(nodeType);
    } else {
        m_NodeType.Empty();
        m_NodeTypeHash = 0;
    }
}









} // namespace GameCore::Definition
