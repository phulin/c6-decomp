#include "xp2/GameCore/AI/CombatTypeMatchesRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20ef0f0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> CombatTypeMatchesRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ef0f0: push   r15
    0x20ef0f2: push   r14
    0x20ef0f4: push   rbx
    0x20ef0f5: sub    rsp,0x20
    0x20ef0f9: mov    r14,rsi
    0x20ef0fc: xorps  xmm0,xmm0
    0x20ef0ff: movaps XMMWORD PTR [rsp],xmm0
    0x20ef103: mov    QWORD PTR [rsp+0x10],0x0
    0x20ef10c: lea    rbx,[rip+0xd256ec]        # 2e147ff <std::__1::piecewise_construct+0x6a>
    0x20ef113: mov    rdi,rbx
    0x20ef116: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20ef11b: mov    r15,rsp
    0x20ef11e: mov    rdi,r15
    0x20ef121: mov    rsi,rbx
    0x20ef124: mov    rdx,rax
    0x20ef127: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20ef12c: mov    rdi,r14
    0x20ef12f: mov    rsi,r15
    0x20ef132: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20ef137: mov    rbx,rax
    0x20ef13a: mov    rdi,rsp
    0x20ef13d: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20ef142: mov    rdi,r14
    0x20ef145: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20ef14a: cmp    rbx,rax
    0x20ef14d: je     20ef194
    0x20ef14f: mov    r15,rbx
    0x20ef152: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ef157: lea    rdx,[rip+0xd25638]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20ef15e: mov    edi,0x10
    0x20ef163: mov    ecx,0x2ef
    0x20ef168: mov    r8d,0x33
    0x20ef16e: xor    r9d,r9d
    0x20ef171: mov    esi,eax
    0x20ef173: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ef178: mov    r14,rax
    0x20ef17b: mov    rdi,r14
    0x20ef17e: call   1f096a0 <GameCore::AI::CombatTypeMatchesRequirement::CombatTypeData::CombatTypeData()@plt>
    0x20ef183: add    rbx,0x28
    0x20ef187: test   BYTE PTR [r15+0x28],0x1
    0x20ef18c: jne    20ef199
    0x20ef18e: add    rbx,0x1
    0x20ef192: jmp    20ef19d
    0x20ef194: xor    r14d,r14d
    0x20ef197: jmp    20ef1a9
    0x20ef199: mov    rbx,QWORD PTR [rbx+0x10]
    0x20ef19d: mov    rdi,rbx
    0x20ef1a0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20ef1a5: mov    DWORD PTR [r14+0x8],eax
    0x20ef1a9: mov    rax,r14
    0x20ef1ac: add    rsp,0x20
    0x20ef1b0: pop    rbx
    0x20ef1b1: pop    r14
    0x20ef1b3: pop    r15
    0x20ef1b5: ret
    0x20ef1b6: mov    rbx,rax
    0x20ef1b9: mov    rdi,rsp
    0x20ef1bc: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20ef1c1: mov    rdi,rbx
    0x20ef1c4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20ef0f0);
}

