#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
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
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Reconstruction/src/Types/BitwiseHash.inl"
#include "au/GameCore/Trade/Vertex.cpp.h"

namespace GameCore::Trade {

// Linux XP2 RVA 0x2bf8680
PlayerTypes Vertex::GetPlayer() const {
    if (m_eType == VertexTypes::VERTEX_CITY || m_eType == VertexTypes::VERTEX_UNIT)
        return static_cast<PlayerTypes>(m_iData1);
    if (m_eType == VertexTypes::VERTEX_PLOT) {
        const auto* plot = Context::Globals::GetMap()->GetPlotAtHex(m_iData1, m_iData2);
        if (plot) return plot->GetOwner();
    }
    return PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x2bf86d0
Player::CityID Vertex::AsCityID() const {
    return Player::CityID(static_cast<PlayerTypes>(m_iData1), m_iData2);
}

// Linux XP2 RVA 0x2bf86f0
Player::UnitID Vertex::AsUnitID() const {
    return Player::UnitID(static_cast<PlayerTypes>(m_iData1), m_iData2);
}

// Linux XP2 RVA 0x2bf8710
PlotCoord Vertex::AsPlotCoord() const {
    return PlotCoord(m_iData1, m_iData2);
}

// Linux XP2 RVA 0x2bf8730
bool Vertex::HasActiveTradingPost(PlayerTypes ePlayer) const {
    if (m_eType != VertexTypes::VERTEX_CITY) return false;
    const auto* city = City::CManager::GetCity(AsCityID());
    return city && city->GetTrade().HasActiveTradingPost(ePlayer);
}

// Linux XP2 RVA 0x2bf7f10
void Vertex::Write(::Serialization::OStream & saveTo) const {
    const int version = 1;
    saveTo << version;
    saveTo << static_cast<int>(m_eType);
    saveTo << m_iData1;
    saveTo << m_iData2;
}

// Linux XP2 RVA 0x2bf7f90
void Vertex::Read(::Serialization::IStream & loadFrom) {
    int version, type;
    loadFrom >> version;
    loadFrom >> type;
    m_eType = static_cast<VertexTypes>(type);
    loadFrom >> m_iData1;
    loadFrom >> m_iData2;
}

} // namespace GameCore::Trade

// Linux XP2 RVA 0x2bfc9c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Trade::Vertex & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
