#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player::Operations {

class BaseHandler {
public:
    // XP2 declaration 0x26a4d70
    // XP2 declaration 0x2b56080
    virtual ~BaseHandler();
    // XP2 declaration 0x2b55fc0
    BaseHandler();
    // XP2 declaration 0x2b55fe0
    void Initialize(GameCore::PlayerTypes ePlayer, const GameCore::Player::Operations::ParameterMap & kParameters);
    // XP2 declaration 0x2b56040
    virtual bool Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2b56050
    virtual bool Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x2b56070
    GameCore::Player::Operations::Types::TypeHash GetType() const;
    // XP2 declaration 0x2b56090
    virtual void Start();
private:
    GameCore::Player::Operations::Types::TypeHash m_eOperationType;  // 0x8
    GameCore::PlayerTypes m_ePlayer;  // 0xc
    GameCore::Player::Operations::ParameterMap m_kParameters;  // 0x10
};

} // namespace xp2::GameCore::Player::Operations
