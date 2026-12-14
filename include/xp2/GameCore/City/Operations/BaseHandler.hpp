#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City::Operations {

class BaseHandler {
public:
    // XP2 declaration 0x28215f0
    virtual void Start(GameCore::City::Instance * pkCity, const GameCore::City::Operations::Request & kRequest);
    // XP2 declaration 0x2821690
    // XP2 declaration 0x28216a0
    virtual ~BaseHandler();
    // XP2 declaration 0x28216d0
    virtual GameCore::SharedParameters::Instance * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x28216e0
    virtual const GameCore::SharedParameters::Instance * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2822940
    BaseHandler();
private:
    GameCore::CityOperationTypes m_eOperationType;  // 0x8
    unsigned int m_uiOperationTypeHash;  // 0xc
};

} // namespace xp2::GameCore::City::Operations
