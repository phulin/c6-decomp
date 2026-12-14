#include "xp2/GameCore/AI/OpponentUnitTypeRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20efcc0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> OpponentUnitTypeRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20efcc0: push   r15
    0x20efcc2: push   r14
    0x20efcc4: push   r13
    0x20efcc6: push   r12
    0x20efcc8: push   rbx
    0x20efcc9: sub    rsp,0x20
    0x20efccd: mov    rbx,rsi
    0x20efcd0: xorps  xmm0,xmm0
    0x20efcd3: movaps XMMWORD PTR [rsp],xmm0
    0x20efcd7: mov    QWORD PTR [rsp+0x10],0x0
    0x20efce0: lea    r14,[rip+0xe19d93]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x20efce7: mov    rdi,r14
    0x20efcea: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20efcef: mov    r15,rsp
    0x20efcf2: mov    rdi,r15
    0x20efcf5: mov    rsi,r14
    0x20efcf8: mov    rdx,rax
    0x20efcfb: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20efd00: mov    rdi,rbx
    0x20efd03: mov    rsi,r15
    0x20efd06: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20efd0b: mov    r15,rax
    0x20efd0e: mov    rdi,rsp
    0x20efd11: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20efd16: mov    rdi,rbx
    0x20efd19: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20efd1e: cmp    r15,rax
    0x20efd21: je     20efdcc
    0x20efd27: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20efd2c: mov    r14,rax
    0x20efd2f: mov    rdi,r14
    0x20efd32: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x20efd37: mov    rbx,rax
    0x20efd3a: mov    rdi,r14
    0x20efd3d: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x20efd42: mov    r12,rax
    0x20efd45: mov    QWORD PTR [rsp],r15
    0x20efd49: cmp    rbx,r12
    0x20efd4c: je     20efd80
    0x20efd4e: mov    r15,rsp
    0x20efd51: lea    r13,[rsp+0x18]
    0x20efd56: cs nop WORD PTR [rax+rax*1+0x0]
    0x20efd60: mov    rax,QWORD PTR [rbx]
    0x20efd63: mov    QWORD PTR [rsp+0x18],rax
    0x20efd68: mov    rdi,r15
    0x20efd6b: mov    rsi,r13
    0x20efd6e: call   20f2e90 <GameCore::AI::OpponentUnitTypeRequirement::InitializeData(std::MSVC2012::unordered_map<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > > > const&, std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&) const::$_12::operator()(GameCore::Definition::Unit const* const&) const>
    0x20efd73: test   al,al
    0x20efd75: jne    20efd80
    0x20efd77: add    rbx,0x8
    0x20efd7b: cmp    r12,rbx
    0x20efd7e: jne    20efd60
    0x20efd80: mov    rdi,r14
    0x20efd83: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x20efd88: cmp    rbx,rax
    0x20efd8b: je     20efdcc
    0x20efd8d: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20efd92: lea    rdx,[rip+0xd249fd]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20efd99: mov    edi,0x10
    0x20efd9e: mov    ecx,0x412
    0x20efda3: mov    r8d,0x33
    0x20efda9: xor    r9d,r9d
    0x20efdac: mov    esi,eax
    0x20efdae: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20efdb3: mov    r14,rax
    0x20efdb6: mov    rdi,r14
    0x20efdb9: call   1f56110 <GameCore::AI::OpponentUnitTypeRequirement::UnitTypeData::UnitTypeData()@plt>
    0x20efdbe: mov    rdi,QWORD PTR [rbx]
    0x20efdc1: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x20efdc6: mov    DWORD PTR [r14+0x8],eax
    0x20efdca: jmp    20efdcf
    0x20efdcc: xor    r14d,r14d
    0x20efdcf: mov    rax,r14
    0x20efdd2: add    rsp,0x20
    0x20efdd6: pop    rbx
    0x20efdd7: pop    r12
    0x20efdd9: pop    r13
    0x20efddb: pop    r14
    0x20efddd: pop    r15
    0x20efddf: ret
    0x20efde0: mov    rbx,rax
    0x20efde3: mov    rdi,rsp
    0x20efde6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20efdeb: mov    rdi,rbx
    0x20efdee: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20efcc0);
}

// XP2 pending 0x20efe00
bool OpponentUnitTypeRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20efe00: test   rdx,rdx
    0x20efe03: je     20efe0f
    0x20efe05: mov    eax,DWORD PTR [rsi+0x5c]
    0x20efe08: cmp    eax,DWORD PTR [rdx+0x8]
    0x20efe0b: sete   al
    0x20efe0e: ret
    0x20efe0f: xor    eax,eax
    0x20efe11: ret
    */
    xp2::unimplemented(0x20efe00);
}

// XP2 pending 0x20efe20
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> OpponentUnitTypeRequirement::clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const {
    /* XP2 assembly
    0x20efe20: push   r14
    0x20efe22: push   rbx
    0x20efe23: push   rax
    0x20efe24: mov    r14,rsi
    0x20efe27: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20efe2c: lea    rdx,[rip+0xd24963]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20efe33: mov    edi,0x10
    0x20efe38: mov    ecx,0x425
    0x20efe3d: mov    r8d,0x33
    0x20efe43: xor    r9d,r9d
    0x20efe46: mov    esi,eax
    0x20efe48: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20efe4d: mov    rbx,rax
    0x20efe50: mov    rdi,rbx
    0x20efe53: call   1f56110 <GameCore::AI::OpponentUnitTypeRequirement::UnitTypeData::UnitTypeData()@plt>
    0x20efe58: mov    eax,DWORD PTR [r14+0x8]
    0x20efe5c: mov    DWORD PTR [rbx+0x8],eax
    0x20efe5f: mov    rax,rbx
    0x20efe62: add    rsp,0x8
    0x20efe66: pop    rbx
    0x20efe67: pop    r14
    0x20efe69: ret
    */
    xp2::unimplemented(0x20efe20);
}

// XP2 pending 0x20f3430
OpponentUnitTypeRequirement::UnitTypeData::UnitTypeData() {
    /* XP2 assembly
    0x20f3430: push   rbx
    0x20f3431: mov    rbx,rdi
    0x20f3434: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f3439: mov    rax,QWORD PTR [rip+0x1a264b8]        # 3b198f8 <vtable for GameCore::AI::OpponentUnitTypeRequirement::UnitTypeData+0x103f90>
    0x20f3440: add    rax,0x10
    0x20f3444: mov    QWORD PTR [rbx],rax
    0x20f3447: pop    rbx
    0x20f3448: ret
    */
    xp2::unimplemented(0x20f3430);
}

// XP2 pending 0x20f3af0
OpponentUnitTypeRequirement::UnitTypeData::~UnitTypeData() {
    /* XP2 assembly
    0x20f3af0: push   rbx
    0x20f3af1: mov    rbx,rdi
    0x20f3af4: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3af9: mov    rdi,rbx
    0x20f3afc: pop    rbx
    0x20f3afd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20f3af0);
}

} // namespace xp2::GameCore::AI
