#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { class Instance; }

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

} // namespace GameCore::UnitTest
