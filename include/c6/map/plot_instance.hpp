#pragma once

#if 0 // XP2 scaffold
// GameCore::Map::Plot::IInstance
namespace GameCore::Map::Plot {
class IInstance {
public:
    // XP2 declaration 0x2a49e70
    IInstance(const GameCore::Map::Plot::IInstance &);
    // XP2 declaration 0x2a4a070
    GameCore::Map::Plot::IInstance & operator=(const GameCore::Map::Plot::IInstance &);
    // XP2 declaration 0x2bcaaf0
    IInstance();
    // XP2 declaration 0x2a49e80
    // XP2 declaration 0x2a49e90
    virtual ~IInstance();  // virtual slot 0
    // No separate body
    virtual bool IsKindOf(uint) const = 0;  // virtual slot 2
    // No separate body
    virtual bool IsFinalKindOf(uint) const = 0;  // virtual slot 3
};
}
#endif // XP2 scaffold
