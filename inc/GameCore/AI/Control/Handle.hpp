#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::AI::Control { class Contract; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/IDType.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::AI::Control { class Handle; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::Control::Handle &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::Control::Handle &);
}

namespace GameCore::AI::Control {

class Handle {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::Control::Handle &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::Control::Handle &);
    GameCore::AI::Control::Contract * m_contract;
    GameCore::PlayerTypes m_player;
    GameCore::IDType m_id;
public:
    // XP2 declaration 0x20182e0
    Handle();
    // XP2 declaration 0x20182f0
    ~Handle();
    // XP2 declaration 0x20183c0
    Handle(GameCore::AI::Control::Handle && other);
    // XP2 declaration 0x20183e0
    GameCore::AI::Control::Handle & operator=(GameCore::AI::Control::Handle && rhs);
    // XP2 declaration 0x2018410
    Handle(const GameCore::AI::Control::Handle & other);
    // XP2 declaration 0x2018470
    GameCore::AI::Control::Handle & operator=(const GameCore::AI::Control::Handle & rhs);
    // XP2 declaration 0x20184a0
    void InitializePostLoad();
    // XP2 declaration 0x2018510
    GameCore::AI::Control::Contract * get();
    // XP2 declaration 0x2018550
    const GameCore::AI::Control::Contract * get() const;
    // XP2 declaration 0x1fe3a80
    GameCore::AI::Control::Contract * operator->();
    // XP2 declaration 0x1fe4900
    const GameCore::AI::Control::Contract * operator->() const;
    // XP2 declaration 0x2018430
    void Subscribe(GameCore::AI::Control::Contract * contract);
    // XP2 declaration 0x20184c0
    void Subscribe(GameCore::PlayerTypes player, GameCore::IDType id);
    // XP2 declaration 0x2018310
    void Release();
    // XP2 declaration 0x1fe48b0
    bool operator==(const GameCore::AI::Control::Contract * rhs) const;
    // XP2 declaration 0x1fe48d0
    bool operator!=(const GameCore::AI::Control::Contract * rhs) const;
    // XP2 declaration 0x2018560
    AutoVariableString toString() const;
    // XP2 declaration 0x1fe5960
    // XP2 declaration 0x26d16b0
    // XP2 declaration 0x26d1760
    // XP2 declaration 0x26e0210
    // XP2 declaration 0x2702ed0
    template<class MethodT0>
    MethodT0 * As();
    // XP2 declaration 0x1fe4c00
    // XP2 declaration 0x26d1670
    // XP2 declaration 0x26d1690
    // XP2 declaration 0x26e0200
    template<class MethodT0>
    const MethodT0 * As() const;
};

} // namespace GameCore::AI::Control
