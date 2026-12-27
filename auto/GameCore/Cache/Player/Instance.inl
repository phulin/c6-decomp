#pragma once
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Cache::Player {
inline bool Instance::WasEverAlive() const {
    return m_kConstant.m_bWasEverAlive;
}
}
namespace GameCore::Cache::Player {
inline GameCore::PlayerTypes Instance::GetID() const {
    return m_kConstant.m_id;
}
}
namespace GameCore::Cache::Player {
inline bool Instance::IsTurnActive() const {
    return m_kVariant.m_bIsTurnActive;
}
}
namespace GameCore::Cache::Player {
inline bool Instance::IsAlive() const {
    return m_kVariant.m_bIsAlive;
}
}
namespace GameCore::Cache::Player {
inline bool Instance::IsMajor() const {
    return m_kVariant.m_bIsMajor;
}
}
namespace GameCore::Cache::Player {
inline bool Instance::IsHuman() const {
    return m_kVariant.m_bIsHuman;
}
}
namespace GameCore::Cache::Player {
inline bool Instance::IsInitialized() const {
    return static_cast<int>(m_kConstant.m_id) >= 0;
}
}
