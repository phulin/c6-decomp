#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IUnitOperations1.hpp"

namespace xp2::GameCore::Exports {

class UnitOperations : public GameCore::Interfaces::IUnitOperations1 {
public:
    // XP2 declaration 0x2c94280
    static void operator delete(void * p);
    // XP2 declaration 0x2c94290
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c942a0
    UnitOperations();
    // XP2 declaration 0x2c942c0
    ~UnitOperations();
    // XP2 declaration 0x2c942d0
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c94330
    virtual void Destroy();
    // XP2 declaration 0x2c943a0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c943b0
    unsigned int DecrementReference();
private:
    unsigned int m_uiRefCount;  // 0x8
};

} // namespace xp2::GameCore::Exports
