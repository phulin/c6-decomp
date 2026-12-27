#pragma once

#include "Libraries.hpp"

namespace GameCore::AI::Control { class Callbacks; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/AI/Control/ControlPriority.hpp"
#include "GameCore/IDType.hpp"
#include "uint.hpp"

namespace GameCore::AI::Control { class Instance; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::Control::Instance &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::Control::Instance &);
}

namespace GameCore::AI::Control {

class Instance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::Control::Instance &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::Control::Instance &);
    GameCore::IDType m_id;
    GameCore::AI::Control::ControlPriority m_runPriority;
    GameCore::AI::Control::ControlPriority m_recruitPriority;
    bool m_destroy;
    GameCore::AI::Control::Callbacks * m_callbacks;
public:
    // XP2 declaration 0x201cee0
    Instance();
    // XP2 declaration 0x201cf10
    ~Instance() = default;
    // XP2 declaration 0x201cf20
    bool Initialize(GameCore::IDType id, GameCore::AI::Control::Callbacks * functionoid);
    // XP2 declaration 0x200df60
    GameCore::IDType GetID() const;
    GameCore::AI::Control::ControlPriority GetRunPriority() const;
    // XP2 declaration 0x2021440
    GameCore::AI::Control::ControlPriority GetRecruitPriority() const;
    // XP2 declaration 0x200dc90
    GameCore::AI::Control::Callbacks & GetCallbacks() const;
    // XP2 declaration 0x2020dc0
    bool IsValid() const;
    void ChangeCallbacks(GameCore::AI::Control::Callbacks *);
    // XP2 declaration 0x2020dd0
    void MarkForDestroy();
    // XP2 declaration 0x2020df0
    bool ShouldDestroy() const;
    // XP2 declaration 0x213c870
    void SetRunPriority(GameCore::AI::Control::ControlPriority priority);
    void SetRecruitPriority(GameCore::AI::Control::ControlPriority);
private:
    // XP2 declaration 0x201ce70
    void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x201ce00
    void Write(::Serialization::OStream & stream) const;
};

} // namespace GameCore::AI::Control
