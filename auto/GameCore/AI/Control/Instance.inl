#pragma once
#include "GameCore/AI/Control/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/AI/Control/Callbacks.hpp"
inline void GameCore::AI::Control::Instance::MarkForDestroy() {
    this->m_destroy = true;
}
inline bool GameCore::AI::Control::Instance::ShouldDestroy() const {
    return m_destroy;
}
namespace GameCore::AI::Control {
inline GameCore::IDType Instance::GetID() const {
    return m_id;
}
}
namespace GameCore::AI::Control {
inline bool Instance::IsValid() const {
    return m_callbacks != nullptr;
}
}
namespace GameCore::AI::Control {
inline Callbacks& Instance::GetCallbacks() const {
    return *m_callbacks;
}
}
namespace GameCore::AI::Control {
inline void Instance::SetRunPriority(ControlPriority priority) {
    m_runPriority = priority;
    m_recruitPriority = priority;
}
}
inline GameCore::AI::Control::ControlPriority GameCore::AI::Control::Instance::GetRecruitPriority() const { return m_recruitPriority; }
namespace GameCore::AI::Control {
inline Instance::~Instance() = default;
}
