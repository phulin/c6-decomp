#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "au/GameCore/Game/SecretSociety.cpp.h"

// Linux XP2 RVA 0x2dce460
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::SecretSociety & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Game {

AutoVariableString SecretSociety::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eType = %i, m_iLevel = %i, m_iTurnFounded = %d, m_kLocationFounded = (%d,%d)",
        m_eType, m_iLevel, m_iTurnFounded, m_kLocationFounded.x, m_kLocationFounded.y);
    text += ", m_vMemberPlayers = ";
    AutoVariable::toStringVec(text, m_vMemberPlayers);
    text += ", m_vAwarePlayers = ";
    AutoVariable::toStringVec(text, m_vAwarePlayers);
    return text;
}

} // namespace GameCore::Game
