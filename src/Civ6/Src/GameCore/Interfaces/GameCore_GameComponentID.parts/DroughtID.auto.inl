#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.inl"
namespace GameCore {
inline DroughtID::DroughtID() {
    m_eType = GAME_DROUGHT;
}
}
