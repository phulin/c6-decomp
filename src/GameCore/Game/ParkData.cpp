#include "GameCore/Game/ParkData.hpp"

#include "AutoVariableString.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/NationalParkID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "String/BasicT.inl"

namespace GameCore::Game {

// Linux XP2 RVA 0x2a04a30
ParkData::ParkData() : m_eFounder(static_cast<PlayerTypes>(-1)), m_iTurnFounded(-1) {}

// Linux XP2 RVA 0x2a04a80
ParkData::ParkData(PlayerTypes eFounder, PlotCoord) : m_eFounder(eFounder) {
    m_iTurnFounded = Context::Globals::GetGame()->GetCurrentGameTurn();
}

// Linux XP2 RVA 0x2a04ae0
AutoVariableString ParkData::toString() const {
    AutoVariableString returnVal;
    returnVal.reserve(0x200);
    returnVal.sprintf("m_eFounder = %i, m_iTurnFounded = %i, m_szName = %s",
                      m_eFounder, m_iTurnFounded, m_szName.c_str());
    return returnVal;
}

// Linux XP2 RVA 0x2a04b60
NationalParkID ParkData::GetID() const {
    const unsigned int plotCount = m_aPlotIndices.size();
    const PlayerTypes founder = m_eFounder;
    unsigned int plotID = 0;
    if (plotCount != 0)
        plotID = static_cast<unsigned int>(m_aPlotIndices[0]);
    return NationalParkID(founder, plotID);
}

// Linux XP2 RVA 0x2a816a0
String::Basic ParkData::GetName() const { return m_szName; }

} // namespace GameCore::Game

// Linux XP2 RVA 0x2a07440
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::ParkData & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
