#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::AI::Control {

class Callbacks {
    static const ::String::Basic s_DefaultName;
public:
    // XP2 declaration 0x213d490
    virtual const ::String::Basic & GetName() const;
};

} // namespace GameCore::AI::Control

namespace GameCore::AI::Control { class Callbacks; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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
    ~Instance();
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

inline const ::String::Basic & Callbacks::GetName() const {
    return s_DefaultName;
}
}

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
