#pragma once
#include "GameCore/Game/Techs.hpp"
#include "FAutoVariableAccess.inl"
namespace GameCore::Game {
inline void Techs::ClearTechs() {
    m_vTechNodes.edit().clear();
    m_vActiveTechs.edit().clear();
}
}
namespace GameCore::Game {
inline void Techs::InitializePostLoad() {
    if (m_vActiveTechs.get().empty() || m_vTechNodes.get().empty()) BuildTechs();
}
}
namespace GameCore::Game {
inline TechList::const_iterator Techs::begin() const {
    return m_vActiveTechs.get().begin();
}
}
namespace GameCore::Game {
inline TechList::const_iterator Techs::end() const {
    return m_vActiveTechs.get().end();
}
}
