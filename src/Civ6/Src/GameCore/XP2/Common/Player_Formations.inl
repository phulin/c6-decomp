#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Formations.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
namespace GameCore::Player {
inline void Formations::Reset() { m_kFormations.Clear(); }
}
namespace GameCore::Player {
inline RecycledIDContainer<GameCore::Formation::Instance, 8, 16>::iterator Formations::End() {
    return m_kFormations.End();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<GameCore::Formation::Instance, 8, 16>::iterator Formations::Begin() {
    return m_kFormations.Begin();
}
}
