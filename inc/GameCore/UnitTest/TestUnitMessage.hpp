#pragma once

#include "Libraries.hpp"

namespace GameCore::Messages { class BaseMessage; }

#include "GameCore/Messages/GenericUnitMessage.hpp"

namespace GameCore::UnitTest {

class TestUnitMessage : public GameCore::Messages::GenericUnitMessage {
public:
    // XP2 declaration 0x2dcb370
    TestUnitMessage();
    // XP2 declaration 0x2dcb3f0
    virtual GameCore::Messages::BaseMessage * CreateMessage();
    // XP2 declaration 0x2dcb460
    virtual void Execute() const;
};

} // namespace GameCore::UnitTest
