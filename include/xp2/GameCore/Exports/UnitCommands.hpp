#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IUnitCommands1.hpp"

namespace xp2::GameCore::Exports {

class UnitCommands : public GameCore::Interfaces::IUnitCommands1 {
public:
    // XP2 declaration 0x2c93de0
    static void operator delete(void * p);
    // XP2 declaration 0x2c93df0
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c93e00
    UnitCommands();
    // XP2 declaration 0x2c93e20
    ~UnitCommands();
    // XP2 declaration 0x2c93e30
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c93e90
    virtual void Destroy();
    // XP2 declaration 0x2c93f10
    unsigned int IncrementReference();
    // XP2 declaration 0x2c93f20
    unsigned int DecrementReference();
private:
    unsigned int m_uiRefCount;  // 0x8
};

} // namespace xp2::GameCore::Exports
