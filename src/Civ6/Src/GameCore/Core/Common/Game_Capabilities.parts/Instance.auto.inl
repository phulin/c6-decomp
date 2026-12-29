#pragma once
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
namespace GameCore::Game::Capabilities {
inline Instance::Instance(uint hType) : m_hType(hType), m_pkPlayerAllowances(nullptr) {}
}
namespace GameCore::Game::Capabilities {
inline AllowanceTypes Instance::GetAllowance(PlayerTypes player) const {
    return m_pkPlayerAllowances ? m_pkPlayerAllowances->Get(player) : AllowanceTypes::Full;
}
}
namespace GameCore::Game::Capabilities {
inline bool Instance::operator<(const Instance& rhs) const {
    return m_hType < rhs.m_hType;
}
}
