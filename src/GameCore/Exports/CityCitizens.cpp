#include "GameCore/Exports/CityCitizens.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7b080
void CityCitizens::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c7b090
void* CityCitizens::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c7b0a0
CityCitizens::CityCitizens(GameCore::City::Citizens * pkCityCitizens)
    : m_pkCityCitizens(pkCityCitizens), m_pkCacheCityCitizens(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7b0e0
CityCitizens::CityCitizens(const GameCore::Cache::City::Citizens * pkCityCitizens)
    : m_pkCityCitizens(nullptr), m_pkCacheCityCitizens(pkCityCitizens), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7b120
CityCitizens::~CityCitizens() = default;

// Linux XP2 RVA 0x2c7b130
void * CityCitizens::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ICityCitizens1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ICityCitizens1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c7b190
void CityCitizens::Destroy() {
    DecrementReference();
}

// XP2 pending 0x2c7b1a0
bool CityCitizens::IsPlotWorked(const GameCore::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x2c7b1a0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7b1a4: test   rax,rax
    0x2c7b1a7: je     2c7b1b1
    0x2c7b1a9: mov    rdi,rax
    0x2c7b1ac: jmp    1f118a0 <GameCore::City::Citizens::IsPlotWorked(GameCore::PlotCoord const&) const@plt>
    0x2c7b1b1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7b1b5: jmp    1e6b6f0 <GameCore::Cache::City::Citizens::IsPlotWorked(GameCore::PlotCoord const&) const@plt>
    */
    xp2::unimplemented(0x2c7b1a0);
}

// XP2 pending 0x2c7b1c0
void CityCitizens::FillCache(xp2::Type<"GameCore::CityCitizens::Reflection::Constants1"> * pkData) {
    /* XP2 assembly
    0x2c7b1c0: ret
    */
    xp2::unimplemented(0x2c7b1c0);
}

// XP2 pending 0x2c7b1d0
void CityCitizens::FillCache(xp2::Type<"GameCore::CityCitizens::Reflection::Variants1"> * pkData, bool bOnlyChanged) {
    /* XP2 assembly
    0x2c7b1d0: ret
    */
    xp2::unimplemented(0x2c7b1d0);
}

// Linux XP2 RVA 0x2c7b220
unsigned int CityCitizens::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c7b230
unsigned int CityCitizens::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
