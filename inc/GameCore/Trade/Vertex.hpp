#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class UnitID; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Trade { class Graph; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/PlayerTypes.hpp"
#include "int16.hpp"

namespace GameCore::Trade {

struct Vertex {
    friend class Graph;
    enum class VertexTypes : int16 { NO_VERTEX = -1, VERTEX_CITY = 0, VERTEX_UNIT = 1, VERTEX_PLOT = 2, };
private:
    GameCore::Trade::Vertex::VertexTypes m_eType;
    int m_iData1;
    int m_iData2;
public:
    // XP2 declaration 0x2bf8520
    Vertex();
    // XP2 declaration 0x2bfe340
    bool operator==(const GameCore::Trade::Vertex & rhs) const;
    bool operator!=(const GameCore::Trade::Vertex &) const;
    // XP2 declaration 0x2bf7f10
    void Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2bf7f90
    void Read(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x2bf8530
    bool IsValid() const;
    // XP2 declaration 0x2bf8540
    size_t GetHash() const;
    // XP2 declaration 0x2bf8580
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x2bf85e0
    Vertex(GameCore::Trade::Vertex::VertexTypes eType);
    // XP2 declaration 0x2bf85f0
    Vertex(GameCore::Player::CityID kCityID);
    // XP2 declaration 0x2bf8620
    Vertex(GameCore::Player::UnitID kUnitID);
    // XP2 declaration 0x2bf8650
    Vertex(GameCore::PlotCoord kPlotCoord);
    // XP2 declaration 0x2bf8670
    Vertex(GameCore::Trade::Vertex::VertexTypes eType, int iData1, int iData2);
    // XP2 declaration 0x2bf8680
    GameCore::PlayerTypes GetPlayer() const;
    // XP2 declaration 0x2bf86d0
    GameCore::Player::CityID AsCityID() const;
    // XP2 declaration 0x2bf86f0
    GameCore::Player::UnitID AsUnitID() const;
    // XP2 declaration 0x2bf8710
    GameCore::PlotCoord AsPlotCoord() const;
    // XP2 declaration 0x2bf8730
    bool HasActiveTradingPost(GameCore::PlayerTypes ePlayer) const;
};

} // namespace GameCore::Trade
