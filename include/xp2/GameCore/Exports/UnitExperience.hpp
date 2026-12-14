#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IUnitExperience1.hpp"

namespace xp2::GameCore::Exports {

class UnitExperience : public GameCore::Interfaces::IUnitExperience1 {
public:
    // XP2 declaration 0x2c93f40
    static void operator delete(void * p);
    // XP2 declaration 0x2c93f50
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c93f60
    UnitExperience(GameCore::Unit::Experience * pkExperience);
    // XP2 declaration 0x2c93f90
    ~UnitExperience();
    // XP2 declaration 0x2c93fa0
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c94000
    virtual void Destroy();
public:
    // XP2 declaration 0x2c94010
    virtual void FillCache(GameCore::UnitExperience::Reflection::Constants1 * pkBuffer);
    // XP2 declaration 0x2c94020
    virtual void FillCache(GameCore::UnitExperience::Reflection::Variants1 * pkBuffer);
    // XP2 declaration 0x2c94030
    virtual unsigned int GetPromotionListSize();
    // XP2 declaration 0x2c94040
    virtual void GetPromotionList(bool * pkBuffer, unsigned int uiBufferSize);
protected:
    // XP2 declaration 0x2c940d0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c940e0
    unsigned int DecrementReference();
private:
    GameCore::Unit::Experience * m_pkExperience;  // 0x8
    unsigned int m_uiRefCount;  // 0x10
};

} // namespace xp2::GameCore::Exports
