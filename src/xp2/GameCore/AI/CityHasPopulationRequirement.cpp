#include "xp2/GameCore/AI/CityHasPopulationRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20eee50
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> CityHasPopulationRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20eee50: push   rbp
    0x20eee51: push   rbx
    0x20eee52: sub    rsp,0x58
    0x20eee56: xorps  xmm0,xmm0
    0x20eee59: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20eee5e: lea    rdi,[rsp+0x38]
    0x20eee63: lea    rax,[rsp+0x10]
    0x20eee68: mov    rsi,rdx
    0x20eee6b: mov    rdx,rax
    0x20eee6e: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20eee73: lea    rdi,[rsp+0x10]
    0x20eee78: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20eee7d: lea    rsi,[rip+0xda9d32]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20eee84: lea    rdi,[rsp+0x28]
    0x20eee89: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20eee8e: lea    rdi,[rsp+0x8]
    0x20eee93: xor    esi,esi
    0x20eee95: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20eee9a: mov    rdx,QWORD PTR [rsp+0x28]
    0x20eee9f: mov    rcx,QWORD PTR [rsp+0x30]
    0x20eeea4: lea    rdi,[rsp+0x10]
    0x20eeea9: lea    rsi,[rsp+0x38]
    0x20eeeae: lea    r8,[rsp+0x8]
    0x20eeeb3: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20eeeb8: lea    rdi,[rsp+0x10]
    0x20eeebd: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20eeec2: mov    ebp,eax
    0x20eeec4: test   ebp,ebp
    0x20eeec6: jle    20eeefe
    0x20eeec8: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20eeecd: lea    rdx,[rip+0xd258c2]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20eeed4: mov    edi,0x10
    0x20eeed9: mov    ecx,0x292
    0x20eeede: mov    r8d,0x33
    0x20eeee4: xor    r9d,r9d
    0x20eeee7: mov    esi,eax
    0x20eeee9: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20eeeee: mov    rbx,rax
    0x20eeef1: mov    rdi,rbx
    0x20eeef4: call   1f7ee00 <GameCore::AI::CityHasPopulationRequirement::PopulationData::PopulationData()@plt>
    0x20eeef9: mov    DWORD PTR [rbx+0x8],ebp
    0x20eeefc: jmp    20eef00
    0x20eeefe: xor    ebx,ebx
    0x20eef00: lea    rdi,[rsp+0x38]
    0x20eef05: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20eef0a: mov    rax,rbx
    0x20eef0d: add    rsp,0x58
    0x20eef11: pop    rbx
    0x20eef12: pop    rbp
    0x20eef13: ret
    0x20eef14: jmp    20eef2d
    0x20eef16: mov    rbx,rax
    0x20eef19: lea    rdi,[rsp+0x10]
    0x20eef1e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20eef23: mov    rdi,rbx
    0x20eef26: call   1f76d40 <_Unwind_Resume@plt>
    0x20eef2b: jmp    20eef2d
    0x20eef2d: mov    rbx,rax
    0x20eef30: lea    rdi,[rsp+0x38]
    0x20eef35: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20eef3a: mov    rdi,rbx
    0x20eef3d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20eee50);
}

// XP2 pending 0x20eef50
bool CityHasPopulationRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20eef50: push   rbx
    0x20eef51: mov    rbx,rdx
    0x20eef54: test   rbx,rbx
    0x20eef57: je     20eef70
    0x20eef59: mov    rdi,QWORD PTR [rsi+0x70]
    0x20eef5d: test   rdi,rdi
    0x20eef60: je     20eef70
    0x20eef62: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x20eef67: mov    ecx,eax
    0x20eef69: mov    al,0x1
    0x20eef6b: cmp    ecx,DWORD PTR [rbx+0x8]
    0x20eef6e: jge    20eef72
    0x20eef70: xor    eax,eax
    0x20eef72: pop    rbx
    0x20eef73: ret
    */
    xp2::unimplemented(0x20eef50);
}

// XP2 pending 0x20eef80
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> CityHasPopulationRequirement::clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const {
    /* XP2 assembly
    0x20eef80: push   r14
    0x20eef82: push   rbx
    0x20eef83: push   rax
    0x20eef84: mov    r14,rsi
    0x20eef87: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20eef8c: lea    rdx,[rip+0xd25803]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20eef93: mov    edi,0x10
    0x20eef98: mov    ecx,0x2a7
    0x20eef9d: mov    r8d,0x33
    0x20eefa3: xor    r9d,r9d
    0x20eefa6: mov    esi,eax
    0x20eefa8: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20eefad: mov    rbx,rax
    0x20eefb0: mov    rdi,rbx
    0x20eefb3: call   1f7ee00 <GameCore::AI::CityHasPopulationRequirement::PopulationData::PopulationData()@plt>
    0x20eefb8: mov    eax,DWORD PTR [r14+0x8]
    0x20eefbc: mov    DWORD PTR [rbx+0x8],eax
    0x20eefbf: mov    rax,rbx
    0x20eefc2: add    rsp,0x8
    0x20eefc6: pop    rbx
    0x20eefc7: pop    r14
    0x20eefc9: ret
    */
    xp2::unimplemented(0x20eef80);
}

// XP2 pending 0x20f3300
CityHasPopulationRequirement::PopulationData::PopulationData() {
    /* XP2 assembly
    0x20f3300: push   rbx
    0x20f3301: mov    rbx,rdi
    0x20f3304: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f3309: mov    rax,QWORD PTR [rip+0x1a23bf0]        # 3b16f00 <vtable for GameCore::AI::CityHasPopulationRequirement::PopulationData+0x1016d8>
    0x20f3310: add    rax,0x10
    0x20f3314: mov    QWORD PTR [rbx],rax
    0x20f3317: pop    rbx
    0x20f3318: ret
    */
    xp2::unimplemented(0x20f3300);
}

// XP2 pending 0x20f3a20
CityHasPopulationRequirement::PopulationData::~PopulationData() {
    /* XP2 assembly
    0x20f3a20: push   rbx
    0x20f3a21: mov    rbx,rdi
    0x20f3a24: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3a29: mov    rdi,rbx
    0x20f3a2c: pop    rbx
    0x20f3a2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20f3a20);
}

} // namespace xp2::GameCore::AI
