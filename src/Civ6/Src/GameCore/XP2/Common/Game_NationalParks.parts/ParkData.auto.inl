#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
namespace GameCore::Game {
inline ParkData::ParkData() : m_eFounder(static_cast<PlayerTypes>(-1)), m_iTurnFounded(-1) {}
}
namespace GameCore::Game {
inline String::Basic ParkData::GetName() const { return m_szName; }
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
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
