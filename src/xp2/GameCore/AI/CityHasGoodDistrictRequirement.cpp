#include "xp2/GameCore/AI/CityHasGoodDistrictRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20eec00
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> CityHasGoodDistrictRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20eec00: push   rbp
    0x20eec01: push   r15
    0x20eec03: push   r14
    0x20eec05: push   rbx
    0x20eec06: sub    rsp,0x78
    0x20eec0a: xorps  xmm0,xmm0
    0x20eec0d: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20eec12: lea    rdi,[rsp+0x58]
    0x20eec17: lea    rax,[rsp+0x10]
    0x20eec1c: mov    rsi,rdx
    0x20eec1f: mov    rdx,rax
    0x20eec22: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20eec27: lea    rdi,[rsp+0x10]
    0x20eec2c: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20eec31: lea    rsi,[rip+0xda9f7e]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20eec38: lea    rdi,[rsp+0x48]
    0x20eec3d: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20eec42: lea    rdi,[rsp+0x8]
    0x20eec47: xor    esi,esi
    0x20eec49: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20eec4e: mov    rdx,QWORD PTR [rsp+0x48]
    0x20eec53: mov    rcx,QWORD PTR [rsp+0x50]
    0x20eec58: lea    rdi,[rsp+0x10]
    0x20eec5d: lea    rsi,[rsp+0x58]
    0x20eec62: lea    r8,[rsp+0x8]
    0x20eec67: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20eec6c: lea    rdi,[rsp+0x10]
    0x20eec71: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20eec76: mov    r14d,eax
    0x20eec79: lea    rsi,[rip+0xda8494]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20eec80: lea    rdi,[rsp+0x38]
    0x20eec85: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20eec8a: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20eec8f: mov    rsi,QWORD PTR [rsp+0x38]
    0x20eec94: mov    rdx,QWORD PTR [rsp+0x40]
    0x20eec99: lea    rdi,[rsp+0x58]
    0x20eec9e: mov    r8d,0xffffffff
    0x20eeca4: mov    rcx,rax
    0x20eeca7: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20eecac: mov    r15d,eax
    0x20eecaf: lea    rsi,[rip+0xe41ed2]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x20eecb6: lea    rdi,[rsp+0x28]
    0x20eecbb: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20eecc0: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20eecc5: mov    rsi,QWORD PTR [rsp+0x28]
    0x20eecca: mov    rdx,QWORD PTR [rsp+0x30]
    0x20eeccf: lea    rdi,[rsp+0x58]
    0x20eecd4: mov    r8d,0xffffffff
    0x20eecda: mov    rcx,rax
    0x20eecdd: call   1f470e0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&, unsigned int) const@plt>
    0x20eece2: mov    ebx,eax
    0x20eece4: xor    ebp,ebp
    0x20eece6: cmp    r15d,0xffffffff
    0x20eecea: je     20eed2d
    0x20eecec: cmp    ebx,0xffffffff
    0x20eecef: je     20eed2d
    0x20eecf1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20eecf6: lea    rdx,[rip+0xd25a99]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20eecfd: mov    edi,0x18
    0x20eed02: mov    ecx,0x269
    0x20eed07: mov    r8d,0x33
    0x20eed0d: xor    r9d,r9d
    0x20eed10: mov    esi,eax
    0x20eed12: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20eed17: mov    rbp,rax
    0x20eed1a: mov    rdi,rbp
    0x20eed1d: call   1ecfee0 <GameCore::AI::CityHasGoodDistrictRequirement::DistrictData::DistrictData()@plt>
    0x20eed22: mov    DWORD PTR [rbp+0x10],r14d
    0x20eed26: mov    DWORD PTR [rbp+0x8],ebx
    0x20eed29: mov    DWORD PTR [rbp+0xc],r15d
    0x20eed2d: lea    rdi,[rsp+0x58]
    0x20eed32: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20eed37: mov    rax,rbp
    0x20eed3a: add    rsp,0x78
    0x20eed3e: pop    rbx
    0x20eed3f: pop    r14
    0x20eed41: pop    r15
    0x20eed43: pop    rbp
    0x20eed44: ret
    0x20eed45: jmp    20eed60
    0x20eed47: mov    rbx,rax
    0x20eed4a: lea    rdi,[rsp+0x10]
    0x20eed4f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20eed54: mov    rdi,rbx
    0x20eed57: call   1f76d40 <_Unwind_Resume@plt>
    0x20eed5c: jmp    20eed60
    0x20eed5e: jmp    20eed60
    0x20eed60: mov    rbx,rax
    0x20eed63: lea    rdi,[rsp+0x58]
    0x20eed68: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20eed6d: mov    rdi,rbx
    0x20eed70: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20eec00);
}

