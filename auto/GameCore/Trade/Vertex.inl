#pragma once
#include "GameCore/Trade/Vertex.hpp"
namespace GameCore::Trade {
inline bool Vertex::IsValid() const {
    return m_eType != VertexTypes::NO_VERTEX;
}
}
namespace GameCore::Trade {
inline bool Vertex::operator==(const Vertex & rhs) const {
    return m_eType == rhs.m_eType && m_iData1 == rhs.m_iData1 && m_iData2 == rhs.m_iData2;
}
}
