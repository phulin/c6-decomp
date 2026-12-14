#include "GameCore/Exports/UnitGreatPerson.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c94100
void UnitGreatPerson::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c94110
void* UnitGreatPerson::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c94120
UnitGreatPerson::UnitGreatPerson(GameCore::Unit::GreatPerson * pkGreatPerson)
    : m_pkGreatPerson(pkGreatPerson), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c94150
UnitGreatPerson::~UnitGreatPerson() = default;

// Linux XP2 RVA 0x2c94160
void * UnitGreatPerson::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IUnitGreatPerson1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IUnitGreatPerson1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c941c0
void UnitGreatPerson::Destroy() {
    DecrementReference();
}

// XP2 pending 0x2c941d0
GameCore::GreatPersonIndividualTypes UnitGreatPerson::GetIndividual() const {
    /* XP2 assembly
    0x2c941d0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c941d4: jmp    1fb93b0 <GameCore::Unit::GreatPerson::GetIndividual() const@plt>
    */
    xp2::unimplemented(0x2c941d0);
}

// XP2 pending 0x2c941e0
GameCore::GreatPersonClassTypes UnitGreatPerson::GetClass() const {
    /* XP2 assembly
    0x2c941e0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c941e4: jmp    1fb8d78 <GameCore::Unit::GreatPerson::GetClass() const@plt>
    */
    xp2::unimplemented(0x2c941e0);
}

// XP2 pending 0x2c941f0
int UnitGreatPerson::GetActionCharges() const {
    /* XP2 assembly
    0x2c941f0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c941f4: jmp    1fb9430 <GameCore::Unit::GreatPerson::GetActionCharges() const@plt>
    */
    xp2::unimplemented(0x2c941f0);
}

// XP2 pending 0x2c94200
void UnitGreatPerson::FillCache(GameCore::UnitGreatPerson::Reflection::Variants1 * pkBuffer) {
    /* XP2 assembly
    0x2c94200: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c94204: jmp    1f9dc20 <GameCore::Cache::Unit::GreatPerson::Fill(GameCore::Unit::GreatPerson const*, GameCore::UnitGreatPerson::Reflection::Variants1*)@plt>
    */
    xp2::unimplemented(0x2c94200);
}

// Linux XP2 RVA 0x2c94250
unsigned int UnitGreatPerson::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c94260
unsigned int UnitGreatPerson::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
