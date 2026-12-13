#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::UnitGreatPerson
namespace GameCore::Exports {
class UnitGreatPerson : public GameCore::Interfaces::IUnitGreatPerson1 {
public:
    // XP2 declaration 0x2c94120
    UnitGreatPerson(GameCore::Unit::GreatPerson * pkGreatPerson);
    // XP2 declaration 0x2c94150
    ~UnitGreatPerson();
    // XP2 declaration 0x2c94160
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c941d0
    virtual GameCore::GreatPersonIndividualTypes GetIndividual() const;  // virtual slot 2
    // XP2 declaration 0x2c941e0
    virtual GameCore::GreatPersonClassTypes GetClass() const;  // virtual slot 3
    // XP2 declaration 0x2c941f0
    virtual int GetActionCharges() const;  // virtual slot 4
    // XP2 declaration 0x2c94200
    virtual void FillCache(GameCore::UnitGreatPerson::Reflection::Variants1 * pkBuffer);  // virtual slot 5
protected:
    GameCore::Unit::GreatPerson * m_pkGreatPerson;  // offset 0x8
    // XP2 declaration 0x2c941c0
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x10
protected:
    // XP2 declaration 0x2c94250
    unsigned int IncrementReference();
    // XP2 declaration 0x2c94260
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c94100
    static void operator delete(void * p);
    // XP2 declaration 0x2c94110
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
