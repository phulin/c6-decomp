#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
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
