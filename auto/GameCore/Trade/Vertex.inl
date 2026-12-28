#pragma once
#include "GameCore/Trade/Vertex.hpp"
#include "GameCore/PlotCoordXY.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Trade.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "Types/BitwiseHash.inl"
namespace GameCore::Trade {
inline Vertex::Vertex() : m_eType(VertexTypes::NO_VERTEX) {}
}
namespace GameCore::Trade {
inline bool Vertex::IsValid() const {
    return m_eType != VertexTypes::NO_VERTEX;
}
}
namespace GameCore::Trade {
inline size_t Vertex::GetHash() const {
    auto packed = (static_cast<uint64_t>(m_eType) << 48) |
                  (static_cast<uint64_t>(m_iData1) << 32) | static_cast<uint64_t>(m_iData2);
    return std::MSVC2012::Detail::_Bitwise_hash<std::uint64_t>{}(packed);
}
}
namespace GameCore::Trade {
inline bool Vertex::operator==(const Vertex & rhs) const {
    return m_eType == rhs.m_eType && m_iData1 == rhs.m_iData1 && m_iData2 == rhs.m_iData2;
}
}
namespace GameCore::Trade {
inline Vertex::Vertex(Vertex::VertexTypes eType)
    : m_eType(eType), m_iData1(-1), m_iData2(-1) {}
}
namespace GameCore::Trade {
inline Vertex::Vertex(Player::CityID kCityID)
    : m_eType(VertexTypes::VERTEX_CITY), m_iData1(static_cast<int>(kCityID.GetPlayer())), m_iData2(kCityID.GetID()) {}
}
namespace GameCore::Trade {
inline Vertex::Vertex(Player::UnitID kUnitID)
    : m_eType(VertexTypes::VERTEX_UNIT), m_iData1(static_cast<int>(kUnitID.GetPlayer())), m_iData2(kUnitID.GetID()) {}
}
namespace GameCore::Trade {
inline Vertex::Vertex(PlotCoord kPlotCoord)
    : m_eType(VertexTypes::VERTEX_PLOT), m_iData1(kPlotCoord.x), m_iData2(kPlotCoord.y) {}
}
namespace GameCore::Trade {
inline Vertex::Vertex(Vertex::VertexTypes eType, int iData1, int iData2)
    : m_eType(eType), m_iData1(iData1), m_iData2(iData2) {}
}
namespace GameCore::Trade {
inline AutoVariableString Vertex::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eType = %i, m_iData1 = %i, m_iData2 = %i", static_cast<int>(m_eType), m_iData1, m_iData2);
    return text;
}
}
