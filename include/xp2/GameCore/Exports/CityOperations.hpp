#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICityOperations1.hpp"

namespace xp2::GameCore::Exports {

class CityOperations : public GameCore::Interfaces::ICityOperations1 {
public:
    // XP2 declaration 0x2c7be60
    static void operator delete(void * p);
    // XP2 declaration 0x2c7be70
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c7be80
    CityOperations();
    // XP2 declaration 0x2c7bea0
    ~CityOperations();
    // XP2 declaration 0x2c7beb0
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c7bf10
    virtual void Destroy();
    // XP2 declaration 0x2c7c140
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7c150
    unsigned int DecrementReference();
private:
    unsigned int m_uiRefCount;  // 0x8
};

} // namespace xp2::GameCore::Exports
