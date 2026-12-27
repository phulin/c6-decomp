#pragma once
#include "GameCore/Game/Capabilities/InstanceComparator.hpp"
#include "GameCore/Game/Capabilities/Instance.hpp"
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
