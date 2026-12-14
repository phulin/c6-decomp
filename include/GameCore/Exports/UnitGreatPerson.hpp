#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/IUnitGreatPerson1.hpp"

namespace GameCore::Exports {

class UnitGreatPerson : public GameCore::Interfaces::IUnitGreatPerson1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    UnitGreatPerson(GameCore::Unit::GreatPerson * pkGreatPerson);
    ~UnitGreatPerson();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c941d0
    GameCore::GreatPersonIndividualTypes GetIndividual() const override;
    // XP2 declaration 0x2c941e0
    GameCore::GreatPersonClassTypes GetClass() const override;
    // XP2 declaration 0x2c941f0
    int GetActionCharges() const override;
    // XP2 declaration 0x2c94200
    void FillCache(GameCore::UnitGreatPerson::Reflection::Variants1 * pkBuffer) override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::Unit::GreatPerson * m_pkGreatPerson;  // 0x8
    unsigned int m_uiRefCount;  // 0x10
};

} // namespace GameCore::Exports
