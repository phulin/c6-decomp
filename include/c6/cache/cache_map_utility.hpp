#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Map::Hexspace::Direction
namespace GameCore::Cache::Map::Hexspace {
class Direction {
public:
    // No separate body
    static const int * X();
    // XP2 declaration 0x278b0e0
    static const int X(GameCore::DirectionTypes eDirection);
    // No separate body
    static const int * Y();
    // XP2 declaration 0x278b0f0
    static const int Y(GameCore::DirectionTypes eDirection);
    // No separate body
    static GameCore::DirectionTypes * TurnLeft();
    // No separate body
    static GameCore::DirectionTypes TurnLeft(int);
    // No separate body
    static GameCore::DirectionTypes * TurnRight();
    // No separate body
    static GameCore::DirectionTypes TurnRight(int);
private:
    static int ms_iHexDirectionX[6];
    static int ms_iHexDirectionY[6];
    static GameCore::DirectionTypes ms_eTurnRightDirection[6];
    static GameCore::DirectionTypes ms_eTurnLeftDirection[6];
};
}
#endif // XP2 scaffold
