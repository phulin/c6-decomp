
#if 0 // XP2 scaffold
// GameCore::Scripting::Manager
// XP2 pending 0x2d4d080
GameCore::Scripting::Manager::Manager() {
    /* XP2 assembly
    0x2d4d080: jmp    1e30e10 <Types::List<GameCore::Scripting::Manager::StateEntry, 1u, 0u>::List()@plt>
    */
    throw "TODO: reconstruct 0x2d4d080";
}
// XP2 pending 0x2d4d090
GameCore::Scripting::Manager::~Manager() {
    /* XP2 assembly
    0x2d4d090: push   r14
    0x2d4d092: push   rbx
    0x2d4d093: push   rax
    0x2d4d094: mov    rbx,rdi
    0x2d4d097: call   1e7fc00 <GameCore::Scripting::Manager::Uninitialize()@plt>
    0x2d4d09c: mov    rdi,rbx
    0x2d4d09f: add    rsp,0x8
    0x2d4d0a3: pop    rbx
    0x2d4d0a4: pop    r14
    0x2d4d0a6: jmp    1e065e0 <Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > >::~CustomList_Tail_Member()@plt>
    0x2d4d0ab: mov    r14,rax
    0x2d4d0ae: mov    rdi,rbx
    0x2d4d0b1: call   1e065e0 <Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > >::~CustomList_Tail_Member()@plt>
    0x2d4d0b6: mov    rdi,r14
    0x2d4d0b9: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2d4d090";
}
// XP2 pending 0x2d4d170
bool GameCore::Scripting::Manager::Initialize() {
    /* XP2 assembly
    0x2d4d170: push   rax
    0x2d4d171: call   1e7fc00 <GameCore::Scripting::Manager::Uninitialize()@plt>
    0x2d4d176: mov    al,0x1
    0x2d4d178: pop    rcx
    0x2d4d179: ret
    */
    throw "TODO: reconstruct 0x2d4d170";
}
// XP2 pending 0x2d4d0c0
void GameCore::Scripting::Manager::Uninitialize() {
    /* XP2 assembly
    0x2d4d0c0: push   r15
    0x2d4d0c2: push   r14
    0x2d4d0c4: push   r13
    0x2d4d0c6: push   r12
    0x2d4d0c8: push   rbx
    0x2d4d0c9: sub    rsp,0x20
    0x2d4d0cd: mov    r14,rdi
    0x2d4d0d0: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d4d0d5: mov    r13,rax
    0x2d4d0d8: mov    r15,rsp
    0x2d4d0db: mov    rdi,r15
    0x2d4d0de: mov    rsi,r14
    0x2d4d0e1: call   1f6de30 <Types::List<GameCore::Scripting::Manager::StateEntry, 1u, 0u>::begin()@plt>
    0x2d4d0e6: lea    r12,[rsp+0x10]
    0x2d4d0eb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d4d0f0: mov    rdi,r12
    0x2d4d0f3: mov    rsi,r14
    0x2d4d0f6: call   1eccb40 <Types::List<GameCore::Scripting::Manager::StateEntry, 1u, 0u>::end()@plt>
    0x2d4d0fb: mov    rdi,r15
    0x2d4d0fe: mov    rsi,r12
    0x2d4d101: call   1ee7f10 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail>::operator!=(Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail> const&) const@plt>
    0x2d4d106: mov    ebx,eax
    0x2d4d108: mov    rdi,r12
    0x2d4d10b: call   1e95740 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail>::~base_iterator()@plt>
    0x2d4d110: test   bl,bl
    0x2d4d112: je     2d4d13a
    0x2d4d114: mov    rax,QWORD PTR [r13+0x0]
    0x2d4d118: mov    rbx,QWORD PTR [rax+0x8]
    0x2d4d11c: mov    rdi,r15
    0x2d4d11f: call   1f159b0 <Types::List<GameCore::Scripting::Manager::StateEntry, 1u, 0u>::iterator::operator*()@plt>
    0x2d4d124: mov    rsi,QWORD PTR [rax+0x420]
    0x2d4d12b: mov    rdi,r13
    0x2d4d12e: call   rbx
    0x2d4d130: mov    rdi,r15
    0x2d4d133: call   1e1f610 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail>::operator++()@plt>
    0x2d4d138: jmp    2d4d0f0
    0x2d4d13a: mov    rdi,rsp
    0x2d4d13d: call   1e95740 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail>::~base_iterator()@plt>
    0x2d4d142: mov    rdi,r14
    0x2d4d145: call   1e43eb0 <Types::List<GameCore::Scripting::Manager::StateEntry, 1u, 0u>::clear()@plt>
    0x2d4d14a: add    rsp,0x20
    0x2d4d14e: pop    rbx
    0x2d4d14f: pop    r12
    0x2d4d151: pop    r13
    0x2d4d153: pop    r14
    0x2d4d155: pop    r15
    0x2d4d157: ret
    0x2d4d158: jmp    2d4d15a
    0x2d4d15a: mov    rbx,rax
    0x2d4d15d: mov    rdi,rsp
    0x2d4d160: call   1e95740 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail>::~base_iterator()@plt>
    0x2d4d165: mov    rdi,rbx
    0x2d4d168: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d4d0c0";
}
// XP2 pending 0x2d4d180
void GameCore::Scripting::Manager::StartupGame() {
    /* XP2 assembly
    0x2d4d180: ret
    */
    throw "TODO: reconstruct 0x2d4d180";
}
// XP2 pending 0x2d4d190
void GameCore::Scripting::Manager::ShutdownGame() {
    /* XP2 assembly
    0x2d4d190: jmp    1e7fc00 <GameCore::Scripting::Manager::Uninitialize()@plt>
    */
    throw "TODO: reconstruct 0x2d4d190";
}
// XP2 pending 0x2d4d1e0
bool GameCore::Scripting::Manager::LoadGameplayScripts() {
    /* XP2 assembly
    0x2d4d1e0: push   rbp
    0x2d4d1e1: push   r15
    0x2d4d1e3: push   r14
    0x2d4d1e5: push   r12
    0x2d4d1e7: push   rbx
    0x2d4d1e8: mov    r14,rdi
    0x2d4d1eb: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d4d1f0: mov    r12,rax
    0x2d4d1f3: mov    bpl,0x1
    0x2d4d1f6: test   r12,r12
    0x2d4d1f9: je     2d4d251
    0x2d4d1fb: mov    rax,QWORD PTR [r12]
    0x2d4d1ff: mov    rdi,r12
    0x2d4d202: call   QWORD PTR [rax+0x28]
    0x2d4d205: mov    r15d,eax
    0x2d4d208: test   r15d,r15d
    0x2d4d20b: je     2d4d251
    0x2d4d20d: xor    ebp,ebp
    0x2d4d20f: mov    bl,0x1
    0x2d4d211: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d4d220: mov    rax,QWORD PTR [r12]
    0x2d4d224: mov    rdi,r12
    0x2d4d227: mov    esi,ebp
    0x2d4d229: call   QWORD PTR [rax+0x30]
    0x2d4d22c: mov    edx,0x1
    0x2d4d231: mov    ecx,0x1
    0x2d4d236: mov    rdi,r14
    0x2d4d239: mov    rsi,rax
    0x2d4d23c: call   1e38b20 <GameCore::Scripting::Manager::LoadState(wchar_t const*, bool, bool)@plt>
    0x2d4d241: and    bl,al
    0x2d4d243: add    ebp,0x1
    0x2d4d246: cmp    r15d,ebp
    0x2d4d249: jne    2d4d220
    0x2d4d24b: test   bl,bl
    0x2d4d24d: setne  bpl
    0x2d4d251: mov    eax,ebp
    0x2d4d253: pop    rbx
    0x2d4d254: pop    r12
    0x2d4d256: pop    r14
    0x2d4d258: pop    r15
    0x2d4d25a: pop    rbp
    0x2d4d25b: ret
    */
    throw "TODO: reconstruct 0x2d4d1e0";
}
// XP2 pending 0x2d4d260
bool GameCore::Scripting::Manager::LoadState(const Types::IOPath * pszPath, bool bAllowRedirection, bool bErrorOnFail) {
    /* XP2 assembly
    0x2d4d260: push   rbp
    0x2d4d261: push   r15
    0x2d4d263: push   r14
    0x2d4d265: push   r12
    0x2d4d267: push   rbx
    0x2d4d268: sub    rsp,0x960
    0x2d4d26f: mov    r12d,edx
    0x2d4d272: mov    rbx,rsi
    0x2d4d275: mov    r14,rdi
    0x2d4d278: test   rbx,rbx
    0x2d4d27b: je     2d4d3b8
    0x2d4d281: cmp    DWORD PTR [rbx],0x0
    0x2d4d284: je     2d4d3b8
    0x2d4d28a: mov    rdi,r14
    0x2d4d28d: mov    rsi,rbx
    0x2d4d290: call   1f463b0 <GameCore::Scripting::Manager::UnloadState(wchar_t const*)@plt>
    0x2d4d295: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d4d29a: mov    r15,rax
    0x2d4d29d: lea    rbp,[rsp+0x118]
    0x2d4d2a5: mov    rdi,rbp
    0x2d4d2a8: call   1eaf870 <Path::FixedBuffer::FixedBuffer()@plt>
    0x2d4d2ad: mov    rdi,rsp
    0x2d4d2b0: mov    rsi,rbp
    0x2d4d2b3: call   1e6f380 <String::Buffer<260u, (String::Encoding)4>::GetBufferWriter()@plt>
    0x2d4d2b8: mov    rdi,rsp
    0x2d4d2bb: call   1e54ce0 <String::Buffer<260u, (String::Encoding)4>::Writer::operator wchar_t*()@plt>
    0x2d4d2c0: mov    rbp,rax
    0x2d4d2c3: lea    rdi,[rsp+0x118]
    0x2d4d2cb: call   1e18060 <String::Buffer<260u, (String::Encoding)4>::GetBufferSize() const@plt>
    0x2d4d2d0: mov    rdi,rbx
    0x2d4d2d3: mov    rsi,rbp
    0x2d4d2d6: mov    rdx,rax
    0x2d4d2d9: call   1e2aa40 <Path::GetFileTitle(wchar_t const*, wchar_t*, unsigned long)@plt>
    0x2d4d2de: mov    rdi,rsp
    0x2d4d2e1: call   1eca920 <String::Buffer<260u, (String::Encoding)4>::Writer::~Writer()@plt>
    0x2d4d2e6: lea    rdi,[rsp+0x8]
    0x2d4d2eb: call   1eec480 <String::Buffer<260u, (String::Encoding)1>::Buffer()@plt>
    0x2d4d2f0: lea    rdi,[rsp+0x118]
    0x2d4d2f8: call   1f94280 <String::Base<(String::Encoding)4>::c_str() const@plt>
    0x2d4d2fd: lea    rdi,[rsp+0x8]
    0x2d4d302: mov    rsi,rax
    0x2d4d305: call   1f65300 <Platform::ConvertStringResult String::Buffer<260u, (String::Encoding)1>::TranslateFrom<(String::Encoding)4>(String::EncodingTraits<(String::Encoding)4>::CharacterType const*)@plt>
    0x2d4d30a: mov    rax,QWORD PTR [r15]
    0x2d4d30d: movzx  edx,r12b
    0x2d4d311: mov    rdi,r15
    0x2d4d314: mov    rsi,rbx
    0x2d4d317: call   QWORD PTR [rax+0x20]
    0x2d4d31a: test   al,al
    0x2d4d31c: je     2d4d3c8
    0x2d4d322: mov    rax,QWORD PTR [r15]
    0x2d4d325: mov    rbp,QWORD PTR [rax]
    0x2d4d328: lea    rdi,[rsp+0x8]
    0x2d4d32d: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2d4d332: xor    edx,edx
    0x2d4d334: mov    rdi,r15
    0x2d4d337: mov    rsi,rax
    0x2d4d33a: call   rbp
    0x2d4d33c: mov    rbp,rax
    0x2d4d33f: mov    rax,QWORD PTR [r15]
    0x2d4d342: mov    rdi,r15
    0x2d4d345: mov    rsi,rbp
    0x2d4d348: mov    rdx,rbx
    0x2d4d34b: call   QWORD PTR [rax+0x18]
    0x2d4d34e: test   al,al
    0x2d4d350: je     2d4d3bc
    0x2d4d352: mov    bl,0x1
    0x2d4d354: test   rbp,rbp
    0x2d4d357: je     2d4d3ca
    0x2d4d359: lea    rdi,[rsp+0x538]
    0x2d4d361: call   1e64150 <GameCore::Scripting::Manager::StateEntry::StateEntry()@plt>
    0x2d4d366: lea    rsi,[rsp+0x538]
    0x2d4d36e: mov    rdi,r14
    0x2d4d371: call   1f5aed0 <Types::List<GameCore::Scripting::Manager::StateEntry, 1u, 0u>::push_back(GameCore::Scripting::Manager::StateEntry const&)@plt>
    0x2d4d376: lea    rdi,[rsp+0x538]
    0x2d4d37e: call   1fa86f0 <GameCore::Scripting::Manager::StateEntry::~StateEntry()@plt>
    0x2d4d383: mov    rdi,r14
    0x2d4d386: call   1e41070 <Types::List<GameCore::Scripting::Manager::StateEntry, 1u, 0u>::back()@plt>
    0x2d4d38b: mov    QWORD PTR [rax+0x420],rbp
    0x2d4d392: mov    rdi,r14
    0x2d4d395: call   1e41070 <Types::List<GameCore::Scripting::Manager::StateEntry, 1u, 0u>::back()@plt>
    0x2d4d39a: lea    rsi,[rsp+0x118]
    0x2d4d3a2: mov    rdi,rax
    0x2d4d3a5: call   1f37e30 <Path::FixedBuffer::operator=(Path::FixedBuffer const&)@plt>
    0x2d4d3aa: mov    rax,QWORD PTR [r15]
    0x2d4d3ad: mov    rdi,r15
    0x2d4d3b0: mov    rsi,rbp
    0x2d4d3b3: call   QWORD PTR [rax+0x10]
    0x2d4d3b6: jmp    2d4d3ca
    0x2d4d3b8: xor    ebx,ebx
    0x2d4d3ba: jmp    2d4d3e1
    0x2d4d3bc: mov    rax,QWORD PTR [r15]
    0x2d4d3bf: mov    rdi,r15
    0x2d4d3c2: mov    rsi,rbp
    0x2d4d3c5: call   QWORD PTR [rax+0x8]
    0x2d4d3c8: xor    ebx,ebx
    0x2d4d3ca: lea    rdi,[rsp+0x8]
    0x2d4d3cf: call   1e37e90 <String::Base<(String::Encoding)1>::~Base()@plt>
    0x2d4d3d4: lea    rdi,[rsp+0x118]
    0x2d4d3dc: call   1e56a50 <String::Base<(String::Encoding)4>::~Base()@plt>
    0x2d4d3e1: mov    eax,ebx
    0x2d4d3e3: add    rsp,0x960
    0x2d4d3ea: pop    rbx
    0x2d4d3eb: pop    r12
    0x2d4d3ed: pop    r14
    0x2d4d3ef: pop    r15
    0x2d4d3f1: pop    rbp
    0x2d4d3f2: ret
    0x2d4d3f3: mov    rbx,rax
    0x2d4d3f6: lea    rdi,[rsp+0x538]
    0x2d4d3fe: call   1fa86f0 <GameCore::Scripting::Manager::StateEntry::~StateEntry()@plt>
    0x2d4d403: jmp    2d4d425
    0x2d4d405: jmp    2d4d422
    0x2d4d407: jmp    2d4d422
    0x2d4d409: jmp    2d4d422
    0x2d4d40b: mov    rbx,rax
    0x2d4d40e: jmp    2d4d42f
    0x2d4d410: mov    rbx,rax
    0x2d4d413: mov    rdi,rsp
    0x2d4d416: call   1eca920 <String::Buffer<260u, (String::Encoding)4>::Writer::~Writer()@plt>
    0x2d4d41b: jmp    2d4d42f
    0x2d4d41d: mov    rbx,rax
    0x2d4d420: jmp    2d4d42f
    0x2d4d422: mov    rbx,rax
    0x2d4d425: lea    rdi,[rsp+0x8]
    0x2d4d42a: call   1e37e90 <String::Base<(String::Encoding)1>::~Base()@plt>
    0x2d4d42f: lea    rdi,[rsp+0x118]
    0x2d4d437: call   1e56a50 <String::Base<(String::Encoding)4>::~Base()@plt>
    0x2d4d43c: mov    rdi,rbx
    0x2d4d43f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d4d260";
}
// XP2 pending 0x2d4d450
void GameCore::Scripting::Manager::UnloadState(const Types::IOPath * pszPath) {
    /* XP2 assembly
    0x2d4d450: push   rbp
    0x2d4d451: push   r15
    0x2d4d453: push   r14
    0x2d4d455: push   r13
    0x2d4d457: push   r12
    0x2d4d459: push   rbx
    0x2d4d45a: sub    rsp,0x478
    0x2d4d461: mov    rbx,rsi
    0x2d4d464: mov    r15,rdi
    0x2d4d467: test   rbx,rbx
    0x2d4d46a: je     2d4d5bc
    0x2d4d470: cmp    DWORD PTR [rbx],0x0
    0x2d4d473: je     2d4d5bc
    0x2d4d479: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d4d47e: mov    r14,rax
    0x2d4d481: lea    rbp,[rsp+0x58]
    0x2d4d486: mov    rdi,rbp
    0x2d4d489: call   1eaf870 <Path::FixedBuffer::FixedBuffer()@plt>
    0x2d4d48e: lea    rdi,[rsp+0x18]
    0x2d4d493: mov    rsi,rbp
    0x2d4d496: call   1e6f380 <String::Buffer<260u, (String::Encoding)4>::GetBufferWriter()@plt>
    0x2d4d49b: lea    rdi,[rsp+0x18]
    0x2d4d4a0: call   1e54ce0 <String::Buffer<260u, (String::Encoding)4>::Writer::operator wchar_t*()@plt>
    0x2d4d4a5: mov    rbp,rax
    0x2d4d4a8: lea    rdi,[rsp+0x58]
    0x2d4d4ad: call   1e18060 <String::Buffer<260u, (String::Encoding)4>::GetBufferSize() const@plt>
    0x2d4d4b2: mov    rdi,rbx
    0x2d4d4b5: mov    rsi,rbp
    0x2d4d4b8: mov    rdx,rax
    0x2d4d4bb: call   1e2aa40 <Path::GetFileTitle(wchar_t const*, wchar_t*, unsigned long)@plt>
    0x2d4d4c0: mov    QWORD PTR [rsp+0x30],r14
    0x2d4d4c5: lea    rdi,[rsp+0x18]
    0x2d4d4ca: call   1eca920 <String::Buffer<260u, (String::Encoding)4>::Writer::~Writer()@plt>
    0x2d4d4cf: lea    rdi,[rsp+0x8]
    0x2d4d4d4: mov    rsi,r15
    0x2d4d4d7: call   1f6de30 <Types::List<GameCore::Scripting::Manager::StateEntry, 1u, 0u>::begin()@plt>
    0x2d4d4dc: lea    r12,[rsp+0x48]
    0x2d4d4e1: lea    r14,[rsp+0x8]
    0x2d4d4e6: lea    r13,[rsp+0x58]
    0x2d4d4eb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d4d4f0: mov    rdi,r12
    0x2d4d4f3: mov    rsi,r15
    0x2d4d4f6: call   1eccb40 <Types::List<GameCore::Scripting::Manager::StateEntry, 1u, 0u>::end()@plt>
    0x2d4d4fb: mov    rdi,r14
    0x2d4d4fe: mov    rsi,r12
    0x2d4d501: call   1ee7f10 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail>::operator!=(Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail> const&) const@plt>
    0x2d4d506: mov    ebx,eax
    0x2d4d508: mov    rdi,r12
    0x2d4d50b: call   1e95740 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail>::~base_iterator()@plt>
    0x2d4d510: test   bl,bl
    0x2d4d512: je     2d4d548
    0x2d4d514: mov    rdi,r13
    0x2d4d517: call   1f94280 <String::Base<(String::Encoding)4>::c_str() const@plt>
    0x2d4d51c: mov    rbp,rax
    0x2d4d51f: mov    rdi,r14
    0x2d4d522: call   1f159b0 <Types::List<GameCore::Scripting::Manager::StateEntry, 1u, 0u>::iterator::operator*()@plt>
    0x2d4d527: mov    rdi,rax
    0x2d4d52a: call   1f94280 <String::Base<(String::Encoding)4>::c_str() const@plt>
    0x2d4d52f: mov    rdi,rbp
    0x2d4d532: mov    rsi,rax
    0x2d4d535: call   1f14ac0 <Platform::_wcsicmp(wchar_t const*, wchar_t const*)@plt>
    0x2d4d53a: test   eax,eax
    0x2d4d53c: je     2d4d54f
    0x2d4d53e: mov    rdi,r14
    0x2d4d541: call   1e1f610 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail>::operator++()@plt>
    0x2d4d546: jmp    2d4d4f0
    0x2d4d548: lea    rbx,[rsp+0x8]
    0x2d4d54d: jmp    2d4d5aa
    0x2d4d54f: mov    rbp,QWORD PTR [rsp+0x30]
    0x2d4d554: mov    rax,QWORD PTR [rbp+0x0]
    0x2d4d558: mov    rbx,QWORD PTR [rax+0x8]
    0x2d4d55c: lea    r14,[rsp+0x8]
    0x2d4d561: mov    rdi,r14
    0x2d4d564: call   1f159b0 <Types::List<GameCore::Scripting::Manager::StateEntry, 1u, 0u>::iterator::operator*()@plt>
    0x2d4d569: mov    rsi,QWORD PTR [rax+0x420]
    0x2d4d570: mov    rdi,rbp
    0x2d4d573: call   rbx
    0x2d4d575: movups xmm0,XMMWORD PTR [rsp+0x8]
    0x2d4d57a: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2d4d57f: lea    rdi,[rsp+0x38]
    0x2d4d584: lea    rdx,[rsp+0x20]
    0x2d4d589: mov    rsi,r15
    0x2d4d58c: call   1e430e0 <Types::List<GameCore::Scripting::Manager::StateEntry, 1u, 0u>::erase(Types::List<GameCore::Scripting::Manager::StateEntry, 1u, 0u>::iterator)@plt>
    0x2d4d591: lea    rbx,[rsp+0x8]
    0x2d4d596: lea    rdi,[rsp+0x38]
    0x2d4d59b: call   1e95740 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail>::~base_iterator()@plt>
    0x2d4d5a0: lea    rdi,[rsp+0x20]
    0x2d4d5a5: call   1e95740 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail>::~base_iterator()@plt>
    0x2d4d5aa: mov    rdi,rbx
    0x2d4d5ad: call   1e95740 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail>::~base_iterator()@plt>
    0x2d4d5b2: lea    rdi,[rsp+0x58]
    0x2d4d5b7: call   1e56a50 <String::Base<(String::Encoding)4>::~Base()@plt>
    0x2d4d5bc: add    rsp,0x478
    0x2d4d5c3: pop    rbx
    0x2d4d5c4: pop    r12
    0x2d4d5c6: pop    r13
    0x2d4d5c8: pop    r14
    0x2d4d5ca: pop    r15
    0x2d4d5cc: pop    rbp
    0x2d4d5cd: ret
    0x2d4d5ce: mov    rbx,rax
    0x2d4d5d1: lea    r14,[rsp+0x8]
    0x2d4d5d6: lea    rdi,[rsp+0x20]
    0x2d4d5db: call   1e95740 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail>::~base_iterator()@plt>
    0x2d4d5e0: jmp    2d4d60a
    0x2d4d5e2: jmp    2d4d5fd
    0x2d4d5e4: mov    rbx,rax
    0x2d4d5e7: jmp    2d4d612
    0x2d4d5e9: mov    rbx,rax
    0x2d4d5ec: lea    rdi,[rsp+0x18]
    0x2d4d5f1: call   1eca920 <String::Buffer<260u, (String::Encoding)4>::Writer::~Writer()@plt>
    0x2d4d5f6: jmp    2d4d612
    0x2d4d5f8: mov    rbx,rax
    0x2d4d5fb: jmp    2d4d612
    0x2d4d5fd: mov    rbx,rax
    0x2d4d600: jmp    2d4d60a
    0x2d4d602: mov    rbx,rax
    0x2d4d605: lea    r14,[rsp+0x8]
    0x2d4d60a: mov    rdi,r14
    0x2d4d60d: call   1e95740 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Scripting::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail>::~base_iterator()@plt>
    0x2d4d612: lea    rdi,[rsp+0x58]
    0x2d4d617: call   1e56a50 <String::Base<(String::Encoding)4>::~Base()@plt>
    0x2d4d61c: mov    rdi,rbx
    0x2d4d61f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d4d450";
}
// XP2 pending 0x2d4d1a0
bool GameCore::Scripting::Manager::IsGameCoreState(lua_State * L) const {
    /* XP2 assembly
    0x2d4d1a0: push   rbp
    0x2d4d1a1: push   rbx
    0x2d4d1a2: push   rax
    0x2d4d1a3: mov    rbx,rsi
    0x2d4d1a6: lea    rsi,[rip+0x23bcb0]        # 2f88e5d <typeinfo name for GameCore::Random+0x8d>
    0x2d4d1ad: mov    rdi,rbx
    0x2d4d1b0: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2d4d1b5: mov    esi,0xffffffff
    0x2d4d1ba: mov    rdi,rbx
    0x2d4d1bd: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2d4d1c2: test   eax,eax
    0x2d4d1c4: sete   bpl
    0x2d4d1c8: mov    esi,0x1
    0x2d4d1cd: mov    rdi,rbx
    0x2d4d1d0: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2d4d1d5: mov    eax,ebp
    0x2d4d1d7: add    rsp,0x8
    0x2d4d1db: pop    rbx
    0x2d4d1dc: pop    rbp
    0x2d4d1dd: ret
    */
    throw "TODO: reconstruct 0x2d4d1a0";
}
// XP2 pending 0x2d4d630
GameCore::Scripting::Manager & GameCore::Scripting::Manager::GetInstance() {
    /* XP2 assembly
    0x2d4d630: push   rax
    0x2d4d631: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2d4d636: mov    rdi,rax
    0x2d4d639: call   1ee8c10 <GameCore::Context::Instance::GetScripting()@plt>
    0x2d4d63e: pop    rcx
    0x2d4d63f: ret
    */
    throw "TODO: reconstruct 0x2d4d630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Scripting::Manager::StateEntry
// XP2 pending 0x2d4d800
GameCore::Scripting::Manager::StateEntry::~StateEntry() {
    /* XP2 assembly
    0x2d4d800: jmp    1e56a50 <String::Base<(String::Encoding)4>::~Base()@plt>
    */
    throw "TODO: reconstruct 0x2d4d800";
}
// XP2 pending 0x2d4e160
GameCore::Scripting::Manager::StateEntry::StateEntry(GameCore::Scripting::Manager::StateEntry &&) {
    /* XP2 assembly
    0x2d4e160: push   r14
    0x2d4e162: push   rbx
    0x2d4e163: push   rax
    0x2d4e164: mov    rbx,rsi
    0x2d4e167: mov    r14,rdi
    0x2d4e16a: call   1efdc70 <Path::FixedBuffer::FixedBuffer(Path::FixedBuffer const&)@plt>
    0x2d4e16f: mov    rax,QWORD PTR [rbx+0x420]
    0x2d4e176: mov    QWORD PTR [r14+0x420],rax
    0x2d4e17d: add    rsp,0x8
    0x2d4e181: pop    rbx
    0x2d4e182: pop    r14
    0x2d4e184: ret
    */
    throw "TODO: reconstruct 0x2d4e160";
}
// XP2 pending 0x2d4e190
GameCore::Scripting::Manager::StateEntry::StateEntry(const GameCore::Scripting::Manager::StateEntry &) {
    /* XP2 assembly
    0x2d4e190: push   r14
    0x2d4e192: push   rbx
    0x2d4e193: push   rax
    0x2d4e194: mov    rbx,rsi
    0x2d4e197: mov    r14,rdi
    0x2d4e19a: call   1efdc70 <Path::FixedBuffer::FixedBuffer(Path::FixedBuffer const&)@plt>
    0x2d4e19f: mov    rax,QWORD PTR [rbx+0x420]
    0x2d4e1a6: mov    QWORD PTR [r14+0x420],rax
    0x2d4e1ad: add    rsp,0x8
    0x2d4e1b1: pop    rbx
    0x2d4e1b2: pop    r14
    0x2d4e1b4: ret
    */
    throw "TODO: reconstruct 0x2d4e190";
}
// XP2 pending 0x2d4d7e0
GameCore::Scripting::Manager::StateEntry::StateEntry() {
    /* XP2 assembly
    0x2d4d7e0: push   rbx
    0x2d4d7e1: mov    rbx,rdi
    0x2d4d7e4: call   1eaf870 <Path::FixedBuffer::FixedBuffer()@plt>
    0x2d4d7e9: mov    QWORD PTR [rbx+0x420],0x0
    0x2d4d7f4: pop    rbx
    0x2d4d7f5: ret
    */
    throw "TODO: reconstruct 0x2d4d7e0";
}
#endif // XP2 scaffold
