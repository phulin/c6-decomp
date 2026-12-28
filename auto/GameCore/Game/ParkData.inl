#pragma once
#include "GameCore/Game/ParkData.hpp"
namespace GameCore::Game {
inline ParkData::ParkData() : m_eFounder(static_cast<PlayerTypes>(-1)), m_iTurnFounded(-1) {}
}
namespace GameCore::Game {
inline String::Basic ParkData::GetName() const { return m_szName; }
}
#include "AutoVariableString.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/NationalParkID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "String/BasicT.inl"
namespace GameCore::Game {
inline ParkData::ParkData(PlayerTypes eFounder, PlotCoord) : m_eFounder(eFounder) {
    m_iTurnFounded = Context::Globals::GetGame()->GetCurrentGameTurn();
}
}
namespace GameCore::Game {
inline AutoVariableString ParkData::toString() const {
    AutoVariableString returnVal;
    returnVal.reserve(0x200);
    returnVal.sprintf("m_eFounder = %i, m_iTurnFounded = %i, m_szName = %s",
                      m_eFounder, m_iTurnFounded, m_szName.c_str());
    return returnVal;
}
}