// XP2 pending 0x20eed80
bool CityHasGoodDistrictRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20eed80: push   rbp
    0x20eed81: push   r15
    0x20eed83: push   r14
    0x20eed85: push   rbx
    0x20eed86: push   rax
    0x20eed87: mov    rbx,rdx
    0x20eed8a: mov    r14,rsi
    0x20eed8d: xor    ebp,ebp
    0x20eed8f: test   rbx,rbx
    0x20eed92: je     20eedd9
    0x20eed94: mov    rdi,QWORD PTR [r14+0x70]
    0x20eed98: test   rdi,rdi
    0x20eed9b: je     20eedd9
    0x20eed9d: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20eeda2: mov    esi,DWORD PTR [rbx+0x8]
    0x20eeda5: mov    edx,0x1
    0x20eedaa: mov    rdi,rax
    0x20eedad: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x20eedb2: mov    r15,rax
    0x20eedb5: test   r15,r15
    0x20eedb8: je     20eedd7
    0x20eedba: mov    esi,DWORD PTR [rbx+0xc]
    0x20eedbd: xor    ebp,ebp
    0x20eedbf: xor    edx,edx
    0x20eedc1: mov    rdi,r15
    0x20eedc4: call   1f653e0 <GameCore::District::Instance::GetAdjacencyYield(GameCore::YieldTypes, bool) const@plt>
    0x20eedc9: cmp    eax,DWORD PTR [rbx+0x10]
    0x20eedcc: jl     20eedd9
    0x20eedce: mov    QWORD PTR [r14+0x78],r15
    0x20eedd2: mov    bpl,0x1
    0x20eedd5: jmp    20eedd9
    0x20eedd7: xor    ebp,ebp
    0x20eedd9: mov    eax,ebp
    0x20eeddb: add    rsp,0x8
    0x20eeddf: pop    rbx
    0x20eede0: pop    r14
    0x20eede2: pop    r15
    0x20eede4: pop    rbp
    0x20eede5: ret
    */
    xp2::unimplemented(0x20eed80);
}

// XP2 pending 0x20eedf0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> CityHasGoodDistrictRequirement::clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const {
    /* XP2 assembly
    0x20eedf0: push   r14
    0x20eedf2: push   rbx
    0x20eedf3: push   rax
    0x20eedf4: mov    r14,rsi
    0x20eedf7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20eedfc: lea    rdx,[rip+0xd25993]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20eee03: mov    edi,0x18
    0x20eee08: mov    ecx,0x282
    0x20eee0d: mov    r8d,0x33
    0x20eee13: xor    r9d,r9d
    0x20eee16: mov    esi,eax
    0x20eee18: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20eee1d: mov    rbx,rax
    0x20eee20: mov    rdi,rbx
    0x20eee23: call   1ecfee0 <GameCore::AI::CityHasGoodDistrictRequirement::DistrictData::DistrictData()@plt>
    0x20eee28: mov    eax,DWORD PTR [r14+0x10]
    0x20eee2c: mov    DWORD PTR [rbx+0x10],eax
    0x20eee2f: mov    eax,DWORD PTR [r14+0x8]
    0x20eee33: mov    DWORD PTR [rbx+0x8],eax
    0x20eee36: mov    eax,DWORD PTR [r14+0xc]
    0x20eee3a: mov    DWORD PTR [rbx+0xc],eax
    0x20eee3d: mov    rax,rbx
    0x20eee40: add    rsp,0x8
    0x20eee44: pop    rbx
    0x20eee45: pop    r14
    0x20eee47: ret
    */
    xp2::unimplemented(0x20eedf0);
}

// XP2 pending 0x20f32e0
CityHasGoodDistrictRequirement::DistrictData::DistrictData() {
    /* XP2 assembly
    0x20f32e0: push   rbx
    0x20f32e1: mov    rbx,rdi
    0x20f32e4: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f32e9: mov    rax,QWORD PTR [rip+0x1a262e8]        # 3b195d8 <vtable for GameCore::AI::CityHasGoodDistrictRequirement::DistrictData+0x103df0>
    0x20f32f0: add    rax,0x10
    0x20f32f4: mov    QWORD PTR [rbx],rax
    0x20f32f7: pop    rbx
    0x20f32f8: ret
    */
    xp2::unimplemented(0x20f32e0);
}

// XP2 pending 0x20f3a00
CityHasGoodDistrictRequirement::DistrictData::~DistrictData() {
    /* XP2 assembly
    0x20f3a00: push   rbx
    0x20f3a01: mov    rbx,rdi
    0x20f3a04: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3a09: mov    rdi,rbx
    0x20f3a0c: pop    rbx
    0x20f3a0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20f3a00);
}

} // namespace xp2::GameCore::AI
