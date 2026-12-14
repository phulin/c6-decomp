#include "xp2/GameCore/AI/OpponentUnitDomainRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20efe70
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> OpponentUnitDomainRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20efe70: push   r15
    0x20efe72: push   r14
    0x20efe74: push   rbx
    0x20efe75: sub    rsp,0x20
    0x20efe79: mov    r14,rsi
    0x20efe7c: xorps  xmm0,xmm0
    0x20efe7f: movaps XMMWORD PTR [rsp],xmm0
    0x20efe83: mov    QWORD PTR [rsp+0x10],0x0
    0x20efe8c: lea    rbx,[rip+0xd1afae]        # 2e0ae41 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0xa1>
    0x20efe93: mov    rdi,rbx
    0x20efe96: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20efe9b: mov    r15,rsp
    0x20efe9e: mov    rdi,r15
    0x20efea1: mov    rsi,rbx
    0x20efea4: mov    rdx,rax
    0x20efea7: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20efeac: mov    rdi,r14
    0x20efeaf: mov    rsi,r15
    0x20efeb2: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20efeb7: mov    rbx,rax
    0x20efeba: mov    rdi,rsp
    0x20efebd: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20efec2: mov    rdi,r14
    0x20efec5: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20efeca: cmp    rbx,rax
    0x20efecd: je     20eff14
    0x20efecf: mov    r15,rbx
    0x20efed2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20efed7: lea    rdx,[rip+0xd248b8]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20efede: mov    edi,0x10
    0x20efee3: mov    ecx,0x431
    0x20efee8: mov    r8d,0x33
    0x20efeee: xor    r9d,r9d
    0x20efef1: mov    esi,eax
    0x20efef3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20efef8: mov    r14,rax
    0x20efefb: mov    rdi,r14
    0x20efefe: call   1ee33d0 <GameCore::AI::OpponentUnitDomainRequirement::UnitDomainData::UnitDomainData()@plt>
    0x20eff03: add    rbx,0x28
    0x20eff07: test   BYTE PTR [r15+0x28],0x1
    0x20eff0c: jne    20eff19
    0x20eff0e: add    rbx,0x1
    0x20eff12: jmp    20eff1d
    0x20eff14: xor    r14d,r14d
    0x20eff17: jmp    20eff29
    0x20eff19: mov    rbx,QWORD PTR [rbx+0x10]
    0x20eff1d: mov    rdi,rbx
    0x20eff20: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20eff25: mov    DWORD PTR [r14+0x8],eax
    0x20eff29: mov    rax,r14
    0x20eff2c: add    rsp,0x20
    0x20eff30: pop    rbx
    0x20eff31: pop    r14
    0x20eff33: pop    r15
    0x20eff35: ret
    0x20eff36: mov    rbx,rax
    0x20eff39: mov    rdi,rsp
    0x20eff3c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20eff41: mov    rdi,rbx
    0x20eff44: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20efe70);
}

// XP2 pending 0x20eff50
bool OpponentUnitDomainRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20eff50: push   r14
    0x20eff52: push   rbx
    0x20eff53: push   rax
    0x20eff54: mov    rbx,rdx
    0x20eff57: mov    r14,rsi
    0x20eff5a: test   rbx,rbx
    0x20eff5d: je     20eff80
    0x20eff5f: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20eff64: mov    esi,DWORD PTR [r14+0x5c]
    0x20eff68: mov    rdi,rax
    0x20eff6b: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20eff70: mov    rdi,rax
    0x20eff73: call   1f5fe00 <GameCore::Definition::Unit::GetDomainHash() const@plt>
    0x20eff78: cmp    eax,DWORD PTR [rbx+0x8]
    0x20eff7b: sete   al
    0x20eff7e: jmp    20eff82
    0x20eff80: xor    eax,eax
    0x20eff82: add    rsp,0x8
    0x20eff86: pop    rbx
    0x20eff87: pop    r14
    0x20eff89: ret
    */
    xp2::unimplemented(0x20eff50);
}

// XP2 pending 0x20eff90
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> OpponentUnitDomainRequirement::clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const {
    /* XP2 assembly
    0x20eff90: push   r14
    0x20eff92: push   rbx
    0x20eff93: push   rax
    0x20eff94: mov    r14,rsi
    0x20eff97: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20eff9c: lea    rdx,[rip+0xd247f3]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20effa3: mov    edi,0x10
    0x20effa8: mov    ecx,0x444
    0x20effad: mov    r8d,0x33
    0x20effb3: xor    r9d,r9d
    0x20effb6: mov    esi,eax
    0x20effb8: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20effbd: mov    rbx,rax
    0x20effc0: mov    rdi,rbx
    0x20effc3: call   1ee33d0 <GameCore::AI::OpponentUnitDomainRequirement::UnitDomainData::UnitDomainData()@plt>
    0x20effc8: mov    eax,DWORD PTR [r14+0x8]
    0x20effcc: mov    DWORD PTR [rbx+0x8],eax
    0x20effcf: mov    rax,rbx
    0x20effd2: add    rsp,0x8
    0x20effd6: pop    rbx
    0x20effd7: pop    r14
    0x20effd9: ret
    */
    xp2::unimplemented(0x20eff90);
}

// XP2 pending 0x20f3450
OpponentUnitDomainRequirement::UnitDomainData::UnitDomainData() {
    /* XP2 assembly
    0x20f3450: push   rbx
    0x20f3451: mov    rbx,rdi
    0x20f3454: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f3459: mov    rax,QWORD PTR [rip+0x1a21bb0]        # 3b15010 <vtable for GameCore::AI::OpponentUnitDomainRequirement::UnitDomainData+0xff668>
    0x20f3460: add    rax,0x10
    0x20f3464: mov    QWORD PTR [rbx],rax
    0x20f3467: pop    rbx
    0x20f3468: ret
    */
    xp2::unimplemented(0x20f3450);
}

// XP2 pending 0x20f3b10
OpponentUnitDomainRequirement::UnitDomainData::~UnitDomainData() {
    /* XP2 assembly
    0x20f3b10: push   rbx
    0x20f3b11: mov    rbx,rdi
    0x20f3b14: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3b19: mov    rdi,rbx
    0x20f3b1c: pop    rbx
    0x20f3b1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20f3b10);
}

} // namespace xp2::GameCore::AI
