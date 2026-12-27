#include "GameCore/PlotCoordXY.inl"
#include "GameCore/Trade/Vertex.hpp"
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

// Linux XP2 RVA 0x2bf8520
Vertex::Vertex() : m_eType(VertexTypes::NO_VERTEX) {}

// Linux XP2 RVA 0x2bf85e0
Vertex::Vertex(Vertex::VertexTypes eType)
    : m_eType(eType), m_iData1(-1), m_iData2(-1) {}

// Linux XP2 RVA 0x2bf85f0
Vertex::Vertex(Player::CityID kCityID)
    : m_eType(VertexTypes::VERTEX_CITY), m_iData1(static_cast<int>(kCityID.GetPlayer())), m_iData2(kCityID.GetID()) {}

// Linux XP2 RVA 0x2bf8620
Vertex::Vertex(Player::UnitID kUnitID)
    : m_eType(VertexTypes::VERTEX_UNIT), m_iData1(static_cast<int>(kUnitID.GetPlayer())), m_iData2(kUnitID.GetID()) {}

// Linux XP2 RVA 0x2bf8650
Vertex::Vertex(PlotCoord kPlotCoord)
    : m_eType(VertexTypes::VERTEX_PLOT), m_iData1(kPlotCoord.x), m_iData2(kPlotCoord.y) {}

// Linux XP2 RVA 0x2bf8670
Vertex::Vertex(Vertex::VertexTypes eType, int iData1, int iData2)
    : m_eType(eType), m_iData1(iData1), m_iData2(iData2) {}

// Linux XP2 RVA 0x2bf8530
bool Vertex::IsValid() const {
    return m_eType != VertexTypes::NO_VERTEX;
}

// Linux XP2 RVA 0x2bf8540
size_t Vertex::GetHash() const {
    auto packed = (static_cast<uint64_t>(m_eType) << 48) |
                  (static_cast<uint64_t>(m_iData1) << 32) | static_cast<uint64_t>(m_iData2);
    return std::MSVC2012::Detail::_Bitwise_hash<unsigned long long>{}(packed);
}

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
    saveTo << 1;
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

// Linux XP2 RVA 0x2bfe340
bool Vertex::operator==(const Vertex & rhs) const {
    return m_eType == rhs.m_eType && m_iData1 == rhs.m_iData1 && m_iData2 == rhs.m_iData2;
}

// Linux XP2 RVA 0x2bf8580
AutoVariableString Vertex::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eType = %i, m_iData1 = %i, m_iData2 = %i", static_cast<int>(m_eType), m_iData1, m_iData2);
    return text;
}

} // namespace GameCore::Trade

// Linux XP2 RVA 0x2bfc9c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Trade::Vertex & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
