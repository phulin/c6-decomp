#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI::Control {

class Instance {
public:
    // XP2 declaration 0x200dc90
    GameCore::AI::Control::Callbacks & GetCallbacks() const;
private:
    // XP2 declaration 0x201ce00
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x201ce70
    void Read(Serialization::IStream & stream);
public:
    // XP2 declaration 0x201cee0
    Instance();
    // XP2 declaration 0x201cf10
    ~Instance();
    // XP2 declaration 0x201cf20
    bool Initialize(GameCore::IDType id, GameCore::AI::Control::Callbacks * functionoid);
    // XP2 declaration 0x2021440
    GameCore::AI::Control::ControlPriority GetRecruitPriority() const;
    // XP2 declaration 0x213c870
    void SetRunPriority(GameCore::AI::Control::ControlPriority priority);
private:
    GameCore::IDType m_id;  // 0x0
    GameCore::AI::Control::ControlPriority m_runPriority;  // 0x4
    GameCore::AI::Control::ControlPriority m_recruitPriority;  // 0x8
    bool m_destroy;  // 0xc
    GameCore::AI::Control::Callbacks * m_callbacks;  // 0x10
};

} // namespace xp2::GameCore::AI::Control
