#pragma once
#include "GameCore/Game/GreatWork.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
namespace GameCore::Game {
inline GreatWork::GreatWork()
    : m_eType(static_cast<GameCore::GreatWorkTypes>(-1)),
      m_ePlayer(static_cast<GameCore::PlayerTypes>(-1)),
      m_iTurnCreated(-1),
      m_szGreatPersonName() {}
}
namespace GameCore::Game {
inline GreatWork::GreatWork(GameCore::GreatWorkTypes eType,
                     GameCore::PlayerTypes ePlayer,
                     ::String::Basic szGreatPersonName)
    : m_eType(eType),
      m_ePlayer(ePlayer),
      m_iTurnCreated(-1),
      m_szGreatPersonName(szGreatPersonName) {
    m_iTurnCreated = Context::Globals::GetGame()->GetCurrentGameTurn();
}
}
namespace GameCore::Game {
inline AutoVariableString GreatWork::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eType = %i, m_ePlayer = %i, m_iTurnCreated = %i, m_szGreatPersonName = %s",
        m_eType, m_ePlayer, m_iTurnCreated, m_szGreatPersonName.c_str());
    return text;
}
}
