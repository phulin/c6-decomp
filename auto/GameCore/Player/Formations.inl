#pragma once
#include "GameCore/Player/Formations.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "RecycledIDContainer.inl"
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
