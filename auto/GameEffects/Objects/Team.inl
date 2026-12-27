#pragma once
#include "GameEffects/Objects/Team.hpp"
namespace GameEffects::Objects {
inline Team::~Team() = default;
}
namespace GameEffects::Objects {
inline Team::Team(GameCore::TeamTypes team) : m_Team(team) {}
}
