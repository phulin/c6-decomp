#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICityCommands1.hpp"

namespace xp2::GameCore::Exports {

class CityCommands : public GameCore::Interfaces::ICityCommands1 {
public:
    // XP2 declaration 0x2c7b250
    static void operator delete(void * p);
    // XP2 declaration 0x2c7b260
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c7b270
    CityCommands();
    // XP2 declaration 0x2c7b290
    ~CityCommands();
    // XP2 declaration 0x2c7b2a0
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c7b300
    virtual void Destroy();
    // XP2 declaration 0x2c7b590
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7b5a0
    unsigned int DecrementReference();
private:
    unsigned int m_uiRefCount;  // 0x8
};

} // namespace xp2::GameCore::Exports
