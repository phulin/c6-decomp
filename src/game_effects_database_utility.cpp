
#if 0 // XP2 scaffold
// GameEffects::DatabaseUtility
// XP2 pending 0x23cbdc0
std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > GameEffects::DatabaseUtility::CreateModifierQuery(const char * szQuery) const {
    /* XP2 assembly
    0x23cbdc0: push   r14
    0x23cbdc2: push   rbx
    0x23cbdc3: push   rax
    0x23cbdc4: mov    r14,rdx
    0x23cbdc7: mov    rbx,rdi
    0x23cbdca: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x23cbdcf: mov    rdi,rax
    0x23cbdd2: call   1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    0x23cbdd7: test   rax,rax
    0x23cbdda: je     23cbdef
    0x23cbddc: mov    rcx,QWORD PTR [rax]
    0x23cbddf: mov    edx,0xffffffff
    0x23cbde4: mov    rdi,rax
    0x23cbde7: mov    rsi,r14
    0x23cbdea: call   QWORD PTR [rcx+0x18]
    0x23cbded: jmp    23cbdf1
    0x23cbdef: xor    eax,eax
    0x23cbdf1: mov    QWORD PTR [rbx],rax
    0x23cbdf4: mov    rax,rbx
    0x23cbdf7: add    rsp,0x8
    0x23cbdfb: pop    rbx
    0x23cbdfc: pop    r14
    0x23cbdfe: ret
    */
    throw "TODO: reconstruct 0x23cbdc0";
}
// XP2 pending 0x23cbe00
bool GameEffects::DatabaseUtility::GetModifierDefinitions(Database::IDatabaseQuery1 * pQuery, GameEffects::ModifierDefinitionReferenceList & list) const {
    /* XP2 assembly
    0x23cbe00: push   rbp
    0x23cbe01: push   r15
    0x23cbe03: push   r14
    0x23cbe05: push   r13
    0x23cbe07: push   r12
    0x23cbe09: push   rbx
    0x23cbe0a: sub    rsp,0x58
    0x23cbe0e: mov    r14,rdx
    0x23cbe11: mov    rbx,rsi
    0x23cbe14: mov    r15,rdi
    0x23cbe17: test   rbx,rbx
    0x23cbe1a: je     23cbf83
    0x23cbe20: xorps  xmm0,xmm0
    0x23cbe23: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x23cbe28: mov    QWORD PTR [rsp+0x20],0x0
    0x23cbe31: lea    rax,[r14+0x10]
    0x23cbe35: mov    QWORD PTR [rsp+0x50],rax
    0x23cbe3a: lea    rbp,[rsp+0x30]
    0x23cbe3f: lea    r13,[rsp+0xf]
    0x23cbe44: lea    r12,[rsp+0x10]
    0x23cbe49: jmp    23cbe58
    0x23cbe4b: nop    DWORD PTR [rax+rax*1+0x0]
    0x23cbe50: mov    rdi,rbp
    0x23cbe53: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x23cbe58: mov    rax,QWORD PTR [rbx]
    0x23cbe5b: mov    rdi,rbx
    0x23cbe5e: call   QWORD PTR [rax+0x20]
    0x23cbe61: test   al,al
    0x23cbe63: je     23cbf79
    0x23cbe69: mov    rax,QWORD PTR [rbx]
    0x23cbe6c: xor    esi,esi
    0x23cbe6e: mov    rdi,rbx
    0x23cbe71: call   QWORD PTR [rax+0xe8]
    0x23cbe77: mov    rdi,rbp
    0x23cbe7a: mov    rsi,rax
    0x23cbe7d: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cbe82: test   BYTE PTR [rsp+0x10],0x1
    0x23cbe87: jne    23cbeb0
    0x23cbe89: mov    BYTE PTR [rsp+0xf],0x0
    0x23cbe8e: lea    rdi,[rsp+0x11]
    0x23cbe93: mov    rsi,r13
    0x23cbe96: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x23cbe9b: mov    BYTE PTR [rsp+0x10],0x0
    0x23cbea0: jmp    23cbecb
    0x23cbea2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23cbeb0: mov    rdi,QWORD PTR [rsp+0x20]
    0x23cbeb5: mov    BYTE PTR [rsp+0xf],0x0
    0x23cbeba: mov    rsi,r13
    0x23cbebd: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x23cbec2: mov    QWORD PTR [rsp+0x18],0x0
    0x23cbecb: xor    esi,esi
    0x23cbecd: mov    rdi,r12
    0x23cbed0: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x23cbed5: mov    rax,QWORD PTR [rsp+0x40]
    0x23cbeda: mov    QWORD PTR [rsp+0x20],rax
    0x23cbedf: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x23cbee4: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x23cbee9: xorps  xmm0,xmm0
    0x23cbeec: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x23cbef1: mov    QWORD PTR [rsp+0x40],0x0
    0x23cbefa: mov    rdi,rbp
    0x23cbefd: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cbf02: movzx  eax,BYTE PTR [rsp+0x10]
    0x23cbf07: test   al,0x1
    0x23cbf09: je     23cbf20
    0x23cbf0b: mov    rax,QWORD PTR [rsp+0x18]
    0x23cbf10: test   rax,rax
    0x23cbf13: je     23cbe58
    0x23cbf19: jmp    23cbf2e
    0x23cbf1b: nop    DWORD PTR [rax+rax*1+0x0]
    0x23cbf20: shr    al,1
    0x23cbf22: movzx  eax,al
    0x23cbf25: test   rax,rax
    0x23cbf28: je     23cbe58
    0x23cbf2e: mov    rsi,QWORD PTR [r15]
    0x23cbf31: mov    rdi,rbp
    0x23cbf34: mov    rdx,r12
    0x23cbf37: call   1f587a0 <GameEffects::ModifierSystem::GetModifierDefinition(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x23cbf3c: cmp    QWORD PTR [rsp+0x30],0x0
    0x23cbf42: je     23cbe50
    0x23cbf48: mov    rsi,QWORD PTR [r14+0x8]
    0x23cbf4c: cmp    rsi,QWORD PTR [r14+0x10]
    0x23cbf50: jae    23cbf69
    0x23cbf52: mov    rdi,QWORD PTR [rsp+0x50]
    0x23cbf57: mov    rdx,rbp
    0x23cbf5a: call   1f0fe50 <void GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> >::construct<std::__1::shared_ptr<GameEffects::IModifierDefinition>, std::__1::shared_ptr<GameEffects::IModifierDefinition> >(std::__1::shared_ptr<GameEffects::IModifierDefinition>*, std::__1::shared_ptr<GameEffects::IModifierDefinition>&&)@plt>
    0x23cbf5f: add    QWORD PTR [r14+0x8],0x10
    0x23cbf64: jmp    23cbe50
    0x23cbf69: mov    rdi,r14
    0x23cbf6c: mov    rsi,rbp
    0x23cbf6f: call   1e86050 <void std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::__emplace_back_slow_path<std::__1::shared_ptr<GameEffects::IModifierDefinition> >(std::__1::shared_ptr<GameEffects::IModifierDefinition>&&)@plt>
    0x23cbf74: jmp    23cbe50
    0x23cbf79: lea    rdi,[rsp+0x10]
    0x23cbf7e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cbf83: xor    eax,eax
    0x23cbf85: add    rsp,0x58
    0x23cbf89: pop    rbx
    0x23cbf8a: pop    r12
    0x23cbf8c: pop    r13
    0x23cbf8e: pop    r14
    0x23cbf90: pop    r15
    0x23cbf92: pop    rbp
    0x23cbf93: ret
    0x23cbf94: mov    rbx,rax
    0x23cbf97: lea    rdi,[rsp+0x30]
    0x23cbf9c: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x23cbfa1: jmp    23cbfb2
    0x23cbfa3: jmp    23cbfaf
    0x23cbfa5: mov    rdi,rax
    0x23cbfa8: call   1fcd1f0 <__clang_call_terminate>
    0x23cbfad: jmp    23cbfaf
    0x23cbfaf: mov    rbx,rax
    0x23cbfb2: lea    rdi,[rsp+0x10]
    0x23cbfb7: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cbfbc: mov    rdi,rbx
    0x23cbfbf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23cbe00";
}
// XP2 pending 0x23cbfd0
GameEffects::ModifierDefinitionReferenceList GameEffects::DatabaseUtility::GetModifierDefinitions(Database::IDatabaseQuery1 * pQuery) const {
    /* XP2 assembly
    0x23cbfd0: push   rbp
    0x23cbfd1: push   r15
    0x23cbfd3: push   r14
    0x23cbfd5: push   r13
    0x23cbfd7: push   r12
    0x23cbfd9: push   rbx
    0x23cbfda: sub    rsp,0x48
    0x23cbfde: mov    rbx,rdx
    0x23cbfe1: mov    r15,rsi
    0x23cbfe4: mov    r14,rdi
    0x23cbfe7: lea    r12,[r14+0x10]
    0x23cbfeb: xorps  xmm0,xmm0
    0x23cbfee: movups XMMWORD PTR [r14],xmm0
    0x23cbff2: mov    QWORD PTR [r14+0x10],0x0
    0x23cbffa: mov    rdi,r12
    0x23cbffd: call   1e82850 <GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> >::Allocator()@plt>
    0x23cc002: test   rbx,rbx
    0x23cc005: je     23cc16a
    0x23cc00b: xorps  xmm0,xmm0
    0x23cc00e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x23cc013: mov    QWORD PTR [rsp+0x20],0x0
    0x23cc01c: lea    rbp,[rsp+0x30]
    0x23cc021: lea    r13,[rsp+0x10]
    0x23cc026: jmp    23cc038
    0x23cc028: nop    DWORD PTR [rax+rax*1+0x0]
    0x23cc030: mov    rdi,rbp
    0x23cc033: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x23cc038: mov    rax,QWORD PTR [rbx]
    0x23cc03b: mov    rdi,rbx
    0x23cc03e: call   QWORD PTR [rax+0x20]
    0x23cc041: test   al,al
    0x23cc043: je     23cc157
    0x23cc049: mov    rax,QWORD PTR [rbx]
    0x23cc04c: xor    esi,esi
    0x23cc04e: mov    rdi,rbx
    0x23cc051: call   QWORD PTR [rax+0xe8]
    0x23cc057: mov    rdi,rbp
    0x23cc05a: mov    rsi,rax
    0x23cc05d: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cc062: test   BYTE PTR [rsp+0x10],0x1
    0x23cc067: jne    23cc090
    0x23cc069: mov    BYTE PTR [rsp+0xf],0x0
    0x23cc06e: lea    rdi,[rsp+0x11]
    0x23cc073: lea    rsi,[rsp+0xf]
    0x23cc078: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x23cc07d: mov    BYTE PTR [rsp+0x10],0x0
    0x23cc082: jmp    23cc0ad
    0x23cc084: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23cc090: mov    rdi,QWORD PTR [rsp+0x20]
    0x23cc095: mov    BYTE PTR [rsp+0xf],0x0
    0x23cc09a: lea    rsi,[rsp+0xf]
    0x23cc09f: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x23cc0a4: mov    QWORD PTR [rsp+0x18],0x0
    0x23cc0ad: xor    esi,esi
    0x23cc0af: mov    rdi,r13
    0x23cc0b2: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x23cc0b7: mov    rax,QWORD PTR [rsp+0x40]
    0x23cc0bc: mov    QWORD PTR [rsp+0x20],rax
    0x23cc0c1: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x23cc0c6: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x23cc0cb: xorps  xmm0,xmm0
    0x23cc0ce: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x23cc0d3: mov    QWORD PTR [rsp+0x40],0x0
    0x23cc0dc: mov    rdi,rbp
    0x23cc0df: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cc0e4: movzx  eax,BYTE PTR [rsp+0x10]
    0x23cc0e9: test   al,0x1
    0x23cc0eb: je     23cc100
    0x23cc0ed: mov    rax,QWORD PTR [rsp+0x18]
    0x23cc0f2: test   rax,rax
    0x23cc0f5: je     23cc038
    0x23cc0fb: jmp    23cc10e
    0x23cc0fd: nop    DWORD PTR [rax]
    0x23cc100: shr    al,1
    0x23cc102: movzx  eax,al
    0x23cc105: test   rax,rax
    0x23cc108: je     23cc038
    0x23cc10e: mov    rsi,QWORD PTR [r15]
    0x23cc111: mov    rdi,rbp
    0x23cc114: mov    rdx,r13
    0x23cc117: call   1f587a0 <GameEffects::ModifierSystem::GetModifierDefinition(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x23cc11c: cmp    QWORD PTR [rsp+0x30],0x0
    0x23cc122: je     23cc030
    0x23cc128: mov    rsi,QWORD PTR [r14+0x8]
    0x23cc12c: cmp    rsi,QWORD PTR [r14+0x10]
    0x23cc130: jae    23cc147
    0x23cc132: mov    rdi,r12
    0x23cc135: mov    rdx,rbp
    0x23cc138: call   1f0fe50 <void GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> >::construct<std::__1::shared_ptr<GameEffects::IModifierDefinition>, std::__1::shared_ptr<GameEffects::IModifierDefinition> >(std::__1::shared_ptr<GameEffects::IModifierDefinition>*, std::__1::shared_ptr<GameEffects::IModifierDefinition>&&)@plt>
    0x23cc13d: add    QWORD PTR [r14+0x8],0x10
    0x23cc142: jmp    23cc030
    0x23cc147: mov    rdi,r14
    0x23cc14a: mov    rsi,rbp
    0x23cc14d: call   1e86050 <void std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::__emplace_back_slow_path<std::__1::shared_ptr<GameEffects::IModifierDefinition> >(std::__1::shared_ptr<GameEffects::IModifierDefinition>&&)@plt>
    0x23cc152: jmp    23cc030
    0x23cc157: mov    rax,QWORD PTR [rbx]
    0x23cc15a: mov    rdi,rbx
    0x23cc15d: call   QWORD PTR [rax+0x38]
    0x23cc160: lea    rdi,[rsp+0x10]
    0x23cc165: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cc16a: mov    rax,r14
    0x23cc16d: add    rsp,0x48
    0x23cc171: pop    rbx
    0x23cc172: pop    r12
    0x23cc174: pop    r13
    0x23cc176: pop    r14
    0x23cc178: pop    r15
    0x23cc17a: pop    rbp
    0x23cc17b: ret
    0x23cc17c: jmp    23cc199
    0x23cc17e: mov    rbx,rax
    0x23cc181: lea    rdi,[rsp+0x30]
    0x23cc186: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x23cc18b: jmp    23cc19c
    0x23cc18d: jmp    23cc199
    0x23cc18f: mov    rdi,rax
    0x23cc192: call   1fcd1f0 <__clang_call_terminate>
    0x23cc197: jmp    23cc199
    0x23cc199: mov    rbx,rax
    0x23cc19c: lea    rdi,[rsp+0x10]
    0x23cc1a1: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cc1a6: mov    rdi,r14
    0x23cc1a9: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x23cc1ae: mov    rdi,rbx
    0x23cc1b1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23cbfd0";
}
// XP2 pending 0x23cc1c0
GameEffects::ModifierDefinitionReferenceList GameEffects::DatabaseUtility::GetModifierDefinitions(const char * modQueryString) const {
    /* XP2 assembly
    0x23cc1c0: push   r15
    0x23cc1c2: push   r14
    0x23cc1c4: push   rbx
    0x23cc1c5: sub    rsp,0x20
    0x23cc1c9: mov    rbx,rdx
    0x23cc1cc: mov    r14,rsi
    0x23cc1cf: mov    r15,rdi
    0x23cc1d2: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x23cc1d7: mov    rdi,rax
    0x23cc1da: call   1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    0x23cc1df: mov    rcx,QWORD PTR [rax]
    0x23cc1e2: mov    edx,0xffffffff
    0x23cc1e7: mov    rdi,rax
    0x23cc1ea: mov    rsi,rbx
    0x23cc1ed: call   QWORD PTR [rcx+0x18]
    0x23cc1f0: mov    rbx,rax
    0x23cc1f3: test   rbx,rbx
    0x23cc1f6: je     23cc210
    0x23cc1f8: mov    rdi,r15
    0x23cc1fb: mov    rsi,r14
    0x23cc1fe: mov    rdx,rbx
    0x23cc201: call   1f36eb0 <GameEffects::DatabaseUtility::GetModifierDefinitions(Database::IDatabaseQuery1*) const@plt>
    0x23cc206: mov    rdi,rbx
    0x23cc209: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cc20e: jmp    23cc279
    0x23cc210: lea    rbx,[rsp+0x10]
    0x23cc215: xorps  xmm0,xmm0
    0x23cc218: movaps XMMWORD PTR [rsp],xmm0
    0x23cc21c: mov    QWORD PTR [rsp+0x10],0x0
    0x23cc225: mov    rdi,rbx
    0x23cc228: call   1e82850 <GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> >::Allocator()@plt>
    0x23cc22d: lea    rdi,[r15+0x10]
    0x23cc231: xorps  xmm0,xmm0
    0x23cc234: movups XMMWORD PTR [r15],xmm0
    0x23cc238: mov    QWORD PTR [r15+0x10],0x0
    0x23cc240: mov    rsi,rbx
    0x23cc243: call   1efc230 <GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> >::Allocator(GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > const&)@plt>
    0x23cc248: mov    rax,QWORD PTR [rsp]
    0x23cc24c: mov    QWORD PTR [r15],rax
    0x23cc24f: mov    rax,QWORD PTR [rsp+0x8]
    0x23cc254: mov    QWORD PTR [r15+0x8],rax
    0x23cc258: mov    rax,QWORD PTR [rsp+0x10]
    0x23cc25d: mov    QWORD PTR [r15+0x10],rax
    0x23cc261: xorps  xmm0,xmm0
    0x23cc264: movaps XMMWORD PTR [rsp],xmm0
    0x23cc268: mov    QWORD PTR [rsp+0x10],0x0
    0x23cc271: mov    rdi,rsp
    0x23cc274: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x23cc279: mov    rax,r15
    0x23cc27c: add    rsp,0x20
    0x23cc280: pop    rbx
    0x23cc281: pop    r14
    0x23cc283: pop    r15
    0x23cc285: ret
    0x23cc286: mov    r14,rax
    0x23cc289: mov    rdi,rbx
    0x23cc28c: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cc291: mov    rdi,r14
    0x23cc294: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23cc1c0";
}
// XP2 pending 0x23cc2a0
GameEffects::ModifierDefinitionReferenceList GameEffects::DatabaseUtility::GetModifierDefinitions(const char * modQueryString, const char * modQueryArg1) const {
    /* XP2 assembly
    0x23cc2a0: push   r15
    0x23cc2a2: push   r14
    0x23cc2a4: push   r12
    0x23cc2a6: push   rbx
    0x23cc2a7: sub    rsp,0x18
    0x23cc2ab: mov    r15,rcx
    0x23cc2ae: mov    rbx,rdx
    0x23cc2b1: mov    r14,rsi
    0x23cc2b4: mov    r12,rdi
    0x23cc2b7: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x23cc2bc: mov    rdi,rax
    0x23cc2bf: call   1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    0x23cc2c4: mov    rcx,QWORD PTR [rax]
    0x23cc2c7: mov    edx,0xffffffff
    0x23cc2cc: mov    rdi,rax
    0x23cc2cf: mov    rsi,rbx
    0x23cc2d2: call   QWORD PTR [rcx+0x18]
    0x23cc2d5: mov    rbx,rax
    0x23cc2d8: test   rbx,rbx
    0x23cc2db: je     23cc30e
    0x23cc2dd: mov    rax,QWORD PTR [rbx]
    0x23cc2e0: mov    esi,0x1
    0x23cc2e5: mov    ecx,0xffffffff
    0x23cc2ea: mov    rdi,rbx
    0x23cc2ed: mov    rdx,r15
    0x23cc2f0: call   QWORD PTR [rax+0x90]
    0x23cc2f6: mov    rdi,r12
    0x23cc2f9: mov    rsi,r14
    0x23cc2fc: mov    rdx,rbx
    0x23cc2ff: call   1f36eb0 <GameEffects::DatabaseUtility::GetModifierDefinitions(Database::IDatabaseQuery1*) const@plt>
    0x23cc304: mov    rdi,rbx
    0x23cc307: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cc30c: jmp    23cc37d
    0x23cc30e: lea    rbx,[rsp+0x10]
    0x23cc313: xorps  xmm0,xmm0
    0x23cc316: movaps XMMWORD PTR [rsp],xmm0
    0x23cc31a: mov    QWORD PTR [rsp+0x10],0x0
    0x23cc323: mov    rdi,rbx
    0x23cc326: call   1e82850 <GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> >::Allocator()@plt>
    0x23cc32b: lea    rdi,[r12+0x10]
    0x23cc330: xorps  xmm0,xmm0
    0x23cc333: movups XMMWORD PTR [r12],xmm0
    0x23cc338: mov    QWORD PTR [r12+0x10],0x0
    0x23cc341: mov    rsi,rbx
    0x23cc344: call   1efc230 <GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> >::Allocator(GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > const&)@plt>
    0x23cc349: mov    rax,QWORD PTR [rsp]
    0x23cc34d: mov    QWORD PTR [r12],rax
    0x23cc351: mov    rax,QWORD PTR [rsp+0x8]
    0x23cc356: mov    QWORD PTR [r12+0x8],rax
    0x23cc35b: mov    rax,QWORD PTR [rsp+0x10]
    0x23cc360: mov    QWORD PTR [r12+0x10],rax
    0x23cc365: xorps  xmm0,xmm0
    0x23cc368: movaps XMMWORD PTR [rsp],xmm0
    0x23cc36c: mov    QWORD PTR [rsp+0x10],0x0
    0x23cc375: mov    rdi,rsp
    0x23cc378: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x23cc37d: mov    rax,r12
    0x23cc380: add    rsp,0x18
    0x23cc384: pop    rbx
    0x23cc385: pop    r12
    0x23cc387: pop    r14
    0x23cc389: pop    r15
    0x23cc38b: ret
    0x23cc38c: mov    r14,rax
    0x23cc38f: mov    rdi,rbx
    0x23cc392: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cc397: mov    rdi,r14
    0x23cc39a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23cc2a0";
}
// XP2 pending 0x23cc3a0
GameEffects::ModifierDefinitionReferenceList GameEffects::DatabaseUtility::GetModifierDefinitions(const char * modQueryString, const char * modQueryArg1, const char * modQueryArg2) const {
    /* XP2 assembly
    0x23cc3a0: push   r15
    0x23cc3a2: push   r14
    0x23cc3a4: push   r13
    0x23cc3a6: push   r12
    0x23cc3a8: push   rbx
    0x23cc3a9: sub    rsp,0x20
    0x23cc3ad: mov    r15,r8
    0x23cc3b0: mov    r13,rcx
    0x23cc3b3: mov    rbx,rdx
    0x23cc3b6: mov    r14,rsi
    0x23cc3b9: mov    r12,rdi
    0x23cc3bc: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x23cc3c1: mov    rdi,rax
    0x23cc3c4: call   1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    0x23cc3c9: mov    rcx,QWORD PTR [rax]
    0x23cc3cc: mov    edx,0xffffffff
    0x23cc3d1: mov    rdi,rax
    0x23cc3d4: mov    rsi,rbx
    0x23cc3d7: call   QWORD PTR [rcx+0x18]
    0x23cc3da: mov    rbx,rax
    0x23cc3dd: test   rbx,rbx
    0x23cc3e0: je     23cc42c
    0x23cc3e2: mov    rax,QWORD PTR [rbx]
    0x23cc3e5: mov    esi,0x1
    0x23cc3ea: mov    ecx,0xffffffff
    0x23cc3ef: mov    rdi,rbx
    0x23cc3f2: mov    rdx,r13
    0x23cc3f5: call   QWORD PTR [rax+0x90]
    0x23cc3fb: mov    rax,QWORD PTR [rbx]
    0x23cc3fe: mov    esi,0x2
    0x23cc403: mov    ecx,0xffffffff
    0x23cc408: mov    rdi,rbx
    0x23cc40b: mov    rdx,r15
    0x23cc40e: call   QWORD PTR [rax+0x90]
    0x23cc414: mov    rdi,r12
    0x23cc417: mov    rsi,r14
    0x23cc41a: mov    rdx,rbx
    0x23cc41d: call   1f36eb0 <GameEffects::DatabaseUtility::GetModifierDefinitions(Database::IDatabaseQuery1*) const@plt>
    0x23cc422: mov    rdi,rbx
    0x23cc425: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cc42a: jmp    23cc49b
    0x23cc42c: lea    rbx,[rsp+0x10]
    0x23cc431: xorps  xmm0,xmm0
    0x23cc434: movaps XMMWORD PTR [rsp],xmm0
    0x23cc438: mov    QWORD PTR [rsp+0x10],0x0
    0x23cc441: mov    rdi,rbx
    0x23cc444: call   1e82850 <GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> >::Allocator()@plt>
    0x23cc449: lea    rdi,[r12+0x10]
    0x23cc44e: xorps  xmm0,xmm0
    0x23cc451: movups XMMWORD PTR [r12],xmm0
    0x23cc456: mov    QWORD PTR [r12+0x10],0x0
    0x23cc45f: mov    rsi,rbx
    0x23cc462: call   1efc230 <GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> >::Allocator(GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > const&)@plt>
    0x23cc467: mov    rax,QWORD PTR [rsp]
    0x23cc46b: mov    QWORD PTR [r12],rax
    0x23cc46f: mov    rax,QWORD PTR [rsp+0x8]
    0x23cc474: mov    QWORD PTR [r12+0x8],rax
    0x23cc479: mov    rax,QWORD PTR [rsp+0x10]
    0x23cc47e: mov    QWORD PTR [r12+0x10],rax
    0x23cc483: xorps  xmm0,xmm0
    0x23cc486: movaps XMMWORD PTR [rsp],xmm0
    0x23cc48a: mov    QWORD PTR [rsp+0x10],0x0
    0x23cc493: mov    rdi,rsp
    0x23cc496: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x23cc49b: mov    rax,r12
    0x23cc49e: add    rsp,0x20
    0x23cc4a2: pop    rbx
    0x23cc4a3: pop    r12
    0x23cc4a5: pop    r13
    0x23cc4a7: pop    r14
    0x23cc4a9: pop    r15
    0x23cc4ab: ret
    0x23cc4ac: mov    r14,rax
    0x23cc4af: mov    rdi,rbx
    0x23cc4b2: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cc4b7: mov    rdi,r14
    0x23cc4ba: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23cc3a0";
}
// XP2 pending 0x232eed0
std::__1::vector<GameEffects::DatabaseUtility::DynamicModifier, std::__1::allocator<GameEffects::DatabaseUtility::DynamicModifier> > GameEffects::DatabaseUtility::GetDynamicModifiers() {
    /* XP2 assembly
    0x232eed0: push   r15
    0x232eed2: push   r14
    0x232eed4: push   rbx
    0x232eed5: sub    rsp,0x10
    0x232eed9: mov    r14,rdi
    0x232eedc: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x232eee1: mov    rdi,rax
    0x232eee4: call   1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    0x232eee9: xorps  xmm0,xmm0
    0x232eeec: movups XMMWORD PTR [r14],xmm0
    0x232eef0: mov    QWORD PTR [r14+0x10],0x0
    0x232eef8: mov    rcx,QWORD PTR [rax]
    0x232eefb: lea    rsi,[rip+0xb71d4d]        # 2ea0c4f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb51f>
    0x232ef02: mov    edx,0xffffffff
    0x232ef07: mov    rdi,rax
    0x232ef0a: call   QWORD PTR [rcx+0x18]
    0x232ef0d: mov    rbx,rax
    0x232ef10: test   rbx,rbx
    0x232ef13: je     232ef9a
    0x232ef19: mov    r15,rsp
    0x232ef1c: jmp    232ef33
    0x232ef1e: xchg   ax,ax
    0x232ef20: mov    ecx,DWORD PTR [rsp+0x8]
    0x232ef24: mov    DWORD PTR [rax+0x8],ecx
    0x232ef27: mov    rcx,QWORD PTR [rsp]
    0x232ef2b: mov    QWORD PTR [rax],rcx
    0x232ef2e: add    QWORD PTR [r14+0x8],0xc
    0x232ef33: mov    rax,QWORD PTR [rbx]
    0x232ef36: mov    rdi,rbx
    0x232ef39: call   QWORD PTR [rax+0x20]
    0x232ef3c: test   al,al
    0x232ef3e: je     232ef92
    0x232ef40: mov    rax,QWORD PTR [rbx]
    0x232ef43: xor    esi,esi
    0x232ef45: mov    rdi,rbx
    0x232ef48: call   QWORD PTR [rax+0xf8]
    0x232ef4e: mov    DWORD PTR [rsp+0x8],eax
    0x232ef52: mov    rax,QWORD PTR [rbx]
    0x232ef55: mov    esi,0x1
    0x232ef5a: mov    rdi,rbx
    0x232ef5d: call   QWORD PTR [rax+0xf8]
    0x232ef63: mov    DWORD PTR [rsp],eax
    0x232ef66: mov    rax,QWORD PTR [rbx]
    0x232ef69: mov    esi,0x2
    0x232ef6e: mov    rdi,rbx
    0x232ef71: call   QWORD PTR [rax+0xf8]
    0x232ef77: mov    DWORD PTR [rsp+0x4],eax
    0x232ef7b: mov    rax,QWORD PTR [r14+0x8]
    0x232ef7f: cmp    rax,QWORD PTR [r14+0x10]
    0x232ef83: jne    232ef20
    0x232ef85: mov    rdi,r14
    0x232ef88: mov    rsi,r15
    0x232ef8b: call   1eaddb0 <void std::__1::vector<GameEffects::DatabaseUtility::DynamicModifier, std::__1::allocator<GameEffects::DatabaseUtility::DynamicModifier> >::__push_back_slow_path<GameEffects::DatabaseUtility::DynamicModifier const&>(GameEffects::DatabaseUtility::DynamicModifier const&)@plt>
    0x232ef90: jmp    232ef33
    0x232ef92: mov    rdi,rbx
    0x232ef95: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x232ef9a: mov    rax,r14
    0x232ef9d: add    rsp,0x10
    0x232efa1: pop    rbx
    0x232efa2: pop    r14
    0x232efa4: pop    r15
    0x232efa6: ret
    0x232efa7: mov    r15,rax
    0x232efaa: jmp    232efb9
    0x232efac: jmp    232efae
    0x232efae: mov    r15,rax
    0x232efb1: mov    rdi,rbx
    0x232efb4: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x232efb9: mov    rdi,r14
    0x232efbc: call   1ed7090 <std::__1::__vector_base<GameEffects::DatabaseUtility::DynamicModifier, std::__1::allocator<GameEffects::DatabaseUtility::DynamicModifier> >::~__vector_base()@plt>
    0x232efc1: mov    rdi,r15
    0x232efc4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x232eed0";
}
// XP2 pending 0x23cc4c0
const char * GameEffects::DatabaseUtility::GetAllianceModifiersSingleLevelSql() {
    /* XP2 assembly
    0x23cc4c0: lea    rax,[rip+0xad4908]        # 2ea0dcf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb69f>
    0x23cc4c7: ret
    */
    throw "TODO: reconstruct 0x23cc4c0";
}
// XP2 pending 0x23cc4d0
const char * GameEffects::DatabaseUtility::GetAllianceModifiersSql() {
    /* XP2 assembly
    0x23cc4d0: lea    rax,[rip+0xad4964]        # 2ea0e3b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb70b>
    0x23cc4d7: ret
    */
    throw "TODO: reconstruct 0x23cc4d0";
}
// XP2 pending 0x23cc4e0
const char * GameEffects::DatabaseUtility::GetBuildingModifiersSql() {
    /* XP2 assembly
    0x23cc4e0: lea    rax,[rip+0xad49c1]        # 2ea0ea8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb778>
    0x23cc4e7: ret
    */
    throw "TODO: reconstruct 0x23cc4e0";
}
// XP2 pending 0x23cc4f0
const char * GameEffects::DatabaseUtility::GetCivicModifiersSql() {
    /* XP2 assembly
    0x23cc4f0: lea    rax,[rip+0xad4a06]        # 2ea0efd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb7cd>
    0x23cc4f7: ret
    */
    throw "TODO: reconstruct 0x23cc4f0";
}
// XP2 pending 0x23cc500
const char * GameEffects::DatabaseUtility::GetDistrictModifiersSql() {
    /* XP2 assembly
    0x23cc500: lea    rax,[rip+0xad4a45]        # 2ea0f4c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb81c>
    0x23cc507: ret
    */
    throw "TODO: reconstruct 0x23cc500";
}
// XP2 pending 0x23cc510
const char * GameEffects::DatabaseUtility::GetGameModifiersSql() {
    /* XP2 assembly
    0x23cc510: lea    rax,[rip+0xad4a8a]        # 2ea0fa1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb871>
    0x23cc517: ret
    */
    throw "TODO: reconstruct 0x23cc510";
}
// XP2 pending 0x23cc520
const char * GameEffects::DatabaseUtility::GetImprovementModifiersSql() {
    /* XP2 assembly
    0x23cc520: lea    rax,[rip+0xad4ab4]        # 2ea0fdb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb8ab>
    0x23cc527: ret
    */
    throw "TODO: reconstruct 0x23cc520";
}
// XP2 pending 0x23cc530
const char * GameEffects::DatabaseUtility::GetPlayerTraitModifiersSql() {
    /* XP2 assembly
    0x23cc530: lea    rax,[rip+0xad4aff]        # 2ea1036 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb906>
    0x23cc537: ret
    */
    throw "TODO: reconstruct 0x23cc530";
}
// XP2 pending 0x23cc540
const char * GameEffects::DatabaseUtility::GetProjectModifiersSql() {
    /* XP2 assembly
    0x23cc540: lea    rax,[rip+0xad4ce3]        # 2ea122a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbafa>
    0x23cc547: ret
    */
    throw "TODO: reconstruct 0x23cc540";
}
// XP2 pending 0x23cc550
const char * GameEffects::DatabaseUtility::GetAgendaTraitModifiersSql() {
    /* XP2 assembly
    0x23cc550: lea    rax,[rip+0xad4d30]        # 2ea1287 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbb57>
    0x23cc557: ret
    */
    throw "TODO: reconstruct 0x23cc550";
}
// XP2 pending 0x23cc560
const char * GameEffects::DatabaseUtility::GetPolicyModifiersSql() {
    /* XP2 assembly
    0x23cc560: lea    rax,[rip+0xad4de6]        # 2ea134d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbc1d>
    0x23cc567: ret
    */
    throw "TODO: reconstruct 0x23cc560";
}
// XP2 pending 0x23cc570
const char * GameEffects::DatabaseUtility::GetGovernmentModifiersSql() {
    /* XP2 assembly
    0x23cc570: lea    rax,[rip+0xad4e27]        # 2ea139e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbc6e>
    0x23cc577: ret
    */
    throw "TODO: reconstruct 0x23cc570";
}
// XP2 pending 0x23cc580
const char * GameEffects::DatabaseUtility::GetBeliefModifiersSql() {
    /* XP2 assembly
    0x23cc580: lea    rax,[rip+0xad4e70]        # 2ea13f7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbcc7>
    0x23cc587: ret
    */
    throw "TODO: reconstruct 0x23cc580";
}
// XP2 pending 0x23cc590
const char * GameEffects::DatabaseUtility::GetTechModifiersSql() {
    /* XP2 assembly
    0x23cc590: lea    rax,[rip+0xad4eb1]        # 2ea1448 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbd18>
    0x23cc597: ret
    */
    throw "TODO: reconstruct 0x23cc590";
}
// XP2 pending 0x23cc5a0
const char * GameEffects::DatabaseUtility::GetUnitAbilityModifiersSql() {
    /* XP2 assembly
    0x23cc5a0: lea    rax,[rip+0xad4efa]        # 2ea14a1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbd71>
    0x23cc5a7: ret
    */
    throw "TODO: reconstruct 0x23cc5a0";
}
// XP2 pending 0x23cc5b0
const char * GameEffects::DatabaseUtility::GetUnitAbilityModifiersForUnitSql() {
    /* XP2 assembly
    0x23cc5b0: lea    rax,[rip+0xad4f45]        # 2ea14fc <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbdcc>
    0x23cc5b7: ret
    */
    throw "TODO: reconstruct 0x23cc5b0";
}
// XP2 pending 0x23cc5c0
const char * GameEffects::DatabaseUtility::GetUnitPromotionModifiersSql() {
    /* XP2 assembly
    0x23cc5c0: lea    rax,[rip+0xad5080]        # 2ea1647 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbf17>
    0x23cc5c7: ret
    */
    throw "TODO: reconstruct 0x23cc5c0";
}
// XP2 pending 0x23cc5d0
const char * GameEffects::DatabaseUtility::GetGoodyHutSql() {
    /* XP2 assembly
    0x23cc5d0: lea    rax,[rip+0xad50cf]        # 2ea16a6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbf76>
    0x23cc5d7: ret
    */
    throw "TODO: reconstruct 0x23cc5d0";
}
// XP2 pending 0x23cc5e0
const char * GameEffects::DatabaseUtility::GetGreatPersonIndividualBirthModifiersSql() {
    /* XP2 assembly
    0x23cc5e0: lea    rax,[rip+0xad5116]        # 2ea16fd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbfcd>
    0x23cc5e7: ret
    */
    throw "TODO: reconstruct 0x23cc5e0";
}
// XP2 pending 0x23cc5f0
const char * GameEffects::DatabaseUtility::GetGreatPersonIndividualActionModifiersSql() {
    /* XP2 assembly
    0x23cc5f0: lea    rax,[rip+0xad517a]        # 2ea1771 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc041>
    0x23cc5f7: ret
    */
    throw "TODO: reconstruct 0x23cc5f0";
}
// XP2 pending 0x23cc600
const char * GameEffects::DatabaseUtility::GetGreatPersonIndividualActionModifiersWithTargetSql() {
    /* XP2 assembly
    0x23cc600: lea    rax,[rip+0xad51df]        # 2ea17e6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc0b6>
    0x23cc607: ret
    */
    throw "TODO: reconstruct 0x23cc600";
}
// XP2 pending 0x23cc610
const char * GameEffects::DatabaseUtility::GetProjectCompletionModifiersSql() {
    /* XP2 assembly
    0x23cc610: lea    rax,[rip+0xad4c13]        # 2ea122a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbafa>
    0x23cc617: ret
    */
    throw "TODO: reconstruct 0x23cc610";
}
// XP2 pending 0x23cc620
const char * GameEffects::DatabaseUtility::GetGovernorModifiersSql() {
    /* XP2 assembly
    0x23cc620: lea    rax,[rip+0xad5267]        # 2ea188e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc15e>
    0x23cc627: ret
    */
    throw "TODO: reconstruct 0x23cc620";
}
// XP2 pending 0x23cc630
const char * GameEffects::DatabaseUtility::GetGovernorPromotionsModifiersSql() {
    /* XP2 assembly
    0x23cc630: lea    rax,[rip+0xad5371]        # 2ea19a8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc278>
    0x23cc637: ret
    */
    throw "TODO: reconstruct 0x23cc630";
}
// XP2 pending 0x23cc640
const char * GameEffects::DatabaseUtility::GetCommemorationModifiersSql() {
    /* XP2 assembly
    0x23cc640: lea    rax,[rip+0xad53c8]        # 2ea1a0f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc2df>
    0x23cc647: ret
    */
    throw "TODO: reconstruct 0x23cc640";
}
// XP2 pending 0x23cc650
const char * GameEffects::DatabaseUtility::GetComplimentModifiersSql() {
    /* XP2 assembly
    0x23cc650: lea    rax,[rip+0xad5417]        # 2ea1a6e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc33e>
    0x23cc657: ret
    */
    throw "TODO: reconstruct 0x23cc650";
}
// XP2 pending 0x23cc660
const char * GameEffects::DatabaseUtility::GetCongressResolutionModifiersSql() {
    /* XP2 assembly
    0x23cc660: lea    rax,[rip+0xad5463]        # 2ea1aca <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc39a>
    0x23cc667: ret
    */
    throw "TODO: reconstruct 0x23cc660";
}
// XP2 pending 0x23cc670
const char * GameEffects::DatabaseUtility::GetGreatWorkModifiersSql() {
    /* XP2 assembly
    0x23cc670: lea    rax,[rip+0xad54be]        # 2ea1b35 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc405>
    0x23cc677: ret
    */
    throw "TODO: reconstruct 0x23cc670";
}
// XP2 pending 0x23cab90
void GameEffects::DatabaseUtility::PopulateModifierDefinitions(Database::IDatabaseConnection1 * pDB, GameEffects::ModifierSystem & modifierSystem) {
    /* XP2 assembly
    0x23cab90: push   rbp
    0x23cab91: push   r15
    0x23cab93: push   r14
    0x23cab95: push   r13
    0x23cab97: push   r12
    0x23cab99: push   rbx
    0x23cab9a: sub    rsp,0x128
    0x23caba1: mov    r12,rsi
    0x23caba4: mov    rbp,rdi
    0x23caba7: mov    rax,QWORD PTR [rbp+0x0]
    0x23cabab: lea    rsi,[rip+0xad6fda]        # 2ea1b8c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc45c>
    0x23cabb2: mov    edx,0xffffffff
    0x23cabb7: call   QWORD PTR [rax+0x18]
    0x23cabba: mov    r14,rax
    0x23cabbd: mov    rax,QWORD PTR [rbp+0x0]
    0x23cabc1: lea    rsi,[rip+0xad70bc]        # 2ea1c84 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc554>
    0x23cabc8: mov    edx,0xffffffff
    0x23cabcd: mov    rdi,rbp
    0x23cabd0: call   QWORD PTR [rax+0x18]
    0x23cabd3: mov    r13,rax
    0x23cabd6: test   r14,r14
    0x23cabd9: je     23cabf1
    0x23cabdb: test   r13,r13
    0x23cabde: je     23cabf1
    0x23cabe0: lea    rbp,[rsp+0x68]
    0x23cabe5: xor    ebx,ebx
    0x23cabe7: mov    QWORD PTR [rsp+0xb0],r12
    0x23cabef: jmp    23cac44
    0x23cabf1: call   1ed3930 <GameEffects::Logging::ErrorLoadingModifierDefinitions()@plt>
    0x23cabf6: test   r13,r13
    0x23cabf9: je     23cac03
    0x23cabfb: mov    rdi,r13
    0x23cabfe: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cac03: test   r14,r14
    0x23cac06: je     23cac10
    0x23cac08: mov    rdi,r14
    0x23cac0b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cac10: add    rsp,0x128
    0x23cac17: pop    rbx
    0x23cac18: pop    r12
    0x23cac1a: pop    r13
    0x23cac1c: pop    r14
    0x23cac1e: pop    r15
    0x23cac20: pop    rbp
    0x23cac21: ret
    0x23cac22: lea    rdi,[rsp+0xf8]
    0x23cac2a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cac2f: lea    rdi,[rsp+0x110]
    0x23cac37: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cac3c: mov    rdi,rbp
    0x23cac3f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cac44: mov    rax,QWORD PTR [r14]
    0x23cac47: mov    rdi,r14
    0x23cac4a: call   QWORD PTR [rax+0x20]
    0x23cac4d: test   al,al
    0x23cac4f: je     23cb0cd
    0x23cac55: mov    rax,QWORD PTR [r14]
    0x23cac58: xor    esi,esi
    0x23cac5a: mov    rdi,r14
    0x23cac5d: call   QWORD PTR [rax+0xe8]
    0x23cac63: mov    rdi,rbp
    0x23cac66: mov    rsi,rax
    0x23cac69: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cac6e: mov    rax,QWORD PTR [r14]
    0x23cac71: mov    esi,0x1
    0x23cac76: mov    rdi,r14
    0x23cac79: call   QWORD PTR [rax+0xf8]
    0x23cac7f: mov    DWORD PTR [rsp+0x1c],eax
    0x23cac83: mov    rax,QWORD PTR [r14]
    0x23cac86: mov    esi,0x2
    0x23cac8b: mov    rdi,r14
    0x23cac8e: call   QWORD PTR [rax+0xf0]
    0x23cac94: mov    BYTE PTR [rsp+0xf],al
    0x23cac98: mov    rax,QWORD PTR [r14]
    0x23cac9b: mov    esi,0x3
    0x23caca0: mov    rdi,r14
    0x23caca3: call   QWORD PTR [rax+0xf0]
    0x23caca9: mov    BYTE PTR [rsp+0xe],al
    0x23cacad: mov    rax,QWORD PTR [r14]
    0x23cacb0: mov    esi,0x4
    0x23cacb5: mov    rdi,r14
    0x23cacb8: call   QWORD PTR [rax+0xf0]
    0x23cacbe: mov    BYTE PTR [rsp+0xd],al
    0x23cacc2: mov    rax,QWORD PTR [r14]
    0x23cacc5: mov    esi,0x5
    0x23cacca: mov    rdi,r14
    0x23caccd: call   QWORD PTR [rax+0xf0]
    0x23cacd3: mov    BYTE PTR [rsp+0xc],al
    0x23cacd7: mov    rax,QWORD PTR [r14]
    0x23cacda: mov    esi,0x6
    0x23cacdf: mov    rdi,r14
    0x23cace2: call   QWORD PTR [rax+0xe8]
    0x23cace8: lea    rdi,[rsp+0x110]
    0x23cacf0: mov    rsi,rax
    0x23cacf3: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cacf8: mov    rax,QWORD PTR [r14]
    0x23cacfb: mov    esi,0x7
    0x23cad00: mov    rdi,r14
    0x23cad03: call   QWORD PTR [rax+0xe8]
    0x23cad09: lea    rdi,[rsp+0xf8]
    0x23cad11: mov    rsi,rax
    0x23cad14: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cad19: mov    rax,QWORD PTR [r14]
    0x23cad1c: mov    esi,0x8
    0x23cad21: mov    rdi,r14
    0x23cad24: call   QWORD PTR [rax+0xf8]
    0x23cad2a: mov    ebp,eax
    0x23cad2c: mov    rax,QWORD PTR [r14]
    0x23cad2f: mov    esi,0x9
    0x23cad34: mov    rdi,r14
    0x23cad37: call   QWORD PTR [rax+0xf8]
    0x23cad3d: mov    cl,BYTE PTR [rsp+0x68]
    0x23cad41: test   cl,0x1
    0x23cad44: je     23caf60
    0x23cad4a: mov    rcx,QWORD PTR [rsp+0x70]
    0x23cad4f: test   rcx,rcx
    0x23cad52: je     23caf6e
    0x23cad58: mov    DWORD PTR [rsp+0x14],eax
    0x23cad5c: mov    DWORD PTR [rsp+0x18],ebp
    0x23cad60: mov    DWORD PTR [rsp+0x10],ebx
    0x23cad64: xorps  xmm0,xmm0
    0x23cad67: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x23cad6c: mov    QWORD PTR [rsp+0x30],0x0
    0x23cad75: lea    rdi,[rsp+0x30]
    0x23cad7a: call   1fb81b0 <GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::Allocator()@plt>
    0x23cad7f: mov    rax,QWORD PTR [r13+0x0]
    0x23cad83: mov    rax,QWORD PTR [rax+0x90]
    0x23cad8a: test   BYTE PTR [rsp+0x68],0x1
    0x23cad8f: lea    rdx,[rsp+0x69]
    0x23cad94: je     23cad9b
    0x23cad96: mov    rdx,QWORD PTR [rsp+0x78]
    0x23cad9b: mov    esi,0x1
    0x23cada0: mov    ecx,0xffffffff
    0x23cada5: mov    rdi,r13
    0x23cada8: call   rax
    0x23cadaa: mov    QWORD PTR [rsp+0x60],r13
    0x23cadaf: jmp    23caded
    0x23cadb1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23cadc0: mov    rdi,rbx
    0x23cadc3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cadc8: mov    rdi,r13
    0x23cadcb: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cadd0: mov    rdi,r15
    0x23cadd3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cadd8: mov    rdi,r12
    0x23caddb: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cade0: mov    rdi,rbp
    0x23cade3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cade8: mov    r13,QWORD PTR [rsp+0x60]
    0x23caded: mov    rax,QWORD PTR [r13+0x0]
    0x23cadf1: mov    rdi,r13
    0x23cadf4: call   QWORD PTR [rax+0x20]
    0x23cadf7: test   al,al
    0x23cadf9: je     23caf78
    0x23cadff: mov    rax,QWORD PTR [r13+0x0]
    0x23cae03: xor    esi,esi
    0x23cae05: mov    rdi,r13
    0x23cae08: call   QWORD PTR [rax+0xe8]
    0x23cae0e: lea    rbp,[rsp+0xd0]
    0x23cae16: lea    rbx,[rsp+0x98]
    0x23cae1e: lea    rdi,[rsp+0x40]
    0x23cae23: mov    rsi,rax
    0x23cae26: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cae2b: mov    rax,QWORD PTR [r13+0x0]
    0x23cae2f: mov    esi,0x1
    0x23cae34: mov    rdi,r13
    0x23cae37: call   QWORD PTR [rax+0xe8]
    0x23cae3d: lea    rdi,[rsp+0x80]
    0x23cae45: mov    rsi,rax
    0x23cae48: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cae4d: mov    rax,QWORD PTR [r13+0x0]
    0x23cae51: mov    esi,0x2
    0x23cae56: mov    rdi,r13
    0x23cae59: call   QWORD PTR [rax+0xe8]
    0x23cae5f: mov    rdi,rbp
    0x23cae62: mov    rsi,rax
    0x23cae65: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cae6a: mov    rax,QWORD PTR [r13+0x0]
    0x23cae6e: mov    esi,0x3
    0x23cae73: mov    rdi,r13
    0x23cae76: call   QWORD PTR [rax+0xe8]
    0x23cae7c: lea    rdi,[rsp+0xb8]
    0x23cae84: mov    rsi,rax
    0x23cae87: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cae8c: mov    rax,QWORD PTR [r13+0x0]
    0x23cae90: mov    esi,0x4
    0x23cae95: mov    rdi,r13
    0x23cae98: call   QWORD PTR [rax+0xe8]
    0x23cae9e: mov    rdi,rbx
    0x23caea1: mov    rsi,rax
    0x23caea4: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23caea9: mov    rsi,QWORD PTR [rsp+0x28]
    0x23caeae: cmp    rsi,QWORD PTR [rsp+0x30]
    0x23caeb3: jae    23caf10
    0x23caeb5: sub    rsp,0x8
    0x23caeb9: lea    rdi,[rsp+0x38]
    0x23caebe: lea    rbp,[rsp+0x48]
    0x23caec3: mov    rdx,rbp
    0x23caec6: lea    r12,[rsp+0x88]
    0x23caece: mov    rcx,r12
    0x23caed1: lea    r15,[rsp+0xd8]
    0x23caed9: mov    r8,r15
    0x23caedc: lea    r13,[rsp+0xc0]
    0x23caee4: mov    r9,r13
    0x23caee7: lea    rbx,[rsp+0xa0]
    0x23caeef: push   rbx
    0x23caef0: call   1f0c5f0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >(GameEffects::ArgumentDefinition*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&)@plt>
    0x23caef5: add    rsp,0x10
    0x23caef9: add    QWORD PTR [rsp+0x28],0x78
    0x23caeff: jmp    23cadc0
    0x23caf04: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23caf10: lea    rdi,[rsp+0x20]
    0x23caf15: lea    rbp,[rsp+0x40]
    0x23caf1a: mov    rsi,rbp
    0x23caf1d: lea    r12,[rsp+0x80]
    0x23caf25: mov    rdx,r12
    0x23caf28: lea    r15,[rsp+0xd0]
    0x23caf30: mov    rcx,r15
    0x23caf33: lea    r13,[rsp+0xb8]
    0x23caf3b: mov    r8,r13
    0x23caf3e: lea    rbx,[rsp+0x98]
    0x23caf46: mov    r9,rbx
    0x23caf49: call   1e688c0 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&)@plt>
    0x23caf4e: jmp    23cadc0
    0x23caf53: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23caf60: shr    cl,1
    0x23caf62: movzx  ecx,cl
    0x23caf65: test   rcx,rcx
    0x23caf68: jne    23cad58
    0x23caf6e: lea    rbp,[rsp+0x68]
    0x23caf73: jmp    23cac22
    0x23caf78: mov    rax,QWORD PTR [r13+0x0]
    0x23caf7c: mov    rdi,r13
    0x23caf7f: call   QWORD PTR [rax+0x38]
    0x23caf82: lea    r12,[rsp+0x98]
    0x23caf8a: mov    rdi,r12
    0x23caf8d: call   1ef8820 <GameEffects::ModifierFlags::ModifierFlags()@plt>
    0x23caf92: mov    al,BYTE PTR [rsp+0x98]
    0x23caf99: mov    cl,BYTE PTR [rsp+0xf]
    0x23caf9d: add    cl,cl
    0x23caf9f: and    al,0xf0
    0x23cafa1: mov    dl,BYTE PTR [rsp+0xd]
    0x23cafa5: shl    dl,0x2
    0x23cafa8: mov    bl,BYTE PTR [rsp+0xc]
    0x23cafac: shl    bl,0x3
    0x23cafaf: or     bl,dl
    0x23cafb1: or     cl,BYTE PTR [rsp+0xe]
    0x23cafb5: or     cl,bl
    0x23cafb7: or     cl,al
    0x23cafb9: mov    BYTE PTR [rsp+0x98],cl
    0x23cafc0: lea    rbp,[rsp+0x8]
    0x23cafc5: mov    rdi,rbp
    0x23cafc8: call   1eb3bf0 <GameEffects::Memory::Allocator<GameEffects::IModifierDefinition>::Allocator()@plt>
    0x23cafcd: mov    ecx,DWORD PTR [rsp+0x18]
    0x23cafd1: test   ecx,ecx
    0x23cafd3: mov    eax,0x0
    0x23cafd8: cmovg  ax,cx
    0x23cafdc: mov    ecx,DWORD PTR [rsp+0x14]
    0x23cafe0: test   ecx,ecx
    0x23cafe2: mov    WORD PTR [rsp+0xd0],ax
    0x23cafea: mov    eax,0x0
    0x23cafef: cmovle cx,ax
    0x23caff3: mov    WORD PTR [rsp+0xb8],cx
    0x23caffb: lea    r15,[rsp+0x80]
    0x23cb003: mov    rdi,r15
    0x23cb006: mov    rsi,rbp
    0x23cb009: lea    rbp,[rsp+0x68]
    0x23cb00e: mov    rdx,rbp
    0x23cb011: lea    rcx,[rsp+0x1c]
    0x23cb016: mov    r8,r12
    0x23cb019: lea    r9,[rsp+0x20]
    0x23cb01e: lea    rax,[rsp+0xb8]
    0x23cb026: push   rax
    0x23cb027: lea    rax,[rsp+0xd8]
    0x23cb02f: push   rax
    0x23cb030: lea    rax,[rsp+0x108]
    0x23cb038: push   rax
    0x23cb039: lea    rax,[rsp+0x128]
    0x23cb041: push   rax
    0x23cb042: call   1f42310 <std::__1::shared_ptr<GameEffects::SimpleModifierDefinition> std::__1::shared_ptr<GameEffects::SimpleModifierDefinition>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::IModifierDefinition>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, unsigned int&, GameEffects::ModifierFlags&, std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, unsigned short, unsigned short>(GameEffects::Memory::Allocator<GameEffects::IModifierDefinition> const&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, unsigned int&, GameEffects::ModifierFlags&, std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, unsigned short&&, unsigned short&&)@plt>
    0x23cb047: add    rsp,0x20
    0x23cb04b: movaps xmm0,XMMWORD PTR [rsp+0x80]
    0x23cb053: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x23cb058: xorps  xmm0,xmm0
    0x23cb05b: movaps XMMWORD PTR [rsp+0x80],xmm0
    0x23cb063: mov    rdi,r15
    0x23cb066: call   1f32e50 <std::__1::shared_ptr<GameEffects::SimpleModifierDefinition>::~shared_ptr()@plt>
    0x23cb06b: movaps xmm0,XMMWORD PTR [rsp+0x40]
    0x23cb070: movups XMMWORD PTR [rsp+0xe8],xmm0
    0x23cb078: xorps  xmm0,xmm0
    0x23cb07b: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x23cb080: mov    r12,QWORD PTR [rsp+0xb0]
    0x23cb088: mov    rdi,r12
    0x23cb08b: lea    rbx,[rsp+0xe8]
    0x23cb093: mov    rsi,rbx
    0x23cb096: call   1f227b0 <GameEffects::ModifierSystem::AddModifierDefinition(std::__1::shared_ptr<GameEffects::IModifierDefinition>)@plt>
    0x23cb09b: mov    rdi,rbx
    0x23cb09e: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x23cb0a3: mov    ebx,DWORD PTR [rsp+0x10]
    0x23cb0a7: add    ebx,0x1
    0x23cb0aa: lea    rdi,[rsp+0x40]
    0x23cb0af: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x23cb0b4: lea    rdi,[rsp+0x8]
    0x23cb0b9: call   1f62fc0 <GameEffects::Memory::Allocator<GameEffects::IModifierDefinition>::~Allocator()@plt>
    0x23cb0be: lea    rdi,[rsp+0x20]
    0x23cb0c3: call   1ec2d40 <std::__1::__vector_base<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::~__vector_base()@plt>
    0x23cb0c8: jmp    23cac22
    0x23cb0cd: mov    edi,ebx
    0x23cb0cf: call   1fa4f00 <GameEffects::Logging::LoadedModifierDefinitions(unsigned int)@plt>
    0x23cb0d4: mov    rax,QWORD PTR [r14]
    0x23cb0d7: mov    rdi,r14
    0x23cb0da: call   QWORD PTR [rax+0x38]
    0x23cb0dd: jmp    23cabf6
    0x23cb0e2: jmp    23cb1bd
    0x23cb0e7: jmp    23cb1bd
    0x23cb0ec: mov    rbp,rax
    0x23cb0ef: test   r14,r14
    0x23cb0f2: jne    23cb219
    0x23cb0f8: jmp    23cb221
    0x23cb0fd: mov    rbp,rax
    0x23cb100: lea    rdi,[rsp+0xe8]
    0x23cb108: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x23cb10d: lea    rdi,[rsp+0x40]
    0x23cb112: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x23cb117: jmp    23cb11c
    0x23cb119: mov    rbp,rax
    0x23cb11c: lea    rdi,[rsp+0x8]
    0x23cb121: call   1f62fc0 <GameEffects::Memory::Allocator<GameEffects::IModifierDefinition>::~Allocator()@plt>
    0x23cb126: jmp    23cb1d9
    0x23cb12b: jmp    23cb1d6
    0x23cb130: jmp    23cb132
    0x23cb132: mov    rbp,rax
    0x23cb135: jmp    23cb1e3
    0x23cb13a: mov    rbp,rax
    0x23cb13d: lea    rdi,[rsp+0x98]
    0x23cb145: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb14a: mov    r13,QWORD PTR [rsp+0x60]
    0x23cb14f: jmp    23cb18a
    0x23cb151: mov    rbp,rax
    0x23cb154: jmp    23cb1fd
    0x23cb159: mov    rbp,rax
    0x23cb15c: jmp    23cb1fd
    0x23cb161: mov    rbp,rax
    0x23cb164: jmp    23cb1fd
    0x23cb169: mov    rbp,rax
    0x23cb16c: jmp    23cb1fd
    0x23cb171: mov    rbp,rax
    0x23cb174: jmp    23cb1fd
    0x23cb179: jmp    23cb1bd
    0x23cb17b: jmp    23cb1d6
    0x23cb17d: mov    rbp,rax
    0x23cb180: jmp    23cb1f0
    0x23cb182: mov    rbp,rax
    0x23cb185: jmp    23cb1fd
    0x23cb187: mov    rbp,rax
    0x23cb18a: lea    rdi,[rsp+0xb8]
    0x23cb192: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb197: jmp    23cb19c
    0x23cb199: mov    rbp,rax
    0x23cb19c: lea    rdi,[rsp+0xd0]
    0x23cb1a4: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb1a9: jmp    23cb1ae
    0x23cb1ab: mov    rbp,rax
    0x23cb1ae: lea    rdi,[rsp+0x80]
    0x23cb1b6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb1bb: jmp    23cb1ca
    0x23cb1bd: mov    rbp,rax
    0x23cb1c0: test   r13,r13
    0x23cb1c3: jne    23cb20c
    0x23cb1c5: jmp    23cb214
    0x23cb1c7: mov    rbp,rax
    0x23cb1ca: lea    rdi,[rsp+0x40]
    0x23cb1cf: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb1d4: jmp    23cb1d9
    0x23cb1d6: mov    rbp,rax
    0x23cb1d9: lea    rdi,[rsp+0x20]
    0x23cb1de: call   1ec2d40 <std::__1::__vector_base<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::~__vector_base()@plt>
    0x23cb1e3: lea    rdi,[rsp+0xf8]
    0x23cb1eb: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb1f0: lea    rdi,[rsp+0x110]
    0x23cb1f8: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb1fd: lea    rdi,[rsp+0x68]
    0x23cb202: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb207: test   r13,r13
    0x23cb20a: je     23cb214
    0x23cb20c: mov    rdi,r13
    0x23cb20f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cb214: test   r14,r14
    0x23cb217: je     23cb221
    0x23cb219: mov    rdi,r14
    0x23cb21c: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cb221: mov    rdi,rbp
    0x23cb224: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23cab90";
}
// XP2 pending 0x23cb230
void GameEffects::DatabaseUtility::PopulateRequirementDefinitions(Database::IDatabaseConnection1 * pDB, GameEffects::RequirementSystem & requirementSystem) {
    /* XP2 assembly
    0x23cb230: push   rbp
    0x23cb231: push   r15
    0x23cb233: push   r14
    0x23cb235: push   r13
    0x23cb237: push   r12
    0x23cb239: push   rbx
    0x23cb23a: sub    rsp,0x148
    0x23cb241: mov    rbx,rsi
    0x23cb244: mov    rbp,rdi
    0x23cb247: mov    rax,QWORD PTR [rbp+0x0]
    0x23cb24b: lea    rsi,[rip+0xad6a8b]        # 2ea1cdd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc5ad>
    0x23cb252: mov    edx,0xffffffff
    0x23cb257: call   QWORD PTR [rax+0x18]
    0x23cb25a: mov    r15,rax
    0x23cb25d: mov    rax,QWORD PTR [rbp+0x0]
    0x23cb261: lea    rsi,[rip+0xad6b44]        # 2ea1dac <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc67c>
    0x23cb268: mov    edx,0xffffffff
    0x23cb26d: mov    rdi,rbp
    0x23cb270: call   QWORD PTR [rax+0x18]
    0x23cb273: mov    r14,rax
    0x23cb276: test   r15,r15
    0x23cb279: je     23cb2bb
    0x23cb27b: test   r14,r14
    0x23cb27e: je     23cb2bb
    0x23cb280: mov    QWORD PTR [rsp+0x90],rbx
    0x23cb288: xorps  xmm0,xmm0
    0x23cb28b: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x23cb290: mov    QWORD PTR [rsp+0x40],0x0
    0x23cb299: mov    DWORD PTR [rsp+0x2c],0x0
    0x23cb2a1: lea    r12,[rsp+0xa0]
    0x23cb2a9: lea    r13,[rsp+0xe0]
    0x23cb2b1: lea    rbx,[rsp+0x130]
    0x23cb2b9: jmp    23cb2fa
    0x23cb2bb: call   1f1f6a0 <GameEffects::Logging::ErrorLoadingRequirementDefinitions()@plt>
    0x23cb2c0: test   r14,r14
    0x23cb2c3: je     23cb2cd
    0x23cb2c5: mov    rdi,r14
    0x23cb2c8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cb2cd: test   r15,r15
    0x23cb2d0: je     23cb2da
    0x23cb2d2: mov    rdi,r15
    0x23cb2d5: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cb2da: add    rsp,0x148
    0x23cb2e1: pop    rbx
    0x23cb2e2: pop    r12
    0x23cb2e4: pop    r13
    0x23cb2e6: pop    r14
    0x23cb2e8: pop    r15
    0x23cb2ea: pop    rbp
    0x23cb2eb: ret
    0x23cb2ec: nop    DWORD PTR [rax+0x0]
    0x23cb2f0: lea    rdi,[rsp+0x10]
    0x23cb2f5: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb2fa: mov    rax,QWORD PTR [r15]
    0x23cb2fd: mov    rdi,r15
    0x23cb300: call   QWORD PTR [rax+0x20]
    0x23cb303: test   al,al
    0x23cb305: je     23cb68c
    0x23cb30b: mov    rax,QWORD PTR [r15]
    0x23cb30e: xor    esi,esi
    0x23cb310: mov    rdi,r15
    0x23cb313: call   QWORD PTR [rax+0xe8]
    0x23cb319: lea    rdi,[rsp+0x10]
    0x23cb31e: mov    rsi,rax
    0x23cb321: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cb326: mov    rax,QWORD PTR [r15]
    0x23cb329: mov    esi,0x1
    0x23cb32e: mov    rdi,r15
    0x23cb331: call   QWORD PTR [rax+0xf8]
    0x23cb337: mov    DWORD PTR [rsp+0x7c],eax
    0x23cb33b: mov    rax,QWORD PTR [r15]
    0x23cb33e: mov    esi,0x2
    0x23cb343: mov    rdi,r15
    0x23cb346: call   QWORD PTR [rax+0xf0]
    0x23cb34c: mov    BYTE PTR [rsp+0xf],al
    0x23cb350: mov    rax,QWORD PTR [r15]
    0x23cb353: mov    esi,0x3
    0x23cb358: mov    rdi,r15
    0x23cb35b: call   QWORD PTR [rax+0xf0]
    0x23cb361: mov    BYTE PTR [rsp+0xe],al
    0x23cb365: mov    rax,QWORD PTR [r15]
    0x23cb368: mov    esi,0x4
    0x23cb36d: mov    rdi,r15
    0x23cb370: call   QWORD PTR [rax+0xf0]
    0x23cb376: mov    BYTE PTR [rsp+0xd],al
    0x23cb37a: mov    rax,QWORD PTR [r15]
    0x23cb37d: mov    esi,0x5
    0x23cb382: mov    rdi,r15
    0x23cb385: call   QWORD PTR [rax+0xf0]
    0x23cb38b: mov    BYTE PTR [rsp+0xc],al
    0x23cb38f: mov    rax,QWORD PTR [r15]
    0x23cb392: mov    esi,0x6
    0x23cb397: mov    rdi,r15
    0x23cb39a: call   QWORD PTR [rax+0xf8]
    0x23cb3a0: mov    DWORD PTR [rsp+0x78],eax
    0x23cb3a4: mov    rax,QWORD PTR [r15]
    0x23cb3a7: mov    esi,0x7
    0x23cb3ac: mov    rdi,r15
    0x23cb3af: call   QWORD PTR [rax+0xf8]
    0x23cb3b5: mov    DWORD PTR [rsp+0x74],eax
    0x23cb3b9: mov    rax,QWORD PTR [r15]
    0x23cb3bc: mov    esi,0x8
    0x23cb3c1: mov    rdi,r15
    0x23cb3c4: call   QWORD PTR [rax+0xf8]
    0x23cb3ca: mov    DWORD PTR [rsp+0x70],eax
    0x23cb3ce: mov    al,BYTE PTR [rsp+0x10]
    0x23cb3d2: test   al,0x1
    0x23cb3d4: je     23cb3e0
    0x23cb3d6: mov    rax,QWORD PTR [rsp+0x18]
    0x23cb3db: jmp    23cb3e5
    0x23cb3dd: nop    DWORD PTR [rax]
    0x23cb3e0: shr    al,1
    0x23cb3e2: movzx  eax,al
    0x23cb3e5: xorps  xmm0,xmm0
    0x23cb3e8: test   rax,rax
    0x23cb3eb: je     23cb2f0
    0x23cb3f1: movaps XMMWORD PTR [rsp+0x50],xmm0
    0x23cb3f6: mov    QWORD PTR [rsp+0x60],0x0
    0x23cb3ff: lea    rdi,[rsp+0x60]
    0x23cb404: call   1fb81b0 <GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::Allocator()@plt>
    0x23cb409: mov    rax,QWORD PTR [r14]
    0x23cb40c: mov    rax,QWORD PTR [rax+0x90]
    0x23cb413: test   BYTE PTR [rsp+0x10],0x1
    0x23cb418: lea    rdx,[rsp+0x11]
    0x23cb41d: je     23cb424
    0x23cb41f: mov    rdx,QWORD PTR [rsp+0x20]
    0x23cb424: mov    esi,0x1
    0x23cb429: mov    ecx,0xffffffff
    0x23cb42e: mov    rdi,r14
    0x23cb431: call   rax
    0x23cb433: mov    QWORD PTR [rsp+0x98],r14
    0x23cb43b: jmp    23cb476
    0x23cb43d: nop    DWORD PTR [rax]
    0x23cb440: mov    rdi,rbx
    0x23cb443: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb448: mov    rdi,rbp
    0x23cb44b: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb450: mov    rdi,r13
    0x23cb453: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb458: mov    rdi,r14
    0x23cb45b: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb460: mov    rdi,r12
    0x23cb463: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb468: mov    rbx,rbp
    0x23cb46b: mov    r13,r14
    0x23cb46e: mov    r14,QWORD PTR [rsp+0x98]
    0x23cb476: mov    rax,QWORD PTR [r14]
    0x23cb479: mov    rdi,r14
    0x23cb47c: call   QWORD PTR [rax+0x20]
    0x23cb47f: test   al,al
    0x23cb481: je     23cb59f
    0x23cb487: mov    rax,QWORD PTR [r14]
    0x23cb48a: xor    esi,esi
    0x23cb48c: mov    rdi,r14
    0x23cb48f: call   QWORD PTR [rax+0xe8]
    0x23cb495: lea    rbp,[rsp+0x118]
    0x23cb49d: mov    rdi,r12
    0x23cb4a0: mov    rsi,rax
    0x23cb4a3: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cb4a8: mov    rax,QWORD PTR [r14]
    0x23cb4ab: mov    esi,0x1
    0x23cb4b0: mov    rdi,r14
    0x23cb4b3: call   QWORD PTR [rax+0xe8]
    0x23cb4b9: mov    rdi,r13
    0x23cb4bc: mov    rsi,rax
    0x23cb4bf: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cb4c4: mov    rax,QWORD PTR [r14]
    0x23cb4c7: mov    esi,0x2
    0x23cb4cc: mov    rdi,r14
    0x23cb4cf: call   QWORD PTR [rax+0xe8]
    0x23cb4d5: mov    rdi,rbp
    0x23cb4d8: mov    rsi,rax
    0x23cb4db: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cb4e0: mov    rax,QWORD PTR [r14]
    0x23cb4e3: mov    esi,0x3
    0x23cb4e8: mov    rdi,r14
    0x23cb4eb: call   QWORD PTR [rax+0xe8]
    0x23cb4f1: mov    rdi,rbx
    0x23cb4f4: mov    rsi,rax
    0x23cb4f7: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cb4fc: mov    rax,QWORD PTR [r14]
    0x23cb4ff: mov    esi,0x4
    0x23cb504: mov    rdi,r14
    0x23cb507: call   QWORD PTR [rax+0xe8]
    0x23cb50d: lea    rdi,[rsp+0x100]
    0x23cb515: mov    rsi,rax
    0x23cb518: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cb51d: mov    rsi,QWORD PTR [rsp+0x58]
    0x23cb522: cmp    rsi,QWORD PTR [rsp+0x60]
    0x23cb527: jae    23cb570
    0x23cb529: sub    rsp,0x8
    0x23cb52d: lea    rdi,[rsp+0x68]
    0x23cb532: mov    rdx,r12
    0x23cb535: mov    rcx,r13
    0x23cb538: mov    r8,rbp
    0x23cb53b: mov    r9,rbx
    0x23cb53e: mov    r14,r13
    0x23cb541: mov    r13,rbp
    0x23cb544: mov    rbp,rbx
    0x23cb547: lea    rbx,[rsp+0x108]
    0x23cb54f: push   rbx
    0x23cb550: call   1f0c5f0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >(GameEffects::ArgumentDefinition*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&)@plt>
    0x23cb555: add    rsp,0x10
    0x23cb559: add    QWORD PTR [rsp+0x58],0x78
    0x23cb55f: jmp    23cb440
    0x23cb564: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23cb570: lea    rdi,[rsp+0x50]
    0x23cb575: mov    rsi,r12
    0x23cb578: mov    rdx,r13
    0x23cb57b: mov    rcx,rbp
    0x23cb57e: mov    r8,rbx
    0x23cb581: mov    r14,r13
    0x23cb584: mov    r13,rbp
    0x23cb587: mov    rbp,rbx
    0x23cb58a: lea    rbx,[rsp+0x100]
    0x23cb592: mov    r9,rbx
    0x23cb595: call   1e688c0 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&)@plt>
    0x23cb59a: jmp    23cb440
    0x23cb59f: mov    rax,QWORD PTR [r14]
    0x23cb5a2: mov    rdi,r14
    0x23cb5a5: call   QWORD PTR [rax+0x38]
    0x23cb5a8: lea    rbp,[rsp+0x118]
    0x23cb5b0: mov    rdi,rbp
    0x23cb5b3: call   1eba920 <GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition>::Allocator()@plt>
    0x23cb5b8: mov    rdi,r13
    0x23cb5bb: mov    rsi,rbp
    0x23cb5be: lea    rdx,[rsp+0x10]
    0x23cb5c3: lea    rcx,[rsp+0x7c]
    0x23cb5c8: lea    r8,[rsp+0x78]
    0x23cb5cd: lea    r9,[rsp+0x74]
    0x23cb5d2: lea    rax,[rsp+0x50]
    0x23cb5d7: push   rax
    0x23cb5d8: lea    rax,[rsp+0x14]
    0x23cb5dd: push   rax
    0x23cb5de: lea    rax,[rsp+0x1d]
    0x23cb5e3: push   rax
    0x23cb5e4: lea    rax,[rsp+0x26]
    0x23cb5e9: push   rax
    0x23cb5ea: lea    rax,[rsp+0x2f]
    0x23cb5ef: push   rax
    0x23cb5f0: lea    rax,[rsp+0x98]
    0x23cb5f8: push   rax
    0x23cb5f9: call   1f52fe0 <std::__1::shared_ptr<GameEffects::SimpleRequirementDefinition> std::__1::shared_ptr<GameEffects::SimpleRequirementDefinition>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, unsigned int&, int&, int&, int&, bool&, bool&, bool&, bool&, std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > >(GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> const&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, unsigned int&, int&, int&, int&, bool&, bool&, bool&, bool&, std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >&&)@plt>
    0x23cb5fe: add    rsp,0x30
    0x23cb602: movaps xmm0,XMMWORD PTR [rsp+0xe0]
    0x23cb60a: movups XMMWORD PTR [rsp+0xa0],xmm0
    0x23cb612: xorps  xmm0,xmm0
    0x23cb615: movaps XMMWORD PTR [rsp+0xe0],xmm0
    0x23cb61d: mov    rdi,r13
    0x23cb620: call   1e97f10 <std::__1::shared_ptr<GameEffects::SimpleRequirementDefinition>::~shared_ptr()@plt>
    0x23cb625: mov    rax,QWORD PTR [rsp+0x38]
    0x23cb62a: cmp    rax,QWORD PTR [rsp+0x40]
    0x23cb62f: jae    23cb65b
    0x23cb631: mov    rcx,QWORD PTR [rsp+0xa0]
    0x23cb639: mov    QWORD PTR [rax],rcx
    0x23cb63c: mov    rcx,QWORD PTR [rsp+0xa8]
    0x23cb644: mov    QWORD PTR [rax+0x8],rcx
    0x23cb648: xorps  xmm0,xmm0
    0x23cb64b: movaps XMMWORD PTR [rsp+0xa0],xmm0
    0x23cb653: add    QWORD PTR [rsp+0x38],0x10
    0x23cb659: jmp    23cb668
    0x23cb65b: lea    rdi,[rsp+0x30]
    0x23cb660: mov    rsi,r12
    0x23cb663: call   1ed6f60 <void std::__1::vector<std::__1::shared_ptr<GameEffects::IRequirementDefinition>, std::__1::allocator<std::__1::shared_ptr<GameEffects::IRequirementDefinition> > >::__push_back_slow_path<std::__1::shared_ptr<GameEffects::IRequirementDefinition> >(std::__1::shared_ptr<GameEffects::IRequirementDefinition>&&)@plt>
    0x23cb668: add    DWORD PTR [rsp+0x2c],0x1
    0x23cb66d: mov    rdi,r12
    0x23cb670: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x23cb675: mov    rdi,rbp
    0x23cb678: call   1f83640 <GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition>::~Allocator()@plt>
    0x23cb67d: lea    rdi,[rsp+0x50]
    0x23cb682: call   1ec2d40 <std::__1::__vector_base<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::~__vector_base()@plt>
    0x23cb687: jmp    23cb2f0
    0x23cb68c: xorps  xmm0,xmm0
    0x23cb68f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x23cb694: mov    QWORD PTR [rsp+0x20],0x0
    0x23cb69d: mov    rcx,QWORD PTR [rsp+0x30]
    0x23cb6a2: cmp    rcx,QWORD PTR [rsp+0x38]
    0x23cb6a7: je     23cb8e3
    0x23cb6ad: mov    QWORD PTR [rsp+0x88],rcx
    0x23cb6b5: mov    r12,QWORD PTR [rsp+0x10]
    0x23cb6ba: mov    r13,QWORD PTR [rsp+0x18]
    0x23cb6bf: cmp    r13,r12
    0x23cb6c2: je     23cb6e2
    0x23cb6c4: mov    rbp,r12
    0x23cb6c7: sub    rbp,r13
    0x23cb6ca: add    r13,0xffffffffffffffe8
    0x23cb6ce: xchg   ax,ax
    0x23cb6d0: mov    rdi,r13
    0x23cb6d3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb6d8: add    r13,0xffffffffffffffe8
    0x23cb6dc: add    rbp,0x18
    0x23cb6e0: jne    23cb6d0
    0x23cb6e2: mov    QWORD PTR [rsp+0x18],r12
    0x23cb6e7: mov    r13,QWORD PTR [rsp+0x88]
    0x23cb6ef: mov    rax,QWORD PTR [r13+0x0]
    0x23cb6f3: mov    QWORD PTR [rsp+0xd0],rax
    0x23cb6fb: mov    rax,QWORD PTR [r13+0x8]
    0x23cb6ff: mov    QWORD PTR [rsp+0xd8],rax
    0x23cb707: test   rax,rax
    0x23cb70a: je     23cb715
    0x23cb70c: lock add QWORD PTR [rax+0x8],0x1
    0x23cb715: mov    rbp,QWORD PTR [rsp+0x90]
    0x23cb71d: mov    rdi,rbp
    0x23cb720: lea    r12,[rsp+0xd0]
    0x23cb728: mov    rsi,r12
    0x23cb72b: call   1e40070 <GameEffects::RequirementSystem::AddRequirementDefinition(std::__1::shared_ptr<GameEffects::IRequirementDefinition>)@plt>
    0x23cb730: mov    rdi,r12
    0x23cb733: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x23cb738: lea    rax,[r13+0x10]
    0x23cb73c: mov    QWORD PTR [rsp+0x80],rax
    0x23cb744: cmp    QWORD PTR [rsp+0x38],rax
    0x23cb749: je     23cb8cd
    0x23cb74f: mov    rax,QWORD PTR [rsp+0x80]
    0x23cb757: mov    r12,rax
    0x23cb75a: mov    rbx,rax
    0x23cb75d: mov    rdi,QWORD PTR [r13+0x0]
    0x23cb761: mov    rax,QWORD PTR [rdi]
    0x23cb764: mov    rsi,QWORD PTR [r12]
    0x23cb768: call   QWORD PTR [rax+0x68]
    0x23cb76b: test   al,al
    0x23cb76d: je     23cb7e3
    0x23cb76f: mov    rax,QWORD PTR [rbx]
    0x23cb772: mov    QWORD PTR [rsp+0xc0],rax
    0x23cb77a: mov    rax,QWORD PTR [r12+0x8]
    0x23cb77f: mov    QWORD PTR [rsp+0xc8],rax
    0x23cb787: test   rax,rax
    0x23cb78a: je     23cb795
    0x23cb78c: lock add QWORD PTR [rax+0x8],0x1
    0x23cb795: mov    rdi,rbp
    0x23cb798: lea    rbp,[rsp+0xc0]
    0x23cb7a0: mov    rsi,rbp
    0x23cb7a3: call   1e40070 <GameEffects::RequirementSystem::AddRequirementDefinition(std::__1::shared_ptr<GameEffects::IRequirementDefinition>)@plt>
    0x23cb7a8: mov    rdi,rbp
    0x23cb7ab: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x23cb7b0: mov    rdi,QWORD PTR [r13+0x0]
    0x23cb7b4: mov    rsi,QWORD PTR [r12]
    0x23cb7b8: call   1f30680 <GameEffects::Logging::DuplicateRequirementDefinition(GameEffects::IRequirementDefinition*, GameEffects::IRequirementDefinition*)@plt>
    0x23cb7bd: mov    rdi,QWORD PTR [r12]
    0x23cb7c1: mov    rax,QWORD PTR [rdi]
    0x23cb7c4: call   QWORD PTR [rax+0x10]
    0x23cb7c7: mov    rdi,QWORD PTR [rsp+0x18]
    0x23cb7cc: cmp    rdi,QWORD PTR [rsp+0x20]
    0x23cb7d1: jae    23cb7fa
    0x23cb7d3: mov    rsi,rax
    0x23cb7d6: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x23cb7db: add    QWORD PTR [rsp+0x18],0x18
    0x23cb7e1: jmp    23cb807
    0x23cb7e3: add    r12,0x10
    0x23cb7e7: mov    rbx,r12
    0x23cb7ea: cmp    QWORD PTR [rsp+0x38],rbx
    0x23cb7ef: jne    23cb75d
    0x23cb7f5: jmp    23cb8cd
    0x23cb7fa: lea    rdi,[rsp+0x10]
    0x23cb7ff: mov    rsi,rax
    0x23cb802: call   1f7cc80 <void std::__1::vector<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::allocator<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >::__emplace_back_slow_path<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&>(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x23cb807: mov    QWORD PTR [rsp+0xb8],rbx
    0x23cb80f: lea    rax,[r12+0x10]
    0x23cb814: mov    rbp,QWORD PTR [rsp+0x38]
    0x23cb819: cmp    rax,rbp
    0x23cb81c: lea    rbx,[rsp+0x50]
    0x23cb821: je     23cb871
    0x23cb823: add    rbp,0xfffffffffffffff0
    0x23cb827: nop    WORD PTR [rax+rax*1+0x0]
    0x23cb830: mov    rax,QWORD PTR [r12]
    0x23cb834: mov    rcx,QWORD PTR [r12+0x10]
    0x23cb839: mov    rdx,QWORD PTR [r12+0x18]
    0x23cb83e: xorps  xmm0,xmm0
    0x23cb841: movups XMMWORD PTR [r12+0x10],xmm0
    0x23cb847: mov    QWORD PTR [rsp+0x50],rax
    0x23cb84c: mov    QWORD PTR [r12],rcx
    0x23cb850: mov    rax,QWORD PTR [r12+0x8]
    0x23cb855: mov    QWORD PTR [rsp+0x58],rax
    0x23cb85a: mov    QWORD PTR [r12+0x8],rdx
    0x23cb85f: lea    r12,[r12+0x10]
    0x23cb864: mov    rdi,rbx
    0x23cb867: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x23cb86c: cmp    rbp,r12
    0x23cb86f: jne    23cb830
    0x23cb871: mov    rbp,QWORD PTR [rsp+0x38]
    0x23cb876: cmp    rbp,r12
    0x23cb879: je     23cb8a2
    0x23cb87b: mov    r13,r12
    0x23cb87e: sub    r13,rbp
    0x23cb881: add    rbp,0xfffffffffffffff0
    0x23cb885: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23cb890: mov    rdi,rbp
    0x23cb893: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x23cb898: add    rbp,0xfffffffffffffff0
    0x23cb89c: add    r13,0x10
    0x23cb8a0: jne    23cb890
    0x23cb8a2: mov    QWORD PTR [rsp+0x38],r12
    0x23cb8a7: mov    rbx,QWORD PTR [rsp+0xb8]
    0x23cb8af: mov    r12,rbx
    0x23cb8b2: mov    rbp,QWORD PTR [rsp+0x90]
    0x23cb8ba: mov    r13,QWORD PTR [rsp+0x88]
    0x23cb8c2: cmp    QWORD PTR [rsp+0x38],rbx
    0x23cb8c7: jne    23cb75d
    0x23cb8cd: mov    rax,QWORD PTR [rsp+0x80]
    0x23cb8d5: mov    rcx,rax
    0x23cb8d8: cmp    rax,QWORD PTR [rsp+0x38]
    0x23cb8dd: jne    23cb6ad
    0x23cb8e3: mov    edi,DWORD PTR [rsp+0x2c]
    0x23cb8e7: call   1e03880 <GameEffects::Logging::LoadedRequirementDefinitions(unsigned int)@plt>
    0x23cb8ec: mov    rax,QWORD PTR [r15]
    0x23cb8ef: mov    rdi,r15
    0x23cb8f2: call   QWORD PTR [rax+0x38]
    0x23cb8f5: lea    rdi,[rsp+0x10]
    0x23cb8fa: call   1e97120 <std::__1::__vector_base<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::allocator<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >::~__vector_base()@plt>
    0x23cb8ff: lea    rdi,[rsp+0x30]
    0x23cb904: call   1f451d0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IRequirementDefinition>, std::__1::allocator<std::__1::shared_ptr<GameEffects::IRequirementDefinition> > >::~__vector_base()@plt>
    0x23cb909: test   r14,r14
    0x23cb90c: jne    23cb2c5
    0x23cb912: jmp    23cb2cd
    0x23cb917: jmp    23cb986
    0x23cb919: mov    rbp,rax
    0x23cb91c: test   r14,r14
    0x23cb91f: jne    23cba44
    0x23cb925: jmp    23cba4c
    0x23cb92a: mov    rbp,rax
    0x23cb92d: test   r15,r15
    0x23cb930: jne    23cba51
    0x23cb936: jmp    23cba59
    0x23cb93b: mov    rbp,rax
    0x23cb93e: lea    rdi,[rsp+0xa0]
    0x23cb946: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x23cb94b: jmp    23cb950
    0x23cb94d: mov    rbp,rax
    0x23cb950: lea    rdi,[rsp+0x118]
    0x23cb958: call   1f83640 <GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition>::~Allocator()@plt>
    0x23cb95d: jmp    23cba21
    0x23cb962: mov    rbp,rax
    0x23cb965: lea    rdi,[rsp+0xd0]
    0x23cb96d: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x23cb972: jmp    23cb989
    0x23cb974: mov    rbp,rax
    0x23cb977: lea    rdi,[rsp+0xc0]
    0x23cb97f: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x23cb984: jmp    23cb989
    0x23cb986: mov    rbp,rax
    0x23cb989: lea    rdi,[rsp+0x10]
    0x23cb98e: call   1e97120 <std::__1::__vector_base<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::allocator<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >::~__vector_base()@plt>
    0x23cb993: jmp    23cba35
    0x23cb998: jmp    23cba1e
    0x23cb99d: jmp    23cb9c5
    0x23cb99f: jmp    23cb9c5
    0x23cb9a1: jmp    23cb9c5
    0x23cb9a3: jmp    23cb9c5
    0x23cb9a5: jmp    23cb9c5
    0x23cb9a7: jmp    23cb9c5
    0x23cb9a9: mov    rbp,rax
    0x23cb9ac: lea    rdi,[rsp+0x100]
    0x23cb9b4: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb9b9: mov    r14,QWORD PTR [rsp+0x98]
    0x23cb9c1: jmp    23cb9d4
    0x23cb9c3: jmp    23cb9c5
    0x23cb9c5: mov    rbp,rax
    0x23cb9c8: jmp    23cba2b
    0x23cb9ca: mov    rbp,rax
    0x23cb9cd: jmp    23cba35
    0x23cb9cf: jmp    23cba1e
    0x23cb9d1: mov    rbp,rax
    0x23cb9d4: lea    rdi,[rsp+0x130]
    0x23cb9dc: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb9e1: jmp    23cb9eb
    0x23cb9e3: mov    rbp,rax
    0x23cb9e6: jmp    23cba35
    0x23cb9e8: mov    rbp,rax
    0x23cb9eb: lea    rdi,[rsp+0x118]
    0x23cb9f3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb9f8: jmp    23cb9fd
    0x23cb9fa: mov    rbp,rax
    0x23cb9fd: lea    rdi,[rsp+0xe0]
    0x23cba05: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cba0a: jmp    23cba0f
    0x23cba0c: mov    rbp,rax
    0x23cba0f: lea    rdi,[rsp+0xa0]
    0x23cba17: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cba1c: jmp    23cba21
    0x23cba1e: mov    rbp,rax
    0x23cba21: lea    rdi,[rsp+0x50]
    0x23cba26: call   1ec2d40 <std::__1::__vector_base<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::~__vector_base()@plt>
    0x23cba2b: lea    rdi,[rsp+0x10]
    0x23cba30: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cba35: lea    rdi,[rsp+0x30]
    0x23cba3a: call   1f451d0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IRequirementDefinition>, std::__1::allocator<std::__1::shared_ptr<GameEffects::IRequirementDefinition> > >::~__vector_base()@plt>
    0x23cba3f: test   r14,r14
    0x23cba42: je     23cba4c
    0x23cba44: mov    rdi,r14
    0x23cba47: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cba4c: test   r15,r15
    0x23cba4f: je     23cba59
    0x23cba51: mov    rdi,r15
    0x23cba54: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cba59: mov    rdi,rbp
    0x23cba5c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23cb230";
}
// XP2 pending 0x23cba70
void GameEffects::DatabaseUtility::PopulateRequirementSetDefinitions(Database::IDatabaseConnection1 * pDB, GameEffects::RequirementSystem & requirementSystem) {
    /* XP2 assembly
    0x23cba70: push   rbp
    0x23cba71: push   r15
    0x23cba73: push   r14
    0x23cba75: push   r13
    0x23cba77: push   r12
    0x23cba79: push   rbx
    0x23cba7a: sub    rsp,0x88
    0x23cba81: mov    r15,rsi
    0x23cba84: mov    rbx,rdi
    0x23cba87: mov    rax,QWORD PTR [rbx]
    0x23cba8a: lea    rsi,[rip+0xad637a]        # 2ea1e0b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc6db>
    0x23cba91: mov    edx,0xffffffff
    0x23cba96: call   QWORD PTR [rax+0x18]
    0x23cba99: mov    r14,rax
    0x23cba9c: mov    rax,QWORD PTR [rbx]
    0x23cba9f: lea    rsi,[rip+0xad6406]        # 2ea1eac <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc77c>
    0x23cbaa6: mov    edx,0xffffffff
    0x23cbaab: mov    rdi,rbx
    0x23cbaae: call   QWORD PTR [rax+0x18]
    0x23cbab1: mov    rbx,rax
    0x23cbab4: test   r14,r14
    0x23cbab7: je     23cbad7
    0x23cbab9: test   rbx,rbx
    0x23cbabc: je     23cbad7
    0x23cbabe: lea    rbp,[rsp+0x20]
    0x23cbac3: mov    DWORD PTR [rsp+0x8],0x0
    0x23cbacb: lea    r13,[rsp+0x48]
    0x23cbad0: lea    r12,[rsp+0x30]
    0x23cbad5: jmp    23cbb18
    0x23cbad7: call   1ef1150 <GameEffects::Logging::ErrorLoadingRequirementSetDefinitions()@plt>
    0x23cbadc: test   rbx,rbx
    0x23cbadf: je     23cbae9
    0x23cbae1: mov    rdi,rbx
    0x23cbae4: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cbae9: test   r14,r14
    0x23cbaec: je     23cbaf6
    0x23cbaee: mov    rdi,r14
    0x23cbaf1: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cbaf6: add    rsp,0x88
    0x23cbafd: pop    rbx
    0x23cbafe: pop    r12
    0x23cbb00: pop    r13
    0x23cbb02: pop    r14
    0x23cbb04: pop    r15
    0x23cbb06: pop    rbp
    0x23cbb07: ret
    0x23cbb08: nop    DWORD PTR [rax+rax*1+0x0]
    0x23cbb10: mov    rdi,r13
    0x23cbb13: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cbb18: mov    rax,QWORD PTR [r14]
    0x23cbb1b: mov    rdi,r14
    0x23cbb1e: call   QWORD PTR [rax+0x20]
    0x23cbb21: test   al,al
    0x23cbb23: je     23cbd02
    0x23cbb29: mov    rax,QWORD PTR [r14]
    0x23cbb2c: xor    esi,esi
    0x23cbb2e: mov    rdi,r14
    0x23cbb31: call   QWORD PTR [rax+0xe8]
    0x23cbb37: mov    rdi,r13
    0x23cbb3a: mov    rsi,rax
    0x23cbb3d: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cbb42: mov    rax,QWORD PTR [r14]
    0x23cbb45: mov    esi,0x1
    0x23cbb4a: mov    rdi,r14
    0x23cbb4d: call   QWORD PTR [rax+0xf8]
    0x23cbb53: mov    DWORD PTR [rsp+0xc],eax
    0x23cbb57: mov    al,BYTE PTR [rsp+0x48]
    0x23cbb5b: test   al,0x1
    0x23cbb5d: je     23cbb70
    0x23cbb5f: mov    rax,QWORD PTR [rsp+0x50]
    0x23cbb64: test   rax,rax
    0x23cbb67: jne    23cbb7a
    0x23cbb69: jmp    23cbb10
    0x23cbb6b: nop    DWORD PTR [rax+rax*1+0x0]
    0x23cbb70: shr    al,1
    0x23cbb72: movzx  eax,al
    0x23cbb75: test   rax,rax
    0x23cbb78: je     23cbb10
    0x23cbb7a: xorps  xmm0,xmm0
    0x23cbb7d: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x23cbb82: mov    QWORD PTR [rsp+0x20],0x0
    0x23cbb8b: mov    rdi,rbp
    0x23cbb8e: call   1ea4a40 <GameEffects::Memory::Allocator<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >::Allocator()@plt>
    0x23cbb93: mov    rax,QWORD PTR [rbx]
    0x23cbb96: mov    rax,QWORD PTR [rax+0x90]
    0x23cbb9d: test   BYTE PTR [rsp+0x48],0x1
    0x23cbba2: lea    rdx,[rsp+0x49]
    0x23cbba7: je     23cbbae
    0x23cbba9: mov    rdx,QWORD PTR [rsp+0x58]
    0x23cbbae: mov    esi,0x1
    0x23cbbb3: mov    ecx,0xffffffff
    0x23cbbb8: mov    rdi,rbx
    0x23cbbbb: call   rax
    0x23cbbbd: jmp    23cbbc8
    0x23cbbbf: nop
    0x23cbbc0: mov    rdi,r12
    0x23cbbc3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cbbc8: mov    rax,QWORD PTR [rbx]
    0x23cbbcb: mov    rdi,rbx
    0x23cbbce: call   QWORD PTR [rax+0x20]
    0x23cbbd1: test   al,al
    0x23cbbd3: je     23cbc52
    0x23cbbd5: mov    rax,QWORD PTR [rbx]
    0x23cbbd8: xor    esi,esi
    0x23cbbda: mov    rdi,rbx
    0x23cbbdd: call   QWORD PTR [rax+0xe8]
    0x23cbbe3: mov    rdi,r12
    0x23cbbe6: mov    rsi,rax
    0x23cbbe9: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cbbee: movzx  eax,BYTE PTR [rsp+0x30]
    0x23cbbf3: test   al,0x1
    0x23cbbf5: je     23cbc10
    0x23cbbf7: mov    rax,QWORD PTR [rsp+0x38]
    0x23cbbfc: test   rax,rax
    0x23cbbff: jne    23cbc1a
    0x23cbc01: jmp    23cbbc0
    0x23cbc03: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23cbc10: shr    al,1
    0x23cbc12: movzx  eax,al
    0x23cbc15: test   rax,rax
    0x23cbc18: je     23cbbc0
    0x23cbc1a: mov    rsi,QWORD PTR [rsp+0x18]
    0x23cbc1f: cmp    rsi,QWORD PTR [rsp+0x20]
    0x23cbc24: jae    23cbc40
    0x23cbc26: mov    rdi,rbp
    0x23cbc29: mov    rdx,r12
    0x23cbc2c: call   1ec91b0 <void GameEffects::Memory::Allocator<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >::construct<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&)@plt>
    0x23cbc31: add    QWORD PTR [rsp+0x18],0x18
    0x23cbc37: jmp    23cbbc0
    0x23cbc39: nop    DWORD PTR [rax+0x0]
    0x23cbc40: lea    rdi,[rsp+0x10]
    0x23cbc45: mov    rsi,r12
    0x23cbc48: call   1e8cf20 <void std::__1::vector<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, GameEffects::Memory::Allocator<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >::__emplace_back_slow_path<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&)@plt>
    0x23cbc4d: jmp    23cbbc0
    0x23cbc52: mov    rax,QWORD PTR [rbx]
    0x23cbc55: mov    rdi,rbx
    0x23cbc58: call   QWORD PTR [rax+0x38]
    0x23cbc5b: mov    QWORD PTR [rsp+0x28],r15
    0x23cbc60: mov    rbp,r13
    0x23cbc63: mov    r13,rsp
    0x23cbc66: mov    rdi,r13
    0x23cbc69: call   1eba920 <GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition>::Allocator()@plt>
    0x23cbc6e: lea    r15,[rsp+0x60]
    0x23cbc73: mov    rdi,r15
    0x23cbc76: mov    rsi,r13
    0x23cbc79: mov    r13,rbp
    0x23cbc7c: mov    rdx,r13
    0x23cbc7f: lea    rcx,[rsp+0xc]
    0x23cbc84: lea    r8,[rsp+0x10]
    0x23cbc89: call   1f3ecf0 <std::__1::shared_ptr<GameEffects::SimpleRequirementSetDefinition> std::__1::shared_ptr<GameEffects::SimpleRequirementSetDefinition>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, unsigned int&, std::__1::vector<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, GameEffects::Memory::Allocator<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > > >(GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> const&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, unsigned int&, std::__1::vector<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, GameEffects::Memory::Allocator<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >&&)@plt>
    0x23cbc8e: movaps xmm0,XMMWORD PTR [rsp+0x60]
    0x23cbc93: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x23cbc98: xorps  xmm0,xmm0
    0x23cbc9b: movaps XMMWORD PTR [rsp+0x60],xmm0
    0x23cbca0: mov    rdi,r15
    0x23cbca3: call   1ea2c80 <std::__1::shared_ptr<GameEffects::SimpleRequirementSetDefinition>::~shared_ptr()@plt>
    0x23cbca8: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x23cbcad: movups XMMWORD PTR [rsp+0x78],xmm0
    0x23cbcb2: xorps  xmm0,xmm0
    0x23cbcb5: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x23cbcba: mov    rdi,QWORD PTR [rsp+0x28]
    0x23cbcbf: lea    rbp,[rsp+0x78]
    0x23cbcc4: mov    rsi,rbp
    0x23cbcc7: call   1edea80 <GameEffects::RequirementSystem::AddRequirementSetDefinition(std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>)@plt>
    0x23cbccc: mov    rdi,rbp
    0x23cbccf: call   1e1e6b0 <std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>::~shared_ptr()@plt>
    0x23cbcd4: add    DWORD PTR [rsp+0x8],0x1
    0x23cbcd9: mov    rdi,r12
    0x23cbcdc: call   1e1e6b0 <std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>::~shared_ptr()@plt>
    0x23cbce1: mov    rdi,rsp
    0x23cbce4: call   1f83640 <GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition>::~Allocator()@plt>
    0x23cbce9: lea    rdi,[rsp+0x10]
    0x23cbcee: call   1f6aa00 <std::__1::__vector_base<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, GameEffects::Memory::Allocator<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >::~__vector_base()@plt>
    0x23cbcf3: lea    rbp,[rsp+0x20]
    0x23cbcf8: mov    r15,QWORD PTR [rsp+0x28]
    0x23cbcfd: jmp    23cbb10
    0x23cbd02: mov    edi,DWORD PTR [rsp+0x8]
    0x23cbd06: call   1e3beb0 <GameEffects::Logging::LoadedRequirementSetDefinitions(unsigned int)@plt>
    0x23cbd0b: mov    rax,QWORD PTR [r14]
    0x23cbd0e: mov    rdi,r14
    0x23cbd11: call   QWORD PTR [rax+0x38]
    0x23cbd14: jmp    23cbadc
    0x23cbd19: jmp    23cbd77
    0x23cbd1b: jmp    23cbd77
    0x23cbd1d: mov    rbp,rax
    0x23cbd20: test   r14,r14
    0x23cbd23: je     23cbdb0
    0x23cbd29: mov    rdi,r14
    0x23cbd2c: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cbd31: mov    rdi,rbp
    0x23cbd34: call   1f76d40 <_Unwind_Resume@plt>
    0x23cbd39: mov    rbp,rax
    0x23cbd3c: lea    rdi,[rsp+0x78]
    0x23cbd41: call   1e1e6b0 <std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>::~shared_ptr()@plt>
    0x23cbd46: lea    rdi,[rsp+0x30]
    0x23cbd4b: call   1e1e6b0 <std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>::~shared_ptr()@plt>
    0x23cbd50: jmp    23cbd55
    0x23cbd52: mov    rbp,rax
    0x23cbd55: mov    rdi,rsp
    0x23cbd58: call   1f83640 <GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition>::~Allocator()@plt>
    0x23cbd5d: jmp    23cbd86
    0x23cbd5f: jmp    23cbd83
    0x23cbd61: mov    rbp,rax
    0x23cbd64: jmp    23cbd90
    0x23cbd66: jmp    23cbd77
    0x23cbd68: mov    rbp,rax
    0x23cbd6b: lea    rdi,[rsp+0x30]
    0x23cbd70: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cbd75: jmp    23cbd86
    0x23cbd77: mov    rbp,rax
    0x23cbd7a: test   rbx,rbx
    0x23cbd7d: jne    23cbd9f
    0x23cbd7f: jmp    23cbda7
    0x23cbd81: jmp    23cbd83
    0x23cbd83: mov    rbp,rax
    0x23cbd86: lea    rdi,[rsp+0x10]
    0x23cbd8b: call   1f6aa00 <std::__1::__vector_base<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, GameEffects::Memory::Allocator<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >::~__vector_base()@plt>
    0x23cbd90: lea    rdi,[rsp+0x48]
    0x23cbd95: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cbd9a: test   rbx,rbx
    0x23cbd9d: je     23cbda7
    0x23cbd9f: mov    rdi,rbx
    0x23cbda2: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cbda7: test   r14,r14
    0x23cbdaa: jne    23cbd29
    0x23cbdb0: mov    rdi,rbp
    0x23cbdb3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23cba70";
}
#endif // XP2 scaffold
