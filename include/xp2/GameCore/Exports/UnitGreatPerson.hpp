#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IUnitGreatPerson1.hpp"

namespace xp2::GameCore::Exports {

class UnitGreatPerson : public GameCore::Interfaces::IUnitGreatPerson1 {
public:
    // XP2 declaration 0x2c94100
    static void operator delete(void * p);
    // XP2 declaration 0x2c94110
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c94120
    UnitGreatPerson(GameCore::Unit::GreatPerson * pkGreatPerson);
    // XP2 declaration 0x2c94150
    ~UnitGreatPerson();
    // XP2 declaration 0x2c94160
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c941c0
    virtual void Destroy();
public:
    // XP2 declaration 0x2c941d0
    virtual GameCore::GreatPersonIndividualTypes GetIndividual() const;
    // XP2 declaration 0x2c941e0
    virtual GameCore::GreatPersonClassTypes GetClass() const;
    // XP2 declaration 0x2c941f0
    virtual int GetActionCharges() const;
    // XP2 declaration 0x2c94200
    virtual void FillCache(GameCore::UnitGreatPerson::Reflection::Variants1 * pkBuffer);
protected:
    // XP2 declaration 0x2c94250
    unsigned int IncrementReference();
    // XP2 declaration 0x2c94260
    unsigned int DecrementReference();
private:
    GameCore::Unit::GreatPerson * m_pkGreatPerson;  // 0x8
    unsigned int m_uiRefCount;  // 0x10
};

} // namespace xp2::GameCore::Exports
