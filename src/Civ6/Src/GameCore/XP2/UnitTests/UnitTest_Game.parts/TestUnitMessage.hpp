#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Messages { class BaseMessage; }

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_GenericUnit.h"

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
