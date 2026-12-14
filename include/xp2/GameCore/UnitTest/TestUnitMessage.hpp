#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Messages/GenericUnitMessage.hpp"

namespace xp2::GameCore::UnitTest {

class TestUnitMessage : public GameCore::Messages::GenericUnitMessage {
public:
    // XP2 declaration 0x2dcb370
    TestUnitMessage();
    // XP2 declaration 0x2dcb3d0
    virtual ~TestUnitMessage();
    // XP2 declaration 0x2dcb3f0
    virtual GameCore::Messages::BaseMessage * CreateMessage();
    // XP2 declaration 0x2dcb460
    virtual void Execute() const;
};

} // namespace xp2::GameCore::UnitTest