// XP2 pending 0x20ef1d0
bool CombatTypeMatchesRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ef1d0: push   r15
    0x20ef1d2: push   r14
    0x20ef1d4: push   rbx
    0x20ef1d5: mov    r15,rdx
    0x20ef1d8: mov    rbx,rsi
    0x20ef1db: xor    eax,eax
    0x20ef1dd: test   r15,r15
    0x20ef1e0: je     20ef25a
    0x20ef1e2: cmp    DWORD PTR [rbx+0x5c],0xffffffff
    0x20ef1e6: je     20ef25a
    0x20ef1e8: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20ef1ed: mov    esi,DWORD PTR [rbx+0x5c]
    0x20ef1f0: mov    rdi,rax
    0x20ef1f3: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20ef1f8: mov    r14,rax
    0x20ef1fb: test   r14,r14
    0x20ef1fe: je     20ef258
    0x20ef200: mov    eax,DWORD PTR [r15+0x8]
    0x20ef204: cmp    eax,0x2ec4ce4d
    0x20ef209: jne    20ef21f
    0x20ef20b: mov    rdi,r14
    0x20ef20e: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x20ef213: mov    ecx,eax
    0x20ef215: mov    al,0x1
    0x20ef217: test   ecx,ecx
    0x20ef219: jg     20ef25a
    0x20ef21b: mov    eax,DWORD PTR [r15+0x8]
    0x20ef21f: cmp    eax,0x4fc9163d
    0x20ef224: jne    20ef236
    0x20ef226: mov    rdi,r14
    0x20ef229: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x20ef22e: mov    ecx,eax
    0x20ef230: mov    al,0x1
    0x20ef232: test   ecx,ecx
    0x20ef234: jg     20ef25a
    0x20ef236: cmp    DWORD PTR [r15+0x8],0x2ca3edd1
    0x20ef23e: jne    20ef258
    0x20ef240: mov    rdi,r14
    0x20ef243: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x20ef248: test   eax,eax
    0x20ef24a: jne    20ef258
    0x20ef24c: mov    rdi,r14
    0x20ef24f: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x20ef254: test   eax,eax
    0x20ef256: je     20ef260
    0x20ef258: xor    eax,eax
    0x20ef25a: pop    rbx
    0x20ef25b: pop    r14
    0x20ef25d: pop    r15
    0x20ef25f: ret
    0x20ef260: mov    al,0x1
    0x20ef262: jmp    20ef25a
    */
    xp2::unimplemented(0x20ef1d0);
}

// XP2 pending 0x20ef270
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> CombatTypeMatchesRequirement::clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const {
    /* XP2 assembly
    0x20ef270: push   r14
    0x20ef272: push   rbx
    0x20ef273: push   rax
    0x20ef274: mov    r14,rsi
    0x20ef277: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ef27c: lea    rdx,[rip+0xd25513]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20ef283: mov    edi,0x10
    0x20ef288: mov    ecx,0x315
    0x20ef28d: mov    r8d,0x33
    0x20ef293: xor    r9d,r9d
    0x20ef296: mov    esi,eax
    0x20ef298: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ef29d: mov    rbx,rax
    0x20ef2a0: mov    rdi,rbx
    0x20ef2a3: call   1f096a0 <GameCore::AI::CombatTypeMatchesRequirement::CombatTypeData::CombatTypeData()@plt>
    0x20ef2a8: mov    eax,DWORD PTR [r14+0x8]
    0x20ef2ac: mov    DWORD PTR [rbx+0x8],eax
    0x20ef2af: mov    rax,rbx
    0x20ef2b2: add    rsp,0x8
    0x20ef2b6: pop    rbx
    0x20ef2b7: pop    r14
    0x20ef2b9: ret
    */
    xp2::unimplemented(0x20ef270);
}

// XP2 pending 0x20f3330
CombatTypeMatchesRequirement::CombatTypeData::CombatTypeData() {
    /* XP2 assembly
    0x20f3330: push   rbx
    0x20f3331: mov    rbx,rdi
    0x20f3334: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f3339: mov    rax,QWORD PTR [rip+0x1a2ae48]        # 3b1e188 <vtable for GameCore::AI::CombatTypeMatchesRequirement::CombatTypeData+0x108920>
    0x20f3340: add    rax,0x10
    0x20f3344: mov    QWORD PTR [rbx],rax
    0x20f3347: pop    rbx
    0x20f3348: ret
    */
    xp2::unimplemented(0x20f3330);
}

// XP2 pending 0x20f3a40
CombatTypeMatchesRequirement::CombatTypeData::~CombatTypeData() {
    /* XP2 assembly
    0x20f3a40: push   rbx
    0x20f3a41: mov    rbx,rdi
    0x20f3a44: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3a49: mov    rdi,rbx
    0x20f3a4c: pop    rbx
    0x20f3a4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20f3a40);
}

} // namespace xp2::GameCore::AI
