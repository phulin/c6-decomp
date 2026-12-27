#pragma once
#include "GameCore/Game/Capabilities/Instance.hpp"
namespace GameCore::Game::Capabilities {
inline Instance::Instance(uint hType) : m_hType(hType), m_pkPlayerAllowances(nullptr) {}
}
namespace GameCore::Game::Capabilities {
inline bool Instance::operator<(const Instance& rhs) const {
    return m_hType < rhs.m_hType;
}
}
