#include "GameCore/Exports/UnitRockBand.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c943d0
void UnitRockBand::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c943e0
void* UnitRockBand::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c943f0
UnitRockBand::UnitRockBand(GameCore::Unit::RockBand * pkRockBand)
    : m_pkRockBand(pkRockBand), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c94420
UnitRockBand::~UnitRockBand() = default;

// Linux XP2 RVA 0x2c94430
void * UnitRockBand::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IUnitRockBand1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IUnitRockBand1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c94490
void UnitRockBand::Destroy() {
    DecrementReference();
}

// XP2 pending 0x2c944a0
int UnitRockBand::GetRockBandLevel() const {
    /* XP2 assembly
    0x2c944a0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c944a4: jmp    1fb8a20 <GameCore::Unit::RockBand::GetLevel() const@plt>
    */
    xp2::unimplemented(0x2c944a0);
}

// XP2 pending 0x2c944b0
int UnitRockBand::GetAlbumSales() const {
    /* XP2 assembly
    0x2c944b0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c944b4: jmp    1fb89f8 <GameCore::Unit::RockBand::GetAlbumSales() const@plt>
    */
    xp2::unimplemented(0x2c944b0);
}

// XP2 pending 0x2c944c0
bool UnitRockBand::IsMaxLevel() const {
    /* XP2 assembly
    0x2c944c0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c944c4: jmp    1fb9438 <GameCore::Unit::RockBand::IsMaxLevel() const@plt>
    */
    xp2::unimplemented(0x2c944c0);
}

// XP2 pending 0x2c944d0
bool UnitRockBand::IsMaxPromotions() const {
    /* XP2 assembly
    0x2c944d0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c944d4: jmp    1fb8af8 <GameCore::Unit::RockBand::IsMaxPromotions() const@plt>
    */
    xp2::unimplemented(0x2c944d0);
}

// XP2 pending 0x2c944e0
void UnitRockBand::FillCache(GameCore::UnitRockBand::Reflection::Variants1 * pkBuffer) {
    /* XP2 assembly
    0x2c944e0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c944e4: jmp    1e2f770 <GameCore::Cache::Unit::RockBand::Fill(GameCore::Unit::RockBand const*, GameCore::UnitRockBand::Reflection::Variants1*)@plt>
    */
    xp2::unimplemented(0x2c944e0);
}

// Linux XP2 RVA 0x2c94530
unsigned int UnitRockBand::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c94540
unsigned int UnitRockBand::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
