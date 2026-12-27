#pragma once
#include "GameCore/Game/Capabilities/Instance.hpp"
#include "GameCore/Game/Capabilities/InstanceComparator.hpp"
#include "GameCore/Game/Capabilities/PlayerAllowances.hpp"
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
