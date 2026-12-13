#pragma once

#if 0 // XP2 scaffold
// GameCore::UnitTest::Game
namespace GameCore::UnitTest {
class Game {
public:
    // XP2 declaration 0x2dcaa80
    static void TestSetup(GameCore::Game::Instance * pkInstance);
    // XP2 declaration 0x2dcaa90
    static void TestMessages();
    // XP2 declaration 0x2dcab30
    static void Test(GameCore::Game::Instance * pkInstance);
    // XP2 declaration 0x2dcab50
    static void TestMap();
    // XP2 declaration 0x2dcab60
    static void TestUnits();
    // XP2 declaration 0x2dcad60
    static void TestFormations();
    // XP2 declaration 0x2dcae50
    static void TestCities();
    // XP2 declaration 0x2dcb050
    static void TestCleanUp();
    // XP2 declaration 0x2dcafc0
    static void TestTurnProcessing();
    // XP2 declaration 0x2dcb060
    static void TestClassSizes();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::UnitTest::TestUnitMessage
namespace GameCore::UnitTest {
class TestUnitMessage : public GameCore::Messages::GenericUnitMessage {
public:
    // XP2 declaration 0x2dcb3d0
    virtual ~TestUnitMessage();  // virtual slot 0
    // XP2 declaration 0x2dcb370
    TestUnitMessage();
    // XP2 declaration 0x2dcb3f0
    virtual GameCore::Messages::BaseMessage * CreateMessage();  // virtual slot 2
    // XP2 declaration 0x2dcb460
    virtual void Execute() const;  // virtual slot 4
};
}
#endif // XP2 scaffold
