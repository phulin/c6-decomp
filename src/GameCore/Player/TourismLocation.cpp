#include "GameCore/Player/TourismLocation.hpp"

#include "GameCore/City/Culture/TourismSort.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a81580
TourismLocation::TourismLocation() = default;

// Linux XP2 RVA 0x2a815e0
TourismLocation::~TourismLocation() = default;

// Linux XP2 RVA 0x2a8edc0
TourismLocation::TourismLocation(TourismLocation&&) noexcept = default;

// Linux XP2 RVA 0x2a8f140
TourismLocation& TourismLocation::operator=(TourismLocation&&) noexcept = default;

// Linux XP2 RVA 0x2a98c90
TourismLocation& TourismLocation::operator=(const TourismLocation&) = default;

// Linux XP2 RVA 0x2a98fd0
TourismLocation::TourismLocation(const TourismLocation&) = default;

// Linux XP2 RVA 0x2a7d610
bool TourismLocation::MatchesPlot(int index) const { return m_iPlotIndex == index; }

// Linux XP2 RVA 0x2a7de10
// Linux XP2 RVA 0x2a7de30
bool TourismLocation::MatchesVisitorPlot(int index) const { return m_iPlotIndex == index; }

// Linux XP2 RVA 0x2a7dae0
bool TourismLocation::HigherTourism(const TourismLocation& first, const TourismLocation& second) {
    return first.m_iLifetimeTourism > second.m_iLifetimeTourism;
}

// The order of tied plots affects which plots receive the remaining tourists.
// Linux XP2 RVA 0x2a7d620
void TourismLocation::Sort(std::span<TourismLocation> plots) {
    Simulation::Detail::SortTourismEntries(plots, HigherTourism);
}

// XP2 pending 0x2a81b20
AutoVariableString TourismLocation::toString() const {
    /* XP2 assembly
    0x2a81b20: push   r14
    0x2a81b22: push   rbx
    0x2a81b23: push   rax
    0x2a81b24: mov    r14,rsi
    0x2a81b27: mov    rbx,rdi
    0x2a81b2a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a81b2f: mov    esi,0x20
    0x2a81b34: mov    rdi,rbx
    0x2a81b37: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a81b3c: mov    edx,DWORD PTR [r14]
    0x2a81b3f: mov    ecx,DWORD PTR [r14+0x4]
    0x2a81b43: lea    rsi,[rip+0x4d737e]        # 2f58ec8 <Serialization::CurrentVersion+0xf6c>
    0x2a81b4a: xor    eax,eax
    0x2a81b4c: mov    rdi,rbx
    0x2a81b4f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a81b54: mov    rax,rbx
    0x2a81b57: add    rsp,0x8
    0x2a81b5b: pop    rbx
    0x2a81b5c: pop    r14
    0x2a81b5e: ret
    0x2a81b5f: mov    r14,rax
    0x2a81b62: mov    rdi,rbx
    0x2a81b65: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a81b6a: mov    rdi,r14
    0x2a81b6d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a81b20);
}

} // namespace GameCore::Player
