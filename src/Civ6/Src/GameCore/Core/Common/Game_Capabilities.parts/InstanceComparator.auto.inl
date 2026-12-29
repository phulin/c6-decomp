#pragma once
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
namespace GameCore::Game::Capabilities {
inline bool InstanceComparator::operator()(const Instance& a, const uint& b) const {
    return a.m_hType < b;
}
}
namespace GameCore::Game::Capabilities {
inline bool InstanceComparator::operator()(const Instance& a, const Instance& b) const {
    return a.m_hType < b.m_hType;
}
}
