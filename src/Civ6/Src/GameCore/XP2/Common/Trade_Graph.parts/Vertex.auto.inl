#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Reconstruction/src/Types/BitwiseHash.inl"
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
