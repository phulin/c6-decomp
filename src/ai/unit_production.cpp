
#if 0 // XP2 scaffold
// GameCore::AI::UnitEfficiencyInfo
// XP2 pending 0x1ff8680
GameCore::AI::UnitEfficiencyInfo::~UnitEfficiencyInfo() {
    /* XP2 assembly
    0x1ff8680: add    rdi,0x38
    0x1ff8684: jmp    1f368e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x1ff8680";
}
// XP2 pending 0x1ffb0c0
GameCore::AI::UnitEfficiencyInfo::UnitEfficiencyInfo(GameCore::AI::UnitEfficiencyInfo &&) {
    /* XP2 assembly
    0x1ffb0c0: push   r15
    0x1ffb0c2: push   r14
    0x1ffb0c4: push   rbx
    0x1ffb0c5: mov    r15,rsi
    0x1ffb0c8: mov    rbx,rdi
    0x1ffb0cb: movups xmm0,XMMWORD PTR [r15]
    0x1ffb0cf: movups xmm1,XMMWORD PTR [r15+0x10]
    0x1ffb0d4: movups xmm2,XMMWORD PTR [r15+0x1c]
    0x1ffb0d9: movups XMMWORD PTR [rbx+0x1c],xmm2
    0x1ffb0dd: movups XMMWORD PTR [rbx+0x10],xmm1
    0x1ffb0e1: movups XMMWORD PTR [rbx],xmm0
    0x1ffb0e4: lea    rdi,[rbx+0x2c]
    0x1ffb0e8: lea    rsi,[r15+0x2c]
    0x1ffb0ec: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1ffb0f1: lea    rdi,[rbx+0x30]
    0x1ffb0f5: lea    rsi,[r15+0x30]
    0x1ffb0f9: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1ffb0fe: lea    r14,[rbx+0x38]
    0x1ffb102: lea    rsi,[r15+0x38]
    0x1ffb106: mov    rdi,r14
    0x1ffb109: call   1f460d0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::Vector(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >&&)@plt>
    0x1ffb10e: add    rbx,0x160
    0x1ffb115: add    r15,0x160
    0x1ffb11c: mov    rdi,rbx
    0x1ffb11f: mov    rsi,r15
    0x1ffb122: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1ffb127: pop    rbx
    0x1ffb128: pop    r14
    0x1ffb12a: pop    r15
    0x1ffb12c: ret
    0x1ffb12d: mov    rbx,rax
    0x1ffb130: mov    rdi,r14
    0x1ffb133: call   1f368e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::~Vector()@plt>
    0x1ffb138: mov    rdi,rbx
    0x1ffb13b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x1ffb0c0";
}
// XP2 pending 0x2134660
GameCore::AI::UnitEfficiencyInfo::UnitEfficiencyInfo(const GameCore::AI::UnitEfficiencyInfo &) {
    /* XP2 assembly
    0x2134660: push   r15
    0x2134662: push   r14
    0x2134664: push   rbx
    0x2134665: mov    r15,rsi
    0x2134668: mov    rbx,rdi
    0x213466b: movups xmm0,XMMWORD PTR [r15]
    0x213466f: movups xmm1,XMMWORD PTR [r15+0x10]
    0x2134674: movups xmm2,XMMWORD PTR [r15+0x1c]
    0x2134679: movups XMMWORD PTR [rbx+0x1c],xmm2
    0x213467d: movups XMMWORD PTR [rbx+0x10],xmm1
    0x2134681: movups XMMWORD PTR [rbx],xmm0
    0x2134684: lea    rdi,[rbx+0x2c]
    0x2134688: lea    rsi,[r15+0x2c]
    0x213468c: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2134691: lea    rdi,[rbx+0x30]
    0x2134695: lea    rsi,[r15+0x30]
    0x2134699: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x213469e: lea    r14,[rbx+0x38]
    0x21346a2: lea    rsi,[r15+0x38]
    0x21346a6: mov    rdi,r14
    0x21346a9: call   1fa0040 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::Vector(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> > const&)@plt>
    0x21346ae: add    rbx,0x160
    0x21346b5: add    r15,0x160
    0x21346bc: mov    rdi,rbx
    0x21346bf: mov    rsi,r15
    0x21346c2: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21346c7: pop    rbx
    0x21346c8: pop    r14
    0x21346ca: pop    r15
    0x21346cc: ret
    0x21346cd: mov    rbx,rax
    0x21346d0: mov    rdi,r14
    0x21346d3: call   1f368e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::~Vector()@plt>
    0x21346d8: mov    rdi,rbx
    0x21346db: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2134660";
}
// XP2 pending 0x21c2090
GameCore::AI::UnitEfficiencyInfo & GameCore::AI::UnitEfficiencyInfo::operator=(GameCore::AI::UnitEfficiencyInfo &&) {
    /* XP2 assembly
    0x21c2090: push   r14
    0x21c2092: push   rbx
    0x21c2093: push   rax
    0x21c2094: mov    rbx,rsi
    0x21c2097: mov    r14,rdi
    0x21c209a: movups xmm0,XMMWORD PTR [rbx]
    0x21c209d: movups xmm1,XMMWORD PTR [rbx+0x10]
    0x21c20a1: movups xmm2,XMMWORD PTR [rbx+0x1c]
    0x21c20a5: movups XMMWORD PTR [r14+0x1c],xmm2
    0x21c20aa: movups XMMWORD PTR [r14+0x10],xmm1
    0x21c20af: movups XMMWORD PTR [r14],xmm0
    0x21c20b3: lea    rdi,[r14+0x2c]
    0x21c20b7: lea    rsi,[rbx+0x2c]
    0x21c20bb: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c20c0: lea    rdi,[r14+0x30]
    0x21c20c4: lea    rsi,[rbx+0x30]
    0x21c20c8: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c20cd: lea    rdi,[r14+0x38]
    0x21c20d1: lea    rsi,[rbx+0x38]
    0x21c20d5: call   1e36b20 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >&&)@plt>
    0x21c20da: lea    rdi,[r14+0x160]
    0x21c20e1: add    rbx,0x160
    0x21c20e8: mov    rsi,rbx
    0x21c20eb: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c20f0: mov    rax,r14
    0x21c20f3: add    rsp,0x8
    0x21c20f7: pop    rbx
    0x21c20f8: pop    r14
    0x21c20fa: ret
    */
    throw "TODO: reconstruct 0x21c2090";
}
// XP2 pending 0x21c2b10
GameCore::AI::UnitEfficiencyInfo & GameCore::AI::UnitEfficiencyInfo::operator=(const GameCore::AI::UnitEfficiencyInfo &) {
    /* XP2 assembly
    0x21c2b10: push   r14
    0x21c2b12: push   rbx
    0x21c2b13: push   rax
    0x21c2b14: mov    rbx,rsi
    0x21c2b17: mov    r14,rdi
    0x21c2b1a: movups xmm0,XMMWORD PTR [rbx]
    0x21c2b1d: movups xmm1,XMMWORD PTR [rbx+0x10]
    0x21c2b21: movups xmm2,XMMWORD PTR [rbx+0x1c]
    0x21c2b25: movups XMMWORD PTR [r14+0x1c],xmm2
    0x21c2b2a: movups XMMWORD PTR [r14+0x10],xmm1
    0x21c2b2f: movups XMMWORD PTR [r14],xmm0
    0x21c2b33: lea    rdi,[r14+0x2c]
    0x21c2b37: lea    rsi,[rbx+0x2c]
    0x21c2b3b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c2b40: lea    rdi,[r14+0x30]
    0x21c2b44: lea    rsi,[rbx+0x30]
    0x21c2b48: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c2b4d: lea    rdi,[r14+0x38]
    0x21c2b51: lea    rsi,[rbx+0x38]
    0x21c2b55: call   1e74980 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> > const&)@plt>
    0x21c2b5a: lea    rdi,[r14+0x160]
    0x21c2b61: add    rbx,0x160
    0x21c2b68: mov    rsi,rbx
    0x21c2b6b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c2b70: mov    rax,r14
    0x21c2b73: add    rsp,0x8
    0x21c2b77: pop    rbx
    0x21c2b78: pop    r14
    0x21c2b7a: ret
    */
    throw "TODO: reconstruct 0x21c2b10";
}
// XP2 pending 0x1ffb550
GameCore::AI::UnitEfficiencyInfo::UnitEfficiencyInfo() {
    /* XP2 assembly
    0x1ffb550: push   rbx
    0x1ffb551: mov    rbx,rdi
    0x1ffb554: mov    DWORD PTR [rbx],0xffffffff
    0x1ffb55a: mov    BYTE PTR [rbx+0x8],0x0
    0x1ffb55e: movabs rax,0xffffffff00000000
    0x1ffb568: mov    QWORD PTR [rbx+0x20],rax
    0x1ffb56c: mov    DWORD PTR [rbx+0x28],0x0
    0x1ffb573: lea    rdi,[rbx+0x2c]
    0x1ffb577: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x1ffb57c: lea    rdi,[rbx+0x30]
    0x1ffb580: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x1ffb585: lea    rdi,[rbx+0x38]
    0x1ffb589: call   1e00760 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::Vector()@plt>
    0x1ffb58e: add    rbx,0x160
    0x1ffb595: mov    rdi,rbx
    0x1ffb598: pop    rbx
    0x1ffb599: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x1ffb550";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::UnitEfficiencyManager
// XP2 pending 0x21bcda0
GameCore::AI::UnitEfficiencyManager::UnitEfficiencyManager() {
    /* XP2 assembly
    0x21bcda0: push   rbx
    0x21bcda1: mov    rbx,rdi
    0x21bcda4: call   1f4b010 <Platform::Job::Job()@plt>
    0x21bcda9: mov    rax,QWORD PTR [rip+0x1965100]        # 3b21eb0 <vtable for GameCore::AI::UnitEfficiencyManager+0xffca0>
    0x21bcdb0: add    rax,0x10
    0x21bcdb4: mov    QWORD PTR [rbx],rax
    0x21bcdb7: mov    DWORD PTR [rbx+0x28],0x0
    0x21bcdbe: xorps  xmm0,xmm0
    0x21bcdc1: movups XMMWORD PTR [rbx+0x30],xmm0
    0x21bcdc5: mov    QWORD PTR [rbx+0x40],0x0
    0x21bcdcd: pop    rbx
    0x21bcdce: ret
    */
    throw "TODO: reconstruct 0x21bcda0";
}
// XP2 pending 0x21bcdd0
GameCore::AI::UnitEfficiencyManager::~UnitEfficiencyManager() {
    /* XP2 assembly
    0x21bcdd0: push   rbx
    0x21bcdd1: mov    rbx,rdi
    0x21bcdd4: mov    rax,QWORD PTR [rip+0x19650d5]        # 3b21eb0 <vtable for GameCore::AI::UnitEfficiencyManager+0xffca0>
    0x21bcddb: add    rax,0x10
    0x21bcddf: mov    QWORD PTR [rbx],rax
    0x21bcde2: call   1eff370 <GameCore::AI::UnitEfficiencyManager::Uninitialize()@plt>
    0x21bcde7: mov    rdi,rbx
    0x21bcdea: pop    rbx
    0x21bcdeb: jmp    1e147b0 <Platform::Job::~Job()@plt>
    */
    throw "TODO: reconstruct 0x21bcdd0";
}
// XP2 pending 0x21bce40
GameCore::AI::UnitEfficiencyManager::~UnitEfficiencyManager() {
    /* XP2 assembly
    0x21bce40: push   rbx
    0x21bce41: mov    rbx,rdi
    0x21bce44: call   1f50b60 <GameCore::AI::UnitEfficiencyManager::~UnitEfficiencyManager()@plt>
    0x21bce49: mov    rdi,rbx
    0x21bce4c: pop    rbx
    0x21bce4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x21bce40";
}
// XP2 pending 0x21bce60
void GameCore::AI::UnitEfficiencyManager::Initialize() {
    /* XP2 assembly
    0x21bce60: push   r15
    0x21bce62: push   r14
    0x21bce64: push   r13
    0x21bce66: push   r12
    0x21bce68: push   rbx
    0x21bce69: mov    r14,rdi
    0x21bce6c: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21bce71: test   rax,rax
    0x21bce74: je     21bcf09
    0x21bce7a: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21bce7f: mov    rdi,rax
    0x21bce82: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x21bce87: mov    r12d,eax
    0x21bce8a: mov    DWORD PTR [r14+0x28],r12d
    0x21bce8e: cmp    QWORD PTR [r14+0x30],0x0
    0x21bce93: jne    21bcf09
    0x21bce95: imul   r12d,r12d
    0x21bce99: lea    r13,[r12*4+0x0]
    0x21bcea1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x21bcea6: lea    rdx,[rip+0xc756d7]        # 2e32584 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Planning::Manager*, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x94>
    0x21bcead: mov    ecx,0xa2
    0x21bceb2: mov    r8d,0x33
    0x21bceb8: xor    r9d,r9d
    0x21bcebb: mov    rdi,r13
    0x21bcebe: mov    esi,eax
    0x21bcec0: call   1e80930 <operator new[](unsigned long, int, char const*, int, int, int)@plt>
    0x21bcec5: mov    r15,rax
    0x21bcec8: test   r12d,r12d
    0x21bcecb: je     21bcee2
    0x21bcecd: mov    rbx,r15
    0x21bced0: mov    rdi,rbx
    0x21bced3: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x21bced8: add    rbx,0x4
    0x21bcedc: add    r13,0xfffffffffffffffc
    0x21bcee0: jne    21bced0
    0x21bcee2: mov    QWORD PTR [r14+0x30],r15
    0x21bcee6: mov    edx,DWORD PTR [r14+0x28]
    0x21bceea: imul   edx,edx
    0x21bceed: shl    rdx,0x2
    0x21bcef1: xor    esi,esi
    0x21bcef3: mov    rdi,r15
    0x21bcef6: call   1f59c70 <memset@plt>
    0x21bcefb: cmp    QWORD PTR [r14+0x38],0x0
    0x21bcf00: jne    21bcf09
    0x21bcf02: cmp    QWORD PTR [r14+0x40],0x0
    0x21bcf07: je     21bcf13
    0x21bcf09: pop    rbx
    0x21bcf0a: pop    r12
    0x21bcf0c: pop    r13
    0x21bcf0e: pop    r14
    0x21bcf10: pop    r15
    0x21bcf12: ret
    0x21bcf13: mov    ebx,DWORD PTR [r14+0x28]
    0x21bcf17: mov    r12,rbx
    0x21bcf1a: shl    r12,0x4
    0x21bcf1e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x21bcf23: lea    rdx,[rip+0xc7565a]        # 2e32584 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Planning::Manager*, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x94>
    0x21bcf2a: mov    ecx,0xa6
    0x21bcf2f: mov    r8d,0x33
    0x21bcf35: xor    r9d,r9d
    0x21bcf38: mov    rdi,r12
    0x21bcf3b: mov    esi,eax
    0x21bcf3d: call   1e80930 <operator new[](unsigned long, int, char const*, int, int, int)@plt>
    0x21bcf42: mov    r15,rax
    0x21bcf45: test   rbx,rbx
    0x21bcf48: je     21bcf62
    0x21bcf4a: mov    rbx,r15
    0x21bcf4d: nop    DWORD PTR [rax]
    0x21bcf50: mov    rdi,rbx
    0x21bcf53: call   1edcaf0 <Types::DynamicBitField<int>::DynamicBitField()@plt>
    0x21bcf58: add    rbx,0x10
    0x21bcf5c: add    r12,0xfffffffffffffff0
    0x21bcf60: jne    21bcf50
    0x21bcf62: mov    QWORD PTR [r14+0x38],r15
    0x21bcf66: call   1ec9000 <GameCore::Definitions::GetUnitAiInfoDefinitions()@plt>
    0x21bcf6b: mov    rdi,rax
    0x21bcf6e: call   1f0dbb0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::GetCount() const@plt>
    0x21bcf73: mov    edi,eax
    0x21bcf75: call   1e53c10 <Types::DynamicBitField<int>::GetMemSizeNeeded(unsigned int)@plt>
    0x21bcf7a: mov    r15d,eax
    0x21bcf7d: mov    ebx,DWORD PTR [r14+0x28]
    0x21bcf81: imul   ebx,r15d
    0x21bcf85: shl    rbx,0x2
    0x21bcf89: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x21bcf8e: lea    rdx,[rip+0xc755ef]        # 2e32584 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Planning::Manager*, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x94>
    0x21bcf95: mov    ecx,0xa9
    0x21bcf9a: mov    r8d,0x33
    0x21bcfa0: xor    r9d,r9d
    0x21bcfa3: mov    rdi,rbx
    0x21bcfa6: mov    esi,eax
    0x21bcfa8: call   1e80930 <operator new[](unsigned long, int, char const*, int, int, int)@plt>
    0x21bcfad: mov    QWORD PTR [r14+0x40],rax
    0x21bcfb1: imul   r15d,DWORD PTR [r14+0x28]
    0x21bcfb6: lea    rdx,[r15*4+0x0]
    0x21bcfbe: xor    esi,esi
    0x21bcfc0: mov    rdi,rax
    0x21bcfc3: call   1f59c70 <memset@plt>
    0x21bcfc8: mov    rax,QWORD PTR [r14]
    0x21bcfcb: mov    rax,QWORD PTR [rax+0x10]
    0x21bcfcf: xor    esi,esi
    0x21bcfd1: mov    rdi,r14
    0x21bcfd4: pop    rbx
    0x21bcfd5: pop    r12
    0x21bcfd7: pop    r13
    0x21bcfd9: pop    r14
    0x21bcfdb: pop    r15
    0x21bcfdd: jmp    rax
    */
    throw "TODO: reconstruct 0x21bce60";
}
// XP2 pending 0x21bcdf0
void GameCore::AI::UnitEfficiencyManager::Uninitialize() {
    /* XP2 assembly
    0x21bcdf0: push   rbx
    0x21bcdf1: mov    rbx,rdi
    0x21bcdf4: mov    rdi,QWORD PTR [rbx+0x30]
    0x21bcdf8: test   rdi,rdi
    0x21bcdfb: je     21bce02
    0x21bcdfd: call   1ed8620 <operator delete[](void*)@plt>
    0x21bce02: mov    QWORD PTR [rbx+0x30],0x0
    0x21bce0a: mov    rdi,QWORD PTR [rbx+0x38]
    0x21bce0e: test   rdi,rdi
    0x21bce11: je     21bce18
    0x21bce13: call   1ed8620 <operator delete[](void*)@plt>
    0x21bce18: mov    QWORD PTR [rbx+0x38],0x0
    0x21bce20: mov    rdi,QWORD PTR [rbx+0x40]
    0x21bce24: test   rdi,rdi
    0x21bce27: je     21bce2e
    0x21bce29: call   1ed8620 <operator delete[](void*)@plt>
    0x21bce2e: mov    QWORD PTR [rbx+0x40],0x0
    0x21bce36: pop    rbx
    0x21bce37: ret
    */
    throw "TODO: reconstruct 0x21bcdf0";
}
// XP2 pending 0x21bcfe0
void GameCore::AI::UnitEfficiencyManager::Execute(const uint32 nThreadID) {
    /* XP2 assembly
    0x21bcfe0: jmp    1e49860 <GameCore::AI::UnitEfficiencyManager::CalculateEfficiencies()@plt>
    */
    throw "TODO: reconstruct 0x21bcfe0";
}
// XP2 pending 0x21bde50
GameCore::FixedPoint GameCore::AI::UnitEfficiencyManager::GetEfficiency(GameCore::UnitTypes aggressor, GameCore::UnitTypes defender) const {
    /* XP2 assembly
    0x21bde50: push   rbx
    0x21bde51: mov    rbx,rdi
    0x21bde54: mov    rax,QWORD PTR [rsi+0x30]
    0x21bde58: imul   edx,DWORD PTR [rsi+0x28]
    0x21bde5c: add    edx,ecx
    0x21bde5e: lea    rsi,[rax+rdx*4]
    0x21bde62: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21bde67: mov    rax,rbx
    0x21bde6a: pop    rbx
    0x21bde6b: ret
    */
    throw "TODO: reconstruct 0x21bde50";
}
// XP2 pending 0x21bde70
bool GameCore::AI::UnitEfficiencyManager::HasAiType(GameCore::UnitTypes unit, GameCore::UnitAITypes aiType) const {
    /* XP2 assembly
    0x21bde70: push   rax
    0x21bde71: movsxd rax,esi
    0x21bde74: shl    rax,0x4
    0x21bde78: add    rax,QWORD PTR [rdi+0x38]
    0x21bde7c: mov    rdi,rax
    0x21bde7f: mov    esi,edx
    0x21bde81: call   1f18170 <Types::DynamicBitField<int>::GetBit(unsigned int) const@plt>
    0x21bde86: test   eax,eax
    0x21bde88: setne  al
    0x21bde8b: pop    rcx
    0x21bde8c: ret
    */
    throw "TODO: reconstruct 0x21bde70";
}
// XP2 pending 0x21bcff0
void GameCore::AI::UnitEfficiencyManager::CalculateEfficiencies() {
    /* XP2 assembly
    0x21bcff0: push   rbp
    0x21bcff1: push   r15
    0x21bcff3: push   r14
    0x21bcff5: push   r13
    0x21bcff7: push   r12
    0x21bcff9: push   rbx
    0x21bcffa: sub    rsp,0x2058
    0x21bd001: mov    r12,rdi
    0x21bd004: xor    edi,edi
    0x21bd006: call   1f3f900 <GameCore::Reporting::Event::Enable(bool)@plt>
    0x21bd00b: mov    r14d,eax
    0x21bd00e: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21bd013: mov    rbp,QWORD PTR [rax]
    0x21bd016: lea    rdx,[rip+0xc755db]        # 2e325f8 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Planning::Manager*, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x108>
    0x21bd01d: mov    esi,0x7dc77f75
    0x21bd022: xor    ecx,ecx
    0x21bd024: xor    r8d,r8d
    0x21bd027: mov    rdi,rax
    0x21bd02a: call   QWORD PTR [rbp+0x40]
    0x21bd02d: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21bd032: mov    rbx,rax
    0x21bd035: mov    rax,QWORD PTR [rbx]
    0x21bd038: mov    rbp,QWORD PTR [rax+0x28]
    0x21bd03c: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21bd041: mov    rcx,QWORD PTR [rax]
    0x21bd044: mov    esi,0x10b39140
    0x21bd049: mov    rdi,rax
    0x21bd04c: call   QWORD PTR [rcx+0x20]
    0x21bd04f: movzx  edx,al
    0x21bd052: mov    esi,0x7dc77f75
    0x21bd057: mov    rdi,rbx
    0x21bd05a: call   rbp
    0x21bd05c: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21bd061: mov    rbp,rax
    0x21bd064: mov    rdi,rbp
    0x21bd067: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x21bd06c: mov    DWORD PTR [r12+0x28],eax
    0x21bd071: call   1ec9000 <GameCore::Definitions::GetUnitAiInfoDefinitions()@plt>
    0x21bd076: mov    rdi,rax
    0x21bd079: call   1f0dbb0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::GetCount() const@plt>
    0x21bd07e: mov    ebx,eax
    0x21bd080: mov    edi,ebx
    0x21bd082: call   1e53c10 <Types::DynamicBitField<int>::GetMemSizeNeeded(unsigned int)@plt>
    0x21bd087: mov    r15d,eax
    0x21bd08a: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21bd08f: mov    esi,0x1
    0x21bd094: mov    rdi,rax
    0x21bd097: call   1e0f510 <GameCore::Player::Manager::GetScratchPlayer(bool)@plt>
    0x21bd09c: mov    r13,rax
    0x21bd09f: test   r13,r13
    0x21bd0a2: je     21bdd9c
    0x21bd0a8: mov    BYTE PTR [rsp+0x17],r14b
    0x21bd0ad: mov    rdi,rbp
    0x21bd0b0: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x21bd0b5: mov    r14d,ebx
    0x21bd0b8: mov    rbx,rax
    0x21bd0bb: mov    QWORD PTR [rsp+0x30],rbp
    0x21bd0c0: mov    rdi,rbp
    0x21bd0c3: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x21bd0c8: mov    DWORD PTR [rsp+0x10],r15d
    0x21bd0cd: mov    r15,rax
    0x21bd0d0: cmp    rbx,r15
    0x21bd0d3: mov    QWORD PTR [rsp+0x40],r13
    0x21bd0d8: je     21bd171
    0x21bd0de: xchg   ax,ax
    0x21bd0e0: mov    ebp,r14d
    0x21bd0e3: mov    r14,QWORD PTR [r12+0x38]
    0x21bd0e8: mov    rdi,QWORD PTR [rbx]
    0x21bd0eb: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x21bd0f0: mov    r13d,eax
    0x21bd0f3: shl    r13,0x4
    0x21bd0f7: add    r13,r14
    0x21bd0fa: mov    r14d,ebp
    0x21bd0fd: mov    rbp,QWORD PTR [r12+0x40]
    0x21bd102: mov    rdi,QWORD PTR [rbx]
    0x21bd105: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x21bd10a: imul   eax,DWORD PTR [rsp+0x10]
    0x21bd10f: lea    rsi,[rax*4+0x0]
    0x21bd117: add    rsi,rbp
    0x21bd11a: mov    rdi,r13
    0x21bd11d: mov    r13,QWORD PTR [rsp+0x40]
    0x21bd122: mov    edx,r14d
    0x21bd125: call   1e8a2e0 <Types::DynamicBitField<int>::Init(int*, unsigned int)@plt>
    0x21bd12a: lea    rbp,[rsp+0x108]
    0x21bd132: mov    rdi,rbp
    0x21bd135: call   1e193e0 <GameCore::Unit::InitializationParameters::InitializationParameters()@plt>
    0x21bd13a: mov    rdi,QWORD PTR [rbx]
    0x21bd13d: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x21bd142: mov    rdi,rax
    0x21bd145: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21bd14a: mov    DWORD PTR [rsp+0x10c],eax
    0x21bd151: mov    rdi,r13
    0x21bd154: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x21bd159: mov    rdi,rax
    0x21bd15c: mov    rsi,rbp
    0x21bd15f: call   1e27100 <GameCore::Player::Units::Create(GameCore::Unit::InitializationParameters const&)@plt>
    0x21bd164: add    rbx,0x8
    0x21bd168: cmp    r15,rbx
    0x21bd16b: jne    21bd0e0
    0x21bd171: cmp    DWORD PTR [r12+0x28],0x0
    0x21bd177: mov    QWORD PTR [rsp+0x18],r12
    0x21bd17c: mov    r15,QWORD PTR [rsp+0x30]
    0x21bd181: je     21bdb33
    0x21bd187: xor    r14d,r14d
    0x21bd18a: mov    rdi,r15
    0x21bd18d: mov    esi,r14d
    0x21bd190: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x21bd195: mov    QWORD PTR [rsp+0x68],rax
    0x21bd19a: mov    rdi,rax
    0x21bd19d: call   1e7d7a0 <GameCore::Definition::Unit::GetAiInfoCollection() const@plt>
    0x21bd1a2: mov    rbp,rax
    0x21bd1a5: mov    rdi,rbp
    0x21bd1a8: call   1f0e7b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::begin() const@plt>
    0x21bd1ad: mov    rbx,rax
    0x21bd1b0: mov    rdi,rbp
    0x21bd1b3: call   1e15290 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::end() const@plt>
    0x21bd1b8: mov    r15,rax
    0x21bd1bb: cmp    rbx,r15
    0x21bd1be: je     21bd1ef
    0x21bd1c0: mov    rdi,QWORD PTR [rbx]
    0x21bd1c3: mov    rbp,r14
    0x21bd1c6: shl    rbp,0x4
    0x21bd1ca: add    rbp,QWORD PTR [r12+0x38]
    0x21bd1cf: call   1fadf80 <GameCore::Definition::UnitAiInfo::GetUnitAiTypeReference() const@plt>
    0x21bd1d4: mov    rdi,rax
    0x21bd1d7: call   1e85010 <GameCore::Definition::UnitAiType::GetCollectionIndex() const@plt>
    0x21bd1dc: mov    rdi,rbp
    0x21bd1df: mov    esi,eax
    0x21bd1e1: call   1ecadf0 <Types::DynamicBitField<int>::SetBit(unsigned int)@plt>
    0x21bd1e6: add    rbx,0x8
    0x21bd1ea: cmp    r15,rbx
    0x21bd1ed: jne    21bd1c0
    0x21bd1ef: mov    rax,QWORD PTR [r12+0x30]
    0x21bd1f4: mov    ecx,DWORD PTR [r12+0x28]
    0x21bd1f9: imul   ecx,r14d
    0x21bd1fd: mov    QWORD PTR [rsp+0x28],r14
    0x21bd202: add    ecx,r14d
    0x21bd205: lea    rdi,[rax+rcx*4]
    0x21bd209: movss  xmm0,DWORD PTR [rip+0xc3da5b]        # 2dfac6c <_fini+0xc98>
    0x21bd211: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x21bd216: mov    rbx,QWORD PTR [rsp+0x68]
    0x21bd21b: mov    rdi,rbx
    0x21bd21e: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x21bd223: mov    r14d,eax
    0x21bd226: mov    rdi,rbx
    0x21bd229: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x21bd22e: mov    ebp,eax
    0x21bd230: mov    rdi,rbx
    0x21bd233: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x21bd238: mov    rdi,rbx
    0x21bd23b: cmp    ebp,eax
    0x21bd23d: jle    21bd250
    0x21bd23f: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x21bd244: jmp    21bd255
    0x21bd246: cs nop WORD PTR [rax+rax*1+0x0]
    0x21bd250: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x21bd255: mov    r15,QWORD PTR [rsp+0x30]
    0x21bd25a: mov    rdi,rbx
    0x21bd25d: cmp    r14d,eax
    0x21bd260: jle    21bd270
    0x21bd262: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x21bd267: mov    ebp,eax
    0x21bd269: mov    r14,QWORD PTR [rsp+0x28]
    0x21bd26e: jmp    21bd299
    0x21bd270: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x21bd275: mov    ebp,eax
    0x21bd277: mov    rdi,rbx
    0x21bd27a: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x21bd27f: cmp    ebp,eax
    0x21bd281: mov    r14,QWORD PTR [rsp+0x28]
    0x21bd286: mov    rdi,rbx
    0x21bd289: jle    21bd292
    0x21bd28b: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x21bd290: jmp    21bd297
    0x21bd292: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x21bd297: mov    ebp,eax
    0x21bd299: mov    rdi,rbx
    0x21bd29c: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x21bd2a1: mov    rdi,rbx
    0x21bd2a4: call   1e52790 <GameCore::Definition::Unit::GetRange() const@plt>
    0x21bd2a9: mov    DWORD PTR [rsp+0x3c],eax
    0x21bd2ad: mov    rdi,rbx
    0x21bd2b0: call   1f994f0 <GameCore::Definition::Unit::GetBaseMoves() const@plt>
    0x21bd2b5: mov    DWORD PTR [rsp+0x60],eax
    0x21bd2b9: mov    rdi,rbx
    0x21bd2bc: call   1e16630 <GameCore::Definition::Unit::GetAntiAirCombat() const@plt>
    0x21bd2c1: mov    DWORD PTR [rsp+0xcc],eax
    0x21bd2c8: test   eax,eax
    0x21bd2ca: setle  BYTE PTR [rsp+0x15]
    0x21bd2cf: test   ebp,ebp
    0x21bd2d1: sete   BYTE PTR [rsp+0xf]
    0x21bd2d6: mov    rdi,rbx
    0x21bd2d9: call   1f5fe00 <GameCore::Definition::Unit::GetDomainHash() const@plt>
    0x21bd2de: mov    edi,eax
    0x21bd2e0: call   1f7d110 <GameCore::Definition::Utility::NameToDomainType(int)@plt>
    0x21bd2e5: mov    DWORD PTR [rsp+0x5c],eax
    0x21bd2e9: lea    rbx,[rsp+0x108]
    0x21bd2f1: mov    rdi,rbx
    0x21bd2f4: call   1f47560 <GameCore::Combat::Results::Results()@plt>
    0x21bd2f9: mov    rdi,r13
    0x21bd2fc: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21bd301: mov    rdi,rax
    0x21bd304: mov    esi,r14d
    0x21bd307: call   1eb6ac0 <GameCore::Player::Units::Find(GameCore::UnitTypes) const@plt>
    0x21bd30c: xor    esi,esi
    0x21bd30e: mov    rdi,rbx
    0x21bd311: mov    rdx,rax
    0x21bd314: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x21bd319: lea    rdi,[rsp+0x10b0]
    0x21bd321: call   1f47560 <GameCore::Combat::Results::Results()@plt>
    0x21bd326: mov    rdi,r13
    0x21bd329: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21bd32e: mov    rdi,rax
    0x21bd331: mov    esi,r14d
    0x21bd334: call   1eb6ac0 <GameCore::Player::Units::Find(GameCore::UnitTypes) const@plt>
    0x21bd339: mov    esi,0x1
    0x21bd33e: lea    rdi,[rsp+0x10b0]
    0x21bd346: mov    rdx,rax
    0x21bd349: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x21bd34e: lea    rcx,[r14+0x1]
    0x21bd352: mov    eax,DWORD PTR [r12+0x28]
    0x21bd357: mov    QWORD PTR [rsp+0xd0],rcx
    0x21bd35f: cmp    rcx,rax
    0x21bd362: jae    21bdb00
    0x21bd368: mov    al,BYTE PTR [rsp+0xf]
    0x21bd36c: and    al,BYTE PTR [rsp+0x15]
    0x21bd370: mov    BYTE PTR [rsp+0xf],al
    0x21bd374: cmp    DWORD PTR [rsp+0x5c],0x1
    0x21bd379: setne  BYTE PTR [rsp+0x16]
    0x21bd37e: mov    eax,DWORD PTR [rsp+0x3c]
    0x21bd382: cvtsi2ss xmm0,eax
    0x21bd386: addss  xmm0,DWORD PTR [rip+0xc6ab3e]        # 2e27ecc <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x8c>
    0x21bd38e: movss  DWORD PTR [rsp+0xc8],xmm0
    0x21bd397: mov    eax,DWORD PTR [rsp+0x60]
    0x21bd39b: xorps  xmm0,xmm0
    0x21bd39e: cvtsi2ss xmm0,eax
    0x21bd3a2: movss  DWORD PTR [rsp+0xc4],xmm0
    0x21bd3ab: mov    rax,QWORD PTR [rsp+0xd0]
    0x21bd3b3: mov    esi,eax
    0x21bd3b5: mov    rdi,r15
    0x21bd3b8: mov    DWORD PTR [rsp+0x10],esi
    0x21bd3bc: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x21bd3c1: mov    r15,rax
    0x21bd3c4: mov    rdi,r15
    0x21bd3c7: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x21bd3cc: mov    ebx,eax
    0x21bd3ce: mov    rdi,r15
    0x21bd3d1: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x21bd3d6: mov    ebp,eax
    0x21bd3d8: mov    rdi,r15
    0x21bd3db: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x21bd3e0: mov    rdi,r15
    0x21bd3e3: cmp    ebp,eax
    0x21bd3e5: jle    21bd3f0
    0x21bd3e7: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x21bd3ec: jmp    21bd3f5
    0x21bd3ee: xchg   ax,ax
    0x21bd3f0: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x21bd3f5: mov    rdi,r15
    0x21bd3f8: cmp    ebx,eax
    0x21bd3fa: jle    21bd410
    0x21bd3fc: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x21bd401: jmp    21bd435
    0x21bd403: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21bd410: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x21bd415: mov    ebx,eax
    0x21bd417: mov    rdi,r15
    0x21bd41a: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x21bd41f: mov    rdi,r15
    0x21bd422: cmp    ebx,eax
    0x21bd424: jle    21bd430
    0x21bd426: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x21bd42b: jmp    21bd435
    0x21bd42d: nop    DWORD PTR [rax]
    0x21bd430: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x21bd435: mov    ebx,eax
    0x21bd437: mov    rdi,r15
    0x21bd43a: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x21bd43f: mov    rdi,r15
    0x21bd442: call   1e52790 <GameCore::Definition::Unit::GetRange() const@plt>
    0x21bd447: mov    r14d,eax
    0x21bd44a: mov    rdi,r15
    0x21bd44d: call   1f994f0 <GameCore::Definition::Unit::GetBaseMoves() const@plt>
    0x21bd452: mov    r12d,eax
    0x21bd455: mov    rdi,r15
    0x21bd458: call   1e16630 <GameCore::Definition::Unit::GetAntiAirCombat() const@plt>
    0x21bd45d: mov    ebp,eax
    0x21bd45f: test   ebp,ebp
    0x21bd461: setle  r13b
    0x21bd465: test   ebx,ebx
    0x21bd467: sete   bl
    0x21bd46a: mov    rdi,r15
    0x21bd46d: call   1f5fe00 <GameCore::Definition::Unit::GetDomainHash() const@plt>
    0x21bd472: mov    edi,eax
    0x21bd474: call   1f7d110 <GameCore::Definition::Utility::NameToDomainType(int)@plt>
    0x21bd479: mov    DWORD PTR [rsp+0x64],eax
    0x21bd47d: and    bl,r13b
    0x21bd480: cmp    BYTE PTR [rsp+0xf],0x0
    0x21bd485: je     21bd4e0
    0x21bd487: mov    rax,QWORD PTR [rsp+0x18]
    0x21bd48c: mov    edi,DWORD PTR [rax+0x28]
    0x21bd48f: imul   edi,DWORD PTR [rsp+0x28]
    0x21bd494: add    edi,DWORD PTR [rsp+0x10]
    0x21bd498: shl    rdi,0x2
    0x21bd49c: add    rdi,QWORD PTR [rax+0x30]
    0x21bd4a0: test   bl,bl
    0x21bd4a2: je     21bd540
    0x21bd4a8: movss  xmm0,DWORD PTR [rip+0xc3d7bc]        # 2dfac6c <_fini+0xc98>
    0x21bd4b0: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x21bd4b5: mov    rcx,QWORD PTR [rsp+0x18]
    0x21bd4ba: mov    rax,QWORD PTR [rcx+0x30]
    0x21bd4be: mov    ecx,DWORD PTR [rcx+0x28]
    0x21bd4c1: imul   ecx,DWORD PTR [rsp+0x10]
    0x21bd4c6: add    ecx,DWORD PTR [rsp+0x28]
    0x21bd4ca: lea    rdi,[rax+rcx*4]
    0x21bd4ce: movss  xmm0,DWORD PTR [rip+0xc3d796]        # 2dfac6c <_fini+0xc98>
    0x21bd4d6: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x21bd4db: jmp    21bdad0
    0x21bd4e0: test   bl,bl
    0x21bd4e2: je     21bd580
    0x21bd4e8: mov    rcx,QWORD PTR [rsp+0x18]
    0x21bd4ed: mov    rax,QWORD PTR [rcx+0x30]
    0x21bd4f1: mov    ecx,DWORD PTR [rcx+0x28]
    0x21bd4f4: imul   ecx,DWORD PTR [rsp+0x28]
    0x21bd4f9: add    ecx,DWORD PTR [rsp+0x10]
    0x21bd4fd: lea    rdi,[rax+rcx*4]
    0x21bd501: movss  xmm0,DWORD PTR [rip+0xc75073]        # 2e3257c <typeinfo name for GameCore::Message::Slot<GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Planning::Manager*, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x8c>
    0x21bd509: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x21bd50e: mov    rcx,QWORD PTR [rsp+0x18]
    0x21bd513: mov    rax,QWORD PTR [rcx+0x30]
    0x21bd517: mov    ecx,DWORD PTR [rcx+0x28]
    0x21bd51a: imul   ecx,DWORD PTR [rsp+0x10]
    0x21bd51f: add    ecx,DWORD PTR [rsp+0x28]
    0x21bd523: lea    rdi,[rax+rcx*4]
    0x21bd527: movss  xmm0,DWORD PTR [rip+0xc3d73d]        # 2dfac6c <_fini+0xc98>
    0x21bd52f: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x21bd534: jmp    21bdad0
    0x21bd539: nop    DWORD PTR [rax+0x0]
    0x21bd540: movss  xmm0,DWORD PTR [rip+0xc4063c]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x21bd548: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x21bd54d: mov    rcx,QWORD PTR [rsp+0x18]
    0x21bd552: mov    rax,QWORD PTR [rcx+0x30]
    0x21bd556: mov    ecx,DWORD PTR [rcx+0x28]
    0x21bd559: imul   ecx,DWORD PTR [rsp+0x10]
    0x21bd55e: add    ecx,DWORD PTR [rsp+0x28]
    0x21bd562: lea    rdi,[rax+rcx*4]
    0x21bd566: movss  xmm0,DWORD PTR [rip+0xc7500e]        # 2e3257c <typeinfo name for GameCore::Message::Slot<GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Planning::Manager*, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x8c>
    0x21bd56e: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x21bd573: jmp    21bdad0
    0x21bd578: nop    DWORD PTR [rax+rax*1+0x0]
    0x21bd580: mov    rdi,QWORD PTR [rsp+0x40]
    0x21bd585: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21bd58a: mov    rdi,rax
    0x21bd58d: mov    esi,DWORD PTR [rsp+0x10]
    0x21bd591: call   1eb6ac0 <GameCore::Player::Units::Find(GameCore::UnitTypes) const@plt>
    0x21bd596: mov    esi,0x1
    0x21bd59b: lea    rdi,[rsp+0x108]
    0x21bd5a3: mov    rdx,rax
    0x21bd5a6: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x21bd5ab: mov    rdi,QWORD PTR [rsp+0x40]
    0x21bd5b0: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21bd5b5: mov    rdi,rax
    0x21bd5b8: mov    esi,DWORD PTR [rsp+0x10]
    0x21bd5bc: call   1eb6ac0 <GameCore::Player::Units::Find(GameCore::UnitTypes) const@plt>
    0x21bd5c1: xor    esi,esi
    0x21bd5c3: lea    rdi,[rsp+0x10b0]
    0x21bd5cb: mov    rdx,rax
    0x21bd5ce: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x21bd5d3: lea    rdi,[rsp+0x108]
    0x21bd5db: call   1ea7a40 <GameCore::Combat::Manager::SetCombatTypeFromMembers(GameCore::Combat::Results*)@plt>
    0x21bd5e0: mov    esi,0x1
    0x21bd5e5: mov    edx,0x1
    0x21bd5ea: lea    rdi,[rsp+0x108]
    0x21bd5f2: call   1f58060 <GameCore::Combat::Manager::GenerateCombatResults(GameCore::Combat::Results*, bool, bool)@plt>
    0x21bd5f7: lea    rdi,[rsp+0x10b0]
    0x21bd5ff: call   1ea7a40 <GameCore::Combat::Manager::SetCombatTypeFromMembers(GameCore::Combat::Results*)@plt>
    0x21bd604: mov    esi,0x1
    0x21bd609: mov    edx,0x1
    0x21bd60e: lea    rdi,[rsp+0x10b0]
    0x21bd616: call   1f58060 <GameCore::Combat::Manager::GenerateCombatResults(GameCore::Combat::Results*, bool, bool)@plt>
    0x21bd61b: mov    esi,0x1
    0x21bd620: lea    rdi,[rsp+0x10b0]
    0x21bd628: call   1f16c50 <GameCore::Combat::Results::GetDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21bd62d: lea    rdi,[rsp+0x70]
    0x21bd632: mov    esi,eax
    0x21bd634: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bd639: xor    esi,esi
    0x21bd63b: lea    rbx,[rsp+0x108]
    0x21bd643: mov    rdi,rbx
    0x21bd646: call   1f16c50 <GameCore::Combat::Results::GetDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21bd64b: lea    rdi,[rsp+0xb8]
    0x21bd653: mov    esi,eax
    0x21bd655: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bd65a: mov    esi,0x1
    0x21bd65f: mov    rdi,rbx
    0x21bd662: call   1f16c50 <GameCore::Combat::Results::GetDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21bd667: lea    rdi,[rsp+0xb0]
    0x21bd66f: mov    esi,eax
    0x21bd671: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bd676: xor    esi,esi
    0x21bd678: lea    rdi,[rsp+0x10b0]
    0x21bd680: call   1f16c50 <GameCore::Combat::Results::GetDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21bd685: lea    rdi,[rsp+0xa8]
    0x21bd68d: mov    esi,eax
    0x21bd68f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bd694: cmp    DWORD PTR [rsp+0x64],0x1
    0x21bd699: sete   al
    0x21bd69c: test   ebp,ebp
    0x21bd69e: setg   cl
    0x21bd6a1: cmp    DWORD PTR [rsp+0x5c],0x1
    0x21bd6a6: sete   bl
    0x21bd6a9: cmp    DWORD PTR [rsp+0xcc],0x0
    0x21bd6b1: setg   dl
    0x21bd6b4: xor    dl,cl
    0x21bd6b6: xor    bl,al
    0x21bd6b8: and    bl,dl
    0x21bd6ba: mov    DWORD PTR [rsp+0x58],0x0
    0x21bd6c2: mov    eax,0x0
    0x21bd6c7: cmp    DWORD PTR [rsp+0x3c],r12d
    0x21bd6cc: mov    ecx,r14d
    0x21bd6cf: jl     21bd703
    0x21bd6d1: mov    eax,0x0
    0x21bd6d6: cmp    DWORD PTR [rsp+0x3c],ecx
    0x21bd6da: jle    21bd703
    0x21bd6dc: mov    eax,0x0
    0x21bd6e1: test   bl,bl
    0x21bd6e3: jne    21bd703
    0x21bd6e5: cvtsi2ss xmm1,r12d
    0x21bd6ea: movss  xmm0,DWORD PTR [rsp+0xc8]
    0x21bd6f3: divss  xmm0,xmm1
    0x21bd6f7: call   1e1c460 <ceilf@plt>
    0x21bd6fc: mov    ecx,r14d
    0x21bd6ff: cvttss2si eax,xmm0
    0x21bd703: mov    DWORD PTR [rsp+0xc0],eax
    0x21bd70a: test   eax,eax
    0x21bd70c: setne  al
    0x21bd70f: cmp    ecx,DWORD PTR [rsp+0x60]
    0x21bd713: jl     21bd748
    0x21bd715: or     bl,al
    0x21bd717: lea    rbx,[rsp+0xa0]
    0x21bd71f: jne    21bd750
    0x21bd721: xorps  xmm0,xmm0
    0x21bd724: cvtsi2ss xmm0,ecx
    0x21bd728: addss  xmm0,DWORD PTR [rip+0xc6a79c]        # 2e27ecc <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x8c>
    0x21bd730: divss  xmm0,DWORD PTR [rsp+0xc4]
    0x21bd739: call   1e1c460 <ceilf@plt>
    0x21bd73e: cvttss2si eax,xmm0
    0x21bd742: mov    DWORD PTR [rsp+0x58],eax
    0x21bd746: jmp    21bd750
    0x21bd748: lea    rbx,[rsp+0xa0]
    0x21bd750: mov    rdi,rbx
    0x21bd753: lea    rsi,[rsp+0xb0]
    0x21bd75b: lea    rdx,[rsp+0xa8]
    0x21bd763: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21bd768: mov    esi,0x1
    0x21bd76d: lea    r12,[rsp+0x20]
    0x21bd772: mov    rdi,r12
    0x21bd775: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bd77a: mov    rdi,rbx
    0x21bd77d: mov    rsi,r12
    0x21bd780: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21bd785: test   al,al
    0x21bd787: je     21bd796
    0x21bd789: mov    esi,0x1
    0x21bd78e: mov    rdi,rbx
    0x21bd791: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21bd796: lea    rdi,[rsp+0x20]
    0x21bd79b: lea    rsi,[rsp+0x70]
    0x21bd7a0: lea    rdx,[rsp+0xb8]
    0x21bd7a8: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21bd7ad: lea    r14,[rsp+0x100]
    0x21bd7b5: mov    esi,0x1
    0x21bd7ba: mov    rdi,r14
    0x21bd7bd: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bd7c2: lea    rdi,[rsp+0x20]
    0x21bd7c7: mov    rsi,r14
    0x21bd7ca: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21bd7cf: test   al,al
    0x21bd7d1: je     21bd7e2
    0x21bd7d3: mov    esi,0x1
    0x21bd7d8: lea    rdi,[rsp+0x20]
    0x21bd7dd: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21bd7e2: lea    rdi,[rsp+0x98]
    0x21bd7ea: mov    esi,DWORD PTR [rsp+0x58]
    0x21bd7ee: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bd7f3: mov    esi,0x64
    0x21bd7f8: lea    rdi,[rsp+0x90]
    0x21bd800: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bd805: lea    rdi,[rsp+0x50]
    0x21bd80a: lea    rsi,[rsp+0x90]
    0x21bd812: mov    rdx,rbx
    0x21bd815: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x21bd81a: mov    rdi,r14
    0x21bd81d: lea    rsi,[rsp+0x98]
    0x21bd825: lea    rdx,[rsp+0x50]
    0x21bd82a: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21bd82f: lea    rdi,[rsp+0x88]
    0x21bd837: mov    esi,DWORD PTR [rsp+0xc0]
    0x21bd83e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bd843: mov    esi,0x64
    0x21bd848: lea    rbp,[rsp+0xf8]
    0x21bd850: mov    rdi,rbp
    0x21bd853: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bd858: lea    rdx,[rsp+0x20]
    0x21bd85d: lea    rbx,[rsp+0x50]
    0x21bd862: lea    r12,[rsp+0x38]
    0x21bd867: mov    rdi,r12
    0x21bd86a: mov    rsi,rbp
    0x21bd86d: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x21bd872: mov    rdi,rbx
    0x21bd875: lea    rsi,[rsp+0x88]
    0x21bd87d: mov    rdx,r12
    0x21bd880: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21bd885: xor    esi,esi
    0x21bd887: mov    rdi,r12
    0x21bd88a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bd88f: mov    rbp,r12
    0x21bd892: mov    rdi,rbx
    0x21bd895: mov    rsi,rbp
    0x21bd898: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x21bd89d: test   al,al
    0x21bd89f: je     21bd8ae
    0x21bd8a1: mov    esi,0x1
    0x21bd8a6: mov    rdi,rbx
    0x21bd8a9: call   1ed8ed0 <FixedPointT<8u>::SetRaw(int)@plt>
    0x21bd8ae: xor    esi,esi
    0x21bd8b0: mov    rdi,rbp
    0x21bd8b3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bd8b8: lea    r12,[rsp+0xf0]
    0x21bd8c0: mov    rdi,r14
    0x21bd8c3: mov    rsi,rbp
    0x21bd8c6: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x21bd8cb: test   al,al
    0x21bd8cd: je     21bd8dc
    0x21bd8cf: mov    esi,0x1
    0x21bd8d4: mov    rdi,r14
    0x21bd8d7: call   1ed8ed0 <FixedPointT<8u>::SetRaw(int)@plt>
    0x21bd8dc: mov    rdi,rbp
    0x21bd8df: mov    rsi,r14
    0x21bd8e2: mov    rdx,rbx
    0x21bd8e5: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x21bd8ea: mov    rdi,r12
    0x21bd8ed: mov    rsi,rbx
    0x21bd8f0: mov    rdx,r14
    0x21bd8f3: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x21bd8f8: cmp    DWORD PTR [rsp+0x64],0x1
    0x21bd8fd: setne  al
    0x21bd900: or     al,BYTE PTR [rsp+0x15]
    0x21bd904: je     21bd9d0
    0x21bd90a: or     r13b,BYTE PTR [rsp+0x16]
    0x21bd90f: jne    21bda8e
    0x21bd915: lea    rbx,[rsp+0xd8]
    0x21bd91d: mov    rdi,rbx
    0x21bd920: movss  xmm0,DWORD PTR [rip+0xc45fa0]        # 2e038c8 <typeinfo name for GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_5+0x38>
    0x21bd928: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21bd92d: mov    rdi,r15
    0x21bd930: call   1e16630 <GameCore::Definition::Unit::GetAntiAirCombat() const@plt>
    0x21bd935: lea    r13,[rsp+0x80]
    0x21bd93d: mov    rdi,r13
    0x21bd940: mov    esi,eax
    0x21bd942: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bd947: lea    rbp,[rsp+0x48]
    0x21bd94c: mov    rdi,rbp
    0x21bd94f: mov    rsi,rbx
    0x21bd952: mov    rdx,r13
    0x21bd955: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21bd95a: mov    rdi,rbp
    0x21bd95d: mov    rsi,r12
    0x21bd960: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21bd965: test   al,al
    0x21bd967: mov    rsi,r12
    0x21bd96a: cmovne rsi,rbp
    0x21bd96e: mov    rdi,r12
    0x21bd971: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21bd976: lea    rdi,[rsp+0x78]
    0x21bd97b: movss  xmm0,DWORD PTR [rip+0xc45f45]        # 2e038c8 <typeinfo name for GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_5+0x38>
    0x21bd983: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21bd988: mov    rdi,r15
    0x21bd98b: call   1e16630 <GameCore::Definition::Unit::GetAntiAirCombat() const@plt>
    0x21bd990: mov    rdi,r13
    0x21bd993: mov    esi,eax
    0x21bd995: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bd99a: lea    rbx,[rsp+0x48]
    0x21bd99f: mov    rdi,rbx
    0x21bd9a2: lea    rsi,[rsp+0x78]
    0x21bd9a7: mov    rdx,r13
    0x21bd9aa: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21bd9af: lea    rbp,[rsp+0x38]
    0x21bd9b4: mov    rdi,rbp
    0x21bd9b7: mov    rsi,rbx
    0x21bd9ba: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21bd9bf: test   al,al
    0x21bd9c1: mov    rsi,rbp
    0x21bd9c4: cmovne rsi,rbx
    0x21bd9c8: mov    rdi,rbp
    0x21bd9cb: jmp    21bda89
    0x21bd9d0: lea    r15,[rsp+0xe8]
    0x21bd9d8: mov    rdi,r15
    0x21bd9db: movss  xmm0,DWORD PTR [rip+0xc45ee5]        # 2e038c8 <typeinfo name for GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_5+0x38>
    0x21bd9e3: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21bd9e8: mov    rdi,QWORD PTR [rsp+0x68]
    0x21bd9ed: call   1e16630 <GameCore::Definition::Unit::GetAntiAirCombat() const@plt>
    0x21bd9f2: lea    r13,[rsp+0x80]
    0x21bd9fa: mov    rdi,r13
    0x21bd9fd: mov    esi,eax
    0x21bd9ff: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bda04: lea    rbp,[rsp+0x48]
    0x21bda09: mov    rdi,rbp
    0x21bda0c: mov    rsi,r15
    0x21bda0f: mov    rdx,r13
    0x21bda12: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21bda17: mov    rdi,rbp
    0x21bda1a: lea    rbx,[rsp+0x38]
    0x21bda1f: mov    rsi,rbx
    0x21bda22: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21bda27: test   al,al
    0x21bda29: mov    rsi,rbx
    0x21bda2c: cmovne rsi,rbp
    0x21bda30: mov    rdi,rbx
    0x21bda33: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21bda38: lea    rbx,[rsp+0xe0]
    0x21bda40: mov    rdi,rbx
    0x21bda43: movss  xmm0,DWORD PTR [rip+0xc45e7d]        # 2e038c8 <typeinfo name for GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_5+0x38>
    0x21bda4b: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21bda50: mov    rdi,QWORD PTR [rsp+0x68]
    0x21bda55: call   1e16630 <GameCore::Definition::Unit::GetAntiAirCombat() const@plt>
    0x21bda5a: mov    rdi,r13
    0x21bda5d: mov    esi,eax
    0x21bda5f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bda64: mov    rdi,rbp
    0x21bda67: mov    rsi,rbx
    0x21bda6a: mov    rdx,r13
    0x21bda6d: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21bda72: mov    rdi,r12
    0x21bda75: mov    rsi,rbp
    0x21bda78: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21bda7d: test   al,al
    0x21bda7f: mov    rsi,r12
    0x21bda82: cmovne rsi,rbp
    0x21bda86: mov    rdi,r12
    0x21bda89: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21bda8e: mov    rbp,QWORD PTR [rsp+0x18]
    0x21bda93: mov    rax,QWORD PTR [rbp+0x30]
    0x21bda97: mov    ecx,DWORD PTR [rbp+0x28]
    0x21bda9a: mov    r15,QWORD PTR [rsp+0x28]
    0x21bda9f: imul   ecx,r15d
    0x21bdaa3: mov    ebx,DWORD PTR [rsp+0x10]
    0x21bdaa7: add    ecx,ebx
    0x21bdaa9: lea    rdi,[rax+rcx*4]
    0x21bdaad: mov    rsi,r12
    0x21bdab0: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21bdab5: mov    rax,QWORD PTR [rbp+0x30]
    0x21bdab9: mov    ecx,DWORD PTR [rbp+0x28]
    0x21bdabc: imul   ecx,ebx
    0x21bdabf: add    ecx,r15d
    0x21bdac2: lea    rdi,[rax+rcx*4]
    0x21bdac6: lea    rsi,[rsp+0x38]
    0x21bdacb: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21bdad0: mov    esi,DWORD PTR [rsp+0x10]
    0x21bdad4: add    esi,0x1
    0x21bdad7: mov    r12,QWORD PTR [rsp+0x18]
    0x21bdadc: cmp    esi,DWORD PTR [r12+0x28]
    0x21bdae1: mov    r13,QWORD PTR [rsp+0x40]
    0x21bdae6: mov    r15,QWORD PTR [rsp+0x30]
    0x21bdaeb: jb     21bd3b5
    0x21bdaf1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21bdb00: lea    rdi,[rsp+0x10b0]
    0x21bdb08: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x21bdb0d: lea    rdi,[rsp+0x108]
    0x21bdb15: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x21bdb1a: mov    eax,DWORD PTR [r12+0x28]
    0x21bdb1f: mov    rcx,QWORD PTR [rsp+0xd0]
    0x21bdb27: mov    r14,rcx
    0x21bdb2a: cmp    rcx,rax
    0x21bdb2d: jb     21bd18a
    0x21bdb33: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21bdb38: mov    rcx,QWORD PTR [rax]
    0x21bdb3b: mov    esi,0x7dc77f75
    0x21bdb40: mov    rdi,rax
    0x21bdb43: call   QWORD PTR [rcx+0x48]
    0x21bdb46: mov    r14,rax
    0x21bdb49: test   r14,r14
    0x21bdb4c: je     21bdce0
    0x21bdb52: mov    rax,QWORD PTR [r14]
    0x21bdb55: mov    rdi,r14
    0x21bdb58: call   QWORD PTR [rax+0x38]
    0x21bdb5b: test   al,al
    0x21bdb5d: je     21bdce0
    0x21bdb63: lea    rsi,[rip+0xc3f1e8]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x21bdb6a: lea    rdi,[rsp+0x108]
    0x21bdb72: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21bdb77: mov    rdi,r15
    0x21bdb7a: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x21bdb7f: mov    rbx,rax
    0x21bdb82: mov    rdi,r15
    0x21bdb85: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x21bdb8a: cmp    rbx,rax
    0x21bdb8d: je     21bdbd1
    0x21bdb8f: lea    r15,[rip+0xc465b7]        # 2e0414d <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5ad>
    0x21bdb96: lea    rbp,[rsp+0x108]
    0x21bdb9e: xchg   ax,ax
    0x21bdba0: mov    rdi,rbp
    0x21bdba3: mov    rsi,r15
    0x21bdba6: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x21bdbab: mov    rdi,QWORD PTR [rbx]
    0x21bdbae: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x21bdbb3: mov    rdi,rbp
    0x21bdbb6: mov    rsi,rax
    0x21bdbb9: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x21bdbbe: add    rbx,0x8
    0x21bdbc2: mov    rdi,QWORD PTR [rsp+0x30]
    0x21bdbc7: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x21bdbcc: cmp    rbx,rax
    0x21bdbcf: jne    21bdba0
    0x21bdbd1: mov    rax,QWORD PTR [r14]
    0x21bdbd4: mov    rbx,QWORD PTR [rax+0x10]
    0x21bdbd8: lea    rdi,[rsp+0x108]
    0x21bdbe0: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21bdbe5: mov    rcx,rax
    0x21bdbe8: xor    eax,eax
    0x21bdbea: mov    rdi,r14
    0x21bdbed: mov    rsi,rcx
    0x21bdbf0: call   rbx
    0x21bdbf2: lea    r15,[rsp+0x10b0]
    0x21bdbfa: lea    r13,[rsp+0x70]
    0x21bdbff: lea    r12,[rip+0xc6a5dc]        # 2e281e2 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x3a2>
    0x21bdc06: xor    ebp,ebp
    0x21bdc08: jmp    21bdc1d
    0x21bdc0a: mov    rdi,r13
    0x21bdc0d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21bdc12: mov    rdi,r15
    0x21bdc15: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21bdc1a: add    ebp,0x1
    0x21bdc1d: mov    rdi,QWORD PTR [rsp+0x30]
    0x21bdc22: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x21bdc27: cmp    ebp,eax
    0x21bdc29: jae    21bdcce
    0x21bdc2f: mov    rdi,QWORD PTR [rsp+0x30]
    0x21bdc34: mov    esi,ebp
    0x21bdc36: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x21bdc3b: mov    rdi,rax
    0x21bdc3e: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x21bdc43: mov    rdi,r15
    0x21bdc46: mov    rsi,rax
    0x21bdc49: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21bdc4e: mov    rdi,r13
    0x21bdc51: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21bdc56: mov    rcx,QWORD PTR [rsp+0x18]
    0x21bdc5b: mov    eax,DWORD PTR [rcx+0x28]
    0x21bdc5e: test   eax,eax
    0x21bdc60: je     21bdcad
    0x21bdc62: xor    ebx,ebx
    0x21bdc64: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21bdc70: mov    rcx,QWORD PTR [rcx+0x30]
    0x21bdc74: imul   eax,ebp
    0x21bdc77: add    eax,ebx
    0x21bdc79: lea    rdi,[rcx+rax*4]
    0x21bdc7d: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21bdc82: cvtss2sd xmm0,xmm0
    0x21bdc86: mov    al,0x1
    0x21bdc88: mov    rdi,r13
    0x21bdc8b: mov    rsi,r12
    0x21bdc8e: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x21bdc93: mov    rdi,r15
    0x21bdc96: mov    rsi,r13
    0x21bdc99: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21bdc9e: add    ebx,0x1
    0x21bdca1: mov    rcx,QWORD PTR [rsp+0x18]
    0x21bdca6: mov    eax,DWORD PTR [rcx+0x28]
    0x21bdca9: cmp    ebx,eax
    0x21bdcab: jb     21bdc70
    0x21bdcad: mov    rax,QWORD PTR [r14]
    0x21bdcb0: mov    rbx,QWORD PTR [rax+0x10]
    0x21bdcb4: mov    rdi,r15
    0x21bdcb7: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21bdcbc: mov    rcx,rax
    0x21bdcbf: xor    eax,eax
    0x21bdcc1: mov    rdi,r14
    0x21bdcc4: mov    rsi,rcx
    0x21bdcc7: call   rbx
    0x21bdcc9: jmp    21bdc0a
    0x21bdcce: lea    rdi,[rsp+0x108]
    0x21bdcd6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21bdcdb: mov    r13,QWORD PTR [rsp+0x40]
    0x21bdce0: mov    rdi,r13
    0x21bdce3: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x21bdce8: mov    r15,rax
    0x21bdceb: mov    rdi,r15
    0x21bdcee: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x21bdcf3: mov    QWORD PTR [rsp+0x108],rax
    0x21bdcfb: mov    rdi,r15
    0x21bdcfe: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x21bdd03: mov    QWORD PTR [rsp+0x10b0],rax
    0x21bdd0b: lea    rdi,[rsp+0x108]
    0x21bdd13: lea    rsi,[rsp+0x10b0]
    0x21bdd1b: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x21bdd20: test   al,al
    0x21bdd22: je     21bdd85
    0x21bdd24: lea    rbp,[rsp+0x108]
    0x21bdd2c: lea    r14,[rsp+0x10b0]
    0x21bdd34: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21bdd40: mov    rdi,r13
    0x21bdd43: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x21bdd48: mov    rbx,rax
    0x21bdd4b: mov    rdi,rbp
    0x21bdd4e: call   1e522b0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x21bdd53: mov    rdi,rbx
    0x21bdd56: mov    rsi,rax
    0x21bdd59: call   1e41660 <GameCore::Player::Units::Destroy(GameCore::Unit::Instance*)@plt>
    0x21bdd5e: mov    rdi,rbp
    0x21bdd61: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x21bdd66: mov    rdi,r15
    0x21bdd69: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x21bdd6e: mov    QWORD PTR [rsp+0x10b0],rax
    0x21bdd76: mov    rdi,rbp
    0x21bdd79: mov    rsi,r14
    0x21bdd7c: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x21bdd81: test   al,al
    0x21bdd83: jne    21bdd40
    0x21bdd85: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21bdd8a: mov    rdi,rax
    0x21bdd8d: call   1e2d7b0 <GameCore::Player::Manager::ReleaseScratchPlayer()@plt>
    0x21bdd92: movzx  edi,BYTE PTR [rsp+0x17]
    0x21bdd97: call   1f3f900 <GameCore::Reporting::Event::Enable(bool)@plt>
    0x21bdd9c: add    rsp,0x2058
    0x21bdda3: pop    rbx
    0x21bdda4: pop    r12
    0x21bdda6: pop    r13
    0x21bdda8: pop    r14
    0x21bddaa: pop    r15
    0x21bddac: pop    rbp
    0x21bddad: ret
    0x21bddae: jmp    21bde0c
    0x21bddb0: jmp    21bde2b
    0x21bddb2: jmp    21bde2b
    0x21bddb4: jmp    21bde2b
    0x21bddb6: jmp    21bde2b
    0x21bddb8: jmp    21bde2b
    0x21bddba: jmp    21bde2b
    0x21bddbc: mov    rbx,rax
    0x21bddbf: jmp    21bddfd
    0x21bddc1: jmp    21bddf0
    0x21bddc3: jmp    21bde0c
    0x21bddc5: jmp    21bde2b
    0x21bddc7: jmp    21bde2b
    0x21bddc9: jmp    21bde2b
    0x21bddcb: jmp    21bde2b
    0x21bddcd: jmp    21bde2b
    0x21bddcf: jmp    21bde2b
    0x21bddd1: jmp    21bde2b
    0x21bddd3: jmp    21bde0c
    0x21bddd5: jmp    21bde2b
    0x21bddd7: jmp    21bde2b
    0x21bddd9: jmp    21bde2b
    0x21bdddb: jmp    21bde2b
    0x21bdddd: jmp    21bde2b
    0x21bdddf: jmp    21bde2b
    0x21bdde1: jmp    21bde2b
    0x21bdde3: jmp    21bde2b
    0x21bdde5: jmp    21bde2b
    0x21bdde7: jmp    21bde2b
    0x21bdde9: jmp    21bde2b
    0x21bddeb: mov    rbx,rax
    0x21bddee: jmp    21bde3b
    0x21bddf0: mov    rbx,rax
    0x21bddf3: lea    rdi,[rsp+0x70]
    0x21bddf8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21bddfd: lea    rdi,[rsp+0x10b0]
    0x21bde05: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21bde0a: jmp    21bde0f
    0x21bde0c: mov    rbx,rax
    0x21bde0f: lea    rdi,[rsp+0x108]
    0x21bde17: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21bde1c: mov    rdi,rbx
    0x21bde1f: call   1f76d40 <_Unwind_Resume@plt>
    0x21bde24: jmp    21bde2b
    0x21bde26: mov    rbx,rax
    0x21bde29: jmp    21bde3b
    0x21bde2b: mov    rbx,rax
    0x21bde2e: lea    rdi,[rsp+0x10b0]
    0x21bde36: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x21bde3b: lea    rdi,[rsp+0x108]
    0x21bde43: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x21bde48: mov    rdi,rbx
    0x21bde4b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21bcff0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::UnitProduction
// XP2 pending 0x2134550
GameCore::AI::UnitProduction & GameCore::AI::UnitProduction::operator=(const GameCore::AI::UnitProduction &) {
    /* XP2 assembly
    0x2134550: push   r14
    0x2134552: push   rbx
    0x2134553: push   rax
    0x2134554: mov    r14,rsi
    0x2134557: mov    rbx,rdi
    0x213455a: mov    rax,QWORD PTR [r14+0x8]
    0x213455e: mov    QWORD PTR [rbx+0x8],rax
    0x2134562: lea    rdi,[rbx+0x10]
    0x2134566: lea    rsi,[r14+0x10]
    0x213456a: call   1e5eef0 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x213456f: mov    al,BYTE PTR [r14+0x28]
    0x2134573: mov    BYTE PTR [rbx+0x28],al
    0x2134576: mov    rax,rbx
    0x2134579: add    rsp,0x8
    0x213457d: pop    rbx
    0x213457e: pop    r14
    0x2134580: ret
    */
    throw "TODO: reconstruct 0x2134550";
}
// XP2 pending 0x21bde90
GameCore::AI::UnitProduction::UnitProduction() {
    /* XP2 assembly
    0x21bde90: push   rbx
    0x21bde91: mov    rbx,rdi
    0x21bde94: mov    rax,QWORD PTR [rip+0x19496d5]        # 3b07570 <vtable for GameCore::AI::UnitProduction+0xe5338>
    0x21bde9b: add    rax,0x10
    0x21bde9f: mov    QWORD PTR [rbx],rax
    0x21bdea2: mov    QWORD PTR [rbx+0x8],0x0
    0x21bdeaa: lea    rdi,[rbx+0x10]
    0x21bdeae: call   1f34320 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21bdeb3: mov    BYTE PTR [rbx+0x28],0x0
    0x21bdeb7: pop    rbx
    0x21bdeb8: ret
    */
    throw "TODO: reconstruct 0x21bde90";
}
// XP2 pending 0x21bdec0
GameCore::AI::UnitProduction::~UnitProduction() {
    /* XP2 assembly
    0x21bdec0: mov    rax,QWORD PTR [rip+0x19496a9]        # 3b07570 <vtable for GameCore::AI::UnitProduction+0xe5338>
    0x21bdec7: add    rax,0x10
    0x21bdecb: mov    QWORD PTR [rdi],rax
    0x21bdece: add    rdi,0x10
    0x21bded2: jmp    1e854a0 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x21bdec0";
}
// XP2 pending 0x21bdee0
void GameCore::AI::UnitProduction::Initialize(GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x21bdee0: mov    QWORD PTR [rdi+0x8],rsi
    0x21bdee4: ret
    */
    throw "TODO: reconstruct 0x21bdee0";
}
// XP2 pending 0x21bdef0
void GameCore::AI::UnitProduction::Uninitialize() {
    /* XP2 assembly
    0x21bdef0: mov    QWORD PTR [rdi+0x8],0x0
    0x21bdef8: ret
    */
    throw "TODO: reconstruct 0x21bdef0";
}
// XP2 pending 0x21bdf00
void GameCore::AI::UnitProduction::CalculateBestUnits() {
    /* XP2 assembly
    0x21bdf00: push   rbp
    0x21bdf01: push   r15
    0x21bdf03: push   r14
    0x21bdf05: push   r13
    0x21bdf07: push   r12
    0x21bdf09: push   rbx
    0x21bdf0a: sub    rsp,0x338
    0x21bdf11: mov    rbx,rdi
    0x21bdf14: lea    rdi,[rsp+0x50]
    0x21bdf19: call   1f34320 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21bdf1e: lea    rdi,[rip+0xc746ac]        # 2e325d1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Planning::Manager*, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0xe1>
    0x21bdf25: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21bdf2a: mov    ebp,eax
    0x21bdf2c: lea    rdi,[rip+0xc746a9]        # 2e325dc <typeinfo name for GameCore::Message::Slot<GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Planning::Manager*, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0xec>
    0x21bdf33: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21bdf38: mov    BYTE PTR [rbx+0x28],0x1
    0x21bdf3c: cmp    QWORD PTR [rbx+0x8],0x0
    0x21bdf41: je     21becca
    0x21bdf47: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21bdf4c: mov    r14,rax
    0x21bdf4f: mov    DWORD PTR [rsp+0x30],ebp
    0x21bdf53: mov    QWORD PTR [rsp+0x8],rbx
    0x21bdf58: call   1ec17a0 <GameCore::Definitions::GetUnit_XP2Definitions()@plt>
    0x21bdf5d: mov    QWORD PTR [rsp+0x20],rax
    0x21bdf62: mov    rdi,r14
    0x21bdf65: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x21bdf6a: mov    rbp,rax
    0x21bdf6d: mov    rdi,r14
    0x21bdf70: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x21bdf75: cmp    rbp,rax
    0x21bdf78: je     21be2eb
    0x21bdf7e: lea    r15,[rsp+0xa8]
    0x21bdf86: mov    QWORD PTR [rsp+0x48],r14
    0x21bdf8b: jmp    21bdfa0
    0x21bdf8d: mov    al,0x1
    0x21bdf8f: jmp    21be1c8
    0x21bdf94: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21bdfa0: mov    r13,QWORD PTR [rbp+0x0]
    0x21bdfa4: mov    rdi,r15
    0x21bdfa7: call   1eb67e0 <GameCore::AI::UnitEfficiencyInfo::UnitEfficiencyInfo()@plt>
    0x21bdfac: mov    rdi,r13
    0x21bdfaf: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x21bdfb4: mov    r12d,eax
    0x21bdfb7: mov    rdi,QWORD PTR [rsp+0x20]
    0x21bdfbc: mov    esi,r12d
    0x21bdfbf: call   1e53c00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::Find(unsigned int) const@plt>
    0x21bdfc4: mov    QWORD PTR [rsp+0x18],rax
    0x21bdfc9: mov    rbx,QWORD PTR [rsp+0x8]
    0x21bdfce: call   1ebda40 <GameCore::Rules::Units::Get()@plt>
    0x21bdfd3: mov    rdx,QWORD PTR [rbx+0x8]
    0x21bdfd7: mov    rdi,rax
    0x21bdfda: mov    esi,r12d
    0x21bdfdd: call   1e15880 <GameCore::Rules::Units::Instance::IsUnitObsolete(GameCore::UnitTypes, GameCore::Player::Instance const&)@plt>
    0x21bdfe2: mov    r14d,eax
    0x21bdfe5: mov    rdi,QWORD PTR [rbx+0x8]
    0x21bdfe9: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x21bdfee: mov    rdi,rax
    0x21bdff1: mov    esi,r12d
    0x21bdff4: call   1f7c590 <GameCore::Player::Techs::HasTechFor(GameCore::UnitTypes) const@plt>
    0x21bdff9: test   al,al
    0x21bdffb: je     21be020
    0x21bdffd: mov    rax,QWORD PTR [rsp+0x8]
    0x21be002: mov    rdi,QWORD PTR [rax+0x8]
    0x21be006: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x21be00b: mov    rdi,rax
    0x21be00e: mov    esi,r12d
    0x21be011: call   1e28400 <GameCore::Player::Culture::HasCivicsFor(GameCore::UnitTypes) const@plt>
    0x21be016: mov    ebx,eax
    0x21be018: jmp    21be022
    0x21be01a: nop    WORD PTR [rax+rax*1+0x0]
    0x21be020: xor    ebx,ebx
    0x21be022: mov    rax,QWORD PTR [rsp+0x8]
    0x21be027: mov    rdi,QWORD PTR [rax+0x8]
    0x21be02b: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21be030: mov    rdi,rax
    0x21be033: mov    esi,r12d
    0x21be036: call   1f9e690 <GameCore::Player::Units::CanEverTrain(GameCore::UnitTypes) const@plt>
    0x21be03b: test   al,al
    0x21be03d: je     21be2c9
    0x21be043: test   r14b,r14b
    0x21be046: je     21be069
    0x21be048: mov    rax,QWORD PTR [rsp+0x8]
    0x21be04d: mov    rdi,QWORD PTR [rax+0x8]
    0x21be051: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21be056: mov    rdi,rax
    0x21be059: mov    esi,r12d
    0x21be05c: call   1e04780 <GameCore::Player::Units::GetNumUnitsOfType(GameCore::UnitTypes) const@plt>
    0x21be061: test   eax,eax
    0x21be063: jle    21be2c9
    0x21be069: test   bl,bl
    0x21be06b: jne    21be092
    0x21be06d: mov    rax,QWORD PTR [rsp+0x8]
    0x21be072: mov    rdi,QWORD PTR [rax+0x8]
    0x21be076: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21be07b: lea    rdi,[rax+0x168]
    0x21be082: mov    esi,r12d
    0x21be085: call   1f65c80 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::Dispatch(GameCore::UnitTypes)@plt>
    0x21be08a: test   al,al
    0x21be08c: je     21be2c9
    0x21be092: mov    DWORD PTR [rsp+0xa8],r12d
    0x21be09a: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x21be09f: mov    rdi,rax
    0x21be0a2: call   1e96d40 <GameCore::Game::GlobalParameters::COMBAT_MAX_HIT_POINTS() const@plt>
    0x21be0a7: mov    DWORD PTR [rsp+0xac],eax
    0x21be0ae: mov    BYTE PTR [rsp+0xb0],r14b
    0x21be0b6: mov    rdi,r13
    0x21be0b9: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x21be0be: mov    cl,0x1
    0x21be0c0: test   eax,eax
    0x21be0c2: jg     21be0d1
    0x21be0c4: mov    rdi,r13
    0x21be0c7: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x21be0cc: test   eax,eax
    0x21be0ce: setg   cl
    0x21be0d1: mov    BYTE PTR [rsp+0xb1],cl
    0x21be0d8: mov    rdi,r13
    0x21be0db: call   1f5fe00 <GameCore::Definition::Unit::GetDomainHash() const@plt>
    0x21be0e0: cmp    eax,DWORD PTR [rsp+0x30]
    0x21be0e4: sete   BYTE PTR [rsp+0xb2]
    0x21be0ec: mov    rdi,r13
    0x21be0ef: call   1e7efb0 <GameCore::Definition::Unit::IsZoneOfControl() const@plt>
    0x21be0f4: mov    BYTE PTR [rsp+0xb3],al
    0x21be0fb: mov    rdi,r13
    0x21be0fe: call   1e58c70 <GameCore::Definition::Unit::GetTraitReference() const@plt>
    0x21be103: test   rax,rax
    0x21be106: setne  BYTE PTR [rsp+0xb4]
    0x21be10e: mov    rdi,r13
    0x21be111: call   1f31340 <GameCore::Definition::Unit::GetPseudoYieldReference() const@plt>
    0x21be116: test   rax,rax
    0x21be119: mov    rbx,QWORD PTR [rsp+0x8]
    0x21be11e: je     21be13e
    0x21be120: mov    rdi,r13
    0x21be123: call   1f31340 <GameCore::Definition::Unit::GetPseudoYieldReference() const@plt>
    0x21be128: mov    rdi,rax
    0x21be12b: call   1f413b0 <GameCore::Definition::PseudoYield::GetCollectionIndex() const@plt>
    0x21be130: mov    rcx,QWORD PTR [rip+0x194a991]        # 3b08ac8 <GameCore::PSEUDOYIELD_UNIT_COMBAT-0xf7c48>
    0x21be137: cmp    eax,DWORD PTR [rcx]
    0x21be139: setne  al
    0x21be13c: jmp    21be140
    0x21be13e: xor    eax,eax
    0x21be140: mov    BYTE PTR [rsp+0xb5],al
    0x21be147: mov    rdi,QWORD PTR [rbx+0x8]
    0x21be14b: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x21be150: mov    rdi,rax
    0x21be153: mov    esi,r12d
    0x21be156: call   1f7c590 <GameCore::Player::Techs::HasTechFor(GameCore::UnitTypes) const@plt>
    0x21be15b: test   al,al
    0x21be15d: je     21be1c6
    0x21be15f: mov    rax,QWORD PTR [rsp+0x8]
    0x21be164: mov    rdi,QWORD PTR [rax+0x8]
    0x21be168: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x21be16d: mov    rdi,rax
    0x21be170: mov    esi,r12d
    0x21be173: call   1e28400 <GameCore::Player::Culture::HasCivicsFor(GameCore::UnitTypes) const@plt>
    0x21be178: test   al,al
    0x21be17a: je     21be1c6
    0x21be17c: mov    rdi,r13
    0x21be17f: call   1e2a040 <GameCore::Definition::Unit::GetStrategicResourceReference() const@plt>
    0x21be184: test   rax,rax
    0x21be187: je     21bdf8d
    0x21be18d: mov    rax,QWORD PTR [rsp+0x8]
    0x21be192: mov    rdi,QWORD PTR [rax+0x8]
    0x21be196: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x21be19b: mov    rbx,rax
    0x21be19e: mov    rdi,r13
    0x21be1a1: call   1e2a040 <GameCore::Definition::Unit::GetStrategicResourceReference() const@plt>
    0x21be1a6: mov    rdi,rax
    0x21be1a9: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x21be1ae: xor    edx,edx
    0x21be1b0: mov    ecx,0x1
    0x21be1b5: mov    rdi,rbx
    0x21be1b8: mov    esi,eax
    0x21be1ba: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x21be1bf: test   eax,eax
    0x21be1c1: setg   al
    0x21be1c4: jmp    21be1c8
    0x21be1c6: xor    eax,eax
    0x21be1c8: mov    BYTE PTR [rsp+0xb6],al
    0x21be1cf: mov    rdi,r13
    0x21be1d2: call   1f994f0 <GameCore::Definition::Unit::GetBaseMoves() const@plt>
    0x21be1d7: mov    DWORD PTR [rsp+0xb8],eax
    0x21be1de: mov    rdi,r13
    0x21be1e1: call   1e52790 <GameCore::Definition::Unit::GetRange() const@plt>
    0x21be1e6: mov    DWORD PTR [rsp+0xbc],eax
    0x21be1ed: mov    rdi,r13
    0x21be1f0: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x21be1f5: mov    ebx,eax
    0x21be1f7: mov    rdi,r13
    0x21be1fa: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x21be1ff: cmp    ebx,eax
    0x21be201: lea    r14,[rsp+0x210]
    0x21be209: mov    rdi,r13
    0x21be20c: jle    21be215
    0x21be20e: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x21be213: jmp    21be21a
    0x21be215: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x21be21a: mov    DWORD PTR [rsp+0xc0],eax
    0x21be221: mov    rdi,r13
    0x21be224: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x21be229: mov    DWORD PTR [rsp+0xc4],eax
    0x21be230: xor    esi,esi
    0x21be232: lea    rdi,[rsp+0x208]
    0x21be23a: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21be23f: xor    esi,esi
    0x21be241: lea    rdi,[rsp+0xd8]
    0x21be249: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21be24e: xor    esi,esi
    0x21be250: lea    rdi,[rsp+0xd4]
    0x21be258: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21be25d: xor    esi,esi
    0x21be25f: mov    rdi,r14
    0x21be262: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21be267: mov    r12,r15
    0x21be26a: mov    esi,0x40
    0x21be26f: lea    rdi,[rsp+0xe0]
    0x21be277: mov    rdx,r14
    0x21be27a: call   1e87b00 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x21be27f: mov    rbx,QWORD PTR [rsp+0x18]
    0x21be284: test   rbx,rbx
    0x21be287: je     21be2bc
    0x21be289: mov    rdi,rbx
    0x21be28c: call   1ed23b0 <GameCore::Definition::Unit_XP2::GetResourceReference() const@plt>
    0x21be291: test   rax,rax
    0x21be294: je     21be2bc
    0x21be296: mov    rdi,rbx
    0x21be299: call   1ed23b0 <GameCore::Definition::Unit_XP2::GetResourceReference() const@plt>
    0x21be29e: mov    rdi,rax
    0x21be2a1: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x21be2a6: mov    DWORD PTR [rsp+0xcc],eax
    0x21be2ad: mov    rdi,rbx
    0x21be2b0: call   1e21900 <GameCore::Definition::Unit_XP2::GetResourceMaintenanceAmount() const@plt>
    0x21be2b5: mov    DWORD PTR [rsp+0xd0],eax
    0x21be2bc: lea    rdi,[rsp+0x50]
    0x21be2c1: mov    rsi,r12
    0x21be2c4: call   1e986a0 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::UnitEfficiencyInfo const&)@plt>
    0x21be2c9: mov    rdi,r15
    0x21be2cc: call   1f2d100 <GameCore::AI::UnitEfficiencyInfo::~UnitEfficiencyInfo()@plt>
    0x21be2d1: add    rbp,0x8
    0x21be2d5: mov    r14,QWORD PTR [rsp+0x48]
    0x21be2da: mov    rdi,r14
    0x21be2dd: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x21be2e2: cmp    rbp,rax
    0x21be2e5: jne    21bdfa0
    0x21be2eb: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21be2f0: mov    rdi,rax
    0x21be2f3: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x21be2f8: mov    r15d,eax
    0x21be2fb: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21be300: mov    rdi,rax
    0x21be303: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21be308: mov    rdi,rax
    0x21be30b: call   1ede3e0 <GameCore::AI::GlobalAi::GetUnitEfficiencyManager() const@plt>
    0x21be310: mov    rbp,rax
    0x21be313: mov    rbx,QWORD PTR [rsp+0x8]
    0x21be318: mov    rdi,QWORD PTR [rbx+0x8]
    0x21be31c: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21be321: mov    rdi,rax
    0x21be324: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x21be329: mov    QWORD PTR [rsp+0x20],rax
    0x21be32e: lea    rdi,[rsp+0xa8]
    0x21be336: call   1ee6960 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::Vector()@plt>
    0x21be33b: mov    DWORD PTR [rsp+0x210],0x0
    0x21be346: lea    rdi,[rsp+0xa8]
    0x21be34e: lea    rdx,[rsp+0x210]
    0x21be356: mov    esi,0x40
    0x21be35b: call   1ef3840 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x21be360: lea    rdi,[rsp+0x210]
    0x21be368: call   1ee6960 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::Vector()@plt>
    0x21be36d: mov    DWORD PTR [rsp],0x0
    0x21be374: lea    rdi,[rsp+0x210]
    0x21be37c: mov    rdx,rsp
    0x21be37f: mov    esi,0x40
    0x21be384: call   1ef3840 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x21be389: test   r15d,r15d
    0x21be38c: je     21be3b0
    0x21be38e: mov    QWORD PTR [rsp+0x80],rbp
    0x21be396: mov    rbp,QWORD PTR [rip+0x194a72b]        # 3b08ac8 <GameCore::PSEUDOYIELD_UNIT_COMBAT-0xf7c48>
    0x21be39d: xor    r12d,r12d
    0x21be3a0: mov    DWORD PTR [rsp+0x14],0x0
    0x21be3a8: xor    r13d,r13d
    0x21be3ab: jmp    21be490
    0x21be3b0: mov    DWORD PTR [rsp+0x14],0x0
    0x21be3b8: lea    rdi,[rsp+0x50]
    0x21be3bd: call   1eefa80 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21be3c2: mov    rbp,rax
    0x21be3c5: lea    rdi,[rsp+0x50]
    0x21be3ca: call   1eac150 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21be3cf: mov    rbx,rax
    0x21be3d2: cmp    rbp,rbx
    0x21be3d5: je     21be460
    0x21be3db: sub    rbx,rbp
    0x21be3de: add    rbp,0x38
    0x21be3e2: mov    r14,rsp
    0x21be3e5: lea    r15,[rsp+0x210]
    0x21be3ed: nop    DWORD PTR [rax]
    0x21be3f0: lea    rdi,[rbp-0x8]
    0x21be3f4: mov    esi,0x1
    0x21be3f9: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21be3fe: lea    rdi,[rbp-0xc]
    0x21be402: mov    esi,0x1
    0x21be407: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21be40c: mov    esi,0x1
    0x21be411: mov    rdi,r14
    0x21be414: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21be419: mov    esi,0x40
    0x21be41e: mov    rdi,rbp
    0x21be421: mov    rdx,r14
    0x21be424: call   1e87b00 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x21be429: mov    DWORD PTR [rsp],0x1
    0x21be430: mov    esi,0x40
    0x21be435: mov    rdi,r15
    0x21be438: mov    rdx,r14
    0x21be43b: call   1ef3840 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x21be440: add    rbp,0x168
    0x21be447: add    rbx,0xfffffffffffffe98
    0x21be44e: jne    21be3f0
    0x21be450: mov    DWORD PTR [rsp+0x14],0x1
    0x21be458: mov    r12d,0x1
    0x21be45e: jmp    21be463
    0x21be460: xor    r12d,r12d
    0x21be463: mov    rbx,QWORD PTR [rsp+0x8]
    0x21be468: jmp    21be7e6
    0x21be46d: mov    rbx,QWORD PTR [rsp+0x8]
    0x21be472: mov    r14,QWORD PTR [rsp+0x48]
    0x21be477: mov    r12d,DWORD PTR [rsp+0x10]
    0x21be47c: mov    r15d,DWORD PTR [rsp+0x2c]
    0x21be481: jmp    21be7ba
    0x21be486: cs nop WORD PTR [rax+rax*1+0x0]
    0x21be490: mov    rdi,r14
    0x21be493: mov    esi,r13d
    0x21be496: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x21be49b: mov    rdi,rax
    0x21be49e: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x21be4a3: test   eax,eax
    0x21be4a5: je     21be7d0
    0x21be4ab: call   1ebda40 <GameCore::Rules::Units::Get()@plt>
    0x21be4b0: mov    rdx,QWORD PTR [rbx+0x8]
    0x21be4b4: mov    rdi,rax
    0x21be4b7: mov    esi,r13d
    0x21be4ba: call   1e15880 <GameCore::Rules::Units::Instance::IsUnitObsolete(GameCore::UnitTypes, GameCore::Player::Instance const&)@plt>
    0x21be4bf: test   al,al
    0x21be4c1: jne    21be7d0
    0x21be4c7: mov    rdi,r14
    0x21be4ca: mov    esi,r13d
    0x21be4cd: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x21be4d2: mov    rdi,rax
    0x21be4d5: call   1f31340 <GameCore::Definition::Unit::GetPseudoYieldReference() const@plt>
    0x21be4da: test   rax,rax
    0x21be4dd: je     21be501
    0x21be4df: mov    rdi,r14
    0x21be4e2: mov    esi,r13d
    0x21be4e5: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x21be4ea: mov    rdi,rax
    0x21be4ed: call   1f31340 <GameCore::Definition::Unit::GetPseudoYieldReference() const@plt>
    0x21be4f2: mov    rdi,rax
    0x21be4f5: call   1f413b0 <GameCore::Definition::PseudoYield::GetCollectionIndex() const@plt>
    0x21be4fa: cmp    eax,DWORD PTR [rbp+0x0]
    0x21be4fd: jne    21be509
    0x21be4ff: jmp    21be523
    0x21be501: mov    eax,DWORD PTR [rbp+0x0]
    0x21be504: cmp    eax,DWORD PTR [rbp+0x0]
    0x21be507: je     21be523
    0x21be509: mov    rcx,QWORD PTR [rip+0x1961d50]        # 3b20260 <GameCore::PSEUDOYIELD_UNIT_NAVAL_COMBAT-0xe04b4>
    0x21be510: cmp    eax,DWORD PTR [rcx]
    0x21be512: je     21be523
    0x21be514: mov    rcx,QWORD PTR [rip+0x19487f5]        # 3b06d10 <GameCore::PSEUDOYIELD_UNIT_AIR_COMBAT-0xf9a08>
    0x21be51b: cmp    eax,DWORD PTR [rcx]
    0x21be51d: jne    21be7d0
    0x21be523: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21be528: mov    DWORD PTR [rsp+0x10],r12d
    0x21be52d: mov    rdi,rax
    0x21be530: call   1e9b910 <GameCore::Player::Manager::GetAliveIDs() const@plt>
    0x21be535: mov    rbx,rax
    0x21be538: mov    rdi,rbx
    0x21be53b: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21be540: mov    rbp,rax
    0x21be543: mov    rdi,rbx
    0x21be546: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21be54b: mov    QWORD PTR [rsp+0x30],rax
    0x21be550: cmp    rbp,rax
    0x21be553: je     21be7b0
    0x21be559: mov    DWORD PTR [rsp+0x2c],r15d
    0x21be55e: mov    QWORD PTR [rsp+0x48],r14
    0x21be563: mov    DWORD PTR [rsp+0x18],0x0
    0x21be56b: xor    r15d,r15d
    0x21be56e: xchg   ax,ax
    0x21be570: mov    r14d,DWORD PTR [rbp+0x0]
    0x21be574: mov    rax,QWORD PTR [rsp+0x8]
    0x21be579: mov    rdi,QWORD PTR [rax+0x8]
    0x21be57d: mov    esi,r14d
    0x21be580: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x21be585: mov    ebx,eax
    0x21be587: mov    rdi,QWORD PTR [rsp+0x20]
    0x21be58c: mov    esi,r14d
    0x21be58f: mov    edx,r13d
    0x21be592: call   1f01810 <GameCore::AI::CivKnowledge::GetNumKnownUnits(GameCore::PlayerTypes, GameCore::UnitTypes) const@plt>
    0x21be597: mov    r12d,eax
    0x21be59a: movsxd rsi,r14d
    0x21be59d: add    DWORD PTR [rsp+0x18],r12d
    0x21be5a2: lea    rdi,[rsp+0xa8]
    0x21be5aa: call   1f6a050 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x21be5af: mov    DWORD PTR [rax],r12d
    0x21be5b2: test   bl,bl
    0x21be5b4: mov    eax,0x0
    0x21be5b9: cmove  r12d,eax
    0x21be5bd: add    r15d,r12d
    0x21be5c0: add    rbp,0x4
    0x21be5c4: cmp    QWORD PTR [rsp+0x30],rbp
    0x21be5c9: jne    21be570
    0x21be5cb: cmp    DWORD PTR [rsp+0x18],0x0
    0x21be5d0: jle    21be46d
    0x21be5d6: lea    rbp,[rsp+0xa8]
    0x21be5de: mov    rdi,rbp
    0x21be5e1: call   1e3e120 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::begin()@plt>
    0x21be5e6: mov    rbx,rax
    0x21be5e9: mov    rdi,rbp
    0x21be5ec: call   1f319b0 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::end()@plt>
    0x21be5f1: mov    rbp,rax
    0x21be5f4: lea    r12,[rsp+0x210]
    0x21be5fc: mov    rdi,r12
    0x21be5ff: call   1e3e120 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::begin()@plt>
    0x21be604: mov    r14,rax
    0x21be607: mov    rdi,r12
    0x21be60a: call   1e3e120 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::begin()@plt>
    0x21be60f: cmp    rbx,rbp
    0x21be612: je     21be633
    0x21be614: sub    rbp,rbx
    0x21be617: xor    ecx,ecx
    0x21be619: nop    DWORD PTR [rax+0x0]
    0x21be620: mov    edx,DWORD PTR [r14+rcx*1]
    0x21be624: add    edx,DWORD PTR [rbx+rcx*1]
    0x21be627: mov    DWORD PTR [rax+rcx*1],edx
    0x21be62a: add    rcx,0x4
    0x21be62e: cmp    rbp,rcx
    0x21be631: jne    21be620
    0x21be633: lea    rbx,[rsp+0x50]
    0x21be638: mov    rdi,rbx
    0x21be63b: call   1eefa80 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21be640: mov    rbp,rax
    0x21be643: mov    r12d,DWORD PTR [rsp+0x10]
    0x21be648: add    r12d,DWORD PTR [rsp+0x18]
    0x21be64d: add    DWORD PTR [rsp+0x14],r15d
    0x21be652: mov    rdi,rbx
    0x21be655: call   1eac150 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21be65a: cmp    rbp,rax
    0x21be65d: mov    r14,QWORD PTR [rsp+0x48]
    0x21be662: mov    DWORD PTR [rsp+0x10],r12d
    0x21be667: je     21be7a4
    0x21be66d: mov    ecx,DWORD PTR [rbp+0x0]
    0x21be670: mov    rdi,rsp
    0x21be673: mov    rsi,QWORD PTR [rsp+0x80]
    0x21be67b: mov    edx,r13d
    0x21be67e: call   1e670a0 <GameCore::AI::UnitEfficiencyManager::GetEfficiency(GameCore::UnitTypes, GameCore::UnitTypes) const@plt>
    0x21be683: mov    QWORD PTR [rsp+0x40],rbp
    0x21be688: lea    rbx,[rsp+0x28]
    0x21be68d: mov    rdi,rbx
    0x21be690: mov    esi,DWORD PTR [rsp+0x18]
    0x21be694: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21be699: lea    rbp,[rsp+0x38]
    0x21be69e: mov    rdi,rbp
    0x21be6a1: mov    rsi,rsp
    0x21be6a4: mov    rdx,rbx
    0x21be6a7: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21be6ac: mov    rax,QWORD PTR [rsp+0x40]
    0x21be6b1: lea    rdi,[rax+0x30]
    0x21be6b5: mov    rsi,rbp
    0x21be6b8: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21be6bd: mov    rdi,rbx
    0x21be6c0: mov    esi,r15d
    0x21be6c3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21be6c8: mov    rdi,rbp
    0x21be6cb: mov    rsi,rsp
    0x21be6ce: mov    rdx,rbx
    0x21be6d1: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21be6d6: mov    rax,QWORD PTR [rsp+0x40]
    0x21be6db: lea    rdi,[rax+0x2c]
    0x21be6df: mov    rsi,rbp
    0x21be6e2: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21be6e7: lea    r12,[rsp+0xa8]
    0x21be6ef: mov    rdi,r12
    0x21be6f2: call   1e58cf0 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::size() const@plt>
    0x21be6f7: test   eax,eax
    0x21be6f9: je     21be780
    0x21be6ff: mov    rax,QWORD PTR [rsp+0x40]
    0x21be704: lea    rax,[rax+0x38]
    0x21be708: mov    QWORD PTR [rsp+0x30],rax
    0x21be70d: xor    ebx,ebx
    0x21be70f: nop
    0x21be710: mov    rdi,r12
    0x21be713: mov    rsi,rbx
    0x21be716: call   1f6a050 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x21be71b: cmp    DWORD PTR [rax],0x0
    0x21be71e: jle    21be76d
    0x21be720: mov    rdi,r12
    0x21be723: mov    rsi,rbx
    0x21be726: call   1f6a050 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x21be72b: mov    esi,DWORD PTR [rax]
    0x21be72d: lea    rbp,[rsp+0x28]
    0x21be732: mov    rdi,rbp
    0x21be735: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21be73a: lea    r12,[rsp+0x38]
    0x21be73f: mov    rdi,r12
    0x21be742: mov    rsi,rsp
    0x21be745: mov    rdx,rbp
    0x21be748: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21be74d: mov    rdi,QWORD PTR [rsp+0x30]
    0x21be752: mov    rsi,rbx
    0x21be755: call   1ef32e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x21be75a: mov    rdi,rax
    0x21be75d: mov    rsi,r12
    0x21be760: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21be765: lea    r12,[rsp+0xa8]
    0x21be76d: add    rbx,0x1
    0x21be771: mov    rdi,r12
    0x21be774: call   1e58cf0 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::size() const@plt>
    0x21be779: mov    eax,eax
    0x21be77b: cmp    rbx,rax
    0x21be77e: jb     21be710
    0x21be780: mov    rbp,QWORD PTR [rsp+0x40]
    0x21be785: add    rbp,0x168
    0x21be78c: lea    rdi,[rsp+0x50]
    0x21be791: call   1eac150 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21be796: cmp    rbp,rax
    0x21be799: mov    r12d,DWORD PTR [rsp+0x10]
    0x21be79e: jne    21be66d
    0x21be7a4: mov    rbx,QWORD PTR [rsp+0x8]
    0x21be7a9: mov    r15d,DWORD PTR [rsp+0x2c]
    0x21be7ae: jmp    21be7ba
    0x21be7b0: mov    rbx,QWORD PTR [rsp+0x8]
    0x21be7b5: mov    r12d,DWORD PTR [rsp+0x10]
    0x21be7ba: mov    rbp,QWORD PTR [rip+0x194a307]        # 3b08ac8 <GameCore::PSEUDOYIELD_UNIT_COMBAT-0xf7c48>
    0x21be7c1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21be7d0: add    r13d,0x1
    0x21be7d4: cmp    r13d,r15d
    0x21be7d7: jb     21be490
    0x21be7dd: test   r12d,r12d
    0x21be7e0: je     21be3b8
    0x21be7e6: lea    rdi,[rsp+0x50]
    0x21be7eb: call   1eefa80 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21be7f0: mov    r13,rax
    0x21be7f3: lea    rdi,[rsp+0x50]
    0x21be7f8: call   1eac150 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21be7fd: mov    QWORD PTR [rsp+0x18],rax
    0x21be802: cmp    r13,rax
    0x21be805: je     21beb7e
    0x21be80b: lea    r15,[rsp+0x38]
    0x21be810: lea    rbp,[rsp+0x78]
    0x21be815: lea    r14,[rsp+0x28]
    0x21be81a: mov    DWORD PTR [rsp+0x10],r12d
    0x21be81f: mov    rdi,QWORD PTR [rbx+0x8]
    0x21be823: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21be828: mov    esi,DWORD PTR [r13+0x0]
    0x21be82c: mov    rdi,rax
    0x21be82f: call   1e30680 <GameCore::Player::Units::GetCost(GameCore::UnitTypes) const@plt>
    0x21be834: mov    rdi,r15
    0x21be837: mov    esi,eax
    0x21be839: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21be83e: mov    rdi,QWORD PTR [rbx+0x8]
    0x21be842: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21be847: mov    edx,DWORD PTR [r13+0x0]
    0x21be84b: mov    rdi,rbp
    0x21be84e: mov    rsi,rax
    0x21be851: call   1f39020 <GameCore::Player::Units::GetUnitProductionMultiplier(GameCore::UnitTypes) const@plt>
    0x21be856: mov    rdi,QWORD PTR [rbx+0x8]
    0x21be85a: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21be85f: mov    esi,DWORD PTR [r13+0x0]
    0x21be863: mov    rdi,rax
    0x21be866: call   1ed98d0 <GameCore::Player::Units::GetExtraUnitCopy(GameCore::UnitTypes) const@plt>
    0x21be86b: add    eax,0x1
    0x21be86e: mov    rdi,r14
    0x21be871: mov    esi,eax
    0x21be873: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21be878: mov    rdi,rsp
    0x21be87b: mov    rsi,rbp
    0x21be87e: mov    rdx,r14
    0x21be881: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21be886: mov    rdi,r15
    0x21be889: mov    rbx,rsp
    0x21be88c: mov    rsi,rbx
    0x21be88f: call   1eeff40 <FixedPointT<8u>::operator/=(FixedPointT<8u> const&)@plt>
    0x21be894: cmp    BYTE PTR [r13+0xb],0x0
    0x21be899: jne    21be8c3
    0x21be89b: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x21be8a0: mov    rdi,rax
    0x21be8a3: call   1e63a20 <GameCore::Game::GlobalParameters::AI_ZONE_OF_CONTROL_DISCOUNT() const@plt>
    0x21be8a8: addss  xmm0,DWORD PTR [rip+0xc3c3bc]        # 2dfac6c <_fini+0xc98>
    0x21be8b0: mov    rdi,rbx
    0x21be8b3: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21be8b8: mov    rdi,r15
    0x21be8bb: mov    rsi,rbx
    0x21be8be: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21be8c3: xor    esi,esi
    0x21be8c5: mov    rdi,rbx
    0x21be8c8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21be8cd: lea    rdi,[r13+0x30]
    0x21be8d1: mov    QWORD PTR [rsp+0x20],rdi
    0x21be8d6: mov    rsi,rbx
    0x21be8d9: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21be8de: test   al,al
    0x21be8e0: je     21bea1a
    0x21be8e6: lea    rbp,[rsp+0xa0]
    0x21be8ee: mov    rdi,rbp
    0x21be8f1: mov    r14,rbx
    0x21be8f4: mov    r12d,DWORD PTR [rsp+0x10]
    0x21be8f9: mov    esi,r12d
    0x21be8fc: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21be901: mov    rbx,QWORD PTR [rsp+0x20]
    0x21be906: mov    rdi,r14
    0x21be909: mov    rsi,rbp
    0x21be90c: mov    rdx,rbx
    0x21be90f: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x21be914: lea    rdi,[r13+0x160]
    0x21be91b: mov    rsi,r14
    0x21be91e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21be923: lea    rbp,[rsp+0x98]
    0x21be92b: mov    rdi,rbp
    0x21be92e: mov    esi,r12d
    0x21be931: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21be936: mov    rdi,r14
    0x21be939: mov    rsi,rbp
    0x21be93c: mov    rdx,rbx
    0x21be93f: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x21be944: mov    rdi,rbx
    0x21be947: mov    rsi,r14
    0x21be94a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21be94f: cmp    DWORD PTR [rsp+0x14],0x0
    0x21be954: jle    21be9a6
    0x21be956: xor    esi,esi
    0x21be958: mov    rbx,rsp
    0x21be95b: mov    rdi,rbx
    0x21be95e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21be963: lea    r15,[r13+0x2c]
    0x21be967: mov    rdi,r15
    0x21be96a: mov    rsi,rbx
    0x21be96d: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21be972: test   al,al
    0x21be974: je     21be9a6
    0x21be976: lea    rbx,[rsp+0x90]
    0x21be97e: mov    rdi,rbx
    0x21be981: mov    esi,DWORD PTR [rsp+0x14]
    0x21be985: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21be98a: mov    r14,rsp
    0x21be98d: mov    rdi,r14
    0x21be990: mov    rsi,rbx
    0x21be993: mov    rdx,r15
    0x21be996: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x21be99b: mov    rdi,r15
    0x21be99e: mov    rsi,r14
    0x21be9a1: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21be9a6: lea    rbp,[rsp+0x210]
    0x21be9ae: mov    rdi,rbp
    0x21be9b1: call   1e3e120 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::begin()@plt>
    0x21be9b6: mov    rbx,rax
    0x21be9b9: mov    rdi,rbp
    0x21be9bc: call   1f319b0 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::end()@plt>
    0x21be9c1: mov    r15,rax
    0x21be9c4: lea    rbp,[r13+0x38]
    0x21be9c8: mov    rdi,rbp
    0x21be9cb: call   1f6ed10 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::begin()@plt>
    0x21be9d0: mov    r14,rax
    0x21be9d3: mov    rdi,rbp
    0x21be9d6: call   1f6ed10 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::begin()@plt>
    0x21be9db: mov    r12,rax
    0x21be9de: cmp    rbx,r15
    0x21be9e1: mov    rbp,rsp
    0x21be9e4: je     21bea1a
    0x21be9e6: cs nop WORD PTR [rax+rax*1+0x0]
    0x21be9f0: mov    rdi,rbp
    0x21be9f3: mov    rsi,rbx
    0x21be9f6: mov    rdx,r14
    0x21be9f9: call   21c0140 <GameCore::AI::UnitProduction::CalculateBestUnits()::$_0::operator()(int const&, FixedPointT<8u> const&) const>
    0x21be9fe: mov    rdi,r12
    0x21bea01: mov    rsi,rbp
    0x21bea04: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21bea09: add    rbx,0x4
    0x21bea0d: add    r14,0x4
    0x21bea11: add    r12,0x4
    0x21bea15: cmp    r15,rbx
    0x21bea18: jne    21be9f0
    0x21bea1a: cmp    BYTE PTR [r13+0xc],0x0
    0x21bea1f: mov    rbx,QWORD PTR [rsp+0x8]
    0x21bea24: lea    r14,[rsp+0x28]
    0x21bea29: je     21bea86
    0x21bea2b: mov    r15,rsp
    0x21bea2e: mov    rdi,r15
    0x21bea31: movss  xmm0,DWORD PTR [rip+0xc73b47]        # 2e32580 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Planning::Manager*, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x90>
    0x21bea39: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21bea3e: lea    rdi,[r13+0x160]
    0x21bea45: mov    rsi,r15
    0x21bea48: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21bea4d: mov    rdi,r15
    0x21bea50: movss  xmm0,DWORD PTR [rip+0xc73b28]        # 2e32580 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Planning::Manager*, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x90>
    0x21bea58: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21bea5d: mov    rdi,QWORD PTR [rsp+0x20]
    0x21bea62: mov    rsi,r15
    0x21bea65: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21bea6a: mov    rdi,r15
    0x21bea6d: movss  xmm0,DWORD PTR [rip+0xc73b0b]        # 2e32580 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Planning::Manager*, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x90>
    0x21bea75: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21bea7a: lea    rdi,[r13+0x2c]
    0x21bea7e: mov    rsi,r15
    0x21bea81: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21bea86: cmp    DWORD PTR [r13+0x24],0xffffffff
    0x21bea8b: lea    r15,[rsp+0x88]
    0x21bea93: je     21beb62
    0x21bea99: mov    rdi,QWORD PTR [rbx+0x8]
    0x21bea9d: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x21beaa2: mov    rbx,rax
    0x21beaa5: mov    edx,DWORD PTR [r13+0x24]
    0x21beaa9: lea    rdi,[rsp+0x70]
    0x21beaae: mov    rsi,rbx
    0x21beab1: call   1f9cd70 <GameCore::Player::Resources::GetResourceAccumulationPerTurn(GameCore::ResourceTypes) const@plt>
    0x21beab6: mov    edx,DWORD PTR [r13+0x24]
    0x21beaba: mov    rdi,r14
    0x21beabd: mov    rsi,rbx
    0x21beac0: call   1e9de50 <GameCore::Player::Resources::GetUnitResourceDemandPerTurn(GameCore::ResourceTypes) const@plt>
    0x21beac5: mov    rdi,rsp
    0x21beac8: lea    rsi,[rsp+0x70]
    0x21beacd: mov    rdx,r14
    0x21bead0: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21bead5: mov    esi,DWORD PTR [r13+0x28]
    0x21bead9: mov    rdi,r14
    0x21beadc: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21beae1: mov    rdi,rsp
    0x21beae4: mov    rsi,r14
    0x21beae7: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21beaec: test   al,al
    0x21beaee: mov    rbx,QWORD PTR [rsp+0x8]
    0x21beaf3: je     21beb62
    0x21beaf5: lea    rdi,[rsp+0x68]
    0x21beafa: mov    rsi,rsp
    0x21beafd: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x21beb02: mov    esi,DWORD PTR [r13+0x28]
    0x21beb06: mov    rdi,r15
    0x21beb09: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21beb0e: mov    rdi,r14
    0x21beb11: lea    rsi,[rsp+0x68]
    0x21beb16: mov    rdx,r15
    0x21beb19: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21beb1e: mov    esi,0x1
    0x21beb23: mov    rdi,r15
    0x21beb26: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21beb2b: mov    rdi,r14
    0x21beb2e: mov    rsi,r15
    0x21beb31: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21beb36: test   al,al
    0x21beb38: je     21beb62
    0x21beb3a: lea    rdi,[r13+0x160]
    0x21beb41: mov    rsi,r14
    0x21beb44: call   1eeff40 <FixedPointT<8u>::operator/=(FixedPointT<8u> const&)@plt>
    0x21beb49: mov    rdi,QWORD PTR [rsp+0x20]
    0x21beb4e: mov    rsi,r14
    0x21beb51: call   1eeff40 <FixedPointT<8u>::operator/=(FixedPointT<8u> const&)@plt>
    0x21beb56: lea    rdi,[r13+0x2c]
    0x21beb5a: mov    rsi,r14
    0x21beb5d: call   1eeff40 <FixedPointT<8u>::operator/=(FixedPointT<8u> const&)@plt>
    0x21beb62: add    r13,0x168
    0x21beb69: cmp    r13,QWORD PTR [rsp+0x18]
    0x21beb6e: lea    rbp,[rsp+0x78]
    0x21beb73: lea    r15,[rsp+0x38]
    0x21beb78: jne    21be81f
    0x21beb7e: mov    rdi,QWORD PTR [rbx+0x8]
    0x21beb82: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21beb87: mov    r14,rax
    0x21beb8a: mov    rdi,r14
    0x21beb8d: call   1e0ea10 <GameCore::Player::Units::Begin() const@plt>
    0x21beb92: mov    QWORD PTR [rsp],rax
    0x21beb96: mov    r12,rsp
    0x21beb99: lea    r15,[rsp+0x38]
    0x21beb9e: lea    r13,[rsp+0x50]
    0x21beba3: jmp    21bebb8
    0x21beba5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21bebb0: mov    rdi,r12
    0x21bebb3: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21bebb8: mov    rdi,r14
    0x21bebbb: call   1f92020 <GameCore::Player::Units::End() const@plt>
    0x21bebc0: mov    QWORD PTR [rsp+0x38],rax
    0x21bebc5: mov    rdi,r12
    0x21bebc8: mov    rsi,r15
    0x21bebcb: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21bebd0: test   al,al
    0x21bebd2: je     21bec1f
    0x21bebd4: mov    rdi,r12
    0x21bebd7: call   1fa62c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x21bebdc: mov    rdi,rax
    0x21bebdf: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x21bebe4: mov    ebx,eax
    0x21bebe6: mov    rdi,r13
    0x21bebe9: call   1eefa80 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21bebee: mov    rbp,rax
    0x21bebf1: jmp    21bec07
    0x21bebf3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21bec00: add    rbp,0x168
    0x21bec07: mov    rdi,r13
    0x21bec0a: call   1eac150 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21bec0f: cmp    rbp,rax
    0x21bec12: je     21bebb0
    0x21bec14: cmp    DWORD PTR [rbp+0x0],ebx
    0x21bec17: jne    21bec00
    0x21bec19: add    DWORD PTR [rbp+0x20],0x1
    0x21bec1d: jmp    21bebb0
    0x21bec1f: lea    rdi,[rsp+0x50]
    0x21bec24: call   1eefa80 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21bec29: mov    r14,rax
    0x21bec2c: lea    rdi,[rsp+0x50]
    0x21bec31: call   1eac150 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21bec36: mov    r15,rax
    0x21bec39: mov    rax,QWORD PTR [rip+0x195d448]        # 3b1c088 <GameCore::AI::UnitProduction::OffenseSort(GameCore::AI::UnitEfficiencyInfo const&, GameCore::AI::UnitEfficiencyInfo const&)+0x195d298>
    0x21bec40: mov    QWORD PTR [rsp],rax
    0x21bec44: mov    rax,r15
    0x21bec47: sub    rax,r14
    0x21bec4a: mov    rcx,rax
    0x21bec4d: sar    rcx,0x3
    0x21bec51: movabs rbx,0x4fa4fa4fa4fa4fa5
    0x21bec5b: imul   rbx,rcx
    0x21bec5f: test   rax,rax
    0x21bec62: jle    21bec74
    0x21bec64: mov    rdi,rbx
    0x21bec67: call   1efc840 <std::__1::pair<GameCore::AI::UnitEfficiencyInfo*, long> std::__1::get_temporary_buffer<GameCore::AI::UnitEfficiencyInfo>(long)@plt>
    0x21bec6c: mov    rbp,rax
    0x21bec6f: mov    r9,rdx
    0x21bec72: jmp    21bec79
    0x21bec74: xor    ebp,ebp
    0x21bec76: xor    r9d,r9d
    0x21bec79: mov    rdx,rsp
    0x21bec7c: mov    rdi,r14
    0x21bec7f: mov    rsi,r15
    0x21bec82: mov    rcx,rbx
    0x21bec85: mov    r8,rbp
    0x21bec88: call   1efecd0 <void std::__1::__stable_sort<bool (*&)(GameCore::AI::UnitEfficiencyInfo const&, GameCore::AI::UnitEfficiencyInfo const&), GameCore::AI::UnitEfficiencyInfo*>(GameCore::AI::UnitEfficiencyInfo*, GameCore::AI::UnitEfficiencyInfo*, bool (*&)(GameCore::AI::UnitEfficiencyInfo const&, GameCore::AI::UnitEfficiencyInfo const&), std::__1::iterator_traits<GameCore::AI::UnitEfficiencyInfo*>::difference_type, std::__1::iterator_traits<GameCore::AI::UnitEfficiencyInfo*>::value_type*, long)@plt>
    0x21bec8d: test   rbp,rbp
    0x21bec90: mov    rbx,QWORD PTR [rsp+0x8]
    0x21bec95: je     21bec9f
    0x21bec97: mov    rdi,rbp
    0x21bec9a: call   1e79f60 <operator delete(void*)@plt>
    0x21bec9f: add    rbx,0x10
    0x21beca3: lea    rsi,[rsp+0x50]
    0x21beca8: mov    rdi,rbx
    0x21becab: call   1e5eef0 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21becb0: lea    rdi,[rsp+0x210]
    0x21becb8: call   1ea5e90 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::~Vector()@plt>
    0x21becbd: lea    rdi,[rsp+0xa8]
    0x21becc5: call   1ea5e90 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::~Vector()@plt>
    0x21becca: lea    rdi,[rsp+0x50]
    0x21beccf: call   1e854a0 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21becd4: add    rsp,0x338
    0x21becdb: pop    rbx
    0x21becdc: pop    r12
    0x21becde: pop    r13
    0x21bece0: pop    r14
    0x21bece2: pop    r15
    0x21bece4: pop    rbp
    0x21bece5: ret
    0x21bece6: mov    rbx,rax
    0x21bece9: test   rbp,rbp
    0x21becec: je     21bed9f
    0x21becf2: mov    rdi,rbp
    0x21becf5: call   1e79f60 <operator delete(void*)@plt>
    0x21becfa: jmp    21bed9f
    0x21becff: jmp    21bed9c
    0x21bed04: jmp    21bed9c
    0x21bed09: jmp    21bed9c
    0x21bed0e: jmp    21bed9c
    0x21bed13: jmp    21bed9c
    0x21bed18: mov    rbx,rax
    0x21bed1b: jmp    21bedac
    0x21bed20: mov    rbx,rax
    0x21bed23: jmp    21bedac
    0x21bed28: mov    rbx,rax
    0x21bed2b: jmp    21bedd4
    0x21bed30: mov    rbx,rax
    0x21bed33: jmp    21bedd4
    0x21bed38: mov    rbx,rax
    0x21bed3b: jmp    21bedd4
    0x21bed40: mov    rbx,rax
    0x21bed43: jmp    21bedd4
    0x21bed48: mov    rbx,rax
    0x21bed4b: jmp    21bedd4
    0x21bed50: mov    rbx,rax
    0x21bed53: jmp    21bedd4
    0x21bed55: mov    rbx,rax
    0x21bed58: jmp    21bedd4
    0x21bed5a: jmp    21bed9c
    0x21bed5c: jmp    21bed9c
    0x21bed5e: jmp    21bed9c
    0x21bed60: jmp    21bed9c
    0x21bed62: jmp    21bed9c
    0x21bed64: jmp    21bed9c
    0x21bed66: jmp    21bed9c
    0x21bed68: jmp    21bed9c
    0x21bed6a: jmp    21bed9c
    0x21bed6c: jmp    21bed9c
    0x21bed6e: jmp    21bed9c
    0x21bed70: jmp    21bed9c
    0x21bed72: jmp    21bed9c
    0x21bed74: jmp    21bed9c
    0x21bed76: jmp    21bed9c
    0x21bed78: jmp    21bed9c
    0x21bed7a: jmp    21bed9c
    0x21bed7c: jmp    21bed9c
    0x21bed7e: jmp    21bed9c
    0x21bed80: jmp    21bed9c
    0x21bed82: jmp    21bed9c
    0x21bed84: jmp    21bed9c
    0x21bed86: jmp    21bed9c
    0x21bed88: jmp    21bed9c
    0x21bed8a: jmp    21bed9c
    0x21bed8c: jmp    21bed9c
    0x21bed8e: jmp    21bed9c
    0x21bed90: jmp    21bed9c
    0x21bed92: jmp    21bed9c
    0x21bed94: jmp    21bedc4
    0x21bed96: jmp    21bed9c
    0x21bed98: jmp    21bed9c
    0x21bed9a: jmp    21bed9c
    0x21bed9c: mov    rbx,rax
    0x21bed9f: lea    rdi,[rsp+0x210]
    0x21beda7: call   1ea5e90 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::~Vector()@plt>
    0x21bedac: lea    rdi,[rsp+0xa8]
    0x21bedb4: call   1ea5e90 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::~Vector()@plt>
    0x21bedb9: jmp    21bedd4
    0x21bedbb: jmp    21bedc4
    0x21bedbd: mov    rbx,rax
    0x21bedc0: jmp    21bedd4
    0x21bedc2: jmp    21bedc4
    0x21bedc4: mov    rbx,rax
    0x21bedc7: lea    rdi,[rsp+0xa8]
    0x21bedcf: call   1f2d100 <GameCore::AI::UnitEfficiencyInfo::~UnitEfficiencyInfo()@plt>
    0x21bedd4: lea    rdi,[rsp+0x50]
    0x21bedd9: call   1e854a0 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21bedde: mov    rdi,rbx
    0x21bede1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21bdf00";
}
// XP2 pending 0x21bee70
void GameCore::AI::UnitProduction::Reset() {
    /* XP2 assembly
    0x21bee70: mov    BYTE PTR [rdi+0x28],0x0
    0x21bee74: ret
    */
    throw "TODO: reconstruct 0x21bee70";
}
// XP2 pending 0x21bee80
bool GameCore::AI::UnitProduction::IsReady() const {
    /* XP2 assembly
    0x21bee80: cmp    BYTE PTR [rdi+0x28],0x0
    0x21bee84: je     21bee9a
    0x21bee86: push   rax
    0x21bee87: add    rdi,0x10
    0x21bee8b: call   1e341b0 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21bee90: test   eax,eax
    0x21bee92: setne  al
    0x21bee95: add    rsp,0x8
    0x21bee99: ret
    0x21bee9a: xor    eax,eax
    0x21bee9c: ret
    */
    throw "TODO: reconstruct 0x21bee80";
}
// XP2 pending 0x21bf5b0
GameCore::UnitTypes GameCore::AI::UnitProduction::GetBestUnitWith(GameCore::UnitAITypes unitType) const {
    /* XP2 assembly
    0x21bf5b0: push   rbp
    0x21bf5b1: push   r15
    0x21bf5b3: push   r14
    0x21bf5b5: push   r13
    0x21bf5b7: push   r12
    0x21bf5b9: push   rbx
    0x21bf5ba: sub    rsp,0x68
    0x21bf5be: mov    r12d,esi
    0x21bf5c1: mov    rbx,rdi
    0x21bf5c4: lea    rbp,[rsp+0x38]
    0x21bf5c9: mov    rdi,rbp
    0x21bf5cc: call   1f2fa60 <GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::WeightedVector()@plt>
    0x21bf5d1: add    rbx,0x10
    0x21bf5d5: mov    rdi,rbx
    0x21bf5d8: call   1e341b0 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21bf5dd: mov    rdi,rbp
    0x21bf5e0: mov    esi,eax
    0x21bf5e2: call   1f43db0 <GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::reserve(unsigned int)@plt>
    0x21bf5e7: lea    rdi,[rsp+0x18]
    0x21bf5ec: mov    esi,0xffffffff
    0x21bf5f1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bf5f6: lea    rdi,[rsp+0x10]
    0x21bf5fb: mov    r15d,0xffffffff
    0x21bf601: mov    esi,0xffffffff
    0x21bf606: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bf60b: mov    rdi,rbx
    0x21bf60e: call   1f8e780 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21bf613: mov    rbp,rax
    0x21bf616: mov    rdi,rbx
    0x21bf619: call   1eab030 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21bf61e: mov    rbx,rax
    0x21bf621: cmp    rbp,rbx
    0x21bf624: je     21bf740
    0x21bf62a: mov    r15d,0xffffffff
    0x21bf630: lea    r13,[rsp+0x30]
    0x21bf635: lea    r14,[rsp+0x28]
    0x21bf63a: mov    QWORD PTR [rsp+0x20],rbx
    0x21bf63f: nop
    0x21bf640: cmp    BYTE PTR [rbp+0xe],0x0
    0x21bf644: je     21bf730
    0x21bf64a: mov    edi,DWORD PTR [rbp+0x0]
    0x21bf64d: mov    esi,r12d
    0x21bf650: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x21bf655: test   al,al
    0x21bf657: je     21bf730
    0x21bf65d: lea    rsi,[rbp+0x30]
    0x21bf661: mov    rdi,r13
    0x21bf664: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21bf669: lea    rsi,[rbp+0x2c]
    0x21bf66d: lea    rdi,[rsp+0x8]
    0x21bf672: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21bf677: cmp    r12d,0x2
    0x21bf67b: jne    21bf6cb
    0x21bf67d: mov    eax,r15d
    0x21bf680: mov    r15d,r12d
    0x21bf683: mov    rbx,r13
    0x21bf686: mov    r12d,eax
    0x21bf689: mov    esi,DWORD PTR [rbp+0x10]
    0x21bf68c: mov    r13,r14
    0x21bf68f: mov    rdi,r13
    0x21bf692: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bf697: mov    rdi,rbx
    0x21bf69a: mov    rsi,r13
    0x21bf69d: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21bf6a2: mov    esi,DWORD PTR [rbp+0x10]
    0x21bf6a5: mov    rdi,r13
    0x21bf6a8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bf6ad: lea    rdi,[rsp+0x8]
    0x21bf6b2: mov    rsi,r13
    0x21bf6b5: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21bf6ba: mov    eax,r12d
    0x21bf6bd: mov    r13,rbx
    0x21bf6c0: mov    r12d,r15d
    0x21bf6c3: mov    r15d,eax
    0x21bf6c6: mov    rbx,QWORD PTR [rsp+0x20]
    0x21bf6cb: mov    rdi,r13
    0x21bf6ce: lea    rsi,[rsp+0x18]
    0x21bf6d3: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21bf6d8: test   al,al
    0x21bf6da: je     21bf730
    0x21bf6dc: lea    rdi,[rsp+0x8]
    0x21bf6e1: lea    rsi,[rsp+0x10]
    0x21bf6e6: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21bf6eb: test   al,al
    0x21bf6ed: je     21bf730
    0x21bf6ef: mov    r15d,DWORD PTR [rbp+0x0]
    0x21bf6f3: mov    edx,0x1
    0x21bf6f8: lea    rdi,[rsp+0x38]
    0x21bf6fd: mov    rsi,rbp
    0x21bf700: call   1f14d90 <GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::push_back(GameCore::UnitTypes const&, int)@plt>
    0x21bf705: lea    rdi,[rsp+0x18]
    0x21bf70a: mov    rsi,r13
    0x21bf70d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21bf712: lea    rdi,[rsp+0x10]
    0x21bf717: lea    rsi,[rsp+0x8]
    0x21bf71c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21bf721: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21bf730: add    rbp,0x168
    0x21bf737: cmp    rbx,rbp
    0x21bf73a: jne    21bf640
    0x21bf740: lea    rdi,[rsp+0x38]
    0x21bf745: call   1e6a210 <GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::size() const@plt>
    0x21bf74a: cmp    eax,0x1
    0x21bf74d: je     21bf765
    0x21bf74f: lea    rdi,[rsp+0x38]
    0x21bf754: call   1e6a210 <GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::size() const@plt>
    0x21bf759: cmp    eax,0x1
    0x21bf75c: mov    eax,0xffffffff
    0x21bf761: cmovle r15d,eax
    0x21bf765: lea    rdi,[rsp+0x38]
    0x21bf76a: call   1f0d280 <GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::~WeightedVector()@plt>
    0x21bf76f: mov    eax,r15d
    0x21bf772: add    rsp,0x68
    0x21bf776: pop    rbx
    0x21bf777: pop    r12
    0x21bf779: pop    r13
    0x21bf77b: pop    r14
    0x21bf77d: pop    r15
    0x21bf77f: pop    rbp
    0x21bf780: ret
    0x21bf781: jmp    21bf78f
    0x21bf783: jmp    21bf78f
    0x21bf785: jmp    21bf78f
    0x21bf787: jmp    21bf78f
    0x21bf789: jmp    21bf78f
    0x21bf78b: jmp    21bf78f
    0x21bf78d: jmp    21bf78f
    0x21bf78f: mov    rbx,rax
    0x21bf792: lea    rdi,[rsp+0x38]
    0x21bf797: call   1f0d280 <GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::~WeightedVector()@plt>
    0x21bf79c: mov    rdi,rbx
    0x21bf79f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21bf5b0";
}
// XP2 pending 0x21bfb80
GameCore::UnitTypes GameCore::AI::UnitProduction::GetBestUnitWith(GameCore::UnitAITypes unitType1, GameCore::UnitAITypes unitType2) const {
    /* XP2 assembly
    0x21bfb80: push   rbp
    0x21bfb81: push   r15
    0x21bfb83: push   r14
    0x21bfb85: push   r13
    0x21bfb87: push   r12
    0x21bfb89: push   rbx
    0x21bfb8a: sub    rsp,0x18
    0x21bfb8e: mov    r14d,edx
    0x21bfb91: mov    r15d,esi
    0x21bfb94: mov    rbp,rdi
    0x21bfb97: add    rbp,0x10
    0x21bfb9b: lea    rdi,[rsp+0x8]
    0x21bfba0: movss  xmm0,DWORD PTR [rip+0xc68324]        # 2e27ecc <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x8c>
    0x21bfba8: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21bfbad: mov    rdi,rbp
    0x21bfbb0: call   1f8e780 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21bfbb5: mov    rbx,rax
    0x21bfbb8: mov    rdi,rbp
    0x21bfbbb: call   1eab030 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21bfbc0: mov    rbp,rax
    0x21bfbc3: cmp    rbx,rbp
    0x21bfbc6: je     21bfc62
    0x21bfbcc: sub    rbp,rbx
    0x21bfbcf: add    rbx,0x2c
    0x21bfbd3: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x21bfbdb: lea    r12,[rsp+0x10]
    0x21bfbe0: lea    r13,[rsp+0x8]
    0x21bfbe5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21bfbf0: cmp    BYTE PTR [rbx-0x1e],0x0
    0x21bfbf4: je     21bfc50
    0x21bfbf6: xor    esi,esi
    0x21bfbf8: mov    rdi,r12
    0x21bfbfb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bfc00: mov    rdi,r13
    0x21bfc03: mov    rsi,r12
    0x21bfc06: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21bfc0b: test   al,al
    0x21bfc0d: jne    21bfc1e
    0x21bfc0f: mov    rdi,rbx
    0x21bfc12: mov    rsi,r13
    0x21bfc15: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21bfc1a: test   al,al
    0x21bfc1c: je     21bfc50
    0x21bfc1e: mov    edi,DWORD PTR [rbx-0x2c]
    0x21bfc21: mov    esi,r15d
    0x21bfc24: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x21bfc29: test   al,al
    0x21bfc2b: je     21bfc50
    0x21bfc2d: mov    edi,DWORD PTR [rbx-0x2c]
    0x21bfc30: mov    esi,r14d
    0x21bfc33: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x21bfc38: test   al,al
    0x21bfc3a: je     21bfc50
    0x21bfc3c: mov    rdi,r13
    0x21bfc3f: mov    rsi,rbx
    0x21bfc42: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21bfc47: mov    eax,DWORD PTR [rbx-0x2c]
    0x21bfc4a: mov    DWORD PTR [rsp+0x4],eax
    0x21bfc4e: xchg   ax,ax
    0x21bfc50: add    rbx,0x168
    0x21bfc57: add    rbp,0xfffffffffffffe98
    0x21bfc5e: jne    21bfbf0
    0x21bfc60: jmp    21bfc6a
    0x21bfc62: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x21bfc6a: mov    eax,DWORD PTR [rsp+0x4]
    0x21bfc6e: add    rsp,0x18
    0x21bfc72: pop    rbx
    0x21bfc73: pop    r12
    0x21bfc75: pop    r13
    0x21bfc77: pop    r14
    0x21bfc79: pop    r15
    0x21bfc7b: pop    rbp
    0x21bfc7c: ret
    */
    throw "TODO: reconstruct 0x21bfb80";
}
// XP2 pending 0x21beea0
GameCore::UnitTypes GameCore::AI::UnitProduction::GetBestUnitWith(Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > desiredUnitTagHash, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > forbiddenUnitTagHash, GameCore::PlayerTypes enemy) const {
    /* XP2 assembly
    0x21beea0: push   rbp
    0x21beea1: push   r15
    0x21beea3: push   r14
    0x21beea5: push   r13
    0x21beea7: push   r12
    0x21beea9: push   rbx
    0x21beeaa: sub    rsp,0xc8
    0x21beeb1: mov    r15d,ecx
    0x21beeb4: mov    r12,rdx
    0x21beeb7: mov    r14,rsi
    0x21beeba: mov    rbx,rdi
    0x21beebd: lea    rbp,[rsp+0x98]
    0x21beec5: mov    rdi,rbp
    0x21beec8: call   1f2fa60 <GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::WeightedVector()@plt>
    0x21beecd: mov    QWORD PTR [rsp+0x78],rbx
    0x21beed2: lea    rbx,[rbx+0x10]
    0x21beed6: mov    rdi,rbx
    0x21beed9: call   1e341b0 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21beede: mov    rdi,rbp
    0x21beee1: mov    esi,eax
    0x21beee3: call   1f43db0 <GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::reserve(unsigned int)@plt>
    0x21beee8: lea    rdi,[rsp+0x60]
    0x21beeed: call   1ef33f0 <Types::Vector<GameCore::UnitAITypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21beef2: lea    rdi,[rsp+0x80]
    0x21beefa: call   1ef33f0 <Types::Vector<GameCore::UnitAITypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21beeff: mov    QWORD PTR [rsp+0x20],r12
    0x21bef04: call   1ebab60 <GameCore::Definitions::GetUnitAiTypeDefinitions()@plt>
    0x21bef09: mov    r13,rax
    0x21bef0c: mov    QWORD PTR [rsp+0x10],rbx
    0x21bef11: mov    DWORD PTR [rsp+0x4],r15d
    0x21bef16: mov    rdi,r14
    0x21bef19: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21bef1e: mov    rbp,rax
    0x21bef21: mov    rdi,r14
    0x21bef24: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21bef29: mov    QWORD PTR [rsp+0x8],rax
    0x21bef2e: cmp    rbp,rax
    0x21bef31: je     21befc5
    0x21bef37: lea    r12,[rsp+0x28]
    0x21bef3c: mov    rbx,rsp
    0x21bef3f: nop
    0x21bef40: mov    rdi,r13
    0x21bef43: call   1f5ad50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::begin() const@plt>
    0x21bef48: mov    r14,rax
    0x21bef4b: mov    rdi,r13
    0x21bef4e: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x21bef53: mov    r15,rax
    0x21bef56: mov    eax,DWORD PTR [rbp+0x0]
    0x21bef59: mov    DWORD PTR [rsp],eax
    0x21bef5c: cmp    r14,r15
    0x21bef5f: je     21bef90
    0x21bef61: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21bef70: mov    rax,QWORD PTR [r14]
    0x21bef73: mov    QWORD PTR [rsp+0x28],rax
    0x21bef78: mov    rdi,rbx
    0x21bef7b: mov    rsi,r12
    0x21bef7e: call   21c01a0 <GameCore::AI::UnitProduction::GetBestUnitWith(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::PlayerTypes) const::$_1::operator()(GameCore::Definition::UnitAiType const* const&) const>
    0x21bef83: test   al,al
    0x21bef85: jne    21bef90
    0x21bef87: add    r14,0x8
    0x21bef8b: cmp    r15,r14
    0x21bef8e: jne    21bef70
    0x21bef90: mov    rdi,r13
    0x21bef93: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x21bef98: cmp    r14,rax
    0x21bef9b: je     21befb6
    0x21bef9d: mov    rdi,QWORD PTR [r14]
    0x21befa0: call   1e85010 <GameCore::Definition::UnitAiType::GetCollectionIndex() const@plt>
    0x21befa5: mov    DWORD PTR [rsp+0x28],eax
    0x21befa9: lea    rdi,[rsp+0x60]
    0x21befae: mov    rsi,r12
    0x21befb1: call   1f1cac0 <Types::Vector<GameCore::UnitAITypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::UnitAITypes&&)@plt>
    0x21befb6: add    rbp,0x4
    0x21befba: cmp    rbp,QWORD PTR [rsp+0x8]
    0x21befbf: jne    21bef40
    0x21befc5: mov    rbx,QWORD PTR [rsp+0x20]
    0x21befca: mov    rdi,rbx
    0x21befcd: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21befd2: mov    rbp,rax
    0x21befd5: mov    rdi,rbx
    0x21befd8: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21befdd: mov    QWORD PTR [rsp+0x8],rax
    0x21befe2: cmp    rbp,rax
    0x21befe5: je     21bf088
    0x21befeb: lea    rbx,[rsp+0x28]
    0x21beff0: mov    r12,rsp
    0x21beff3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21bf000: mov    rdi,r13
    0x21bf003: call   1f5ad50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::begin() const@plt>
    0x21bf008: mov    r14,rax
    0x21bf00b: mov    rdi,r13
    0x21bf00e: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x21bf013: mov    r15,rax
    0x21bf016: mov    eax,DWORD PTR [rbp+0x0]
    0x21bf019: mov    DWORD PTR [rsp],eax
    0x21bf01c: cmp    r14,r15
    0x21bf01f: je     21bf050
    0x21bf021: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21bf030: mov    rax,QWORD PTR [r14]
    0x21bf033: mov    QWORD PTR [rsp+0x28],rax
    0x21bf038: mov    rdi,r12
    0x21bf03b: mov    rsi,rbx
    0x21bf03e: call   21c01c0 <GameCore::AI::UnitProduction::GetBestUnitWith(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::PlayerTypes) const::$_2::operator()(GameCore::Definition::UnitAiType const* const&) const>
    0x21bf043: test   al,al
    0x21bf045: jne    21bf050
    0x21bf047: add    r14,0x8
    0x21bf04b: cmp    r15,r14
    0x21bf04e: jne    21bf030
    0x21bf050: mov    rdi,r13
    0x21bf053: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x21bf058: cmp    r14,rax
    0x21bf05b: je     21bf079
    0x21bf05d: mov    rdi,QWORD PTR [r14]
    0x21bf060: call   1e85010 <GameCore::Definition::UnitAiType::GetCollectionIndex() const@plt>
    0x21bf065: mov    DWORD PTR [rsp+0x28],eax
    0x21bf069: lea    rdi,[rsp+0x80]
    0x21bf071: mov    rsi,rbx
    0x21bf074: call   1f1cac0 <Types::Vector<GameCore::UnitAITypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::UnitAITypes&&)@plt>
    0x21bf079: add    rbp,0x4
    0x21bf07d: cmp    rbp,QWORD PTR [rsp+0x8]
    0x21bf082: jne    21bf000
    0x21bf088: lea    rdi,[rsp+0x28]
    0x21bf08d: mov    rsi,QWORD PTR [rsp+0x10]
    0x21bf092: call   1f1ae10 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21bf097: lea    rdi,[rsp+0x28]
    0x21bf09c: call   1eefa80 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21bf0a1: mov    rbx,rax
    0x21bf0a4: mov    ebp,DWORD PTR [rsp+0x4]
    0x21bf0a8: lea    rdi,[rsp+0x28]
    0x21bf0ad: call   1eac150 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21bf0b2: mov    rdi,rbx
    0x21bf0b5: mov    rsi,rax
    0x21bf0b8: mov    edx,ebp
    0x21bf0ba: call   21bf470 <void ASL::StdLib::Sort::sort<GameCore::AI::UnitEfficiencyInfo*, GameCore::AI::UnitProduction::GetBestUnitWith(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::PlayerTypes) const::$_3>(GameCore::AI::UnitEfficiencyInfo*, GameCore::AI::UnitEfficiencyInfo*, GameCore::AI::UnitProduction::GetBestUnitWith(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::PlayerTypes) const::$_3)>
    0x21bf0bf: mov    rdi,rsp
    0x21bf0c2: mov    esi,0xffffffff
    0x21bf0c7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bf0cc: lea    rdi,[rsp+0x18]
    0x21bf0d1: mov    esi,0xffffffff
    0x21bf0d6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bf0db: lea    rdi,[rsp+0x28]
    0x21bf0e0: call   1eefa80 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21bf0e5: mov    r12,rax
    0x21bf0e8: lea    rdi,[rsp+0x28]
    0x21bf0ed: call   1eac150 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21bf0f2: mov    r14,rax
    0x21bf0f5: mov    ebp,0xffffffff
    0x21bf0fa: cmp    r12,r14
    0x21bf0fd: je     21bf390
    0x21bf103: mov    DWORD PTR [rsp+0x4],0x0
    0x21bf10b: lea    r15,[rsp+0x60]
    0x21bf110: mov    QWORD PTR [rsp+0x20],r14
    0x21bf115: jmp    21bf120
    0x21bf117: mov    r14b,0x1
    0x21bf11a: jmp    21bf17e
    0x21bf11c: nop    DWORD PTR [rax+0x0]
    0x21bf120: cmp    BYTE PTR [r12+0xe],0x0
    0x21bf126: je     21bf380
    0x21bf12c: cmp    BYTE PTR [r12+0x8],0x0
    0x21bf132: jne    21bf380
    0x21bf138: mov    rdi,r15
    0x21bf13b: call   1ee77b0 <Types::Vector<GameCore::UnitAITypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21bf140: mov    rbx,rax
    0x21bf143: mov    rdi,r15
    0x21bf146: call   1e56a10 <Types::Vector<GameCore::UnitAITypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21bf14b: mov    r13,rax
    0x21bf14e: cmp    rbx,r13
    0x21bf151: je     21bf178
    0x21bf153: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21bf160: mov    edi,DWORD PTR [r12]
    0x21bf164: mov    esi,DWORD PTR [rbx]
    0x21bf166: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x21bf16b: test   al,al
    0x21bf16d: jne    21bf1ca
    0x21bf16f: add    rbx,0x4
    0x21bf173: cmp    r13,rbx
    0x21bf176: jne    21bf160
    0x21bf178: mov    r15d,ebp
    0x21bf17b: xor    r14d,r14d
    0x21bf17e: mov    DWORD PTR [rsp+0x10],0x0
    0x21bf186: lea    rbp,[rsp+0x80]
    0x21bf18e: mov    rdi,rbp
    0x21bf191: call   1ee77b0 <Types::Vector<GameCore::UnitAITypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21bf196: mov    rbx,rax
    0x21bf199: mov    rdi,rbp
    0x21bf19c: call   1e56a10 <Types::Vector<GameCore::UnitAITypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21bf1a1: mov    rbp,rax
    0x21bf1a4: mov    r13b,0x1
    0x21bf1a7: cmp    rbx,rbp
    0x21bf1aa: je     21bf234
    0x21bf1b0: mov    edi,DWORD PTR [r12]
    0x21bf1b4: mov    esi,DWORD PTR [rbx]
    0x21bf1b6: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x21bf1bb: test   al,al
    0x21bf1bd: jne    21bf231
    0x21bf1bf: add    rbx,0x4
    0x21bf1c3: cmp    rbp,rbx
    0x21bf1c6: jne    21bf1b0
    0x21bf1c8: jmp    21bf234
    0x21bf1ca: mov    r15d,ebp
    0x21bf1cd: call   1ebab60 <GameCore::Definitions::GetUnitAiTypeDefinitions()@plt>
    0x21bf1d2: lea    rbp,[rsp+0x50]
    0x21bf1d7: mov    esi,DWORD PTR [rbx]
    0x21bf1d9: mov    rdi,rax
    0x21bf1dc: call   1f6bc20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::At(unsigned int) const@plt>
    0x21bf1e1: mov    rdi,rbp
    0x21bf1e4: mov    rsi,rax
    0x21bf1e7: call   1fb0940 <GameCore::Definition::UnitAiType::IsPriority() const@plt>
    0x21bf1ec: mov    rdi,rbp
    0x21bf1ef: call   1e6fe30 <GameCore::Optional<bool>::IsValid() const@plt>
    0x21bf1f4: test   al,al
    0x21bf1f6: je     21bf117
    0x21bf1fc: call   1ebab60 <GameCore::Definitions::GetUnitAiTypeDefinitions()@plt>
    0x21bf201: lea    rbp,[rsp+0x40]
    0x21bf206: mov    esi,DWORD PTR [rbx]
    0x21bf208: mov    rdi,rax
    0x21bf20b: call   1f6bc20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::At(unsigned int) const@plt>
    0x21bf210: mov    rdi,rbp
    0x21bf213: mov    rsi,rax
    0x21bf216: call   1fb0940 <GameCore::Definition::UnitAiType::IsPriority() const@plt>
    0x21bf21b: mov    rdi,rbp
    0x21bf21e: call   1e752d0 <GameCore::Optional<bool>::Get()@plt>
    0x21bf223: mov    al,BYTE PTR [rax]
    0x21bf225: mov    DWORD PTR [rsp+0x10],eax
    0x21bf229: mov    r14b,0x1
    0x21bf22c: jmp    21bf186
    0x21bf231: xor    r13d,r13d
    0x21bf234: test   r14b,r14b
    0x21bf237: mov    DWORD PTR [rsp+0x8],r15d
    0x21bf23c: lea    rbp,[rsp+0x40]
    0x21bf241: je     21bf36a
    0x21bf247: test   r13b,r13b
    0x21bf24a: mov    r14,QWORD PTR [rsp+0x20]
    0x21bf24f: lea    r15,[rsp+0x60]
    0x21bf254: je     21bf374
    0x21bf25a: test   BYTE PTR [rsp+0x4],0x1
    0x21bf25f: lea    rbx,[rsp+0x50]
    0x21bf264: je     21bf271
    0x21bf266: cmp    BYTE PTR [rsp+0x10],0x0
    0x21bf26b: je     21bf374
    0x21bf271: cmp    DWORD PTR [r12+0x24],0xffffffff
    0x21bf277: je     21bf2e3
    0x21bf279: mov    rax,QWORD PTR [rsp+0x78]
    0x21bf27e: mov    rdi,QWORD PTR [rax+0x8]
    0x21bf282: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x21bf287: mov    r13,rax
    0x21bf28a: mov    edx,DWORD PTR [r12+0x24]
    0x21bf28f: lea    rdi,[rsp+0x58]
    0x21bf294: mov    rsi,r13
    0x21bf297: call   1f9cd70 <GameCore::Player::Resources::GetResourceAccumulationPerTurn(GameCore::ResourceTypes) const@plt>
    0x21bf29c: mov    edx,DWORD PTR [r12+0x24]
    0x21bf2a1: lea    rdi,[rsp+0x48]
    0x21bf2a6: mov    rsi,r13
    0x21bf2a9: call   1e9de50 <GameCore::Player::Resources::GetUnitResourceDemandPerTurn(GameCore::ResourceTypes) const@plt>
    0x21bf2ae: mov    edx,DWORD PTR [r12+0x24]
    0x21bf2b3: mov    rdi,rbp
    0x21bf2b6: mov    rsi,r13
    0x21bf2b9: call   1e757e0 <GameCore::Player::Resources::GetPowerResourceDemandPerTurn(GameCore::ResourceTypes) const@plt>
    0x21bf2be: mov    rdi,rbx
    0x21bf2c1: lea    rsi,[rsp+0x48]
    0x21bf2c6: mov    rdx,rbp
    0x21bf2c9: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21bf2ce: lea    rdi,[rsp+0x58]
    0x21bf2d3: mov    rsi,rbx
    0x21bf2d6: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x21bf2db: test   al,al
    0x21bf2dd: jne    21bf374
    0x21bf2e3: lea    rsi,[r12+0x30]
    0x21bf2e8: mov    rdi,rbx
    0x21bf2eb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21bf2f0: lea    rsi,[r12+0x2c]
    0x21bf2f5: mov    rdi,rbp
    0x21bf2f8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21bf2fd: test   BYTE PTR [rsp+0x4],0x1
    0x21bf302: jne    21bf30b
    0x21bf304: cmp    BYTE PTR [rsp+0x10],0x0
    0x21bf309: jne    21bf32b
    0x21bf30b: mov    rdi,rbx
    0x21bf30e: mov    rsi,rsp
    0x21bf311: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21bf316: test   al,al
    0x21bf318: je     21bf374
    0x21bf31a: mov    rdi,rbp
    0x21bf31d: lea    rsi,[rsp+0x18]
    0x21bf322: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21bf327: test   al,al
    0x21bf329: je     21bf374
    0x21bf32b: mov    eax,DWORD PTR [r12]
    0x21bf32f: mov    DWORD PTR [rsp+0x8],eax
    0x21bf333: mov    edx,0x1
    0x21bf338: lea    rdi,[rsp+0x98]
    0x21bf340: mov    rsi,r12
    0x21bf343: call   1f14d90 <GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::push_back(GameCore::UnitTypes const&, int)@plt>
    0x21bf348: mov    rdi,rsp
    0x21bf34b: mov    rsi,rbx
    0x21bf34e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21bf353: lea    rdi,[rsp+0x18]
    0x21bf358: mov    rsi,rbp
    0x21bf35b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21bf360: mov    eax,DWORD PTR [rsp+0x10]
    0x21bf364: mov    DWORD PTR [rsp+0x4],eax
    0x21bf368: jmp    21bf374
    0x21bf36a: mov    r14,QWORD PTR [rsp+0x20]
    0x21bf36f: lea    r15,[rsp+0x60]
    0x21bf374: mov    ebp,DWORD PTR [rsp+0x8]
    0x21bf378: nop    DWORD PTR [rax+rax*1+0x0]
    0x21bf380: add    r12,0x168
    0x21bf387: cmp    r12,r14
    0x21bf38a: jne    21bf120
    0x21bf390: lea    rdi,[rsp+0x98]
    0x21bf398: call   1e6a210 <GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::size() const@plt>
    0x21bf39d: cmp    eax,0x1
    0x21bf3a0: je     21bf3ba
    0x21bf3a2: lea    rdi,[rsp+0x98]
    0x21bf3aa: call   1e6a210 <GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::size() const@plt>
    0x21bf3af: cmp    eax,0x1
    0x21bf3b2: mov    eax,0xffffffff
    0x21bf3b7: cmovle ebp,eax
    0x21bf3ba: lea    rdi,[rsp+0x28]
    0x21bf3bf: call   1e854a0 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21bf3c4: lea    rdi,[rsp+0x80]
    0x21bf3cc: call   1f80130 <Types::Vector<GameCore::UnitAITypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21bf3d1: lea    rdi,[rsp+0x60]
    0x21bf3d6: call   1f80130 <Types::Vector<GameCore::UnitAITypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21bf3db: lea    rdi,[rsp+0x98]
    0x21bf3e3: call   1f0d280 <GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::~WeightedVector()@plt>
    0x21bf3e8: mov    eax,ebp
    0x21bf3ea: add    rsp,0xc8
    0x21bf3f1: pop    rbx
    0x21bf3f2: pop    r12
    0x21bf3f4: pop    r13
    0x21bf3f6: pop    r14
    0x21bf3f8: pop    r15
    0x21bf3fa: pop    rbp
    0x21bf3fb: ret
    0x21bf3fc: jmp    21bf42d
    0x21bf3fe: jmp    21bf42d
    0x21bf400: jmp    21bf42d
    0x21bf402: jmp    21bf42d
    0x21bf404: jmp    21bf43e
    0x21bf406: jmp    21bf43e
    0x21bf408: jmp    21bf43e
    0x21bf40a: jmp    21bf43e
    0x21bf40c: mov    rbx,rax
    0x21bf40f: jmp    21bf44e
    0x21bf411: mov    rbx,rax
    0x21bf414: jmp    21bf458
    0x21bf416: mov    rbx,rax
    0x21bf419: jmp    21bf458
    0x21bf41b: jmp    21bf42d
    0x21bf41d: jmp    21bf42d
    0x21bf41f: jmp    21bf42d
    0x21bf421: jmp    21bf42d
    0x21bf423: jmp    21bf42d
    0x21bf425: jmp    21bf42d
    0x21bf427: jmp    21bf42d
    0x21bf429: jmp    21bf42d
    0x21bf42b: jmp    21bf42d
    0x21bf42d: mov    rbx,rax
    0x21bf430: lea    rdi,[rsp+0x28]
    0x21bf435: call   1e854a0 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21bf43a: jmp    21bf441
    0x21bf43c: jmp    21bf43e
    0x21bf43e: mov    rbx,rax
    0x21bf441: lea    rdi,[rsp+0x80]
    0x21bf449: call   1f80130 <Types::Vector<GameCore::UnitAITypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21bf44e: lea    rdi,[rsp+0x60]
    0x21bf453: call   1f80130 <Types::Vector<GameCore::UnitAITypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21bf458: lea    rdi,[rsp+0x98]
    0x21bf460: call   1f0d280 <GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::~WeightedVector()@plt>
    0x21bf465: mov    rdi,rbx
    0x21bf468: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21beea0";
}
// XP2 pending 0x21bfd00
bool GameCore::AI::UnitProduction::HasUnitTagHashes(GameCore::UnitTypes unit, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > desiredUnitTagHash, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > forbiddenUnitTagHash) {
    /* XP2 assembly
    0x21bfd00: push   rbp
    0x21bfd01: push   r15
    0x21bfd03: push   r14
    0x21bfd05: push   r13
    0x21bfd07: push   r12
    0x21bfd09: push   rbx
    0x21bfd0a: sub    rsp,0x68
    0x21bfd0e: mov    r15,rcx
    0x21bfd11: mov    rbx,rdx
    0x21bfd14: mov    DWORD PTR [rsp+0x1c],esi
    0x21bfd18: mov    rbp,rdi
    0x21bfd1b: lea    rdi,[rsp+0x50]
    0x21bfd20: call   1ef33f0 <Types::Vector<GameCore::UnitAITypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21bfd25: lea    rdi,[rsp+0x38]
    0x21bfd2a: call   1ef33f0 <Types::Vector<GameCore::UnitAITypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21bfd2f: call   1ebab60 <GameCore::Definitions::GetUnitAiTypeDefinitions()@plt>
    0x21bfd34: mov    r14,rax
    0x21bfd37: mov    QWORD PTR [rsp+0x30],r15
    0x21bfd3c: mov    QWORD PTR [rsp+0x28],rbp
    0x21bfd41: mov    rdi,rbx
    0x21bfd44: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21bfd49: mov    rbp,rax
    0x21bfd4c: mov    rdi,rbx
    0x21bfd4f: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21bfd54: mov    QWORD PTR [rsp+0x20],rax
    0x21bfd59: cmp    rbp,rax
    0x21bfd5c: je     21bfdf5
    0x21bfd62: lea    r15,[rsp+0x10]
    0x21bfd67: lea    r12,[rsp+0x8]
    0x21bfd6c: nop    DWORD PTR [rax+0x0]
    0x21bfd70: mov    rdi,r14
    0x21bfd73: call   1f5ad50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::begin() const@plt>
    0x21bfd78: mov    rbx,rax
    0x21bfd7b: mov    rdi,r14
    0x21bfd7e: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x21bfd83: mov    r13,rax
    0x21bfd86: mov    eax,DWORD PTR [rbp+0x0]
    0x21bfd89: mov    DWORD PTR [rsp+0x8],eax
    0x21bfd8d: cmp    rbx,r13
    0x21bfd90: je     21bfdc0
    0x21bfd92: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21bfda0: mov    rax,QWORD PTR [rbx]
    0x21bfda3: mov    QWORD PTR [rsp+0x10],rax
    0x21bfda8: mov    rdi,r12
    0x21bfdab: mov    rsi,r15
    0x21bfdae: call   21c0ee0 <GameCore::AI::UnitProduction::HasUnitTagHashes(GameCore::UnitTypes, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >)::$_9::operator()(GameCore::Definition::UnitAiType const* const&) const>
    0x21bfdb3: test   al,al
    0x21bfdb5: jne    21bfdc0
    0x21bfdb7: add    rbx,0x8
    0x21bfdbb: cmp    r13,rbx
    0x21bfdbe: jne    21bfda0
    0x21bfdc0: mov    rdi,r14
    0x21bfdc3: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x21bfdc8: cmp    rbx,rax
    0x21bfdcb: je     21bfde6
    0x21bfdcd: mov    rdi,QWORD PTR [rbx]
    0x21bfdd0: call   1e85010 <GameCore::Definition::UnitAiType::GetCollectionIndex() const@plt>
    0x21bfdd5: mov    DWORD PTR [rsp+0x10],eax
    0x21bfdd9: lea    rdi,[rsp+0x50]
    0x21bfdde: mov    rsi,r15
    0x21bfde1: call   1f1cac0 <Types::Vector<GameCore::UnitAITypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::UnitAITypes&&)@plt>
    0x21bfde6: add    rbp,0x4
    0x21bfdea: cmp    rbp,QWORD PTR [rsp+0x20]
    0x21bfdef: jne    21bfd70
    0x21bfdf5: mov    rbx,QWORD PTR [rsp+0x30]
    0x21bfdfa: mov    rdi,rbx
    0x21bfdfd: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21bfe02: mov    rbp,rax
    0x21bfe05: mov    rdi,rbx
    0x21bfe08: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21bfe0d: mov    QWORD PTR [rsp+0x20],rax
    0x21bfe12: cmp    rbp,rax
    0x21bfe15: je     21bfeb5
    0x21bfe1b: lea    rbx,[rsp+0x10]
    0x21bfe20: lea    r13,[rsp+0x8]
    0x21bfe25: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21bfe30: mov    rdi,r14
    0x21bfe33: call   1f5ad50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::begin() const@plt>
    0x21bfe38: mov    r15,rax
    0x21bfe3b: mov    rdi,r14
    0x21bfe3e: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x21bfe43: mov    r12,rax
    0x21bfe46: mov    eax,DWORD PTR [rbp+0x0]
    0x21bfe49: mov    DWORD PTR [rsp+0x8],eax
    0x21bfe4d: cmp    r15,r12
    0x21bfe50: je     21bfe80
    0x21bfe52: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21bfe60: mov    rax,QWORD PTR [r15]
    0x21bfe63: mov    QWORD PTR [rsp+0x10],rax
    0x21bfe68: mov    rdi,r13
    0x21bfe6b: mov    rsi,rbx
    0x21bfe6e: call   21c0f00 <GameCore::AI::UnitProduction::HasUnitTagHashes(GameCore::UnitTypes, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >)::$_10::operator()(GameCore::Definition::UnitAiType const* const&) const>
    0x21bfe73: test   al,al
    0x21bfe75: jne    21bfe80
    0x21bfe77: add    r15,0x8
    0x21bfe7b: cmp    r12,r15
    0x21bfe7e: jne    21bfe60
    0x21bfe80: mov    rdi,r14
    0x21bfe83: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x21bfe88: cmp    r15,rax
    0x21bfe8b: je     21bfea6
    0x21bfe8d: mov    rdi,QWORD PTR [r15]
    0x21bfe90: call   1e85010 <GameCore::Definition::UnitAiType::GetCollectionIndex() const@plt>
    0x21bfe95: mov    DWORD PTR [rsp+0x10],eax
    0x21bfe99: lea    rdi,[rsp+0x38]
    0x21bfe9e: mov    rsi,rbx
    0x21bfea1: call   1f1cac0 <Types::Vector<GameCore::UnitAITypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::UnitAITypes&&)@plt>
    0x21bfea6: add    rbp,0x4
    0x21bfeaa: cmp    rbp,QWORD PTR [rsp+0x20]
    0x21bfeaf: jne    21bfe30
    0x21bfeb5: lea    rdi,[rsp+0x10]
    0x21bfeba: mov    esi,0xffffffff
    0x21bfebf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bfec4: lea    rdi,[rsp+0x8]
    0x21bfec9: mov    esi,0xffffffff
    0x21bfece: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bfed3: mov    rbp,QWORD PTR [rsp+0x28]
    0x21bfed8: add    rbp,0x10
    0x21bfedc: mov    rdi,rbp
    0x21bfedf: call   1eefa80 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21bfee4: mov    rbx,rax
    0x21bfee7: mov    rdi,rbp
    0x21bfeea: call   1eac150 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21bfeef: mov    r15,rax
    0x21bfef2: cmp    rbx,r15
    0x21bfef5: je     21bffc6
    0x21bfefb: lea    r14,[rsp+0x50]
    0x21bff00: mov    eax,DWORD PTR [rsp+0x1c]
    0x21bff04: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21bff10: cmp    DWORD PTR [rbx],eax
    0x21bff12: jne    21bff20
    0x21bff14: cmp    BYTE PTR [rbx+0xe],0x0
    0x21bff18: je     21bff20
    0x21bff1a: cmp    BYTE PTR [rbx+0x8],0x0
    0x21bff1e: je     21bff31
    0x21bff20: add    rbx,0x168
    0x21bff27: cmp    rbx,r15
    0x21bff2a: jne    21bff10
    0x21bff2c: jmp    21bffc6
    0x21bff31: mov    rdi,r14
    0x21bff34: call   1ee77b0 <Types::Vector<GameCore::UnitAITypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21bff39: mov    rbp,rax
    0x21bff3c: mov    rdi,r14
    0x21bff3f: call   1e56a10 <Types::Vector<GameCore::UnitAITypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21bff44: mov    r13,rax
    0x21bff47: cmp    rbp,r13
    0x21bff4a: je     21bff67
    0x21bff4c: nop    DWORD PTR [rax+0x0]
    0x21bff50: mov    edi,DWORD PTR [rbx]
    0x21bff52: mov    esi,DWORD PTR [rbp+0x0]
    0x21bff55: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x21bff5a: test   al,al
    0x21bff5c: jne    21bff6c
    0x21bff5e: add    rbp,0x4
    0x21bff62: cmp    r13,rbp
    0x21bff65: jne    21bff50
    0x21bff67: xor    r12d,r12d
    0x21bff6a: jmp    21bff6f
    0x21bff6c: mov    r12b,0x1
    0x21bff6f: lea    r13,[rsp+0x38]
    0x21bff74: mov    rdi,r13
    0x21bff77: call   1ee77b0 <Types::Vector<GameCore::UnitAITypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21bff7c: mov    rbp,rax
    0x21bff7f: mov    rdi,r13
    0x21bff82: call   1e56a10 <Types::Vector<GameCore::UnitAITypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21bff87: mov    r13,rax
    0x21bff8a: cmp    rbp,r13
    0x21bff8d: je     21bffa7
    0x21bff8f: nop
    0x21bff90: mov    edi,DWORD PTR [rbx]
    0x21bff92: mov    esi,DWORD PTR [rbp+0x0]
    0x21bff95: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x21bff9a: test   al,al
    0x21bff9c: jne    21bffab
    0x21bff9e: add    rbp,0x4
    0x21bffa2: cmp    r13,rbp
    0x21bffa5: jne    21bff90
    0x21bffa7: xor    ecx,ecx
    0x21bffa9: jmp    21bffad
    0x21bffab: mov    cl,0x1
    0x21bffad: test   r12b,r12b
    0x21bffb0: mov    eax,DWORD PTR [rsp+0x1c]
    0x21bffb4: je     21bff20
    0x21bffba: test   cl,cl
    0x21bffbc: jne    21bff20
    0x21bffc2: mov    bl,0x1
    0x21bffc4: jmp    21bffc8
    0x21bffc6: xor    ebx,ebx
    0x21bffc8: lea    rdi,[rsp+0x38]
    0x21bffcd: call   1f80130 <Types::Vector<GameCore::UnitAITypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21bffd2: lea    rdi,[rsp+0x50]
    0x21bffd7: call   1f80130 <Types::Vector<GameCore::UnitAITypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21bffdc: mov    eax,ebx
    0x21bffde: add    rsp,0x68
    0x21bffe2: pop    rbx
    0x21bffe3: pop    r12
    0x21bffe5: pop    r13
    0x21bffe7: pop    r14
    0x21bffe9: pop    r15
    0x21bffeb: pop    rbp
    0x21bffec: ret
    0x21bffed: jmp    21c0004
    0x21bffef: jmp    21c0004
    0x21bfff1: jmp    21c0004
    0x21bfff3: jmp    21c0004
    0x21bfff5: jmp    21c0004
    0x21bfff7: jmp    21c0004
    0x21bfff9: mov    rbx,rax
    0x21bfffc: jmp    21c0011
    0x21bfffe: jmp    21c0004
    0x21c0000: jmp    21c0004
    0x21c0002: jmp    21c0004
    0x21c0004: mov    rbx,rax
    0x21c0007: lea    rdi,[rsp+0x38]
    0x21c000c: call   1f80130 <Types::Vector<GameCore::UnitAITypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21c0011: lea    rdi,[rsp+0x50]
    0x21c0016: call   1f80130 <Types::Vector<GameCore::UnitAITypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21c001b: mov    rdi,rbx
    0x21c001e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21bfd00";
}
// XP2 pending 0x21bf500
GameCore::UnitTypes GameCore::AI::UnitProduction::GetBestUnitWith(uint unitTagHash) const {
    /* XP2 assembly
    0x21bf500: push   rbp
    0x21bf501: push   r15
    0x21bf503: push   r14
    0x21bf505: push   r13
    0x21bf507: push   r12
    0x21bf509: push   rbx
    0x21bf50a: sub    rsp,0x18
    0x21bf50e: mov    r14,rdi
    0x21bf511: mov    DWORD PTR [rsp+0x4],esi
    0x21bf515: call   1ebab60 <GameCore::Definitions::GetUnitAiTypeDefinitions()@plt>
    0x21bf51a: mov    r15,rax
    0x21bf51d: mov    rdi,r15
    0x21bf520: call   1f5ad50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::begin() const@plt>
    0x21bf525: mov    rbx,rax
    0x21bf528: mov    rdi,r15
    0x21bf52b: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x21bf530: mov    r12,rax
    0x21bf533: lea    rax,[rsp+0x4]
    0x21bf538: mov    QWORD PTR [rsp+0x10],rax
    0x21bf53d: cmp    rbx,r12
    0x21bf540: je     21bf570
    0x21bf542: lea    r13,[rsp+0x10]
    0x21bf547: lea    rbp,[rsp+0x8]
    0x21bf54c: nop    DWORD PTR [rax+0x0]
    0x21bf550: mov    rax,QWORD PTR [rbx]
    0x21bf553: mov    QWORD PTR [rsp+0x8],rax
    0x21bf558: mov    rdi,r13
    0x21bf55b: mov    rsi,rbp
    0x21bf55e: call   21c0e80 <GameCore::AI::UnitProduction::GetBestUnitWith(unsigned int) const::$_4::operator()(GameCore::Definition::UnitAiType const* const&) const>
    0x21bf563: test   al,al
    0x21bf565: jne    21bf570
    0x21bf567: add    rbx,0x8
    0x21bf56b: cmp    r12,rbx
    0x21bf56e: jne    21bf550
    0x21bf570: mov    rdi,r15
    0x21bf573: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x21bf578: cmp    rbx,rax
    0x21bf57b: je     21bf591
    0x21bf57d: mov    rdi,QWORD PTR [rbx]
    0x21bf580: call   1e85010 <GameCore::Definition::UnitAiType::GetCollectionIndex() const@plt>
    0x21bf585: mov    rdi,r14
    0x21bf588: mov    esi,eax
    0x21bf58a: call   1fb7160 <GameCore::AI::UnitProduction::GetBestUnitWith(GameCore::UnitAITypes) const@plt>
    0x21bf58f: jmp    21bf596
    0x21bf591: mov    eax,0xffffffff
    0x21bf596: add    rsp,0x18
    0x21bf59a: pop    rbx
    0x21bf59b: pop    r12
    0x21bf59d: pop    r13
    0x21bf59f: pop    r14
    0x21bf5a1: pop    r15
    0x21bf5a3: pop    rbp
    0x21bf5a4: ret
    */
    throw "TODO: reconstruct 0x21bf500";
}
// XP2 pending 0x21bf7b0
bool GameCore::AI::UnitProduction::IsUnitOfConcern(GameCore::UnitTypes unit, bool ignoreObsoleteUnits) const {
    /* XP2 assembly
    0x21bf7b0: push   rbp
    0x21bf7b1: push   r15
    0x21bf7b3: push   r14
    0x21bf7b5: push   r12
    0x21bf7b7: push   rbx
    0x21bf7b8: sub    rsp,0x10
    0x21bf7bc: mov    r14d,edx
    0x21bf7bf: mov    r12d,esi
    0x21bf7c2: mov    r15,rdi
    0x21bf7c5: add    r15,0x10
    0x21bf7c9: mov    rdi,r15
    0x21bf7cc: call   1f8e780 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21bf7d1: mov    rbx,rax
    0x21bf7d4: mov    rdi,r15
    0x21bf7d7: call   1eab030 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21bf7dc: mov    rbp,rax
    0x21bf7df: mov    DWORD PTR [rsp+0x8],r12d
    0x21bf7e4: cmp    rbx,rbp
    0x21bf7e7: je     21bf80b
    0x21bf7e9: lea    r12,[rsp+0x8]
    0x21bf7ee: xchg   ax,ax
    0x21bf7f0: mov    rdi,r12
    0x21bf7f3: mov    rsi,rbx
    0x21bf7f6: call   21c0ea0 <GameCore::AI::UnitProduction::IsUnitOfConcern(GameCore::UnitTypes, bool) const::$_5::operator()(GameCore::AI::UnitEfficiencyInfo const&) const>
    0x21bf7fb: test   al,al
    0x21bf7fd: jne    21bf80b
    0x21bf7ff: add    rbx,0x168
    0x21bf806: cmp    rbp,rbx
    0x21bf809: jne    21bf7f0
    0x21bf80b: mov    rdi,r15
    0x21bf80e: call   1eab030 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21bf813: cmp    rbx,rax
    0x21bf816: setne  al
    0x21bf819: je     21bf827
    0x21bf81b: test   r14b,r14b
    0x21bf81e: je     21bf827
    0x21bf820: cmp    BYTE PTR [rbx+0x8],0x0
    0x21bf824: sete   al
    0x21bf827: add    rsp,0x10
    0x21bf82b: pop    rbx
    0x21bf82c: pop    r12
    0x21bf82e: pop    r14
    0x21bf830: pop    r15
    0x21bf832: pop    rbp
    0x21bf833: ret
    */
    throw "TODO: reconstruct 0x21bf7b0";
}
// XP2 pending 0x21bf840
bool GameCore::AI::UnitProduction::IsObsoleteUnitOfConcern(GameCore::UnitTypes unit) const {
    /* XP2 assembly
    0x21bf840: push   rbp
    0x21bf841: push   r15
    0x21bf843: push   r14
    0x21bf845: push   r12
    0x21bf847: push   rbx
    0x21bf848: sub    rsp,0x10
    0x21bf84c: mov    ebp,esi
    0x21bf84e: mov    r14,rdi
    0x21bf851: add    r14,0x10
    0x21bf855: mov    rdi,r14
    0x21bf858: call   1f8e780 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21bf85d: mov    rbx,rax
    0x21bf860: mov    rdi,r14
    0x21bf863: call   1eab030 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21bf868: mov    r15,rax
    0x21bf86b: mov    DWORD PTR [rsp+0x8],ebp
    0x21bf86f: cmp    rbx,r15
    0x21bf872: je     21bf89b
    0x21bf874: lea    r12,[rsp+0x8]
    0x21bf879: nop    DWORD PTR [rax+0x0]
    0x21bf880: mov    rdi,r12
    0x21bf883: mov    rsi,rbx
    0x21bf886: call   21c0eb0 <GameCore::AI::UnitProduction::IsObsoleteUnitOfConcern(GameCore::UnitTypes) const::$_6::operator()(GameCore::AI::UnitEfficiencyInfo const&) const>
    0x21bf88b: test   al,al
    0x21bf88d: jne    21bf89b
    0x21bf88f: add    rbx,0x168
    0x21bf896: cmp    r15,rbx
    0x21bf899: jne    21bf880
    0x21bf89b: mov    rdi,r14
    0x21bf89e: call   1eab030 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21bf8a3: cmp    rbx,rax
    0x21bf8a6: je     21bf8b1
    0x21bf8a8: cmp    BYTE PTR [rbx+0x8],0x0
    0x21bf8ac: setne  al
    0x21bf8af: jmp    21bf8b3
    0x21bf8b1: xor    eax,eax
    0x21bf8b3: add    rsp,0x10
    0x21bf8b7: pop    rbx
    0x21bf8b8: pop    r12
    0x21bf8ba: pop    r14
    0x21bf8bc: pop    r15
    0x21bf8be: pop    rbp
    0x21bf8bf: ret
    */
    throw "TODO: reconstruct 0x21bf840";
}
// XP2 pending 0x21bf8c0
GameCore::FixedPoint GameCore::AI::UnitProduction::GetUnitEfficiencyAgainstEnemy(GameCore::UnitTypes unit) const {
    /* XP2 assembly
    0x21bf8c0: push   r15
    0x21bf8c2: push   r14
    0x21bf8c4: push   r13
    0x21bf8c6: push   r12
    0x21bf8c8: push   rbx
    0x21bf8c9: sub    rsp,0x10
    0x21bf8cd: mov    r15,rsi
    0x21bf8d0: mov    r14,rdi
    0x21bf8d3: mov    DWORD PTR [rsp+0x4],edx
    0x21bf8d7: add    r15,0x10
    0x21bf8db: mov    rdi,r15
    0x21bf8de: call   1f8e780 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21bf8e3: mov    rbx,rax
    0x21bf8e6: mov    rdi,r15
    0x21bf8e9: call   1eab030 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21bf8ee: mov    r12,rax
    0x21bf8f1: lea    rax,[rsp+0x4]
    0x21bf8f6: mov    QWORD PTR [rsp+0x8],rax
    0x21bf8fb: cmp    rbx,r12
    0x21bf8fe: je     21bf92b
    0x21bf900: lea    r13,[rsp+0x8]
    0x21bf905: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21bf910: mov    rdi,r13
    0x21bf913: mov    rsi,rbx
    0x21bf916: call   21c0ec0 <GameCore::AI::UnitProduction::GetUnitEfficiencyAgainstEnemy(GameCore::UnitTypes) const::$_7::operator()(GameCore::AI::UnitEfficiencyInfo const&) const>
    0x21bf91b: test   al,al
    0x21bf91d: jne    21bf92b
    0x21bf91f: add    rbx,0x168
    0x21bf926: cmp    r12,rbx
    0x21bf929: jne    21bf910
    0x21bf92b: mov    rdi,r15
    0x21bf92e: call   1eab030 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21bf933: cmp    rbx,rax
    0x21bf936: je     21bf949
    0x21bf938: add    rbx,0x2c
    0x21bf93c: mov    rdi,r14
    0x21bf93f: mov    rsi,rbx
    0x21bf942: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21bf947: jmp    21bf959
    0x21bf949: movss  xmm0,DWORD PTR [rip+0xc6857b]        # 2e27ecc <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x8c>
    0x21bf951: mov    rdi,r14
    0x21bf954: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21bf959: mov    rax,r14
    0x21bf95c: add    rsp,0x10
    0x21bf960: pop    rbx
    0x21bf961: pop    r12
    0x21bf963: pop    r13
    0x21bf965: pop    r14
    0x21bf967: pop    r15
    0x21bf969: ret
    */
    throw "TODO: reconstruct 0x21bf8c0";
}
// XP2 pending 0x21bf970
GameCore::FixedPoint GameCore::AI::UnitProduction::GetUnitEfficiency(GameCore::UnitTypes unit) const {
    /* XP2 assembly
    0x21bf970: push   r15
    0x21bf972: push   r14
    0x21bf974: push   r13
    0x21bf976: push   r12
    0x21bf978: push   rbx
    0x21bf979: sub    rsp,0x10
    0x21bf97d: mov    r15,rsi
    0x21bf980: mov    r14,rdi
    0x21bf983: mov    DWORD PTR [rsp+0x4],edx
    0x21bf987: add    r15,0x10
    0x21bf98b: mov    rdi,r15
    0x21bf98e: call   1f8e780 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21bf993: mov    rbx,rax
    0x21bf996: mov    rdi,r15
    0x21bf999: call   1eab030 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21bf99e: mov    r12,rax
    0x21bf9a1: lea    rax,[rsp+0x4]
    0x21bf9a6: mov    QWORD PTR [rsp+0x8],rax
    0x21bf9ab: cmp    rbx,r12
    0x21bf9ae: je     21bf9db
    0x21bf9b0: lea    r13,[rsp+0x8]
    0x21bf9b5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21bf9c0: mov    rdi,r13
    0x21bf9c3: mov    rsi,rbx
    0x21bf9c6: call   21c0ed0 <GameCore::AI::UnitProduction::GetUnitEfficiency(GameCore::UnitTypes) const::$_8::operator()(GameCore::AI::UnitEfficiencyInfo const&) const>
    0x21bf9cb: test   al,al
    0x21bf9cd: jne    21bf9db
    0x21bf9cf: add    rbx,0x168
    0x21bf9d6: cmp    r12,rbx
    0x21bf9d9: jne    21bf9c0
    0x21bf9db: mov    rdi,r15
    0x21bf9de: call   1eab030 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21bf9e3: cmp    rbx,rax
    0x21bf9e6: je     21bf9fc
    0x21bf9e8: add    rbx,0x160
    0x21bf9ef: mov    rdi,r14
    0x21bf9f2: mov    rsi,rbx
    0x21bf9f5: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21bf9fa: jmp    21bfa07
    0x21bf9fc: xorps  xmm0,xmm0
    0x21bf9ff: mov    rdi,r14
    0x21bfa02: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21bfa07: mov    rax,r14
    0x21bfa0a: add    rsp,0x10
    0x21bfa0e: pop    rbx
    0x21bfa0f: pop    r12
    0x21bfa11: pop    r13
    0x21bfa13: pop    r14
    0x21bfa15: pop    r15
    0x21bfa17: ret
    */
    throw "TODO: reconstruct 0x21bf970";
}
// XP2 pending 0x21bfa20
void GameCore::AI::UnitProduction::CalculateBestUnitsInCity(const GameCore::City::Instance * city, GameCore::AI::EfficiencyInfoList & efficiencies) const {
    /* XP2 assembly
    0x21bfa20: push   r15
    0x21bfa22: push   r14
    0x21bfa24: push   r13
    0x21bfa26: push   r12
    0x21bfa28: push   rbx
    0x21bfa29: sub    rsp,0x10
    0x21bfa2d: mov    r14,rdx
    0x21bfa30: mov    rbx,rsi
    0x21bfa33: mov    rax,rdi
    0x21bfa36: test   rbx,rbx
    0x21bfa39: je     21bfb53
    0x21bfa3f: add    rax,0x10
    0x21bfa43: mov    rdi,r14
    0x21bfa46: mov    rsi,rax
    0x21bfa49: call   1e5eef0 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21bfa4e: mov    rdi,rbx
    0x21bfa51: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x21bfa56: mov    r15,rax
    0x21bfa59: mov    rdi,r14
    0x21bfa5c: call   1eefa80 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21bfa61: mov    rbx,rax
    0x21bfa64: mov    rdi,r14
    0x21bfa67: call   1eac150 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21bfa6c: mov    r12,rax
    0x21bfa6f: cmp    rbx,r12
    0x21bfa72: je     21bfad8
    0x21bfa74: sub    r12,rbx
    0x21bfa77: add    rbx,0x30
    0x21bfa7b: lea    r13,[rsp+0x8]
    0x21bfa80: mov    esi,DWORD PTR [rbx-0x30]
    0x21bfa83: cmp    esi,0xffffffff
    0x21bfa86: je     21bfac8
    0x21bfa88: mov    rdi,r15
    0x21bfa8b: call   1fabca0 <GameCore::City::BuildQueue::GetExtraUnitCopy(GameCore::UnitTypes) const@plt>
    0x21bfa90: lea    esi,[rax+0x1]
    0x21bfa93: mov    rdi,r13
    0x21bfa96: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bfa9b: mov    rdi,rbx
    0x21bfa9e: mov    rsi,r13
    0x21bfaa1: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21bfaa6: mov    esi,DWORD PTR [rbx-0x30]
    0x21bfaa9: mov    rdi,r15
    0x21bfaac: call   1fabca0 <GameCore::City::BuildQueue::GetExtraUnitCopy(GameCore::UnitTypes) const@plt>
    0x21bfab1: lea    esi,[rax+0x1]
    0x21bfab4: mov    rdi,r13
    0x21bfab7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bfabc: lea    rdi,[rbx-0x4]
    0x21bfac0: mov    rsi,r13
    0x21bfac3: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21bfac8: add    rbx,0x168
    0x21bfacf: add    r12,0xfffffffffffffe98
    0x21bfad6: jne    21bfa80
    0x21bfad8: mov    rdi,r14
    0x21bfadb: call   1eefa80 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21bfae0: mov    r15,rax
    0x21bfae3: mov    rdi,r14
    0x21bfae6: call   1eac150 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21bfaeb: mov    r14,rax
    0x21bfaee: mov    rax,QWORD PTR [rip+0x195c593]        # 3b1c088 <GameCore::AI::UnitProduction::OffenseSort(GameCore::AI::UnitEfficiencyInfo const&, GameCore::AI::UnitEfficiencyInfo const&)+0x195d298>
    0x21bfaf5: mov    QWORD PTR [rsp+0x8],rax
    0x21bfafa: mov    rax,r14
    0x21bfafd: sub    rax,r15
    0x21bfb00: mov    rcx,rax
    0x21bfb03: sar    rcx,0x3
    0x21bfb07: movabs rbx,0x4fa4fa4fa4fa4fa5
    0x21bfb11: imul   rbx,rcx
    0x21bfb15: test   rax,rax
    0x21bfb18: jle    21bfb2a
    0x21bfb1a: mov    rdi,rbx
    0x21bfb1d: call   1efc840 <std::__1::pair<GameCore::AI::UnitEfficiencyInfo*, long> std::__1::get_temporary_buffer<GameCore::AI::UnitEfficiencyInfo>(long)@plt>
    0x21bfb22: mov    r12,rax
    0x21bfb25: mov    r9,rdx
    0x21bfb28: jmp    21bfb30
    0x21bfb2a: xor    r12d,r12d
    0x21bfb2d: xor    r9d,r9d
    0x21bfb30: lea    rdx,[rsp+0x8]
    0x21bfb35: mov    rdi,r15
    0x21bfb38: mov    rsi,r14
    0x21bfb3b: mov    rcx,rbx
    0x21bfb3e: mov    r8,r12
    0x21bfb41: call   1efecd0 <void std::__1::__stable_sort<bool (*&)(GameCore::AI::UnitEfficiencyInfo const&, GameCore::AI::UnitEfficiencyInfo const&), GameCore::AI::UnitEfficiencyInfo*>(GameCore::AI::UnitEfficiencyInfo*, GameCore::AI::UnitEfficiencyInfo*, bool (*&)(GameCore::AI::UnitEfficiencyInfo const&, GameCore::AI::UnitEfficiencyInfo const&), std::__1::iterator_traits<GameCore::AI::UnitEfficiencyInfo*>::difference_type, std::__1::iterator_traits<GameCore::AI::UnitEfficiencyInfo*>::value_type*, long)@plt>
    0x21bfb46: test   r12,r12
    0x21bfb49: je     21bfb53
    0x21bfb4b: mov    rdi,r12
    0x21bfb4e: call   1e79f60 <operator delete(void*)@plt>
    0x21bfb53: add    rsp,0x10
    0x21bfb57: pop    rbx
    0x21bfb58: pop    r12
    0x21bfb5a: pop    r13
    0x21bfb5c: pop    r14
    0x21bfb5e: pop    r15
    0x21bfb60: ret
    0x21bfb61: mov    rbx,rax
    0x21bfb64: test   r12,r12
    0x21bfb67: je     21bfb71
    0x21bfb69: mov    rdi,r12
    0x21bfb6c: call   1e79f60 <operator delete(void*)@plt>
    0x21bfb71: mov    rdi,rbx
    0x21bfb74: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21bfa20";
}
// XP2 pending 0x20dfff0
GameCore::AI::UnitProduction::const_iterator GameCore::AI::UnitProduction::begin() const {
    /* XP2 assembly
    0x20dfff0: add    rdi,0x10
    0x20dfff4: jmp    1f8e780 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    */
    throw "TODO: reconstruct 0x20dfff0";
}
// XP2 pending 0x20e0000
GameCore::AI::UnitProduction::const_iterator GameCore::AI::UnitProduction::end() const {
    /* XP2 assembly
    0x20e0000: add    rdi,0x10
    0x20e0004: jmp    1eab030 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    */
    throw "TODO: reconstruct 0x20e0000";
}
// XP2 pending 0x21bfc80
GameCore::UnitAITypes GameCore::AI::UnitProduction::DefaultUnitAi(GameCore::UnitTypes unit) {
    /* XP2 assembly
    0x21bfc80: push   rbp
    0x21bfc81: push   r15
    0x21bfc83: push   r14
    0x21bfc85: push   rbx
    0x21bfc86: push   rax
    0x21bfc87: mov    r15d,edi
    0x21bfc8a: mov    r14d,0xffffffff
    0x21bfc90: call   1f14190 <GameCore::AI::GlobalAi::IsInstanced()@plt>
    0x21bfc95: test   al,al
    0x21bfc97: je     21bfcee
    0x21bfc99: call   1f5c540 <GameCore::AI::GlobalAi::Get()@plt>
    0x21bfc9e: mov    rdi,rax
    0x21bfca1: call   1eb0d80 <GameCore::AI::GlobalAi::IsInitialized() const@plt>
    0x21bfca6: test   al,al
    0x21bfca8: je     21bfcee
    0x21bfcaa: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21bfcaf: mov    rdi,rax
    0x21bfcb2: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21bfcb7: mov    rdi,rax
    0x21bfcba: call   1ede3e0 <GameCore::AI::GlobalAi::GetUnitEfficiencyManager() const@plt>
    0x21bfcbf: mov    rbp,rax
    0x21bfcc2: mov    ebx,0x3
    0x21bfcc7: nop    WORD PTR [rax+rax*1+0x0]
    0x21bfcd0: mov    rdi,rbp
    0x21bfcd3: mov    esi,r15d
    0x21bfcd6: mov    edx,ebx
    0x21bfcd8: call   1f54ad0 <GameCore::AI::UnitEfficiencyManager::HasAiType(GameCore::UnitTypes, GameCore::UnitAITypes) const@plt>
    0x21bfcdd: test   al,al
    0x21bfcdf: jne    21bfceb
    0x21bfce1: add    ebx,0xffffffff
    0x21bfce4: cmp    ebx,0xffffffff
    0x21bfce7: jne    21bfcd0
    0x21bfce9: jmp    21bfcee
    0x21bfceb: mov    r14d,ebx
    0x21bfcee: mov    eax,r14d
    0x21bfcf1: add    rsp,0x8
    0x21bfcf5: pop    rbx
    0x21bfcf6: pop    r14
    0x21bfcf8: pop    r15
    0x21bfcfa: pop    rbp
    0x21bfcfb: ret
    */
    throw "TODO: reconstruct 0x21bfc80";
}
// XP2 pending 0x21bf4a0
bool GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes unit, GameCore::UnitAITypes aiType) {
    /* XP2 assembly
    0x21bf4a0: push   rbp
    0x21bf4a1: push   rbx
    0x21bf4a2: push   rax
    0x21bf4a3: mov    ebx,esi
    0x21bf4a5: mov    ebp,edi
    0x21bf4a7: cmp    ebp,0xffffffff
    0x21bf4aa: je     21bf4f2
    0x21bf4ac: cmp    ebx,0xffffffff
    0x21bf4af: je     21bf4f2
    0x21bf4b1: call   1f14190 <GameCore::AI::GlobalAi::IsInstanced()@plt>
    0x21bf4b6: test   al,al
    0x21bf4b8: je     21bf4f2
    0x21bf4ba: call   1f5c540 <GameCore::AI::GlobalAi::Get()@plt>
    0x21bf4bf: mov    rdi,rax
    0x21bf4c2: call   1eb0d80 <GameCore::AI::GlobalAi::IsInitialized() const@plt>
    0x21bf4c7: test   al,al
    0x21bf4c9: je     21bf4f2
    0x21bf4cb: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21bf4d0: mov    rdi,rax
    0x21bf4d3: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21bf4d8: mov    rdi,rax
    0x21bf4db: call   1ede3e0 <GameCore::AI::GlobalAi::GetUnitEfficiencyManager() const@plt>
    0x21bf4e0: mov    rdi,rax
    0x21bf4e3: mov    esi,ebp
    0x21bf4e5: mov    edx,ebx
    0x21bf4e7: add    rsp,0x8
    0x21bf4eb: pop    rbx
    0x21bf4ec: pop    rbp
    0x21bf4ed: jmp    1f54ad0 <GameCore::AI::UnitEfficiencyManager::HasAiType(GameCore::UnitTypes, GameCore::UnitAITypes) const@plt>
    0x21bf4f2: xor    eax,eax
    0x21bf4f4: add    rsp,0x8
    0x21bf4f8: pop    rbx
    0x21bf4f9: pop    rbp
    0x21bf4fa: ret
    */
    throw "TODO: reconstruct 0x21bf4a0";
}
// XP2 pending 0x21c0030
void GameCore::AI::UnitProduction::Init(int numFlavors) {
    /* XP2 assembly
    0x21c0030: ret
    */
    throw "TODO: reconstruct 0x21c0030";
}
// XP2 pending 0x21bedf0
bool GameCore::AI::UnitProduction::OffenseSort(const GameCore::AI::UnitEfficiencyInfo & a, const GameCore::AI::UnitEfficiencyInfo & b) {
    /* XP2 assembly
    0x21bedf0: push   r15
    0x21bedf2: push   r14
    0x21bedf4: push   r12
    0x21bedf6: push   rbx
    0x21bedf7: push   rax
    0x21bedf8: mov    r14,rsi
    0x21bedfb: mov    rbx,rdi
    0x21bedfe: mov    al,BYTE PTR [rbx+0xe]
    0x21bee01: cmp    al,BYTE PTR [r14+0xe]
    0x21bee05: jne    21bee4b
    0x21bee07: lea    r15,[rbx+0x2c]
    0x21bee0b: lea    r12,[r14+0x2c]
    0x21bee0f: mov    rdi,r15
    0x21bee12: mov    rsi,r12
    0x21bee15: call   1f2e9f0 <FixedPointT<8u>::operator!=(FixedPointT<8u> const&) const@plt>
    0x21bee1a: test   al,al
    0x21bee1c: jne    21bee35
    0x21bee1e: lea    r15,[rbx+0x30]
    0x21bee22: lea    r12,[r14+0x30]
    0x21bee26: mov    rdi,r15
    0x21bee29: mov    rsi,r12
    0x21bee2c: call   1f2e9f0 <FixedPointT<8u>::operator!=(FixedPointT<8u> const&) const@plt>
    0x21bee31: test   al,al
    0x21bee33: je     21bee52
    0x21bee35: mov    rdi,r15
    0x21bee38: mov    rsi,r12
    0x21bee3b: add    rsp,0x8
    0x21bee3f: pop    rbx
    0x21bee40: pop    r12
    0x21bee42: pop    r14
    0x21bee44: pop    r15
    0x21bee46: jmp    1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21bee4b: test   al,al
    0x21bee4d: setne  al
    0x21bee50: jmp    21bee5c
    0x21bee52: mov    eax,DWORD PTR [rbx+0x18]
    0x21bee55: cmp    eax,DWORD PTR [r14+0x18]
    0x21bee59: setg   al
    0x21bee5c: add    rsp,0x8
    0x21bee60: pop    rbx
    0x21bee61: pop    r12
    0x21bee63: pop    r14
    0x21bee65: pop    r15
    0x21bee67: ret
    */
    throw "TODO: reconstruct 0x21bedf0";
}
// XP2 pending 0x21c0040
bool GameCore::AI::UnitProduction::OffenseSortAgainst(const GameCore::AI::UnitEfficiencyInfo & a, const GameCore::AI::UnitEfficiencyInfo & b, GameCore::PlayerTypes enemy) {
    /* XP2 assembly
    0x21c0040: push   rbp
    0x21c0041: push   r15
    0x21c0043: push   r14
    0x21c0045: push   r13
    0x21c0047: push   r12
    0x21c0049: push   rbx
    0x21c004a: push   rax
    0x21c004b: mov    r14,rsi
    0x21c004e: mov    rbx,rdi
    0x21c0051: mov    al,BYTE PTR [rbx+0xe]
    0x21c0054: cmp    al,BYTE PTR [r14+0xe]
    0x21c0058: jne    21c00b3
    0x21c005a: cmp    edx,0xffffffff
    0x21c005d: je     21c00c7
    0x21c005f: lea    r12,[rbx+0x38]
    0x21c0063: movsxd r15,edx
    0x21c0066: mov    rdi,r12
    0x21c0069: mov    rsi,r15
    0x21c006c: call   1e74a90 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x21c0071: mov    rbp,rax
    0x21c0074: lea    r13,[r14+0x38]
    0x21c0078: mov    rdi,r13
    0x21c007b: mov    rsi,r15
    0x21c007e: call   1e74a90 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x21c0083: mov    rdi,rbp
    0x21c0086: mov    rsi,rax
    0x21c0089: call   1f2e9f0 <FixedPointT<8u>::operator!=(FixedPointT<8u> const&) const@plt>
    0x21c008e: test   al,al
    0x21c0090: je     21c00c7
    0x21c0092: mov    rdi,r12
    0x21c0095: mov    rsi,r15
    0x21c0098: call   1e74a90 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x21c009d: mov    rbx,rax
    0x21c00a0: mov    rdi,r13
    0x21c00a3: mov    rsi,r15
    0x21c00a6: call   1e74a90 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x21c00ab: mov    rdi,rbx
    0x21c00ae: mov    rsi,rax
    0x21c00b1: jmp    21c00fb
    0x21c00b3: test   al,al
    0x21c00b5: setne  al
    0x21c00b8: add    rsp,0x8
    0x21c00bc: pop    rbx
    0x21c00bd: pop    r12
    0x21c00bf: pop    r13
    0x21c00c1: pop    r14
    0x21c00c3: pop    r15
    0x21c00c5: pop    rbp
    0x21c00c6: ret
    0x21c00c7: lea    r15,[rbx+0x2c]
    0x21c00cb: lea    r12,[r14+0x2c]
    0x21c00cf: mov    rdi,r15
    0x21c00d2: mov    rsi,r12
    0x21c00d5: call   1f2e9f0 <FixedPointT<8u>::operator!=(FixedPointT<8u> const&) const@plt>
    0x21c00da: test   al,al
    0x21c00dc: jne    21c00f5
    0x21c00de: lea    r15,[rbx+0x30]
    0x21c00e2: lea    r12,[r14+0x30]
    0x21c00e6: mov    rdi,r15
    0x21c00e9: mov    rsi,r12
    0x21c00ec: call   1f2e9f0 <FixedPointT<8u>::operator!=(FixedPointT<8u> const&) const@plt>
    0x21c00f1: test   al,al
    0x21c00f3: je     21c010e
    0x21c00f5: mov    rdi,r15
    0x21c00f8: mov    rsi,r12
    0x21c00fb: add    rsp,0x8
    0x21c00ff: pop    rbx
    0x21c0100: pop    r12
    0x21c0102: pop    r13
    0x21c0104: pop    r14
    0x21c0106: pop    r15
    0x21c0108: pop    rbp
    0x21c0109: jmp    1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21c010e: mov    eax,DWORD PTR [rbx+0x18]
    0x21c0111: cmp    eax,DWORD PTR [r14+0x18]
    0x21c0115: setg   al
    0x21c0118: jmp    21c00b8
    */
    throw "TODO: reconstruct 0x21c0040";
}
// XP2 pending 0x21c0120
bool GameCore::AI::UnitProduction::DefenseSort(const GameCore::AI::UnitEfficiencyInfo & a, const GameCore::AI::UnitEfficiencyInfo & b) {
    /* XP2 assembly
    0x21c0120: add    rdi,0x30
    0x21c0124: add    rsi,0x30
    0x21c0128: jmp    1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    */
    throw "TODO: reconstruct 0x21c0120";
}
#endif // XP2 scaffold
