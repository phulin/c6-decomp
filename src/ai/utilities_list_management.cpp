
#if 0 // XP2 scaffold
// GameCore::AI::Lists::Factory
// XP2 pending 0x21c2b80
std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > GameCore::AI::Lists::Factory::MakeLeaderQuery(const char * itemTable, const char * itemColumn, const char * systemName) {
    /* XP2 assembly
    0x21c2b80: push   r15
    0x21c2b82: push   r14
    0x21c2b84: push   r13
    0x21c2b86: push   r12
    0x21c2b88: push   rbx
    0x21c2b89: sub    rsp,0x10
    0x21c2b8d: mov    r15,rcx
    0x21c2b90: mov    r12,rdx
    0x21c2b93: mov    rbx,rsi
    0x21c2b96: mov    r14,rdi
    0x21c2b99: lea    r13,[rsp+0x8]
    0x21c2b9e: mov    rdi,r13
    0x21c2ba1: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21c2ba6: lea    rsi,[rip+0xc6faf2]        # 2e3269f <typeinfo name for GameCore::AI::UnitProduction+0x1f>
    0x21c2bad: xor    eax,eax
    0x21c2baf: mov    rdi,r13
    0x21c2bb2: mov    rdx,rbx
    0x21c2bb5: mov    rcx,r12
    0x21c2bb8: mov    r8,r15
    0x21c2bbb: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x21c2bc0: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x21c2bc5: mov    rdi,rax
    0x21c2bc8: call   1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    0x21c2bcd: mov    rbx,rax
    0x21c2bd0: mov    rax,QWORD PTR [rbx]
    0x21c2bd3: mov    r15,QWORD PTR [rax+0x18]
    0x21c2bd7: lea    rdi,[rsp+0x8]
    0x21c2bdc: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21c2be1: mov    edx,0xffffffff
    0x21c2be6: mov    rdi,rbx
    0x21c2be9: mov    rsi,rax
    0x21c2bec: call   r15
    0x21c2bef: mov    QWORD PTR [r14],rax
    0x21c2bf2: lea    rdi,[rsp+0x8]
    0x21c2bf7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21c2bfc: mov    rax,r14
    0x21c2bff: add    rsp,0x10
    0x21c2c03: pop    rbx
    0x21c2c04: pop    r12
    0x21c2c06: pop    r13
    0x21c2c08: pop    r14
    0x21c2c0a: pop    r15
    0x21c2c0c: ret
    0x21c2c0d: jmp    21c2c0f
    0x21c2c0f: mov    rbx,rax
    0x21c2c12: lea    rdi,[rsp+0x8]
    0x21c2c17: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21c2c1c: mov    rdi,rbx
    0x21c2c1f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21c2b80";
}
// XP2 pending 0x21c2c30
std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > GameCore::AI::Lists::Factory::MakeCivilizationQuery(const char * itemTable, const char * itemColumn, const char * systemName) {
    /* XP2 assembly
    0x21c2c30: push   r15
    0x21c2c32: push   r14
    0x21c2c34: push   r13
    0x21c2c36: push   r12
    0x21c2c38: push   rbx
    0x21c2c39: sub    rsp,0x10
    0x21c2c3d: mov    r15,rcx
    0x21c2c40: mov    r12,rdx
    0x21c2c43: mov    rbx,rsi
    0x21c2c46: mov    r14,rdi
    0x21c2c49: lea    r13,[rsp+0x8]
    0x21c2c4e: mov    rdi,r13
    0x21c2c51: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21c2c56: lea    rsi,[rip+0xc6fe70]        # 2e32acd <typeinfo name for GameCore::AI::UnitProduction+0x44d>
    0x21c2c5d: xor    eax,eax
    0x21c2c5f: mov    rdi,r13
    0x21c2c62: mov    rdx,rbx
    0x21c2c65: mov    rcx,r12
    0x21c2c68: mov    r8,r15
    0x21c2c6b: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x21c2c70: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x21c2c75: mov    rdi,rax
    0x21c2c78: call   1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    0x21c2c7d: mov    rbx,rax
    0x21c2c80: mov    rax,QWORD PTR [rbx]
    0x21c2c83: mov    r15,QWORD PTR [rax+0x18]
    0x21c2c87: lea    rdi,[rsp+0x8]
    0x21c2c8c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21c2c91: mov    edx,0xffffffff
    0x21c2c96: mov    rdi,rbx
    0x21c2c99: mov    rsi,rax
    0x21c2c9c: call   r15
    0x21c2c9f: mov    QWORD PTR [r14],rax
    0x21c2ca2: lea    rdi,[rsp+0x8]
    0x21c2ca7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21c2cac: mov    rax,r14
    0x21c2caf: add    rsp,0x10
    0x21c2cb3: pop    rbx
    0x21c2cb4: pop    r12
    0x21c2cb6: pop    r13
    0x21c2cb8: pop    r14
    0x21c2cba: pop    r15
    0x21c2cbc: ret
    0x21c2cbd: jmp    21c2cbf
    0x21c2cbf: mov    rbx,rax
    0x21c2cc2: lea    rdi,[rsp+0x8]
    0x21c2cc7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21c2ccc: mov    rdi,rbx
    0x21c2ccf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21c2c30";
}
// XP2 pending 0x21c2ce0
std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > GameCore::AI::Lists::Factory::MakeAgendaQuery(const char * itemTable, const char * itemColumn, const char * systemName) {
    /* XP2 assembly
    0x21c2ce0: push   r15
    0x21c2ce2: push   r14
    0x21c2ce4: push   r13
    0x21c2ce6: push   r12
    0x21c2ce8: push   rbx
    0x21c2ce9: sub    rsp,0x10
    0x21c2ced: mov    r15,rcx
    0x21c2cf0: mov    r12,rdx
    0x21c2cf3: mov    rbx,rsi
    0x21c2cf6: mov    r14,rdi
    0x21c2cf9: lea    r13,[rsp+0x8]
    0x21c2cfe: mov    rdi,r13
    0x21c2d01: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21c2d06: lea    rsi,[rip+0xc7000e]        # 2e32d1b <typeinfo name for GameCore::AI::UnitProduction+0x69b>
    0x21c2d0d: xor    eax,eax
    0x21c2d0f: mov    rdi,r13
    0x21c2d12: mov    rdx,rbx
    0x21c2d15: mov    rcx,r12
    0x21c2d18: mov    r8,r15
    0x21c2d1b: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x21c2d20: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x21c2d25: mov    rdi,rax
    0x21c2d28: call   1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    0x21c2d2d: mov    rbx,rax
    0x21c2d30: mov    rax,QWORD PTR [rbx]
    0x21c2d33: mov    r15,QWORD PTR [rax+0x18]
    0x21c2d37: lea    rdi,[rsp+0x8]
    0x21c2d3c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21c2d41: mov    edx,0xffffffff
    0x21c2d46: mov    rdi,rbx
    0x21c2d49: mov    rsi,rax
    0x21c2d4c: call   r15
    0x21c2d4f: mov    QWORD PTR [r14],rax
    0x21c2d52: lea    rdi,[rsp+0x8]
    0x21c2d57: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21c2d5c: mov    rax,r14
    0x21c2d5f: add    rsp,0x10
    0x21c2d63: pop    rbx
    0x21c2d64: pop    r12
    0x21c2d66: pop    r13
    0x21c2d68: pop    r14
    0x21c2d6a: pop    r15
    0x21c2d6c: ret
    0x21c2d6d: jmp    21c2d6f
    0x21c2d6f: mov    rbx,rax
    0x21c2d72: lea    rdi,[rsp+0x8]
    0x21c2d77: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21c2d7c: mov    rdi,rbx
    0x21c2d7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21c2ce0";
}
// XP2 pending 0x21c2d90
std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > GameCore::AI::Lists::Factory::MakeListQuery(const char * itemTable, const char * itemColumn, const char * systemName) {
    /* XP2 assembly
    0x21c2d90: push   r15
    0x21c2d92: push   r14
    0x21c2d94: push   r13
    0x21c2d96: push   r12
    0x21c2d98: push   rbx
    0x21c2d99: sub    rsp,0x10
    0x21c2d9d: mov    r15,rcx
    0x21c2da0: mov    r12,rdx
    0x21c2da3: mov    rbx,rsi
    0x21c2da6: mov    r14,rdi
    0x21c2da9: lea    r13,[rsp+0x8]
    0x21c2dae: mov    rdi,r13
    0x21c2db1: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21c2db6: lea    rsi,[rip+0xc701a0]        # 2e32f5d <typeinfo name for GameCore::AI::UnitProduction+0x8dd>
    0x21c2dbd: xor    eax,eax
    0x21c2dbf: mov    rdi,r13
    0x21c2dc2: mov    rdx,rbx
    0x21c2dc5: mov    rcx,r12
    0x21c2dc8: mov    r8,r15
    0x21c2dcb: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x21c2dd0: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x21c2dd5: mov    rdi,rax
    0x21c2dd8: call   1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    0x21c2ddd: mov    rbx,rax
    0x21c2de0: mov    rax,QWORD PTR [rbx]
    0x21c2de3: mov    r15,QWORD PTR [rax+0x18]
    0x21c2de7: lea    rdi,[rsp+0x8]
    0x21c2dec: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21c2df1: mov    edx,0xffffffff
    0x21c2df6: mov    rdi,rbx
    0x21c2df9: mov    rsi,rax
    0x21c2dfc: call   r15
    0x21c2dff: mov    QWORD PTR [r14],rax
    0x21c2e02: lea    rdi,[rsp+0x8]
    0x21c2e07: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21c2e0c: mov    rax,r14
    0x21c2e0f: add    rsp,0x10
    0x21c2e13: pop    rbx
    0x21c2e14: pop    r12
    0x21c2e16: pop    r13
    0x21c2e18: pop    r14
    0x21c2e1a: pop    r15
    0x21c2e1c: ret
    0x21c2e1d: jmp    21c2e1f
    0x21c2e1f: mov    rbx,rax
    0x21c2e22: lea    rdi,[rsp+0x8]
    0x21c2e27: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21c2e2c: mov    rdi,rbx
    0x21c2e2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21c2d90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Lists::Handler<FixedPointT<8> >
// XP2 pending 0x21014a0
GameCore::AI::Lists::Handler<FixedPointT<8> >::~Handler() {
    /* XP2 assembly
    0x21014a0: push   rbx
    0x21014a1: mov    rbx,rdi
    0x21014a4: lea    rdi,[rbx+0x110]
    0x21014ab: call   1f47570 <std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x21014b0: lea    rdi,[rbx+0xe0]
    0x21014b7: call   1f8cb90 <std::__1::function<void (Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)>::~function()@plt>
    0x21014bc: lea    rdi,[rbx+0xb0]
    0x21014c3: call   1ed6380 <std::__1::function<FixedPointT<8u> (Database::IDatabaseQuery1*)>::~function()@plt>
    0x21014c8: mov    rdi,rbx
    0x21014cb: sub    rdi,0xffffffffffffff80
    0x21014cf: call   1e206c0 <std::__1::function<void (Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)>::~function()@plt>
    0x21014d4: lea    rdi,[rbx+0x50]
    0x21014d8: call   1f23a70 <std::__1::function<int (int)>::~function()@plt>
    0x21014dd: lea    rdi,[rbx+0x20]
    0x21014e1: call   1ea3450 <std::__1::function<int ()>::~function()@plt>
    0x21014e6: mov    rdi,QWORD PTR [rbx+0x18]
    0x21014ea: mov    QWORD PTR [rbx+0x18],0x0
    0x21014f2: test   rdi,rdi
    0x21014f5: je     21014fc
    0x21014f7: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21014fc: mov    rdi,QWORD PTR [rbx+0x10]
    0x2101500: mov    QWORD PTR [rbx+0x10],0x0
    0x2101508: test   rdi,rdi
    0x210150b: je     2101512
    0x210150d: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101512: mov    rdi,QWORD PTR [rbx+0x8]
    0x2101516: mov    QWORD PTR [rbx+0x8],0x0
    0x210151e: test   rdi,rdi
    0x2101521: je     2101528
    0x2101523: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101528: mov    rdi,QWORD PTR [rbx]
    0x210152b: mov    QWORD PTR [rbx],0x0
    0x2101532: test   rdi,rdi
    0x2101535: je     210153d
    0x2101537: pop    rbx
    0x2101538: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210153d: pop    rbx
    0x210153e: ret
    */
    throw "TODO: reconstruct 0x21014a0";
}
// XP2 pending 0x21011c0
GameCore::AI::Lists::Handler<FixedPointT<8> >::Handler() {
    /* XP2 assembly
    0x21011c0: mov    QWORD PTR [rdi+0x40],0x0
    0x21011c8: mov    QWORD PTR [rdi+0x70],0x0
    0x21011d0: mov    QWORD PTR [rdi+0xa0],0x0
    0x21011db: mov    QWORD PTR [rdi+0xd0],0x0
    0x21011e6: mov    QWORD PTR [rdi+0x100],0x0
    0x21011f1: mov    QWORD PTR [rdi+0x130],0x0
    0x21011fc: xorps  xmm0,xmm0
    0x21011ff: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2101203: movups XMMWORD PTR [rdi],xmm0
    0x2101206: lea    rdi,[rdi+0x140]
    0x210120d: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x21011c0";
}
// XP2 pending 0x2103ea0
void GameCore::AI::Lists::Handler<FixedPointT<8> >::Uninitialize() {
    /* XP2 assembly
    0x2103ea0: push   rbx
    0x2103ea1: mov    rbx,rdi
    0x2103ea4: mov    rdi,QWORD PTR [rbx]
    0x2103ea7: mov    QWORD PTR [rbx],0x0
    0x2103eae: test   rdi,rdi
    0x2103eb1: je     2103eb8
    0x2103eb3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103eb8: mov    rdi,QWORD PTR [rbx+0x8]
    0x2103ebc: mov    QWORD PTR [rbx+0x8],0x0
    0x2103ec4: test   rdi,rdi
    0x2103ec7: je     2103ece
    0x2103ec9: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103ece: mov    rdi,QWORD PTR [rbx+0x10]
    0x2103ed2: mov    QWORD PTR [rbx+0x10],0x0
    0x2103eda: test   rdi,rdi
    0x2103edd: je     2103ee5
    0x2103edf: pop    rbx
    0x2103ee0: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103ee5: pop    rbx
    0x2103ee6: ret
    */
    throw "TODO: reconstruct 0x2103ea0";
}
// XP2 pending 0x21274d0
void GameCore::AI::Lists::Handler<FixedPointT<8> >::ExecuteLeaderQuery(GameCore::AI::Lists::Handler<FixedPointT<8> >::LIST & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap) {
    /* XP2 assembly
    0x21274d0: push   rbp
    0x21274d1: push   r15
    0x21274d3: push   r14
    0x21274d5: push   r13
    0x21274d7: push   r12
    0x21274d9: push   rbx
    0x21274da: push   rax
    0x21274db: mov    r14d,r8d
    0x21274de: mov    r12,rdx
    0x21274e1: mov    QWORD PTR [rsp],rsi
    0x21274e5: mov    rbx,rdi
    0x21274e8: mov    rdi,QWORD PTR [rbx]
    0x21274eb: test   rdi,rdi
    0x21274ee: je     2127767
    0x21274f4: mov    r15d,ecx
    0x21274f7: mov    rax,QWORD PTR [rdi]
    0x21274fa: call   QWORD PTR [rax+0x38]
    0x21274fd: mov    rdi,QWORD PTR [rbx]
    0x2127500: mov    rax,QWORD PTR [rdi]
    0x2127503: mov    esi,0x1
    0x2127508: mov    ecx,0xffffffff
    0x212750d: mov    rdx,r12
    0x2127510: call   QWORD PTR [rax+0x90]
    0x2127516: mov    rbp,QWORD PTR [rsp]
    0x212751a: mov    rdi,rbp
    0x212751d: call   1f5e730 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2127522: lea    rdi,[rbx+0x20]
    0x2127526: call   1fb1ba0 <std::__1::function<int ()>::operator()() const@plt>
    0x212752b: lea    rdx,[rbx+0x140]
    0x2127532: mov    rdi,rbp
    0x2127535: mov    esi,eax
    0x2127537: call   1eb8ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned int, FixedPointT<8u> const&)@plt>
    0x212753c: mov    rdi,rbx
    0x212753f: sub    rdi,0xffffffffffffff80
    0x2127543: mov    rsi,rbp
    0x2127546: call   1eb9950 <std::__1::function<void (Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)>::operator()(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x212754b: mov    rdi,QWORD PTR [rbx]
    0x212754e: mov    rax,QWORD PTR [rdi]
    0x2127551: call   QWORD PTR [rax+0x20]
    0x2127554: mov    rdi,QWORD PTR [rbx]
    0x2127557: test   al,al
    0x2127559: je     2127627
    0x212755f: lea    r12,[rbx+0x50]
    0x2127563: lea    r13,[rbx+0xe0]
    0x212756a: mov    ebp,r15d
    0x212756d: nop    DWORD PTR [rax]
    0x2127570: mov    rax,QWORD PTR [rdi]
    0x2127573: mov    esi,0x6
    0x2127578: call   QWORD PTR [rax+0xd0]
    0x212757e: cmp    eax,0x5
    0x2127581: je     212759c
    0x2127583: mov    rdi,QWORD PTR [rbx]
    0x2127586: mov    rax,QWORD PTR [rdi]
    0x2127589: mov    esi,0x6
    0x212758e: call   QWORD PTR [rax+0xf8]
    0x2127594: add    eax,0xffffffff
    0x2127597: cmp    eax,r14d
    0x212759a: jg     2127611
    0x212759c: mov    rdi,QWORD PTR [rbx]
    0x212759f: mov    rax,QWORD PTR [rdi]
    0x21275a2: mov    esi,0x7
    0x21275a7: call   QWORD PTR [rax+0xd0]
    0x21275ad: cmp    eax,0x5
    0x21275b0: je     21275c8
    0x21275b2: mov    rdi,QWORD PTR [rbx]
    0x21275b5: mov    rax,QWORD PTR [rdi]
    0x21275b8: mov    esi,0x7
    0x21275bd: call   QWORD PTR [rax+0xf8]
    0x21275c3: cmp    eax,r14d
    0x21275c6: jle    2127611
    0x21275c8: mov    rdi,QWORD PTR [rbx]
    0x21275cb: mov    rax,QWORD PTR [rdi]
    0x21275ce: xor    esi,esi
    0x21275d0: call   QWORD PTR [rax+0xf8]
    0x21275d6: test   eax,eax
    0x21275d8: jle    2127611
    0x21275da: mov    rdi,QWORD PTR [rbx]
    0x21275dd: mov    rax,QWORD PTR [rdi]
    0x21275e0: xor    esi,esi
    0x21275e2: call   QWORD PTR [rax+0xf8]
    0x21275e8: mov    rdi,r12
    0x21275eb: mov    esi,eax
    0x21275ed: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x21275f2: mov    r15,QWORD PTR [rbx]
    0x21275f5: movsxd rsi,eax
    0x21275f8: mov    rdi,QWORD PTR [rsp]
    0x21275fc: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2127601: xor    ecx,ecx
    0x2127603: mov    rdi,r13
    0x2127606: mov    rsi,r15
    0x2127609: mov    rdx,rax
    0x212760c: call   1e65860 <std::__1::function<void (Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)>::operator()(Database::IDatabaseQuery1*, FixedPointT<8u>&, bool) const@plt>
    0x2127611: mov    rdi,QWORD PTR [rbx]
    0x2127614: mov    rax,QWORD PTR [rdi]
    0x2127617: call   QWORD PTR [rax+0x20]
    0x212761a: mov    rdi,QWORD PTR [rbx]
    0x212761d: test   al,al
    0x212761f: jne    2127570
    0x2127625: jmp    212762a
    0x2127627: mov    ebp,r15d
    0x212762a: mov    rax,QWORD PTR [rdi]
    0x212762d: call   QWORD PTR [rax+0x38]
    0x2127630: call   1ec8e20 <GameCore::Definitions::GetCivilizationDefinitions()@plt>
    0x2127635: mov    rdi,rax
    0x2127638: mov    esi,ebp
    0x212763a: call   1fa2d70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::Find(unsigned int) const@plt>
    0x212763f: test   rax,rax
    0x2127642: je     2127767
    0x2127648: mov    rdi,rax
    0x212764b: call   1f72720 <GameCore::Definition::Civilization::GetCivilizationType() const@plt>
    0x2127650: mov    r15,rax
    0x2127653: mov    rdi,QWORD PTR [rbx+0x8]
    0x2127657: mov    rax,QWORD PTR [rdi]
    0x212765a: call   QWORD PTR [rax+0x38]
    0x212765d: mov    rdi,QWORD PTR [rbx+0x8]
    0x2127661: mov    rax,QWORD PTR [rdi]
    0x2127664: mov    esi,0x1
    0x2127669: mov    ecx,0xffffffff
    0x212766e: mov    rdx,r15
    0x2127671: call   QWORD PTR [rax+0x90]
    0x2127677: mov    rdi,QWORD PTR [rbx+0x8]
    0x212767b: mov    rax,QWORD PTR [rdi]
    0x212767e: call   QWORD PTR [rax+0x20]
    0x2127681: mov    rdi,QWORD PTR [rbx+0x8]
    0x2127685: test   al,al
    0x2127687: je     2127761
    0x212768d: lea    r15,[rbx+0x50]
    0x2127691: lea    r12,[rbx+0xe0]
    0x2127698: nop    DWORD PTR [rax+rax*1+0x0]
    0x21276a0: mov    rax,QWORD PTR [rdi]
    0x21276a3: mov    esi,0x6
    0x21276a8: call   QWORD PTR [rax+0xd0]
    0x21276ae: cmp    eax,0x5
    0x21276b1: je     21276d1
    0x21276b3: mov    rdi,QWORD PTR [rbx+0x8]
    0x21276b7: mov    rax,QWORD PTR [rdi]
    0x21276ba: mov    esi,0x6
    0x21276bf: call   QWORD PTR [rax+0xf8]
    0x21276c5: add    eax,0xffffffff
    0x21276c8: cmp    eax,r14d
    0x21276cb: jg     2127767
    0x21276d1: mov    rdi,QWORD PTR [rbx+0x8]
    0x21276d5: mov    rax,QWORD PTR [rdi]
    0x21276d8: mov    esi,0x7
    0x21276dd: call   QWORD PTR [rax+0xd0]
    0x21276e3: cmp    eax,0x5
    0x21276e6: je     21276ff
    0x21276e8: mov    rdi,QWORD PTR [rbx+0x8]
    0x21276ec: mov    rax,QWORD PTR [rdi]
    0x21276ef: mov    esi,0x7
    0x21276f4: call   QWORD PTR [rax+0xf8]
    0x21276fa: cmp    eax,r14d
    0x21276fd: jle    2127767
    0x21276ff: mov    rdi,QWORD PTR [rbx+0x8]
    0x2127703: mov    rax,QWORD PTR [rdi]
    0x2127706: xor    esi,esi
    0x2127708: call   QWORD PTR [rax+0xf8]
    0x212770e: test   eax,eax
    0x2127710: jle    212774b
    0x2127712: mov    rdi,QWORD PTR [rbx+0x8]
    0x2127716: mov    rax,QWORD PTR [rdi]
    0x2127719: xor    esi,esi
    0x212771b: call   QWORD PTR [rax+0xf8]
    0x2127721: mov    rdi,r15
    0x2127724: mov    esi,eax
    0x2127726: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x212772b: mov    rbp,QWORD PTR [rbx+0x8]
    0x212772f: movsxd rsi,eax
    0x2127732: mov    rdi,QWORD PTR [rsp]
    0x2127736: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x212773b: xor    ecx,ecx
    0x212773d: mov    rdi,r12
    0x2127740: mov    rsi,rbp
    0x2127743: mov    rdx,rax
    0x2127746: call   1e65860 <std::__1::function<void (Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)>::operator()(Database::IDatabaseQuery1*, FixedPointT<8u>&, bool) const@plt>
    0x212774b: mov    rdi,QWORD PTR [rbx+0x8]
    0x212774f: mov    rax,QWORD PTR [rdi]
    0x2127752: call   QWORD PTR [rax+0x20]
    0x2127755: mov    rdi,QWORD PTR [rbx+0x8]
    0x2127759: test   al,al
    0x212775b: jne    21276a0
    0x2127761: mov    rax,QWORD PTR [rdi]
    0x2127764: call   QWORD PTR [rax+0x38]
    0x2127767: add    rsp,0x8
    0x212776b: pop    rbx
    0x212776c: pop    r12
    0x212776e: pop    r13
    0x2127770: pop    r14
    0x2127772: pop    r15
    0x2127774: pop    rbp
    0x2127775: ret
    */
    throw "TODO: reconstruct 0x21274d0";
}
// XP2 pending 0x2127350
void GameCore::AI::Lists::Handler<FixedPointT<8> >::ExecuteAgendaQuery(GameCore::AI::Lists::Handler<FixedPointT<8> >::LIST & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap) {
    /* XP2 assembly
    0x2127350: push   rbp
    0x2127351: push   r15
    0x2127353: push   r14
    0x2127355: push   r13
    0x2127357: push   r12
    0x2127359: push   rbx
    0x212735a: push   rax
    0x212735b: mov    r13d,ecx
    0x212735e: mov    ebp,edx
    0x2127360: mov    r14,rsi
    0x2127363: mov    rbx,rdi
    0x2127366: cmp    ebp,0xffffffff
    0x2127369: je     21274a6
    0x212736f: mov    rax,QWORD PTR [rbx+0x10]
    0x2127373: test   rax,rax
    0x2127376: je     21274a6
    0x212737c: call   1ef1980 <GameCore::Definitions::GetAgendaDefinitions()@plt>
    0x2127381: mov    rdi,rax
    0x2127384: mov    esi,ebp
    0x2127386: call   1eeb8a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::At(unsigned int) const@plt>
    0x212738b: mov    rdi,rax
    0x212738e: call   1f2f490 <GameCore::Definition::Agenda::GetAgendaType() const@plt>
    0x2127393: mov    rbp,rax
    0x2127396: mov    rdi,QWORD PTR [rbx+0x10]
    0x212739a: mov    rax,QWORD PTR [rdi]
    0x212739d: call   QWORD PTR [rax+0x38]
    0x21273a0: mov    rdi,QWORD PTR [rbx+0x10]
    0x21273a4: mov    rax,QWORD PTR [rdi]
    0x21273a7: mov    esi,0x1
    0x21273ac: mov    ecx,0xffffffff
    0x21273b1: mov    rdx,rbp
    0x21273b4: call   QWORD PTR [rax+0x90]
    0x21273ba: mov    rdi,QWORD PTR [rbx+0x10]
    0x21273be: mov    rax,QWORD PTR [rdi]
    0x21273c1: call   QWORD PTR [rax+0x20]
    0x21273c4: mov    rdi,QWORD PTR [rbx+0x10]
    0x21273c8: test   al,al
    0x21273ca: je     21274a0
    0x21273d0: lea    r15,[rbx+0x50]
    0x21273d4: lea    r12,[rbx+0xe0]
    0x21273db: nop    DWORD PTR [rax+rax*1+0x0]
    0x21273e0: mov    rax,QWORD PTR [rdi]
    0x21273e3: mov    esi,0x6
    0x21273e8: call   QWORD PTR [rax+0xd0]
    0x21273ee: cmp    eax,0x5
    0x21273f1: je     2127411
    0x21273f3: mov    rdi,QWORD PTR [rbx+0x10]
    0x21273f7: mov    rax,QWORD PTR [rdi]
    0x21273fa: mov    esi,0x6
    0x21273ff: call   QWORD PTR [rax+0xf8]
    0x2127405: add    eax,0xffffffff
    0x2127408: cmp    eax,r13d
    0x212740b: jg     21274a6
    0x2127411: mov    rdi,QWORD PTR [rbx+0x10]
    0x2127415: mov    rax,QWORD PTR [rdi]
    0x2127418: mov    esi,0x7
    0x212741d: call   QWORD PTR [rax+0xd0]
    0x2127423: cmp    eax,0x5
    0x2127426: je     212743f
    0x2127428: mov    rdi,QWORD PTR [rbx+0x10]
    0x212742c: mov    rax,QWORD PTR [rdi]
    0x212742f: mov    esi,0x7
    0x2127434: call   QWORD PTR [rax+0xf8]
    0x212743a: cmp    eax,r13d
    0x212743d: jle    21274a6
    0x212743f: mov    rdi,QWORD PTR [rbx+0x10]
    0x2127443: mov    rax,QWORD PTR [rdi]
    0x2127446: xor    esi,esi
    0x2127448: call   QWORD PTR [rax+0xf8]
    0x212744e: test   eax,eax
    0x2127450: jle    212748a
    0x2127452: mov    rdi,QWORD PTR [rbx+0x10]
    0x2127456: mov    rax,QWORD PTR [rdi]
    0x2127459: xor    esi,esi
    0x212745b: call   QWORD PTR [rax+0xf8]
    0x2127461: mov    rdi,r15
    0x2127464: mov    esi,eax
    0x2127466: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x212746b: mov    rbp,QWORD PTR [rbx+0x10]
    0x212746f: movsxd rsi,eax
    0x2127472: mov    rdi,r14
    0x2127475: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x212747a: xor    ecx,ecx
    0x212747c: mov    rdi,r12
    0x212747f: mov    rsi,rbp
    0x2127482: mov    rdx,rax
    0x2127485: call   1e65860 <std::__1::function<void (Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)>::operator()(Database::IDatabaseQuery1*, FixedPointT<8u>&, bool) const@plt>
    0x212748a: mov    rdi,QWORD PTR [rbx+0x10]
    0x212748e: mov    rax,QWORD PTR [rdi]
    0x2127491: call   QWORD PTR [rax+0x20]
    0x2127494: mov    rdi,QWORD PTR [rbx+0x10]
    0x2127498: test   al,al
    0x212749a: jne    21273e0
    0x21274a0: mov    rax,QWORD PTR [rdi]
    0x21274a3: call   QWORD PTR [rax+0x38]
    0x21274a6: add    rsp,0x8
    0x21274aa: pop    rbx
    0x21274ab: pop    r12
    0x21274ad: pop    r13
    0x21274af: pop    r14
    0x21274b1: pop    r15
    0x21274b3: pop    rbp
    0x21274b4: ret
    */
    throw "TODO: reconstruct 0x2127350";
}
// XP2 pending 0x21dd620
void GameCore::AI::Lists::Handler<FixedPointT<8> >::AddListDirectly(const char * listName, GameCore::Player::Instance & player, GameCore::HandicapTypes handicap, bool removeValue) {
    /* XP2 assembly
    0x21dd620: push   rbp
    0x21dd621: push   r15
    0x21dd623: push   r14
    0x21dd625: push   r13
    0x21dd627: push   r12
    0x21dd629: push   rbx
    0x21dd62a: push   rax
    0x21dd62b: mov    r13d,r8d
    0x21dd62e: mov    r15d,ecx
    0x21dd631: mov    rbp,rsi
    0x21dd634: mov    rbx,rdi
    0x21dd637: cmp    QWORD PTR [rbx+0x130],0x0
    0x21dd63f: je     21dd794
    0x21dd645: test   rbp,rbp
    0x21dd648: je     21dd794
    0x21dd64e: mov    rax,QWORD PTR [rbx+0x18]
    0x21dd652: test   rax,rax
    0x21dd655: je     21dd794
    0x21dd65b: lea    rdi,[rbx+0x110]
    0x21dd662: mov    rsi,rdx
    0x21dd665: call   1eb3610 <std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::operator()(GameCore::Player::Instance&) const@plt>
    0x21dd66a: mov    r14,rax
    0x21dd66d: mov    rdi,r14
    0x21dd670: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21dd675: test   eax,eax
    0x21dd677: je     21dd794
    0x21dd67d: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dd681: mov    rax,QWORD PTR [rdi]
    0x21dd684: call   QWORD PTR [rax+0x38]
    0x21dd687: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dd68b: mov    rax,QWORD PTR [rdi]
    0x21dd68e: mov    esi,0x1
    0x21dd693: mov    ecx,0xffffffff
    0x21dd698: mov    rdx,rbp
    0x21dd69b: call   QWORD PTR [rax+0x90]
    0x21dd6a1: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dd6a5: mov    rax,QWORD PTR [rdi]
    0x21dd6a8: call   QWORD PTR [rax+0x20]
    0x21dd6ab: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dd6af: test   al,al
    0x21dd6b1: je     21dd78e
    0x21dd6b7: lea    rax,[rbx+0x50]
    0x21dd6bb: mov    QWORD PTR [rsp],rax
    0x21dd6bf: lea    r12,[rbx+0xe0]
    0x21dd6c6: movzx  r13d,r13b
    0x21dd6ca: nop    WORD PTR [rax+rax*1+0x0]
    0x21dd6d0: mov    rax,QWORD PTR [rdi]
    0x21dd6d3: mov    esi,0x6
    0x21dd6d8: call   QWORD PTR [rax+0xd0]
    0x21dd6de: cmp    eax,0x5
    0x21dd6e1: je     21dd6fd
    0x21dd6e3: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dd6e7: mov    rax,QWORD PTR [rdi]
    0x21dd6ea: mov    esi,0x6
    0x21dd6ef: call   QWORD PTR [rax+0xf8]
    0x21dd6f5: add    eax,0xffffffff
    0x21dd6f8: cmp    eax,r15d
    0x21dd6fb: jg     21dd778
    0x21dd6fd: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dd701: mov    rax,QWORD PTR [rdi]
    0x21dd704: mov    esi,0x7
    0x21dd709: call   QWORD PTR [rax+0xd0]
    0x21dd70f: cmp    eax,0x5
    0x21dd712: je     21dd72b
    0x21dd714: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dd718: mov    rax,QWORD PTR [rdi]
    0x21dd71b: mov    esi,0x7
    0x21dd720: call   QWORD PTR [rax+0xf8]
    0x21dd726: cmp    eax,r15d
    0x21dd729: jle    21dd778
    0x21dd72b: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dd72f: mov    rax,QWORD PTR [rdi]
    0x21dd732: xor    esi,esi
    0x21dd734: call   QWORD PTR [rax+0xf8]
    0x21dd73a: test   eax,eax
    0x21dd73c: jle    21dd778
    0x21dd73e: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dd742: mov    rax,QWORD PTR [rdi]
    0x21dd745: xor    esi,esi
    0x21dd747: call   QWORD PTR [rax+0xf8]
    0x21dd74d: mov    rdi,QWORD PTR [rsp]
    0x21dd751: mov    esi,eax
    0x21dd753: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x21dd758: mov    rbp,QWORD PTR [rbx+0x18]
    0x21dd75c: movsxd rsi,eax
    0x21dd75f: mov    rdi,r14
    0x21dd762: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21dd767: mov    rdi,r12
    0x21dd76a: mov    rsi,rbp
    0x21dd76d: mov    rdx,rax
    0x21dd770: mov    ecx,r13d
    0x21dd773: call   1e65860 <std::__1::function<void (Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)>::operator()(Database::IDatabaseQuery1*, FixedPointT<8u>&, bool) const@plt>
    0x21dd778: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dd77c: mov    rax,QWORD PTR [rdi]
    0x21dd77f: call   QWORD PTR [rax+0x20]
    0x21dd782: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dd786: test   al,al
    0x21dd788: jne    21dd6d0
    0x21dd78e: mov    rax,QWORD PTR [rdi]
    0x21dd791: call   QWORD PTR [rax+0x38]
    0x21dd794: add    rsp,0x8
    0x21dd798: pop    rbx
    0x21dd799: pop    r12
    0x21dd79b: pop    r13
    0x21dd79d: pop    r14
    0x21dd79f: pop    r15
    0x21dd7a1: pop    rbp
    0x21dd7a2: ret
    */
    throw "TODO: reconstruct 0x21dd620";
}
// XP2 pending 0x2102a20
void GameCore::AI::Lists::Handler<FixedPointT<8> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> >(const char * itemTable, const char * itemColumn, const GameCore::FixedPoint && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> & repository, GameCore::AI::Lists::Handler<FixedPointT<8> >::LISTFUNC && list) {
    /* XP2 assembly
    0x2102a20: push   rbp
    0x2102a21: push   r15
    0x2102a23: push   r14
    0x2102a25: push   r13
    0x2102a27: push   r12
    0x2102a29: push   rbx
    0x2102a2a: push   rax
    0x2102a2b: mov    r14,r9
    0x2102a2e: mov    r15,r8
    0x2102a31: mov    r12,rcx
    0x2102a34: mov    rbp,rdx
    0x2102a37: mov    r13,rsi
    0x2102a3a: mov    rbx,rdi
    0x2102a3d: mov    rdi,rsp
    0x2102a40: mov    rcx,r13
    0x2102a43: call   1f4ead0 <GameCore::AI::Lists::Factory::MakeLeaderQuery(char const*, char const*, char const*)@plt>
    0x2102a48: mov    rax,QWORD PTR [rsp]
    0x2102a4c: mov    QWORD PTR [rsp],0x0
    0x2102a54: mov    rdi,QWORD PTR [rbx]
    0x2102a57: mov    QWORD PTR [rbx],rax
    0x2102a5a: test   rdi,rdi
    0x2102a5d: je     2102a64
    0x2102a5f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102a64: mov    rdi,QWORD PTR [rsp]
    0x2102a68: mov    QWORD PTR [rsp],0x0
    0x2102a70: test   rdi,rdi
    0x2102a73: je     2102a7a
    0x2102a75: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102a7a: mov    rdi,rsp
    0x2102a7d: mov    rsi,r13
    0x2102a80: mov    rdx,rbp
    0x2102a83: mov    rcx,r13
    0x2102a86: call   1ed6eb0 <GameCore::AI::Lists::Factory::MakeCivilizationQuery(char const*, char const*, char const*)@plt>
    0x2102a8b: mov    rax,QWORD PTR [rsp]
    0x2102a8f: mov    QWORD PTR [rsp],0x0
    0x2102a97: mov    rdi,QWORD PTR [rbx+0x8]
    0x2102a9b: mov    QWORD PTR [rbx+0x8],rax
    0x2102a9f: test   rdi,rdi
    0x2102aa2: je     2102aa9
    0x2102aa4: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102aa9: mov    rdi,QWORD PTR [rsp]
    0x2102aad: mov    QWORD PTR [rsp],0x0
    0x2102ab5: test   rdi,rdi
    0x2102ab8: je     2102abf
    0x2102aba: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102abf: mov    rdi,rsp
    0x2102ac2: mov    rsi,r13
    0x2102ac5: mov    rdx,rbp
    0x2102ac8: mov    rcx,r13
    0x2102acb: call   1e88ff0 <GameCore::AI::Lists::Factory::MakeAgendaQuery(char const*, char const*, char const*)@plt>
    0x2102ad0: mov    rax,QWORD PTR [rsp]
    0x2102ad4: mov    QWORD PTR [rsp],0x0
    0x2102adc: mov    rdi,QWORD PTR [rbx+0x10]
    0x2102ae0: mov    QWORD PTR [rbx+0x10],rax
    0x2102ae4: test   rdi,rdi
    0x2102ae7: je     2102aee
    0x2102ae9: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102aee: mov    rdi,QWORD PTR [rsp]
    0x2102af2: mov    QWORD PTR [rsp],0x0
    0x2102afa: test   rdi,rdi
    0x2102afd: je     2102b04
    0x2102aff: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102b04: mov    rdi,rsp
    0x2102b07: mov    rsi,r13
    0x2102b0a: mov    rdx,rbp
    0x2102b0d: mov    rcx,r13
    0x2102b10: call   1e9b210 <GameCore::AI::Lists::Factory::MakeListQuery(char const*, char const*, char const*)@plt>
    0x2102b15: mov    rax,QWORD PTR [rsp]
    0x2102b19: mov    QWORD PTR [rsp],0x0
    0x2102b21: mov    rdi,QWORD PTR [rbx+0x18]
    0x2102b25: mov    QWORD PTR [rbx+0x18],rax
    0x2102b29: test   rdi,rdi
    0x2102b2c: je     2102b33
    0x2102b2e: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102b33: mov    rdi,QWORD PTR [rsp]
    0x2102b37: mov    QWORD PTR [rsp],0x0
    0x2102b3f: test   rdi,rdi
    0x2102b42: je     2102b49
    0x2102b44: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102b49: lea    rdi,[rbx+0x140]
    0x2102b50: mov    rsi,r12
    0x2102b53: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2102b58: mov    rdi,rbx
    0x2102b5b: sub    rdi,0xffffffffffffff80
    0x2102b5f: mov    rsi,rsp
    0x2102b62: call   1e5bc70 <std::__1::function<void (Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)>& std::__1::function<void (Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)#1}&&)@plt>
    0x2102b67: lea    rdi,[rbx+0xb0]
    0x2102b6e: mov    rsi,rsp
    0x2102b71: call   1eea0f0 <std::__1::function<FixedPointT<8u> (Database::IDatabaseQuery1*)>& std::__1::function<FixedPointT<8u> (Database::IDatabaseQuery1*)>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}&&)@plt>
    0x2102b76: lea    rdi,[rbx+0xe0]
    0x2102b7d: mov    rsi,rsp
    0x2102b80: call   1e67130 <std::__1::function<void (Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)>& std::__1::function<void (Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)#1}&&)@plt>
    0x2102b85: mov    QWORD PTR [rsp],r15
    0x2102b89: lea    rdi,[rbx+0x20]
    0x2102b8d: mov    rsi,rsp
    0x2102b90: call   1fb6b20 <std::__1::function<int ()>& std::__1::function<int ()>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}&&)@plt>
    0x2102b95: mov    QWORD PTR [rsp],r15
    0x2102b99: lea    rdi,[rbx+0x50]
    0x2102b9d: mov    rsi,rsp
    0x2102ba0: call   1e86d00 <std::__1::function<int (int)>& std::__1::function<int (int)>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}&&)@plt>
    0x2102ba5: add    rbx,0x110
    0x2102bac: mov    rdi,rbx
    0x2102baf: mov    rsi,r14
    0x2102bb2: call   1e1af90 <std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::operator=(std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)> const&)@plt>
    0x2102bb7: add    rsp,0x8
    0x2102bbb: pop    rbx
    0x2102bbc: pop    r12
    0x2102bbe: pop    r13
    0x2102bc0: pop    r14
    0x2102bc2: pop    r15
    0x2102bc4: pop    rbp
    0x2102bc5: ret
    */
    throw "TODO: reconstruct 0x2102a20";
}
// XP2 pending 0x2102bf0
void GameCore::AI::Lists::Handler<FixedPointT<8> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> >(const char * itemTable, const char * itemColumn, const GameCore::FixedPoint && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> & repository, GameCore::AI::Lists::Handler<FixedPointT<8> >::LISTFUNC && list) {
    /* XP2 assembly
    0x2102bf0: push   rbp
    0x2102bf1: push   r15
    0x2102bf3: push   r14
    0x2102bf5: push   r13
    0x2102bf7: push   r12
    0x2102bf9: push   rbx
    0x2102bfa: push   rax
    0x2102bfb: mov    r14,r9
    0x2102bfe: mov    r15,r8
    0x2102c01: mov    r12,rcx
    0x2102c04: mov    rbp,rdx
    0x2102c07: mov    r13,rsi
    0x2102c0a: mov    rbx,rdi
    0x2102c0d: mov    rdi,rsp
    0x2102c10: mov    rcx,r13
    0x2102c13: call   1f4ead0 <GameCore::AI::Lists::Factory::MakeLeaderQuery(char const*, char const*, char const*)@plt>
    0x2102c18: mov    rax,QWORD PTR [rsp]
    0x2102c1c: mov    QWORD PTR [rsp],0x0
    0x2102c24: mov    rdi,QWORD PTR [rbx]
    0x2102c27: mov    QWORD PTR [rbx],rax
    0x2102c2a: test   rdi,rdi
    0x2102c2d: je     2102c34
    0x2102c2f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102c34: mov    rdi,QWORD PTR [rsp]
    0x2102c38: mov    QWORD PTR [rsp],0x0
    0x2102c40: test   rdi,rdi
    0x2102c43: je     2102c4a
    0x2102c45: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102c4a: mov    rdi,rsp
    0x2102c4d: mov    rsi,r13
    0x2102c50: mov    rdx,rbp
    0x2102c53: mov    rcx,r13
    0x2102c56: call   1ed6eb0 <GameCore::AI::Lists::Factory::MakeCivilizationQuery(char const*, char const*, char const*)@plt>
    0x2102c5b: mov    rax,QWORD PTR [rsp]
    0x2102c5f: mov    QWORD PTR [rsp],0x0
    0x2102c67: mov    rdi,QWORD PTR [rbx+0x8]
    0x2102c6b: mov    QWORD PTR [rbx+0x8],rax
    0x2102c6f: test   rdi,rdi
    0x2102c72: je     2102c79
    0x2102c74: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102c79: mov    rdi,QWORD PTR [rsp]
    0x2102c7d: mov    QWORD PTR [rsp],0x0
    0x2102c85: test   rdi,rdi
    0x2102c88: je     2102c8f
    0x2102c8a: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102c8f: mov    rdi,rsp
    0x2102c92: mov    rsi,r13
    0x2102c95: mov    rdx,rbp
    0x2102c98: mov    rcx,r13
    0x2102c9b: call   1e88ff0 <GameCore::AI::Lists::Factory::MakeAgendaQuery(char const*, char const*, char const*)@plt>
    0x2102ca0: mov    rax,QWORD PTR [rsp]
    0x2102ca4: mov    QWORD PTR [rsp],0x0
    0x2102cac: mov    rdi,QWORD PTR [rbx+0x10]
    0x2102cb0: mov    QWORD PTR [rbx+0x10],rax
    0x2102cb4: test   rdi,rdi
    0x2102cb7: je     2102cbe
    0x2102cb9: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102cbe: mov    rdi,QWORD PTR [rsp]
    0x2102cc2: mov    QWORD PTR [rsp],0x0
    0x2102cca: test   rdi,rdi
    0x2102ccd: je     2102cd4
    0x2102ccf: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102cd4: mov    rdi,rsp
    0x2102cd7: mov    rsi,r13
    0x2102cda: mov    rdx,rbp
    0x2102cdd: mov    rcx,r13
    0x2102ce0: call   1e9b210 <GameCore::AI::Lists::Factory::MakeListQuery(char const*, char const*, char const*)@plt>
    0x2102ce5: mov    rax,QWORD PTR [rsp]
    0x2102ce9: mov    QWORD PTR [rsp],0x0
    0x2102cf1: mov    rdi,QWORD PTR [rbx+0x18]
    0x2102cf5: mov    QWORD PTR [rbx+0x18],rax
    0x2102cf9: test   rdi,rdi
    0x2102cfc: je     2102d03
    0x2102cfe: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102d03: mov    rdi,QWORD PTR [rsp]
    0x2102d07: mov    QWORD PTR [rsp],0x0
    0x2102d0f: test   rdi,rdi
    0x2102d12: je     2102d19
    0x2102d14: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102d19: lea    rdi,[rbx+0x140]
    0x2102d20: mov    rsi,r12
    0x2102d23: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2102d28: mov    rdi,rbx
    0x2102d2b: sub    rdi,0xffffffffffffff80
    0x2102d2f: mov    rsi,rsp
    0x2102d32: call   1e43b60 <std::__1::function<void (Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)>& std::__1::function<void (Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)#1}&&)@plt>
    0x2102d37: lea    rdi,[rbx+0xb0]
    0x2102d3e: mov    rsi,rsp
    0x2102d41: call   1eb6450 <std::__1::function<FixedPointT<8u> (Database::IDatabaseQuery1*)>& std::__1::function<FixedPointT<8u> (Database::IDatabaseQuery1*)>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}&&)@plt>
    0x2102d46: lea    rdi,[rbx+0xe0]
    0x2102d4d: mov    rsi,rsp
    0x2102d50: call   1f0c940 <std::__1::function<void (Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)>& std::__1::function<void (Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)#1}&&)@plt>
    0x2102d55: mov    QWORD PTR [rsp],r15
    0x2102d59: lea    rdi,[rbx+0x20]
    0x2102d5d: mov    rsi,rsp
    0x2102d60: call   1f16ba0 <std::__1::function<int ()>& std::__1::function<int ()>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}&&)@plt>
    0x2102d65: mov    QWORD PTR [rsp],r15
    0x2102d69: lea    rdi,[rbx+0x50]
    0x2102d6d: mov    rsi,rsp
    0x2102d70: call   1ef9fd0 <std::__1::function<int (int)>& std::__1::function<int (int)>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}&&)@plt>
    0x2102d75: add    rbx,0x110
    0x2102d7c: mov    rdi,rbx
    0x2102d7f: mov    rsi,r14
    0x2102d82: call   1e1af90 <std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::operator=(std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)> const&)@plt>
    0x2102d87: add    rsp,0x8
    0x2102d8b: pop    rbx
    0x2102d8c: pop    r12
    0x2102d8e: pop    r13
    0x2102d90: pop    r14
    0x2102d92: pop    r15
    0x2102d94: pop    rbp
    0x2102d95: ret
    */
    throw "TODO: reconstruct 0x2102bf0";
}
// XP2 pending 0x2102da0
void GameCore::AI::Lists::Handler<FixedPointT<8> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(const char * itemTable, const char * itemColumn, const GameCore::FixedPoint && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & repository, GameCore::AI::Lists::Handler<FixedPointT<8> >::LISTFUNC && list) {
    /* XP2 assembly
    0x2102da0: push   rbp
    0x2102da1: push   r15
    0x2102da3: push   r14
    0x2102da5: push   r13
    0x2102da7: push   r12
    0x2102da9: push   rbx
    0x2102daa: push   rax
    0x2102dab: mov    r14,r9
    0x2102dae: mov    r15,r8
    0x2102db1: mov    r12,rcx
    0x2102db4: mov    rbp,rdx
    0x2102db7: mov    r13,rsi
    0x2102dba: mov    rbx,rdi
    0x2102dbd: mov    rdi,rsp
    0x2102dc0: mov    rcx,r13
    0x2102dc3: call   1f4ead0 <GameCore::AI::Lists::Factory::MakeLeaderQuery(char const*, char const*, char const*)@plt>
    0x2102dc8: mov    rax,QWORD PTR [rsp]
    0x2102dcc: mov    QWORD PTR [rsp],0x0
    0x2102dd4: mov    rdi,QWORD PTR [rbx]
    0x2102dd7: mov    QWORD PTR [rbx],rax
    0x2102dda: test   rdi,rdi
    0x2102ddd: je     2102de4
    0x2102ddf: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102de4: mov    rdi,QWORD PTR [rsp]
    0x2102de8: mov    QWORD PTR [rsp],0x0
    0x2102df0: test   rdi,rdi
    0x2102df3: je     2102dfa
    0x2102df5: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102dfa: mov    rdi,rsp
    0x2102dfd: mov    rsi,r13
    0x2102e00: mov    rdx,rbp
    0x2102e03: mov    rcx,r13
    0x2102e06: call   1ed6eb0 <GameCore::AI::Lists::Factory::MakeCivilizationQuery(char const*, char const*, char const*)@plt>
    0x2102e0b: mov    rax,QWORD PTR [rsp]
    0x2102e0f: mov    QWORD PTR [rsp],0x0
    0x2102e17: mov    rdi,QWORD PTR [rbx+0x8]
    0x2102e1b: mov    QWORD PTR [rbx+0x8],rax
    0x2102e1f: test   rdi,rdi
    0x2102e22: je     2102e29
    0x2102e24: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102e29: mov    rdi,QWORD PTR [rsp]
    0x2102e2d: mov    QWORD PTR [rsp],0x0
    0x2102e35: test   rdi,rdi
    0x2102e38: je     2102e3f
    0x2102e3a: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102e3f: mov    rdi,rsp
    0x2102e42: mov    rsi,r13
    0x2102e45: mov    rdx,rbp
    0x2102e48: mov    rcx,r13
    0x2102e4b: call   1e88ff0 <GameCore::AI::Lists::Factory::MakeAgendaQuery(char const*, char const*, char const*)@plt>
    0x2102e50: mov    rax,QWORD PTR [rsp]
    0x2102e54: mov    QWORD PTR [rsp],0x0
    0x2102e5c: mov    rdi,QWORD PTR [rbx+0x10]
    0x2102e60: mov    QWORD PTR [rbx+0x10],rax
    0x2102e64: test   rdi,rdi
    0x2102e67: je     2102e6e
    0x2102e69: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102e6e: mov    rdi,QWORD PTR [rsp]
    0x2102e72: mov    QWORD PTR [rsp],0x0
    0x2102e7a: test   rdi,rdi
    0x2102e7d: je     2102e84
    0x2102e7f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102e84: mov    rdi,rsp
    0x2102e87: mov    rsi,r13
    0x2102e8a: mov    rdx,rbp
    0x2102e8d: mov    rcx,r13
    0x2102e90: call   1e9b210 <GameCore::AI::Lists::Factory::MakeListQuery(char const*, char const*, char const*)@plt>
    0x2102e95: mov    rax,QWORD PTR [rsp]
    0x2102e99: mov    QWORD PTR [rsp],0x0
    0x2102ea1: mov    rdi,QWORD PTR [rbx+0x18]
    0x2102ea5: mov    QWORD PTR [rbx+0x18],rax
    0x2102ea9: test   rdi,rdi
    0x2102eac: je     2102eb3
    0x2102eae: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102eb3: mov    rdi,QWORD PTR [rsp]
    0x2102eb7: mov    QWORD PTR [rsp],0x0
    0x2102ebf: test   rdi,rdi
    0x2102ec2: je     2102ec9
    0x2102ec4: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102ec9: lea    rdi,[rbx+0x140]
    0x2102ed0: mov    rsi,r12
    0x2102ed3: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2102ed8: mov    rdi,rbx
    0x2102edb: sub    rdi,0xffffffffffffff80
    0x2102edf: mov    rsi,rsp
    0x2102ee2: call   1ebe300 <std::__1::function<void (Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)>& std::__1::function<void (Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)#1}&&)@plt>
    0x2102ee7: lea    rdi,[rbx+0xb0]
    0x2102eee: mov    rsi,rsp
    0x2102ef1: call   1f39300 <std::__1::function<FixedPointT<8u> (Database::IDatabaseQuery1*)>& std::__1::function<FixedPointT<8u> (Database::IDatabaseQuery1*)>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}&&)@plt>
    0x2102ef6: lea    rdi,[rbx+0xe0]
    0x2102efd: mov    rsi,rsp
    0x2102f00: call   1f03100 <std::__1::function<void (Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)>& std::__1::function<void (Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)#1}&&)@plt>
    0x2102f05: mov    QWORD PTR [rsp],r15
    0x2102f09: lea    rdi,[rbx+0x20]
    0x2102f0d: mov    rsi,rsp
    0x2102f10: call   1e40e30 <std::__1::function<int ()>& std::__1::function<int ()>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}&&)@plt>
    0x2102f15: mov    QWORD PTR [rsp],r15
    0x2102f19: lea    rdi,[rbx+0x50]
    0x2102f1d: mov    rsi,rsp
    0x2102f20: call   1e07440 <std::__1::function<int (int)>& std::__1::function<int (int)>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}&&)@plt>
    0x2102f25: add    rbx,0x110
    0x2102f2c: mov    rdi,rbx
    0x2102f2f: mov    rsi,r14
    0x2102f32: call   1e1af90 <std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::operator=(std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)> const&)@plt>
    0x2102f37: add    rsp,0x8
    0x2102f3b: pop    rbx
    0x2102f3c: pop    r12
    0x2102f3e: pop    r13
    0x2102f40: pop    r14
    0x2102f42: pop    r15
    0x2102f44: pop    rbp
    0x2102f45: ret
    */
    throw "TODO: reconstruct 0x2102da0";
}
// XP2 pending 0x2102f50
void GameCore::AI::Lists::Handler<FixedPointT<8> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(const char * itemTable, const char * itemColumn, const GameCore::FixedPoint && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> & repository, GameCore::AI::Lists::Handler<FixedPointT<8> >::LISTFUNC && list) {
    /* XP2 assembly
    0x2102f50: push   rbp
    0x2102f51: push   r15
    0x2102f53: push   r14
    0x2102f55: push   r13
    0x2102f57: push   r12
    0x2102f59: push   rbx
    0x2102f5a: push   rax
    0x2102f5b: mov    r14,r9
    0x2102f5e: mov    r15,r8
    0x2102f61: mov    r12,rcx
    0x2102f64: mov    rbp,rdx
    0x2102f67: mov    r13,rsi
    0x2102f6a: mov    rbx,rdi
    0x2102f6d: mov    rdi,rsp
    0x2102f70: mov    rcx,r13
    0x2102f73: call   1f4ead0 <GameCore::AI::Lists::Factory::MakeLeaderQuery(char const*, char const*, char const*)@plt>
    0x2102f78: mov    rax,QWORD PTR [rsp]
    0x2102f7c: mov    QWORD PTR [rsp],0x0
    0x2102f84: mov    rdi,QWORD PTR [rbx]
    0x2102f87: mov    QWORD PTR [rbx],rax
    0x2102f8a: test   rdi,rdi
    0x2102f8d: je     2102f94
    0x2102f8f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102f94: mov    rdi,QWORD PTR [rsp]
    0x2102f98: mov    QWORD PTR [rsp],0x0
    0x2102fa0: test   rdi,rdi
    0x2102fa3: je     2102faa
    0x2102fa5: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102faa: mov    rdi,rsp
    0x2102fad: mov    rsi,r13
    0x2102fb0: mov    rdx,rbp
    0x2102fb3: mov    rcx,r13
    0x2102fb6: call   1ed6eb0 <GameCore::AI::Lists::Factory::MakeCivilizationQuery(char const*, char const*, char const*)@plt>
    0x2102fbb: mov    rax,QWORD PTR [rsp]
    0x2102fbf: mov    QWORD PTR [rsp],0x0
    0x2102fc7: mov    rdi,QWORD PTR [rbx+0x8]
    0x2102fcb: mov    QWORD PTR [rbx+0x8],rax
    0x2102fcf: test   rdi,rdi
    0x2102fd2: je     2102fd9
    0x2102fd4: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102fd9: mov    rdi,QWORD PTR [rsp]
    0x2102fdd: mov    QWORD PTR [rsp],0x0
    0x2102fe5: test   rdi,rdi
    0x2102fe8: je     2102fef
    0x2102fea: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102fef: mov    rdi,rsp
    0x2102ff2: mov    rsi,r13
    0x2102ff5: mov    rdx,rbp
    0x2102ff8: mov    rcx,r13
    0x2102ffb: call   1e88ff0 <GameCore::AI::Lists::Factory::MakeAgendaQuery(char const*, char const*, char const*)@plt>
    0x2103000: mov    rax,QWORD PTR [rsp]
    0x2103004: mov    QWORD PTR [rsp],0x0
    0x210300c: mov    rdi,QWORD PTR [rbx+0x10]
    0x2103010: mov    QWORD PTR [rbx+0x10],rax
    0x2103014: test   rdi,rdi
    0x2103017: je     210301e
    0x2103019: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210301e: mov    rdi,QWORD PTR [rsp]
    0x2103022: mov    QWORD PTR [rsp],0x0
    0x210302a: test   rdi,rdi
    0x210302d: je     2103034
    0x210302f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103034: mov    rdi,rsp
    0x2103037: mov    rsi,r13
    0x210303a: mov    rdx,rbp
    0x210303d: mov    rcx,r13
    0x2103040: call   1e9b210 <GameCore::AI::Lists::Factory::MakeListQuery(char const*, char const*, char const*)@plt>
    0x2103045: mov    rax,QWORD PTR [rsp]
    0x2103049: mov    QWORD PTR [rsp],0x0
    0x2103051: mov    rdi,QWORD PTR [rbx+0x18]
    0x2103055: mov    QWORD PTR [rbx+0x18],rax
    0x2103059: test   rdi,rdi
    0x210305c: je     2103063
    0x210305e: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103063: mov    rdi,QWORD PTR [rsp]
    0x2103067: mov    QWORD PTR [rsp],0x0
    0x210306f: test   rdi,rdi
    0x2103072: je     2103079
    0x2103074: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103079: lea    rdi,[rbx+0x140]
    0x2103080: mov    rsi,r12
    0x2103083: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2103088: mov    rdi,rbx
    0x210308b: sub    rdi,0xffffffffffffff80
    0x210308f: mov    rsi,rsp
    0x2103092: call   1ea2ec0 <std::__1::function<void (Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)>& std::__1::function<void (Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)#1}&&)@plt>
    0x2103097: lea    rdi,[rbx+0xb0]
    0x210309e: mov    rsi,rsp
    0x21030a1: call   1facfe0 <std::__1::function<FixedPointT<8u> (Database::IDatabaseQuery1*)>& std::__1::function<FixedPointT<8u> (Database::IDatabaseQuery1*)>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}&&)@plt>
    0x21030a6: lea    rdi,[rbx+0xe0]
    0x21030ad: mov    rsi,rsp
    0x21030b0: call   1e8a0b0 <std::__1::function<void (Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)>& std::__1::function<void (Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)#1}&&)@plt>
    0x21030b5: mov    QWORD PTR [rsp],r15
    0x21030b9: lea    rdi,[rbx+0x20]
    0x21030bd: mov    rsi,rsp
    0x21030c0: call   1f98a70 <std::__1::function<int ()>& std::__1::function<int ()>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}&&)@plt>
    0x21030c5: mov    QWORD PTR [rsp],r15
    0x21030c9: lea    rdi,[rbx+0x50]
    0x21030cd: mov    rsi,rsp
    0x21030d0: call   1f32400 <std::__1::function<int (int)>& std::__1::function<int (int)>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}&&)@plt>
    0x21030d5: add    rbx,0x110
    0x21030dc: mov    rdi,rbx
    0x21030df: mov    rsi,r14
    0x21030e2: call   1e1af90 <std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::operator=(std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)> const&)@plt>
    0x21030e7: add    rsp,0x8
    0x21030eb: pop    rbx
    0x21030ec: pop    r12
    0x21030ee: pop    r13
    0x21030f0: pop    r14
    0x21030f2: pop    r15
    0x21030f4: pop    rbp
    0x21030f5: ret
    */
    throw "TODO: reconstruct 0x2102f50";
}
// XP2 pending 0x2103100
void GameCore::AI::Lists::Handler<FixedPointT<8> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(const char * itemTable, const char * itemColumn, const char * systemName, const GameCore::FixedPoint && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & repository, GameCore::AI::Lists::Handler<FixedPointT<8> >::LISTFUNC && list) {
    /* XP2 assembly
    0x2103100: push   rbp
    0x2103101: push   r15
    0x2103103: push   r14
    0x2103105: push   r13
    0x2103107: push   r12
    0x2103109: push   rbx
    0x210310a: push   rax
    0x210310b: mov    r14,r9
    0x210310e: mov    r15,r8
    0x2103111: mov    r12,rcx
    0x2103114: mov    r13,rdx
    0x2103117: mov    rbp,rsi
    0x210311a: mov    rbx,rdi
    0x210311d: mov    rdi,rsp
    0x2103120: call   1f4ead0 <GameCore::AI::Lists::Factory::MakeLeaderQuery(char const*, char const*, char const*)@plt>
    0x2103125: mov    rax,QWORD PTR [rsp]
    0x2103129: mov    QWORD PTR [rsp],0x0
    0x2103131: mov    rdi,QWORD PTR [rbx]
    0x2103134: mov    QWORD PTR [rbx],rax
    0x2103137: test   rdi,rdi
    0x210313a: je     2103141
    0x210313c: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103141: mov    rdi,QWORD PTR [rsp]
    0x2103145: mov    QWORD PTR [rsp],0x0
    0x210314d: test   rdi,rdi
    0x2103150: je     2103157
    0x2103152: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103157: mov    rdi,rsp
    0x210315a: mov    rsi,rbp
    0x210315d: mov    rdx,r13
    0x2103160: mov    rcx,r12
    0x2103163: call   1ed6eb0 <GameCore::AI::Lists::Factory::MakeCivilizationQuery(char const*, char const*, char const*)@plt>
    0x2103168: mov    rax,QWORD PTR [rsp]
    0x210316c: mov    QWORD PTR [rsp],0x0
    0x2103174: mov    rdi,QWORD PTR [rbx+0x8]
    0x2103178: mov    QWORD PTR [rbx+0x8],rax
    0x210317c: test   rdi,rdi
    0x210317f: je     2103186
    0x2103181: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103186: mov    rdi,QWORD PTR [rsp]
    0x210318a: mov    QWORD PTR [rsp],0x0
    0x2103192: test   rdi,rdi
    0x2103195: je     210319c
    0x2103197: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210319c: mov    rdi,rsp
    0x210319f: mov    rsi,rbp
    0x21031a2: mov    rdx,r13
    0x21031a5: mov    rcx,r12
    0x21031a8: call   1e88ff0 <GameCore::AI::Lists::Factory::MakeAgendaQuery(char const*, char const*, char const*)@plt>
    0x21031ad: mov    rax,QWORD PTR [rsp]
    0x21031b1: mov    QWORD PTR [rsp],0x0
    0x21031b9: mov    rdi,QWORD PTR [rbx+0x10]
    0x21031bd: mov    QWORD PTR [rbx+0x10],rax
    0x21031c1: test   rdi,rdi
    0x21031c4: je     21031cb
    0x21031c6: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21031cb: mov    rdi,QWORD PTR [rsp]
    0x21031cf: mov    QWORD PTR [rsp],0x0
    0x21031d7: test   rdi,rdi
    0x21031da: je     21031e1
    0x21031dc: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21031e1: mov    rdi,rsp
    0x21031e4: mov    rsi,rbp
    0x21031e7: mov    rdx,r13
    0x21031ea: mov    rcx,r12
    0x21031ed: call   1e9b210 <GameCore::AI::Lists::Factory::MakeListQuery(char const*, char const*, char const*)@plt>
    0x21031f2: mov    rax,QWORD PTR [rsp]
    0x21031f6: mov    QWORD PTR [rsp],0x0
    0x21031fe: mov    rdi,QWORD PTR [rbx+0x18]
    0x2103202: mov    QWORD PTR [rbx+0x18],rax
    0x2103206: test   rdi,rdi
    0x2103209: je     2103210
    0x210320b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103210: mov    rbp,QWORD PTR [rsp+0x40]
    0x2103215: mov    rdi,QWORD PTR [rsp]
    0x2103219: mov    QWORD PTR [rsp],0x0
    0x2103221: test   rdi,rdi
    0x2103224: je     210322b
    0x2103226: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210322b: lea    rdi,[rbx+0x140]
    0x2103232: mov    rsi,r15
    0x2103235: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x210323a: mov    rdi,rbx
    0x210323d: sub    rdi,0xffffffffffffff80
    0x2103241: mov    rsi,rsp
    0x2103244: call   1e63740 <std::__1::function<void (Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)>& std::__1::function<void (Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)#1}&&)@plt>
    0x2103249: lea    rdi,[rbx+0xb0]
    0x2103250: mov    rsi,rsp
    0x2103253: call   1eb1730 <std::__1::function<FixedPointT<8u> (Database::IDatabaseQuery1*)>& std::__1::function<FixedPointT<8u> (Database::IDatabaseQuery1*)>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}&&)@plt>
    0x2103258: lea    rdi,[rbx+0xe0]
    0x210325f: mov    rsi,rsp
    0x2103262: call   1e38490 <std::__1::function<void (Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)>& std::__1::function<void (Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)#1}&&)@plt>
    0x2103267: mov    QWORD PTR [rsp],r14
    0x210326b: lea    rdi,[rbx+0x20]
    0x210326f: mov    rsi,rsp
    0x2103272: call   1e6b1c0 <std::__1::function<int ()>& std::__1::function<int ()>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}&&)@plt>
    0x2103277: mov    QWORD PTR [rsp],r14
    0x210327b: lea    rdi,[rbx+0x50]
    0x210327f: mov    rsi,rsp
    0x2103282: call   1f52d80 <std::__1::function<int (int)>& std::__1::function<int (int)>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}&&)@plt>
    0x2103287: add    rbx,0x110
    0x210328e: mov    rdi,rbx
    0x2103291: mov    rsi,rbp
    0x2103294: call   1e1af90 <std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::operator=(std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)> const&)@plt>
    0x2103299: add    rsp,0x8
    0x210329d: pop    rbx
    0x210329e: pop    r12
    0x21032a0: pop    r13
    0x21032a2: pop    r14
    0x21032a4: pop    r15
    0x21032a6: pop    rbp
    0x21032a7: ret
    */
    throw "TODO: reconstruct 0x2103100";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>
// XP2 pending 0x2101690
GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>::~Handler() {
    /* XP2 assembly
    0x2101690: push   rbx
    0x2101691: mov    rbx,rdi
    0x2101694: lea    rdi,[rbx+0x140]
    0x210169b: call   1f65cd0 <GameCore::AI::BoostSupport::~BoostSupport()@plt>
    0x21016a0: lea    rdi,[rbx+0x110]
    0x21016a7: call   1eabf30 <std::__1::function<Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x21016ac: lea    rdi,[rbx+0xe0]
    0x21016b3: call   1ed4670 <std::__1::function<void (Database::IDatabaseQuery1*, GameCore::AI::BoostSupport&, bool)>::~function()@plt>
    0x21016b8: lea    rdi,[rbx+0xb0]
    0x21016bf: call   1eb09e0 <std::__1::function<GameCore::AI::BoostSupport (Database::IDatabaseQuery1*)>::~function()@plt>
    0x21016c4: mov    rdi,rbx
    0x21016c7: sub    rdi,0xffffffffffffff80
    0x21016cb: call   1e19550 <std::__1::function<void (Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >&)>::~function()@plt>
    0x21016d0: lea    rdi,[rbx+0x50]
    0x21016d4: call   1f23a70 <std::__1::function<int (int)>::~function()@plt>
    0x21016d9: lea    rdi,[rbx+0x20]
    0x21016dd: call   1ea3450 <std::__1::function<int ()>::~function()@plt>
    0x21016e2: mov    rdi,QWORD PTR [rbx+0x18]
    0x21016e6: mov    QWORD PTR [rbx+0x18],0x0
    0x21016ee: test   rdi,rdi
    0x21016f1: je     21016f8
    0x21016f3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21016f8: mov    rdi,QWORD PTR [rbx+0x10]
    0x21016fc: mov    QWORD PTR [rbx+0x10],0x0
    0x2101704: test   rdi,rdi
    0x2101707: je     210170e
    0x2101709: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210170e: mov    rdi,QWORD PTR [rbx+0x8]
    0x2101712: mov    QWORD PTR [rbx+0x8],0x0
    0x210171a: test   rdi,rdi
    0x210171d: je     2101724
    0x210171f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101724: mov    rdi,QWORD PTR [rbx]
    0x2101727: mov    QWORD PTR [rbx],0x0
    0x210172e: test   rdi,rdi
    0x2101731: je     2101739
    0x2101733: pop    rbx
    0x2101734: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101739: pop    rbx
    0x210173a: ret
    */
    throw "TODO: reconstruct 0x2101690";
}
// XP2 pending 0x2100f10
GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>::Handler() {
    /* XP2 assembly
    0x2100f10: push   rbp
    0x2100f11: push   r15
    0x2100f13: push   r14
    0x2100f15: push   r13
    0x2100f17: push   r12
    0x2100f19: push   rbx
    0x2100f1a: push   rax
    0x2100f1b: mov    rbx,rdi
    0x2100f1e: mov    QWORD PTR [rbx+0x40],0x0
    0x2100f26: mov    QWORD PTR [rbx+0x70],0x0
    0x2100f2e: mov    QWORD PTR [rbx+0xa0],0x0
    0x2100f39: mov    QWORD PTR [rbx+0xd0],0x0
    0x2100f44: mov    QWORD PTR [rbx+0x100],0x0
    0x2100f4f: mov    QWORD PTR [rbx+0x130],0x0
    0x2100f5a: lea    rdi,[rbx+0x140]
    0x2100f61: xorps  xmm0,xmm0
    0x2100f64: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2100f68: movups XMMWORD PTR [rbx],xmm0
    0x2100f6b: call   1f7b6d0 <GameCore::AI::BoostSupport::BoostSupport()@plt>
    0x2100f70: add    rsp,0x8
    0x2100f74: pop    rbx
    0x2100f75: pop    r12
    0x2100f77: pop    r13
    0x2100f79: pop    r14
    0x2100f7b: pop    r15
    0x2100f7d: pop    rbp
    0x2100f7e: ret
    0x2100f7f: mov    QWORD PTR [rsp],rax
    0x2100f83: lea    rdi,[rbx+0x110]
    0x2100f8a: lea    r15,[rbx+0xe0]
    0x2100f91: lea    r12,[rbx+0xb0]
    0x2100f98: mov    r13,rbx
    0x2100f9b: sub    r13,0xffffffffffffff80
    0x2100f9f: lea    rbp,[rbx+0x50]
    0x2100fa3: lea    r14,[rbx+0x20]
    0x2100fa7: call   1eabf30 <std::__1::function<Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x2100fac: mov    rdi,r15
    0x2100faf: call   1ed4670 <std::__1::function<void (Database::IDatabaseQuery1*, GameCore::AI::BoostSupport&, bool)>::~function()@plt>
    0x2100fb4: mov    rdi,r12
    0x2100fb7: call   1eb09e0 <std::__1::function<GameCore::AI::BoostSupport (Database::IDatabaseQuery1*)>::~function()@plt>
    0x2100fbc: mov    rdi,r13
    0x2100fbf: call   1e19550 <std::__1::function<void (Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >&)>::~function()@plt>
    0x2100fc4: mov    rdi,rbp
    0x2100fc7: call   1f23a70 <std::__1::function<int (int)>::~function()@plt>
    0x2100fcc: mov    rdi,r14
    0x2100fcf: call   1ea3450 <std::__1::function<int ()>::~function()@plt>
    0x2100fd4: mov    rdi,QWORD PTR [rbx+0x18]
    0x2100fd8: mov    QWORD PTR [rbx+0x18],0x0
    0x2100fe0: test   rdi,rdi
    0x2100fe3: je     2100fea
    0x2100fe5: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2100fea: mov    rdi,QWORD PTR [rbx+0x10]
    0x2100fee: mov    QWORD PTR [rbx+0x10],0x0
    0x2100ff6: test   rdi,rdi
    0x2100ff9: je     2101000
    0x2100ffb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101000: mov    rdi,QWORD PTR [rbx+0x8]
    0x2101004: mov    QWORD PTR [rbx+0x8],0x0
    0x210100c: test   rdi,rdi
    0x210100f: je     2101016
    0x2101011: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101016: mov    rdi,QWORD PTR [rbx]
    0x2101019: mov    QWORD PTR [rbx],0x0
    0x2101020: test   rdi,rdi
    0x2101023: je     210102a
    0x2101025: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210102a: mov    rdi,QWORD PTR [rsp]
    0x210102e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2100f10";
}
// XP2 pending 0x2103e00
void GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>::Uninitialize() {
    /* XP2 assembly
    0x2103e00: push   rbx
    0x2103e01: mov    rbx,rdi
    0x2103e04: mov    rdi,QWORD PTR [rbx]
    0x2103e07: mov    QWORD PTR [rbx],0x0
    0x2103e0e: test   rdi,rdi
    0x2103e11: je     2103e18
    0x2103e13: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103e18: mov    rdi,QWORD PTR [rbx+0x8]
    0x2103e1c: mov    QWORD PTR [rbx+0x8],0x0
    0x2103e24: test   rdi,rdi
    0x2103e27: je     2103e2e
    0x2103e29: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103e2e: mov    rdi,QWORD PTR [rbx+0x10]
    0x2103e32: mov    QWORD PTR [rbx+0x10],0x0
    0x2103e3a: test   rdi,rdi
    0x2103e3d: je     2103e45
    0x2103e3f: pop    rbx
    0x2103e40: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103e45: pop    rbx
    0x2103e46: ret
    */
    throw "TODO: reconstruct 0x2103e00";
}
// XP2 pending 0x1fcc350
void GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>::ExecuteLeaderQuery(GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>::LIST & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap) {
    /* XP2 assembly
    0x1fcc350: push   rbp
    0x1fcc351: push   r15
    0x1fcc353: push   r14
    0x1fcc355: push   r13
    0x1fcc357: push   r12
    0x1fcc359: push   rbx
    0x1fcc35a: push   rax
    0x1fcc35b: mov    r14d,r8d
    0x1fcc35e: mov    r12,rdx
    0x1fcc361: mov    QWORD PTR [rsp],rsi
    0x1fcc365: mov    rbx,rdi
    0x1fcc368: mov    rdi,QWORD PTR [rbx]
    0x1fcc36b: test   rdi,rdi
    0x1fcc36e: je     1fcc5e7
    0x1fcc374: mov    r15d,ecx
    0x1fcc377: mov    rax,QWORD PTR [rdi]
    0x1fcc37a: call   QWORD PTR [rax+0x38]
    0x1fcc37d: mov    rdi,QWORD PTR [rbx]
    0x1fcc380: mov    rax,QWORD PTR [rdi]
    0x1fcc383: mov    esi,0x1
    0x1fcc388: mov    ecx,0xffffffff
    0x1fcc38d: mov    rdx,r12
    0x1fcc390: call   QWORD PTR [rax+0x90]
    0x1fcc396: mov    rbp,QWORD PTR [rsp]
    0x1fcc39a: mov    rdi,rbp
    0x1fcc39d: call   1e77580 <Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x1fcc3a2: lea    rdi,[rbx+0x20]
    0x1fcc3a6: call   1fb1ba0 <std::__1::function<int ()>::operator()() const@plt>
    0x1fcc3ab: lea    rdx,[rbx+0x140]
    0x1fcc3b2: mov    rdi,rbp
    0x1fcc3b5: mov    esi,eax
    0x1fcc3b7: call   1e7e330 <Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned int, GameCore::AI::BoostSupport const&)@plt>
    0x1fcc3bc: mov    rdi,rbx
    0x1fcc3bf: sub    rdi,0xffffffffffffff80
    0x1fcc3c3: mov    rsi,rbp
    0x1fcc3c6: call   1e3e5b0 <std::__1::function<void (Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >&)>::operator()(Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x1fcc3cb: mov    rdi,QWORD PTR [rbx]
    0x1fcc3ce: mov    rax,QWORD PTR [rdi]
    0x1fcc3d1: call   QWORD PTR [rax+0x20]
    0x1fcc3d4: mov    rdi,QWORD PTR [rbx]
    0x1fcc3d7: test   al,al
    0x1fcc3d9: je     1fcc4a7
    0x1fcc3df: lea    r12,[rbx+0x50]
    0x1fcc3e3: lea    r13,[rbx+0xe0]
    0x1fcc3ea: mov    ebp,r15d
    0x1fcc3ed: nop    DWORD PTR [rax]
    0x1fcc3f0: mov    rax,QWORD PTR [rdi]
    0x1fcc3f3: mov    esi,0x6
    0x1fcc3f8: call   QWORD PTR [rax+0xd0]
    0x1fcc3fe: cmp    eax,0x5
    0x1fcc401: je     1fcc41c
    0x1fcc403: mov    rdi,QWORD PTR [rbx]
    0x1fcc406: mov    rax,QWORD PTR [rdi]
    0x1fcc409: mov    esi,0x6
    0x1fcc40e: call   QWORD PTR [rax+0xf8]
    0x1fcc414: add    eax,0xffffffff
    0x1fcc417: cmp    eax,r14d
    0x1fcc41a: jg     1fcc491
    0x1fcc41c: mov    rdi,QWORD PTR [rbx]
    0x1fcc41f: mov    rax,QWORD PTR [rdi]
    0x1fcc422: mov    esi,0x7
    0x1fcc427: call   QWORD PTR [rax+0xd0]
    0x1fcc42d: cmp    eax,0x5
    0x1fcc430: je     1fcc448
    0x1fcc432: mov    rdi,QWORD PTR [rbx]
    0x1fcc435: mov    rax,QWORD PTR [rdi]
    0x1fcc438: mov    esi,0x7
    0x1fcc43d: call   QWORD PTR [rax+0xf8]
    0x1fcc443: cmp    eax,r14d
    0x1fcc446: jle    1fcc491
    0x1fcc448: mov    rdi,QWORD PTR [rbx]
    0x1fcc44b: mov    rax,QWORD PTR [rdi]
    0x1fcc44e: xor    esi,esi
    0x1fcc450: call   QWORD PTR [rax+0xf8]
    0x1fcc456: test   eax,eax
    0x1fcc458: jle    1fcc491
    0x1fcc45a: mov    rdi,QWORD PTR [rbx]
    0x1fcc45d: mov    rax,QWORD PTR [rdi]
    0x1fcc460: xor    esi,esi
    0x1fcc462: call   QWORD PTR [rax+0xf8]
    0x1fcc468: mov    rdi,r12
    0x1fcc46b: mov    esi,eax
    0x1fcc46d: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x1fcc472: mov    r15,QWORD PTR [rbx]
    0x1fcc475: movsxd rsi,eax
    0x1fcc478: mov    rdi,QWORD PTR [rsp]
    0x1fcc47c: call   1ed4d10 <Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1fcc481: xor    ecx,ecx
    0x1fcc483: mov    rdi,r13
    0x1fcc486: mov    rsi,r15
    0x1fcc489: mov    rdx,rax
    0x1fcc48c: call   1f06920 <std::__1::function<void (Database::IDatabaseQuery1*, GameCore::AI::BoostSupport&, bool)>::operator()(Database::IDatabaseQuery1*, GameCore::AI::BoostSupport&, bool) const@plt>
    0x1fcc491: mov    rdi,QWORD PTR [rbx]
    0x1fcc494: mov    rax,QWORD PTR [rdi]
    0x1fcc497: call   QWORD PTR [rax+0x20]
    0x1fcc49a: mov    rdi,QWORD PTR [rbx]
    0x1fcc49d: test   al,al
    0x1fcc49f: jne    1fcc3f0
    0x1fcc4a5: jmp    1fcc4aa
    0x1fcc4a7: mov    ebp,r15d
    0x1fcc4aa: mov    rax,QWORD PTR [rdi]
    0x1fcc4ad: call   QWORD PTR [rax+0x38]
    0x1fcc4b0: call   1ec8e20 <GameCore::Definitions::GetCivilizationDefinitions()@plt>
    0x1fcc4b5: mov    rdi,rax
    0x1fcc4b8: mov    esi,ebp
    0x1fcc4ba: call   1fa2d70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::Find(unsigned int) const@plt>
    0x1fcc4bf: test   rax,rax
    0x1fcc4c2: je     1fcc5e7
    0x1fcc4c8: mov    rdi,rax
    0x1fcc4cb: call   1f72720 <GameCore::Definition::Civilization::GetCivilizationType() const@plt>
    0x1fcc4d0: mov    r15,rax
    0x1fcc4d3: mov    rdi,QWORD PTR [rbx+0x8]
    0x1fcc4d7: mov    rax,QWORD PTR [rdi]
    0x1fcc4da: call   QWORD PTR [rax+0x38]
    0x1fcc4dd: mov    rdi,QWORD PTR [rbx+0x8]
    0x1fcc4e1: mov    rax,QWORD PTR [rdi]
    0x1fcc4e4: mov    esi,0x1
    0x1fcc4e9: mov    ecx,0xffffffff
    0x1fcc4ee: mov    rdx,r15
    0x1fcc4f1: call   QWORD PTR [rax+0x90]
    0x1fcc4f7: mov    rdi,QWORD PTR [rbx+0x8]
    0x1fcc4fb: mov    rax,QWORD PTR [rdi]
    0x1fcc4fe: call   QWORD PTR [rax+0x20]
    0x1fcc501: mov    rdi,QWORD PTR [rbx+0x8]
    0x1fcc505: test   al,al
    0x1fcc507: je     1fcc5e1
    0x1fcc50d: lea    r15,[rbx+0x50]
    0x1fcc511: lea    r12,[rbx+0xe0]
    0x1fcc518: nop    DWORD PTR [rax+rax*1+0x0]
    0x1fcc520: mov    rax,QWORD PTR [rdi]
    0x1fcc523: mov    esi,0x6
    0x1fcc528: call   QWORD PTR [rax+0xd0]
    0x1fcc52e: cmp    eax,0x5
    0x1fcc531: je     1fcc551
    0x1fcc533: mov    rdi,QWORD PTR [rbx+0x8]
    0x1fcc537: mov    rax,QWORD PTR [rdi]
    0x1fcc53a: mov    esi,0x6
    0x1fcc53f: call   QWORD PTR [rax+0xf8]
    0x1fcc545: add    eax,0xffffffff
    0x1fcc548: cmp    eax,r14d
    0x1fcc54b: jg     1fcc5e7
    0x1fcc551: mov    rdi,QWORD PTR [rbx+0x8]
    0x1fcc555: mov    rax,QWORD PTR [rdi]
    0x1fcc558: mov    esi,0x7
    0x1fcc55d: call   QWORD PTR [rax+0xd0]
    0x1fcc563: cmp    eax,0x5
    0x1fcc566: je     1fcc57f
    0x1fcc568: mov    rdi,QWORD PTR [rbx+0x8]
    0x1fcc56c: mov    rax,QWORD PTR [rdi]
    0x1fcc56f: mov    esi,0x7
    0x1fcc574: call   QWORD PTR [rax+0xf8]
    0x1fcc57a: cmp    eax,r14d
    0x1fcc57d: jle    1fcc5e7
    0x1fcc57f: mov    rdi,QWORD PTR [rbx+0x8]
    0x1fcc583: mov    rax,QWORD PTR [rdi]
    0x1fcc586: xor    esi,esi
    0x1fcc588: call   QWORD PTR [rax+0xf8]
    0x1fcc58e: test   eax,eax
    0x1fcc590: jle    1fcc5cb
    0x1fcc592: mov    rdi,QWORD PTR [rbx+0x8]
    0x1fcc596: mov    rax,QWORD PTR [rdi]
    0x1fcc599: xor    esi,esi
    0x1fcc59b: call   QWORD PTR [rax+0xf8]
    0x1fcc5a1: mov    rdi,r15
    0x1fcc5a4: mov    esi,eax
    0x1fcc5a6: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x1fcc5ab: mov    rbp,QWORD PTR [rbx+0x8]
    0x1fcc5af: movsxd rsi,eax
    0x1fcc5b2: mov    rdi,QWORD PTR [rsp]
    0x1fcc5b6: call   1ed4d10 <Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1fcc5bb: xor    ecx,ecx
    0x1fcc5bd: mov    rdi,r12
    0x1fcc5c0: mov    rsi,rbp
    0x1fcc5c3: mov    rdx,rax
    0x1fcc5c6: call   1f06920 <std::__1::function<void (Database::IDatabaseQuery1*, GameCore::AI::BoostSupport&, bool)>::operator()(Database::IDatabaseQuery1*, GameCore::AI::BoostSupport&, bool) const@plt>
    0x1fcc5cb: mov    rdi,QWORD PTR [rbx+0x8]
    0x1fcc5cf: mov    rax,QWORD PTR [rdi]
    0x1fcc5d2: call   QWORD PTR [rax+0x20]
    0x1fcc5d5: mov    rdi,QWORD PTR [rbx+0x8]
    0x1fcc5d9: test   al,al
    0x1fcc5db: jne    1fcc520
    0x1fcc5e1: mov    rax,QWORD PTR [rdi]
    0x1fcc5e4: call   QWORD PTR [rax+0x38]
    0x1fcc5e7: add    rsp,0x8
    0x1fcc5eb: pop    rbx
    0x1fcc5ec: pop    r12
    0x1fcc5ee: pop    r13
    0x1fcc5f0: pop    r14
    0x1fcc5f2: pop    r15
    0x1fcc5f4: pop    rbp
    0x1fcc5f5: ret
    */
    throw "TODO: reconstruct 0x1fcc350";
}
// XP2 pending 0x1fcc660
void GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>::ExecuteAgendaQuery(GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>::LIST & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap) {
    /* XP2 assembly
    0x1fcc660: push   rbp
    0x1fcc661: push   r15
    0x1fcc663: push   r14
    0x1fcc665: push   r13
    0x1fcc667: push   r12
    0x1fcc669: push   rbx
    0x1fcc66a: push   rax
    0x1fcc66b: mov    r13d,ecx
    0x1fcc66e: mov    ebp,edx
    0x1fcc670: mov    r14,rsi
    0x1fcc673: mov    rbx,rdi
    0x1fcc676: cmp    ebp,0xffffffff
    0x1fcc679: je     1fcc7b6
    0x1fcc67f: mov    rax,QWORD PTR [rbx+0x10]
    0x1fcc683: test   rax,rax
    0x1fcc686: je     1fcc7b6
    0x1fcc68c: call   1ef1980 <GameCore::Definitions::GetAgendaDefinitions()@plt>
    0x1fcc691: mov    rdi,rax
    0x1fcc694: mov    esi,ebp
    0x1fcc696: call   1eeb8a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::At(unsigned int) const@plt>
    0x1fcc69b: mov    rdi,rax
    0x1fcc69e: call   1f2f490 <GameCore::Definition::Agenda::GetAgendaType() const@plt>
    0x1fcc6a3: mov    rbp,rax
    0x1fcc6a6: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fcc6aa: mov    rax,QWORD PTR [rdi]
    0x1fcc6ad: call   QWORD PTR [rax+0x38]
    0x1fcc6b0: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fcc6b4: mov    rax,QWORD PTR [rdi]
    0x1fcc6b7: mov    esi,0x1
    0x1fcc6bc: mov    ecx,0xffffffff
    0x1fcc6c1: mov    rdx,rbp
    0x1fcc6c4: call   QWORD PTR [rax+0x90]
    0x1fcc6ca: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fcc6ce: mov    rax,QWORD PTR [rdi]
    0x1fcc6d1: call   QWORD PTR [rax+0x20]
    0x1fcc6d4: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fcc6d8: test   al,al
    0x1fcc6da: je     1fcc7b0
    0x1fcc6e0: lea    r15,[rbx+0x50]
    0x1fcc6e4: lea    r12,[rbx+0xe0]
    0x1fcc6eb: nop    DWORD PTR [rax+rax*1+0x0]
    0x1fcc6f0: mov    rax,QWORD PTR [rdi]
    0x1fcc6f3: mov    esi,0x6
    0x1fcc6f8: call   QWORD PTR [rax+0xd0]
    0x1fcc6fe: cmp    eax,0x5
    0x1fcc701: je     1fcc721
    0x1fcc703: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fcc707: mov    rax,QWORD PTR [rdi]
    0x1fcc70a: mov    esi,0x6
    0x1fcc70f: call   QWORD PTR [rax+0xf8]
    0x1fcc715: add    eax,0xffffffff
    0x1fcc718: cmp    eax,r13d
    0x1fcc71b: jg     1fcc7b6
    0x1fcc721: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fcc725: mov    rax,QWORD PTR [rdi]
    0x1fcc728: mov    esi,0x7
    0x1fcc72d: call   QWORD PTR [rax+0xd0]
    0x1fcc733: cmp    eax,0x5
    0x1fcc736: je     1fcc74f
    0x1fcc738: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fcc73c: mov    rax,QWORD PTR [rdi]
    0x1fcc73f: mov    esi,0x7
    0x1fcc744: call   QWORD PTR [rax+0xf8]
    0x1fcc74a: cmp    eax,r13d
    0x1fcc74d: jle    1fcc7b6
    0x1fcc74f: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fcc753: mov    rax,QWORD PTR [rdi]
    0x1fcc756: xor    esi,esi
    0x1fcc758: call   QWORD PTR [rax+0xf8]
    0x1fcc75e: test   eax,eax
    0x1fcc760: jle    1fcc79a
    0x1fcc762: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fcc766: mov    rax,QWORD PTR [rdi]
    0x1fcc769: xor    esi,esi
    0x1fcc76b: call   QWORD PTR [rax+0xf8]
    0x1fcc771: mov    rdi,r15
    0x1fcc774: mov    esi,eax
    0x1fcc776: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x1fcc77b: mov    rbp,QWORD PTR [rbx+0x10]
    0x1fcc77f: movsxd rsi,eax
    0x1fcc782: mov    rdi,r14
    0x1fcc785: call   1ed4d10 <Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1fcc78a: xor    ecx,ecx
    0x1fcc78c: mov    rdi,r12
    0x1fcc78f: mov    rsi,rbp
    0x1fcc792: mov    rdx,rax
    0x1fcc795: call   1f06920 <std::__1::function<void (Database::IDatabaseQuery1*, GameCore::AI::BoostSupport&, bool)>::operator()(Database::IDatabaseQuery1*, GameCore::AI::BoostSupport&, bool) const@plt>
    0x1fcc79a: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fcc79e: mov    rax,QWORD PTR [rdi]
    0x1fcc7a1: call   QWORD PTR [rax+0x20]
    0x1fcc7a4: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fcc7a8: test   al,al
    0x1fcc7aa: jne    1fcc6f0
    0x1fcc7b0: mov    rax,QWORD PTR [rdi]
    0x1fcc7b3: call   QWORD PTR [rax+0x38]
    0x1fcc7b6: add    rsp,0x8
    0x1fcc7ba: pop    rbx
    0x1fcc7bb: pop    r12
    0x1fcc7bd: pop    r13
    0x1fcc7bf: pop    r14
    0x1fcc7c1: pop    r15
    0x1fcc7c3: pop    rbp
    0x1fcc7c4: ret
    */
    throw "TODO: reconstruct 0x1fcc660";
}
// XP2 pending 0x21139f0
int GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>::GetIndexRow(Database::IDatabaseQuery1 * query) {
    /* XP2 assembly
    0x21139f0: mov    rax,QWORD PTR [rdi]
    0x21139f3: mov    rax,QWORD PTR [rax+0xf8]
    0x21139fa: xor    esi,esi
    0x21139fc: jmp    rax
    */
    throw "TODO: reconstruct 0x21139f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation>
// XP2 pending 0x2101540
GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation>::~Handler() {
    /* XP2 assembly
    0x2101540: push   rbx
    0x2101541: mov    rbx,rdi
    0x2101544: lea    rdi,[rbx+0x140]
    0x210154b: call   1e81b20 <GameCore::AI::CitySiteEvaluation::~CitySiteEvaluation()@plt>
    0x2101550: lea    rdi,[rbx+0x110]
    0x2101557: call   1e34ec0 <std::__1::function<Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x210155c: lea    rdi,[rbx+0xe0]
    0x2101563: call   1e95b80 <std::__1::function<void (Database::IDatabaseQuery1*, GameCore::AI::CitySiteEvaluation&, bool)>::~function()@plt>
    0x2101568: lea    rdi,[rbx+0xb0]
    0x210156f: call   1e1adf0 <std::__1::function<GameCore::AI::CitySiteEvaluation (Database::IDatabaseQuery1*)>::~function()@plt>
    0x2101574: mov    rdi,rbx
    0x2101577: sub    rdi,0xffffffffffffff80
    0x210157b: call   1fae1e0 <std::__1::function<void (Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >&)>::~function()@plt>
    0x2101580: lea    rdi,[rbx+0x50]
    0x2101584: call   1f23a70 <std::__1::function<int (int)>::~function()@plt>
    0x2101589: lea    rdi,[rbx+0x20]
    0x210158d: call   1ea3450 <std::__1::function<int ()>::~function()@plt>
    0x2101592: mov    rdi,QWORD PTR [rbx+0x18]
    0x2101596: mov    QWORD PTR [rbx+0x18],0x0
    0x210159e: test   rdi,rdi
    0x21015a1: je     21015a8
    0x21015a3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21015a8: mov    rdi,QWORD PTR [rbx+0x10]
    0x21015ac: mov    QWORD PTR [rbx+0x10],0x0
    0x21015b4: test   rdi,rdi
    0x21015b7: je     21015be
    0x21015b9: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21015be: mov    rdi,QWORD PTR [rbx+0x8]
    0x21015c2: mov    QWORD PTR [rbx+0x8],0x0
    0x21015ca: test   rdi,rdi
    0x21015cd: je     21015d4
    0x21015cf: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21015d4: mov    rdi,QWORD PTR [rbx]
    0x21015d7: mov    QWORD PTR [rbx],0x0
    0x21015de: test   rdi,rdi
    0x21015e1: je     21015e9
    0x21015e3: pop    rbx
    0x21015e4: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21015e9: pop    rbx
    0x21015ea: ret
    */
    throw "TODO: reconstruct 0x2101540";
}
// XP2 pending 0x2101090
GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation>::Handler() {
    /* XP2 assembly
    0x2101090: push   rbp
    0x2101091: push   r15
    0x2101093: push   r14
    0x2101095: push   r13
    0x2101097: push   r12
    0x2101099: push   rbx
    0x210109a: push   rax
    0x210109b: mov    rbx,rdi
    0x210109e: mov    QWORD PTR [rbx+0x40],0x0
    0x21010a6: mov    QWORD PTR [rbx+0x70],0x0
    0x21010ae: mov    QWORD PTR [rbx+0xa0],0x0
    0x21010b9: mov    QWORD PTR [rbx+0xd0],0x0
    0x21010c4: mov    QWORD PTR [rbx+0x100],0x0
    0x21010cf: mov    QWORD PTR [rbx+0x130],0x0
    0x21010da: lea    rdi,[rbx+0x140]
    0x21010e1: xorps  xmm0,xmm0
    0x21010e4: movups XMMWORD PTR [rbx+0x10],xmm0
    0x21010e8: movups XMMWORD PTR [rbx],xmm0
    0x21010eb: call   1f921b0 <GameCore::AI::CitySiteEvaluation::CitySiteEvaluation()@plt>
    0x21010f0: add    rsp,0x8
    0x21010f4: pop    rbx
    0x21010f5: pop    r12
    0x21010f7: pop    r13
    0x21010f9: pop    r14
    0x21010fb: pop    r15
    0x21010fd: pop    rbp
    0x21010fe: ret
    0x21010ff: mov    QWORD PTR [rsp],rax
    0x2101103: lea    rdi,[rbx+0x110]
    0x210110a: lea    r15,[rbx+0xe0]
    0x2101111: lea    r12,[rbx+0xb0]
    0x2101118: mov    r13,rbx
    0x210111b: sub    r13,0xffffffffffffff80
    0x210111f: lea    rbp,[rbx+0x50]
    0x2101123: lea    r14,[rbx+0x20]
    0x2101127: call   1e34ec0 <std::__1::function<Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x210112c: mov    rdi,r15
    0x210112f: call   1e95b80 <std::__1::function<void (Database::IDatabaseQuery1*, GameCore::AI::CitySiteEvaluation&, bool)>::~function()@plt>
    0x2101134: mov    rdi,r12
    0x2101137: call   1e1adf0 <std::__1::function<GameCore::AI::CitySiteEvaluation (Database::IDatabaseQuery1*)>::~function()@plt>
    0x210113c: mov    rdi,r13
    0x210113f: call   1fae1e0 <std::__1::function<void (Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >&)>::~function()@plt>
    0x2101144: mov    rdi,rbp
    0x2101147: call   1f23a70 <std::__1::function<int (int)>::~function()@plt>
    0x210114c: mov    rdi,r14
    0x210114f: call   1ea3450 <std::__1::function<int ()>::~function()@plt>
    0x2101154: mov    rdi,QWORD PTR [rbx+0x18]
    0x2101158: mov    QWORD PTR [rbx+0x18],0x0
    0x2101160: test   rdi,rdi
    0x2101163: je     210116a
    0x2101165: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210116a: mov    rdi,QWORD PTR [rbx+0x10]
    0x210116e: mov    QWORD PTR [rbx+0x10],0x0
    0x2101176: test   rdi,rdi
    0x2101179: je     2101180
    0x210117b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101180: mov    rdi,QWORD PTR [rbx+0x8]
    0x2101184: mov    QWORD PTR [rbx+0x8],0x0
    0x210118c: test   rdi,rdi
    0x210118f: je     2101196
    0x2101191: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101196: mov    rdi,QWORD PTR [rbx]
    0x2101199: mov    QWORD PTR [rbx],0x0
    0x21011a0: test   rdi,rdi
    0x21011a3: je     21011aa
    0x21011a5: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21011aa: mov    rdi,QWORD PTR [rsp]
    0x21011ae: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2101090";
}
// XP2 pending 0x2126580
void GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation>::ExecuteLeaderQuery(GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation>::LIST & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap) {
    /* XP2 assembly
    0x2126580: push   rbp
    0x2126581: push   r15
    0x2126583: push   r14
    0x2126585: push   r13
    0x2126587: push   r12
    0x2126589: push   rbx
    0x212658a: push   rax
    0x212658b: mov    r14d,r8d
    0x212658e: mov    r12,rdx
    0x2126591: mov    QWORD PTR [rsp],rsi
    0x2126595: mov    rbx,rdi
    0x2126598: mov    rdi,QWORD PTR [rbx]
    0x212659b: test   rdi,rdi
    0x212659e: je     2126817
    0x21265a4: mov    r15d,ecx
    0x21265a7: mov    rax,QWORD PTR [rdi]
    0x21265aa: call   QWORD PTR [rax+0x38]
    0x21265ad: mov    rdi,QWORD PTR [rbx]
    0x21265b0: mov    rax,QWORD PTR [rdi]
    0x21265b3: mov    esi,0x1
    0x21265b8: mov    ecx,0xffffffff
    0x21265bd: mov    rdx,r12
    0x21265c0: call   QWORD PTR [rax+0x90]
    0x21265c6: mov    rbp,QWORD PTR [rsp]
    0x21265ca: mov    rdi,rbp
    0x21265cd: call   1f0edc0 <Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21265d2: lea    rdi,[rbx+0x20]
    0x21265d6: call   1fb1ba0 <std::__1::function<int ()>::operator()() const@plt>
    0x21265db: lea    rdx,[rbx+0x140]
    0x21265e2: mov    rdi,rbp
    0x21265e5: mov    esi,eax
    0x21265e7: call   1e8f260 <Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned int, GameCore::AI::CitySiteEvaluation const&)@plt>
    0x21265ec: mov    rdi,rbx
    0x21265ef: sub    rdi,0xffffffffffffff80
    0x21265f3: mov    rsi,rbp
    0x21265f6: call   1e5b000 <std::__1::function<void (Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >&)>::operator()(Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x21265fb: mov    rdi,QWORD PTR [rbx]
    0x21265fe: mov    rax,QWORD PTR [rdi]
    0x2126601: call   QWORD PTR [rax+0x20]
    0x2126604: mov    rdi,QWORD PTR [rbx]
    0x2126607: test   al,al
    0x2126609: je     21266d7
    0x212660f: lea    r12,[rbx+0x50]
    0x2126613: lea    r13,[rbx+0xe0]
    0x212661a: mov    ebp,r15d
    0x212661d: nop    DWORD PTR [rax]
    0x2126620: mov    rax,QWORD PTR [rdi]
    0x2126623: mov    esi,0x6
    0x2126628: call   QWORD PTR [rax+0xd0]
    0x212662e: cmp    eax,0x5
    0x2126631: je     212664c
    0x2126633: mov    rdi,QWORD PTR [rbx]
    0x2126636: mov    rax,QWORD PTR [rdi]
    0x2126639: mov    esi,0x6
    0x212663e: call   QWORD PTR [rax+0xf8]
    0x2126644: add    eax,0xffffffff
    0x2126647: cmp    eax,r14d
    0x212664a: jg     21266c1
    0x212664c: mov    rdi,QWORD PTR [rbx]
    0x212664f: mov    rax,QWORD PTR [rdi]
    0x2126652: mov    esi,0x7
    0x2126657: call   QWORD PTR [rax+0xd0]
    0x212665d: cmp    eax,0x5
    0x2126660: je     2126678
    0x2126662: mov    rdi,QWORD PTR [rbx]
    0x2126665: mov    rax,QWORD PTR [rdi]
    0x2126668: mov    esi,0x7
    0x212666d: call   QWORD PTR [rax+0xf8]
    0x2126673: cmp    eax,r14d
    0x2126676: jle    21266c1
    0x2126678: mov    rdi,QWORD PTR [rbx]
    0x212667b: mov    rax,QWORD PTR [rdi]
    0x212667e: xor    esi,esi
    0x2126680: call   QWORD PTR [rax+0xf8]
    0x2126686: test   eax,eax
    0x2126688: jle    21266c1
    0x212668a: mov    rdi,QWORD PTR [rbx]
    0x212668d: mov    rax,QWORD PTR [rdi]
    0x2126690: xor    esi,esi
    0x2126692: call   QWORD PTR [rax+0xf8]
    0x2126698: mov    rdi,r12
    0x212669b: mov    esi,eax
    0x212669d: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x21266a2: mov    r15,QWORD PTR [rbx]
    0x21266a5: movsxd rsi,eax
    0x21266a8: mov    rdi,QWORD PTR [rsp]
    0x21266ac: call   1e80a20 <Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21266b1: xor    ecx,ecx
    0x21266b3: mov    rdi,r13
    0x21266b6: mov    rsi,r15
    0x21266b9: mov    rdx,rax
    0x21266bc: call   1f6a490 <std::__1::function<void (Database::IDatabaseQuery1*, GameCore::AI::CitySiteEvaluation&, bool)>::operator()(Database::IDatabaseQuery1*, GameCore::AI::CitySiteEvaluation&, bool) const@plt>
    0x21266c1: mov    rdi,QWORD PTR [rbx]
    0x21266c4: mov    rax,QWORD PTR [rdi]
    0x21266c7: call   QWORD PTR [rax+0x20]
    0x21266ca: mov    rdi,QWORD PTR [rbx]
    0x21266cd: test   al,al
    0x21266cf: jne    2126620
    0x21266d5: jmp    21266da
    0x21266d7: mov    ebp,r15d
    0x21266da: mov    rax,QWORD PTR [rdi]
    0x21266dd: call   QWORD PTR [rax+0x38]
    0x21266e0: call   1ec8e20 <GameCore::Definitions::GetCivilizationDefinitions()@plt>
    0x21266e5: mov    rdi,rax
    0x21266e8: mov    esi,ebp
    0x21266ea: call   1fa2d70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::Find(unsigned int) const@plt>
    0x21266ef: test   rax,rax
    0x21266f2: je     2126817
    0x21266f8: mov    rdi,rax
    0x21266fb: call   1f72720 <GameCore::Definition::Civilization::GetCivilizationType() const@plt>
    0x2126700: mov    r15,rax
    0x2126703: mov    rdi,QWORD PTR [rbx+0x8]
    0x2126707: mov    rax,QWORD PTR [rdi]
    0x212670a: call   QWORD PTR [rax+0x38]
    0x212670d: mov    rdi,QWORD PTR [rbx+0x8]
    0x2126711: mov    rax,QWORD PTR [rdi]
    0x2126714: mov    esi,0x1
    0x2126719: mov    ecx,0xffffffff
    0x212671e: mov    rdx,r15
    0x2126721: call   QWORD PTR [rax+0x90]
    0x2126727: mov    rdi,QWORD PTR [rbx+0x8]
    0x212672b: mov    rax,QWORD PTR [rdi]
    0x212672e: call   QWORD PTR [rax+0x20]
    0x2126731: mov    rdi,QWORD PTR [rbx+0x8]
    0x2126735: test   al,al
    0x2126737: je     2126811
    0x212673d: lea    r15,[rbx+0x50]
    0x2126741: lea    r12,[rbx+0xe0]
    0x2126748: nop    DWORD PTR [rax+rax*1+0x0]
    0x2126750: mov    rax,QWORD PTR [rdi]
    0x2126753: mov    esi,0x6
    0x2126758: call   QWORD PTR [rax+0xd0]
    0x212675e: cmp    eax,0x5
    0x2126761: je     2126781
    0x2126763: mov    rdi,QWORD PTR [rbx+0x8]
    0x2126767: mov    rax,QWORD PTR [rdi]
    0x212676a: mov    esi,0x6
    0x212676f: call   QWORD PTR [rax+0xf8]
    0x2126775: add    eax,0xffffffff
    0x2126778: cmp    eax,r14d
    0x212677b: jg     2126817
    0x2126781: mov    rdi,QWORD PTR [rbx+0x8]
    0x2126785: mov    rax,QWORD PTR [rdi]
    0x2126788: mov    esi,0x7
    0x212678d: call   QWORD PTR [rax+0xd0]
    0x2126793: cmp    eax,0x5
    0x2126796: je     21267af
    0x2126798: mov    rdi,QWORD PTR [rbx+0x8]
    0x212679c: mov    rax,QWORD PTR [rdi]
    0x212679f: mov    esi,0x7
    0x21267a4: call   QWORD PTR [rax+0xf8]
    0x21267aa: cmp    eax,r14d
    0x21267ad: jle    2126817
    0x21267af: mov    rdi,QWORD PTR [rbx+0x8]
    0x21267b3: mov    rax,QWORD PTR [rdi]
    0x21267b6: xor    esi,esi
    0x21267b8: call   QWORD PTR [rax+0xf8]
    0x21267be: test   eax,eax
    0x21267c0: jle    21267fb
    0x21267c2: mov    rdi,QWORD PTR [rbx+0x8]
    0x21267c6: mov    rax,QWORD PTR [rdi]
    0x21267c9: xor    esi,esi
    0x21267cb: call   QWORD PTR [rax+0xf8]
    0x21267d1: mov    rdi,r15
    0x21267d4: mov    esi,eax
    0x21267d6: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x21267db: mov    rbp,QWORD PTR [rbx+0x8]
    0x21267df: movsxd rsi,eax
    0x21267e2: mov    rdi,QWORD PTR [rsp]
    0x21267e6: call   1e80a20 <Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21267eb: xor    ecx,ecx
    0x21267ed: mov    rdi,r12
    0x21267f0: mov    rsi,rbp
    0x21267f3: mov    rdx,rax
    0x21267f6: call   1f6a490 <std::__1::function<void (Database::IDatabaseQuery1*, GameCore::AI::CitySiteEvaluation&, bool)>::operator()(Database::IDatabaseQuery1*, GameCore::AI::CitySiteEvaluation&, bool) const@plt>
    0x21267fb: mov    rdi,QWORD PTR [rbx+0x8]
    0x21267ff: mov    rax,QWORD PTR [rdi]
    0x2126802: call   QWORD PTR [rax+0x20]
    0x2126805: mov    rdi,QWORD PTR [rbx+0x8]
    0x2126809: test   al,al
    0x212680b: jne    2126750
    0x2126811: mov    rax,QWORD PTR [rdi]
    0x2126814: call   QWORD PTR [rax+0x38]
    0x2126817: add    rsp,0x8
    0x212681b: pop    rbx
    0x212681c: pop    r12
    0x212681e: pop    r13
    0x2126820: pop    r14
    0x2126822: pop    r15
    0x2126824: pop    rbp
    0x2126825: ret
    */
    throw "TODO: reconstruct 0x2126580";
}
// XP2 pending 0x2126830
void GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation>::ExecuteAgendaQuery(GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation>::LIST & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap) {
    /* XP2 assembly
    0x2126830: push   rbp
    0x2126831: push   r15
    0x2126833: push   r14
    0x2126835: push   r13
    0x2126837: push   r12
    0x2126839: push   rbx
    0x212683a: push   rax
    0x212683b: mov    r13d,ecx
    0x212683e: mov    ebp,edx
    0x2126840: mov    r14,rsi
    0x2126843: mov    rbx,rdi
    0x2126846: cmp    ebp,0xffffffff
    0x2126849: je     2126986
    0x212684f: mov    rax,QWORD PTR [rbx+0x10]
    0x2126853: test   rax,rax
    0x2126856: je     2126986
    0x212685c: call   1ef1980 <GameCore::Definitions::GetAgendaDefinitions()@plt>
    0x2126861: mov    rdi,rax
    0x2126864: mov    esi,ebp
    0x2126866: call   1eeb8a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::At(unsigned int) const@plt>
    0x212686b: mov    rdi,rax
    0x212686e: call   1f2f490 <GameCore::Definition::Agenda::GetAgendaType() const@plt>
    0x2126873: mov    rbp,rax
    0x2126876: mov    rdi,QWORD PTR [rbx+0x10]
    0x212687a: mov    rax,QWORD PTR [rdi]
    0x212687d: call   QWORD PTR [rax+0x38]
    0x2126880: mov    rdi,QWORD PTR [rbx+0x10]
    0x2126884: mov    rax,QWORD PTR [rdi]
    0x2126887: mov    esi,0x1
    0x212688c: mov    ecx,0xffffffff
    0x2126891: mov    rdx,rbp
    0x2126894: call   QWORD PTR [rax+0x90]
    0x212689a: mov    rdi,QWORD PTR [rbx+0x10]
    0x212689e: mov    rax,QWORD PTR [rdi]
    0x21268a1: call   QWORD PTR [rax+0x20]
    0x21268a4: mov    rdi,QWORD PTR [rbx+0x10]
    0x21268a8: test   al,al
    0x21268aa: je     2126980
    0x21268b0: lea    r15,[rbx+0x50]
    0x21268b4: lea    r12,[rbx+0xe0]
    0x21268bb: nop    DWORD PTR [rax+rax*1+0x0]
    0x21268c0: mov    rax,QWORD PTR [rdi]
    0x21268c3: mov    esi,0x6
    0x21268c8: call   QWORD PTR [rax+0xd0]
    0x21268ce: cmp    eax,0x5
    0x21268d1: je     21268f1
    0x21268d3: mov    rdi,QWORD PTR [rbx+0x10]
    0x21268d7: mov    rax,QWORD PTR [rdi]
    0x21268da: mov    esi,0x6
    0x21268df: call   QWORD PTR [rax+0xf8]
    0x21268e5: add    eax,0xffffffff
    0x21268e8: cmp    eax,r13d
    0x21268eb: jg     2126986
    0x21268f1: mov    rdi,QWORD PTR [rbx+0x10]
    0x21268f5: mov    rax,QWORD PTR [rdi]
    0x21268f8: mov    esi,0x7
    0x21268fd: call   QWORD PTR [rax+0xd0]
    0x2126903: cmp    eax,0x5
    0x2126906: je     212691f
    0x2126908: mov    rdi,QWORD PTR [rbx+0x10]
    0x212690c: mov    rax,QWORD PTR [rdi]
    0x212690f: mov    esi,0x7
    0x2126914: call   QWORD PTR [rax+0xf8]
    0x212691a: cmp    eax,r13d
    0x212691d: jle    2126986
    0x212691f: mov    rdi,QWORD PTR [rbx+0x10]
    0x2126923: mov    rax,QWORD PTR [rdi]
    0x2126926: xor    esi,esi
    0x2126928: call   QWORD PTR [rax+0xf8]
    0x212692e: test   eax,eax
    0x2126930: jle    212696a
    0x2126932: mov    rdi,QWORD PTR [rbx+0x10]
    0x2126936: mov    rax,QWORD PTR [rdi]
    0x2126939: xor    esi,esi
    0x212693b: call   QWORD PTR [rax+0xf8]
    0x2126941: mov    rdi,r15
    0x2126944: mov    esi,eax
    0x2126946: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x212694b: mov    rbp,QWORD PTR [rbx+0x10]
    0x212694f: movsxd rsi,eax
    0x2126952: mov    rdi,r14
    0x2126955: call   1e80a20 <Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x212695a: xor    ecx,ecx
    0x212695c: mov    rdi,r12
    0x212695f: mov    rsi,rbp
    0x2126962: mov    rdx,rax
    0x2126965: call   1f6a490 <std::__1::function<void (Database::IDatabaseQuery1*, GameCore::AI::CitySiteEvaluation&, bool)>::operator()(Database::IDatabaseQuery1*, GameCore::AI::CitySiteEvaluation&, bool) const@plt>
    0x212696a: mov    rdi,QWORD PTR [rbx+0x10]
    0x212696e: mov    rax,QWORD PTR [rdi]
    0x2126971: call   QWORD PTR [rax+0x20]
    0x2126974: mov    rdi,QWORD PTR [rbx+0x10]
    0x2126978: test   al,al
    0x212697a: jne    21268c0
    0x2126980: mov    rax,QWORD PTR [rdi]
    0x2126983: call   QWORD PTR [rax+0x38]
    0x2126986: add    rsp,0x8
    0x212698a: pop    rbx
    0x212698b: pop    r12
    0x212698d: pop    r13
    0x212698f: pop    r14
    0x2126991: pop    r15
    0x2126993: pop    rbp
    0x2126994: ret
    */
    throw "TODO: reconstruct 0x2126830";
}
// XP2 pending 0x21dd7b0
void GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation>::AddListDirectly(const char * listName, GameCore::Player::Instance & player, GameCore::HandicapTypes handicap, bool removeValue) {
    /* XP2 assembly
    0x21dd7b0: push   rbp
    0x21dd7b1: push   r15
    0x21dd7b3: push   r14
    0x21dd7b5: push   r13
    0x21dd7b7: push   r12
    0x21dd7b9: push   rbx
    0x21dd7ba: push   rax
    0x21dd7bb: mov    r13d,r8d
    0x21dd7be: mov    r15d,ecx
    0x21dd7c1: mov    rbp,rsi
    0x21dd7c4: mov    rbx,rdi
    0x21dd7c7: cmp    QWORD PTR [rbx+0x130],0x0
    0x21dd7cf: je     21dd924
    0x21dd7d5: test   rbp,rbp
    0x21dd7d8: je     21dd924
    0x21dd7de: mov    rax,QWORD PTR [rbx+0x18]
    0x21dd7e2: test   rax,rax
    0x21dd7e5: je     21dd924
    0x21dd7eb: lea    rdi,[rbx+0x110]
    0x21dd7f2: mov    rsi,rdx
    0x21dd7f5: call   1f3bce0 <std::__1::function<Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::operator()(GameCore::Player::Instance&) const@plt>
    0x21dd7fa: mov    r14,rax
    0x21dd7fd: mov    rdi,r14
    0x21dd800: call   1eb8960 <Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21dd805: test   eax,eax
    0x21dd807: je     21dd924
    0x21dd80d: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dd811: mov    rax,QWORD PTR [rdi]
    0x21dd814: call   QWORD PTR [rax+0x38]
    0x21dd817: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dd81b: mov    rax,QWORD PTR [rdi]
    0x21dd81e: mov    esi,0x1
    0x21dd823: mov    ecx,0xffffffff
    0x21dd828: mov    rdx,rbp
    0x21dd82b: call   QWORD PTR [rax+0x90]
    0x21dd831: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dd835: mov    rax,QWORD PTR [rdi]
    0x21dd838: call   QWORD PTR [rax+0x20]
    0x21dd83b: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dd83f: test   al,al
    0x21dd841: je     21dd91e
    0x21dd847: lea    rax,[rbx+0x50]
    0x21dd84b: mov    QWORD PTR [rsp],rax
    0x21dd84f: lea    r12,[rbx+0xe0]
    0x21dd856: movzx  r13d,r13b
    0x21dd85a: nop    WORD PTR [rax+rax*1+0x0]
    0x21dd860: mov    rax,QWORD PTR [rdi]
    0x21dd863: mov    esi,0x6
    0x21dd868: call   QWORD PTR [rax+0xd0]
    0x21dd86e: cmp    eax,0x5
    0x21dd871: je     21dd88d
    0x21dd873: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dd877: mov    rax,QWORD PTR [rdi]
    0x21dd87a: mov    esi,0x6
    0x21dd87f: call   QWORD PTR [rax+0xf8]
    0x21dd885: add    eax,0xffffffff
    0x21dd888: cmp    eax,r15d
    0x21dd88b: jg     21dd908
    0x21dd88d: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dd891: mov    rax,QWORD PTR [rdi]
    0x21dd894: mov    esi,0x7
    0x21dd899: call   QWORD PTR [rax+0xd0]
    0x21dd89f: cmp    eax,0x5
    0x21dd8a2: je     21dd8bb
    0x21dd8a4: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dd8a8: mov    rax,QWORD PTR [rdi]
    0x21dd8ab: mov    esi,0x7
    0x21dd8b0: call   QWORD PTR [rax+0xf8]
    0x21dd8b6: cmp    eax,r15d
    0x21dd8b9: jle    21dd908
    0x21dd8bb: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dd8bf: mov    rax,QWORD PTR [rdi]
    0x21dd8c2: xor    esi,esi
    0x21dd8c4: call   QWORD PTR [rax+0xf8]
    0x21dd8ca: test   eax,eax
    0x21dd8cc: jle    21dd908
    0x21dd8ce: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dd8d2: mov    rax,QWORD PTR [rdi]
    0x21dd8d5: xor    esi,esi
    0x21dd8d7: call   QWORD PTR [rax+0xf8]
    0x21dd8dd: mov    rdi,QWORD PTR [rsp]
    0x21dd8e1: mov    esi,eax
    0x21dd8e3: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x21dd8e8: mov    rbp,QWORD PTR [rbx+0x18]
    0x21dd8ec: movsxd rsi,eax
    0x21dd8ef: mov    rdi,r14
    0x21dd8f2: call   1e80a20 <Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21dd8f7: mov    rdi,r12
    0x21dd8fa: mov    rsi,rbp
    0x21dd8fd: mov    rdx,rax
    0x21dd900: mov    ecx,r13d
    0x21dd903: call   1f6a490 <std::__1::function<void (Database::IDatabaseQuery1*, GameCore::AI::CitySiteEvaluation&, bool)>::operator()(Database::IDatabaseQuery1*, GameCore::AI::CitySiteEvaluation&, bool) const@plt>
    0x21dd908: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dd90c: mov    rax,QWORD PTR [rdi]
    0x21dd90f: call   QWORD PTR [rax+0x20]
    0x21dd912: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dd916: test   al,al
    0x21dd918: jne    21dd860
    0x21dd91e: mov    rax,QWORD PTR [rdi]
    0x21dd921: call   QWORD PTR [rax+0x38]
    0x21dd924: add    rsp,0x8
    0x21dd928: pop    rbx
    0x21dd929: pop    r12
    0x21dd92b: pop    r13
    0x21dd92d: pop    r14
    0x21dd92f: pop    r15
    0x21dd931: pop    rbp
    0x21dd932: ret
    */
    throw "TODO: reconstruct 0x21dd7b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference>
// XP2 pending 0x21015f0
GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference>::~Handler() {
    /* XP2 assembly
    0x21015f0: push   rbx
    0x21015f1: mov    rbx,rdi
    0x21015f4: lea    rdi,[rbx+0x110]
    0x21015fb: call   1e779a0 <std::__1::function<Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x2101600: lea    rdi,[rbx+0xe0]
    0x2101607: call   1f67ce0 <std::__1::function<void (Database::IDatabaseQuery1*, GameCore::AI::DiplomaticPreference&, bool)>::~function()@plt>
    0x210160c: lea    rdi,[rbx+0xb0]
    0x2101613: call   1e651f0 <std::__1::function<GameCore::AI::DiplomaticPreference (Database::IDatabaseQuery1*)>::~function()@plt>
    0x2101618: mov    rdi,rbx
    0x210161b: sub    rdi,0xffffffffffffff80
    0x210161f: call   1f28a70 <std::__1::function<void (Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1u, 0u> >&)>::~function()@plt>
    0x2101624: lea    rdi,[rbx+0x50]
    0x2101628: call   1f23a70 <std::__1::function<int (int)>::~function()@plt>
    0x210162d: lea    rdi,[rbx+0x20]
    0x2101631: call   1ea3450 <std::__1::function<int ()>::~function()@plt>
    0x2101636: mov    rdi,QWORD PTR [rbx+0x18]
    0x210163a: mov    QWORD PTR [rbx+0x18],0x0
    0x2101642: test   rdi,rdi
    0x2101645: je     210164c
    0x2101647: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210164c: mov    rdi,QWORD PTR [rbx+0x10]
    0x2101650: mov    QWORD PTR [rbx+0x10],0x0
    0x2101658: test   rdi,rdi
    0x210165b: je     2101662
    0x210165d: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101662: mov    rdi,QWORD PTR [rbx+0x8]
    0x2101666: mov    QWORD PTR [rbx+0x8],0x0
    0x210166e: test   rdi,rdi
    0x2101671: je     2101678
    0x2101673: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101678: mov    rdi,QWORD PTR [rbx]
    0x210167b: mov    QWORD PTR [rbx],0x0
    0x2101682: test   rdi,rdi
    0x2101685: je     210168d
    0x2101687: pop    rbx
    0x2101688: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210168d: pop    rbx
    0x210168e: ret
    */
    throw "TODO: reconstruct 0x21015f0";
}
// XP2 pending 0x2101040
GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference>::Handler() {
    /* XP2 assembly
    0x2101040: mov    QWORD PTR [rdi+0x40],0x0
    0x2101048: mov    QWORD PTR [rdi+0x70],0x0
    0x2101050: mov    QWORD PTR [rdi+0xa0],0x0
    0x210105b: mov    QWORD PTR [rdi+0xd0],0x0
    0x2101066: mov    QWORD PTR [rdi+0x100],0x0
    0x2101071: mov    QWORD PTR [rdi+0x130],0x0
    0x210107c: xorps  xmm0,xmm0
    0x210107f: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2101083: movups XMMWORD PTR [rdi],xmm0
    0x2101086: ret
    */
    throw "TODO: reconstruct 0x2101040";
}
// XP2 pending 0x206e330
void GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference>::ExecuteLeaderQuery(GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference>::LIST & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap) {
    /* XP2 assembly
    0x206e330: push   rbp
    0x206e331: push   r15
    0x206e333: push   r14
    0x206e335: push   r13
    0x206e337: push   r12
    0x206e339: push   rbx
    0x206e33a: push   rax
    0x206e33b: mov    r14d,r8d
    0x206e33e: mov    r12,rdx
    0x206e341: mov    QWORD PTR [rsp],rsi
    0x206e345: mov    rbx,rdi
    0x206e348: mov    rdi,QWORD PTR [rbx]
    0x206e34b: test   rdi,rdi
    0x206e34e: je     206e5c7
    0x206e354: mov    r15d,ecx
    0x206e357: mov    rax,QWORD PTR [rdi]
    0x206e35a: call   QWORD PTR [rax+0x38]
    0x206e35d: mov    rdi,QWORD PTR [rbx]
    0x206e360: mov    rax,QWORD PTR [rdi]
    0x206e363: mov    esi,0x1
    0x206e368: mov    ecx,0xffffffff
    0x206e36d: mov    rdx,r12
    0x206e370: call   QWORD PTR [rax+0x90]
    0x206e376: mov    rbp,QWORD PTR [rsp]
    0x206e37a: mov    rdi,rbp
    0x206e37d: call   1f9c490 <Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x206e382: lea    rdi,[rbx+0x20]
    0x206e386: call   1fb1ba0 <std::__1::function<int ()>::operator()() const@plt>
    0x206e38b: lea    rdx,[rbx+0x140]
    0x206e392: mov    rdi,rbp
    0x206e395: mov    esi,eax
    0x206e397: call   1e42380 <Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned int, GameCore::AI::DiplomaticPreference const&)@plt>
    0x206e39c: mov    rdi,rbx
    0x206e39f: sub    rdi,0xffffffffffffff80
    0x206e3a3: mov    rsi,rbp
    0x206e3a6: call   1e4ebb0 <std::__1::function<void (Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1u, 0u> >&)>::operator()(Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x206e3ab: mov    rdi,QWORD PTR [rbx]
    0x206e3ae: mov    rax,QWORD PTR [rdi]
    0x206e3b1: call   QWORD PTR [rax+0x20]
    0x206e3b4: mov    rdi,QWORD PTR [rbx]
    0x206e3b7: test   al,al
    0x206e3b9: je     206e487
    0x206e3bf: lea    r12,[rbx+0x50]
    0x206e3c3: lea    r13,[rbx+0xe0]
    0x206e3ca: mov    ebp,r15d
    0x206e3cd: nop    DWORD PTR [rax]
    0x206e3d0: mov    rax,QWORD PTR [rdi]
    0x206e3d3: mov    esi,0x6
    0x206e3d8: call   QWORD PTR [rax+0xd0]
    0x206e3de: cmp    eax,0x5
    0x206e3e1: je     206e3fc
    0x206e3e3: mov    rdi,QWORD PTR [rbx]
    0x206e3e6: mov    rax,QWORD PTR [rdi]
    0x206e3e9: mov    esi,0x6
    0x206e3ee: call   QWORD PTR [rax+0xf8]
    0x206e3f4: add    eax,0xffffffff
    0x206e3f7: cmp    eax,r14d
    0x206e3fa: jg     206e471
    0x206e3fc: mov    rdi,QWORD PTR [rbx]
    0x206e3ff: mov    rax,QWORD PTR [rdi]
    0x206e402: mov    esi,0x7
    0x206e407: call   QWORD PTR [rax+0xd0]
    0x206e40d: cmp    eax,0x5
    0x206e410: je     206e428
    0x206e412: mov    rdi,QWORD PTR [rbx]
    0x206e415: mov    rax,QWORD PTR [rdi]
    0x206e418: mov    esi,0x7
    0x206e41d: call   QWORD PTR [rax+0xf8]
    0x206e423: cmp    eax,r14d
    0x206e426: jle    206e471
    0x206e428: mov    rdi,QWORD PTR [rbx]
    0x206e42b: mov    rax,QWORD PTR [rdi]
    0x206e42e: xor    esi,esi
    0x206e430: call   QWORD PTR [rax+0xf8]
    0x206e436: test   eax,eax
    0x206e438: jle    206e471
    0x206e43a: mov    rdi,QWORD PTR [rbx]
    0x206e43d: mov    rax,QWORD PTR [rdi]
    0x206e440: xor    esi,esi
    0x206e442: call   QWORD PTR [rax+0xf8]
    0x206e448: mov    rdi,r12
    0x206e44b: mov    esi,eax
    0x206e44d: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x206e452: mov    r15,QWORD PTR [rbx]
    0x206e455: movsxd rsi,eax
    0x206e458: mov    rdi,QWORD PTR [rsp]
    0x206e45c: call   1eb94b0 <Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x206e461: xor    ecx,ecx
    0x206e463: mov    rdi,r13
    0x206e466: mov    rsi,r15
    0x206e469: mov    rdx,rax
    0x206e46c: call   1e6c410 <std::__1::function<void (Database::IDatabaseQuery1*, GameCore::AI::DiplomaticPreference&, bool)>::operator()(Database::IDatabaseQuery1*, GameCore::AI::DiplomaticPreference&, bool) const@plt>
    0x206e471: mov    rdi,QWORD PTR [rbx]
    0x206e474: mov    rax,QWORD PTR [rdi]
    0x206e477: call   QWORD PTR [rax+0x20]
    0x206e47a: mov    rdi,QWORD PTR [rbx]
    0x206e47d: test   al,al
    0x206e47f: jne    206e3d0
    0x206e485: jmp    206e48a
    0x206e487: mov    ebp,r15d
    0x206e48a: mov    rax,QWORD PTR [rdi]
    0x206e48d: call   QWORD PTR [rax+0x38]
    0x206e490: call   1ec8e20 <GameCore::Definitions::GetCivilizationDefinitions()@plt>
    0x206e495: mov    rdi,rax
    0x206e498: mov    esi,ebp
    0x206e49a: call   1fa2d70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::Find(unsigned int) const@plt>
    0x206e49f: test   rax,rax
    0x206e4a2: je     206e5c7
    0x206e4a8: mov    rdi,rax
    0x206e4ab: call   1f72720 <GameCore::Definition::Civilization::GetCivilizationType() const@plt>
    0x206e4b0: mov    r15,rax
    0x206e4b3: mov    rdi,QWORD PTR [rbx+0x8]
    0x206e4b7: mov    rax,QWORD PTR [rdi]
    0x206e4ba: call   QWORD PTR [rax+0x38]
    0x206e4bd: mov    rdi,QWORD PTR [rbx+0x8]
    0x206e4c1: mov    rax,QWORD PTR [rdi]
    0x206e4c4: mov    esi,0x1
    0x206e4c9: mov    ecx,0xffffffff
    0x206e4ce: mov    rdx,r15
    0x206e4d1: call   QWORD PTR [rax+0x90]
    0x206e4d7: mov    rdi,QWORD PTR [rbx+0x8]
    0x206e4db: mov    rax,QWORD PTR [rdi]
    0x206e4de: call   QWORD PTR [rax+0x20]
    0x206e4e1: mov    rdi,QWORD PTR [rbx+0x8]
    0x206e4e5: test   al,al
    0x206e4e7: je     206e5c1
    0x206e4ed: lea    r15,[rbx+0x50]
    0x206e4f1: lea    r12,[rbx+0xe0]
    0x206e4f8: nop    DWORD PTR [rax+rax*1+0x0]
    0x206e500: mov    rax,QWORD PTR [rdi]
    0x206e503: mov    esi,0x6
    0x206e508: call   QWORD PTR [rax+0xd0]
    0x206e50e: cmp    eax,0x5
    0x206e511: je     206e531
    0x206e513: mov    rdi,QWORD PTR [rbx+0x8]
    0x206e517: mov    rax,QWORD PTR [rdi]
    0x206e51a: mov    esi,0x6
    0x206e51f: call   QWORD PTR [rax+0xf8]
    0x206e525: add    eax,0xffffffff
    0x206e528: cmp    eax,r14d
    0x206e52b: jg     206e5c7
    0x206e531: mov    rdi,QWORD PTR [rbx+0x8]
    0x206e535: mov    rax,QWORD PTR [rdi]
    0x206e538: mov    esi,0x7
    0x206e53d: call   QWORD PTR [rax+0xd0]
    0x206e543: cmp    eax,0x5
    0x206e546: je     206e55f
    0x206e548: mov    rdi,QWORD PTR [rbx+0x8]
    0x206e54c: mov    rax,QWORD PTR [rdi]
    0x206e54f: mov    esi,0x7
    0x206e554: call   QWORD PTR [rax+0xf8]
    0x206e55a: cmp    eax,r14d
    0x206e55d: jle    206e5c7
    0x206e55f: mov    rdi,QWORD PTR [rbx+0x8]
    0x206e563: mov    rax,QWORD PTR [rdi]
    0x206e566: xor    esi,esi
    0x206e568: call   QWORD PTR [rax+0xf8]
    0x206e56e: test   eax,eax
    0x206e570: jle    206e5ab
    0x206e572: mov    rdi,QWORD PTR [rbx+0x8]
    0x206e576: mov    rax,QWORD PTR [rdi]
    0x206e579: xor    esi,esi
    0x206e57b: call   QWORD PTR [rax+0xf8]
    0x206e581: mov    rdi,r15
    0x206e584: mov    esi,eax
    0x206e586: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x206e58b: mov    rbp,QWORD PTR [rbx+0x8]
    0x206e58f: movsxd rsi,eax
    0x206e592: mov    rdi,QWORD PTR [rsp]
    0x206e596: call   1eb94b0 <Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x206e59b: xor    ecx,ecx
    0x206e59d: mov    rdi,r12
    0x206e5a0: mov    rsi,rbp
    0x206e5a3: mov    rdx,rax
    0x206e5a6: call   1e6c410 <std::__1::function<void (Database::IDatabaseQuery1*, GameCore::AI::DiplomaticPreference&, bool)>::operator()(Database::IDatabaseQuery1*, GameCore::AI::DiplomaticPreference&, bool) const@plt>
    0x206e5ab: mov    rdi,QWORD PTR [rbx+0x8]
    0x206e5af: mov    rax,QWORD PTR [rdi]
    0x206e5b2: call   QWORD PTR [rax+0x20]
    0x206e5b5: mov    rdi,QWORD PTR [rbx+0x8]
    0x206e5b9: test   al,al
    0x206e5bb: jne    206e500
    0x206e5c1: mov    rax,QWORD PTR [rdi]
    0x206e5c4: call   QWORD PTR [rax+0x38]
    0x206e5c7: add    rsp,0x8
    0x206e5cb: pop    rbx
    0x206e5cc: pop    r12
    0x206e5ce: pop    r13
    0x206e5d0: pop    r14
    0x206e5d2: pop    r15
    0x206e5d4: pop    rbp
    0x206e5d5: ret
    */
    throw "TODO: reconstruct 0x206e330";
}
// XP2 pending 0x206ee80
void GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference>::ExecuteAgendaQuery(GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference>::LIST & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap) {
    /* XP2 assembly
    0x206ee80: push   rbp
    0x206ee81: push   r15
    0x206ee83: push   r14
    0x206ee85: push   r13
    0x206ee87: push   r12
    0x206ee89: push   rbx
    0x206ee8a: push   rax
    0x206ee8b: mov    r13d,ecx
    0x206ee8e: mov    ebp,edx
    0x206ee90: mov    r14,rsi
    0x206ee93: mov    rbx,rdi
    0x206ee96: cmp    ebp,0xffffffff
    0x206ee99: je     206efd6
    0x206ee9f: mov    rax,QWORD PTR [rbx+0x10]
    0x206eea3: test   rax,rax
    0x206eea6: je     206efd6
    0x206eeac: call   1ef1980 <GameCore::Definitions::GetAgendaDefinitions()@plt>
    0x206eeb1: mov    rdi,rax
    0x206eeb4: mov    esi,ebp
    0x206eeb6: call   1eeb8a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::At(unsigned int) const@plt>
    0x206eebb: mov    rdi,rax
    0x206eebe: call   1f2f490 <GameCore::Definition::Agenda::GetAgendaType() const@plt>
    0x206eec3: mov    rbp,rax
    0x206eec6: mov    rdi,QWORD PTR [rbx+0x10]
    0x206eeca: mov    rax,QWORD PTR [rdi]
    0x206eecd: call   QWORD PTR [rax+0x38]
    0x206eed0: mov    rdi,QWORD PTR [rbx+0x10]
    0x206eed4: mov    rax,QWORD PTR [rdi]
    0x206eed7: mov    esi,0x1
    0x206eedc: mov    ecx,0xffffffff
    0x206eee1: mov    rdx,rbp
    0x206eee4: call   QWORD PTR [rax+0x90]
    0x206eeea: mov    rdi,QWORD PTR [rbx+0x10]
    0x206eeee: mov    rax,QWORD PTR [rdi]
    0x206eef1: call   QWORD PTR [rax+0x20]
    0x206eef4: mov    rdi,QWORD PTR [rbx+0x10]
    0x206eef8: test   al,al
    0x206eefa: je     206efd0
    0x206ef00: lea    r15,[rbx+0x50]
    0x206ef04: lea    r12,[rbx+0xe0]
    0x206ef0b: nop    DWORD PTR [rax+rax*1+0x0]
    0x206ef10: mov    rax,QWORD PTR [rdi]
    0x206ef13: mov    esi,0x6
    0x206ef18: call   QWORD PTR [rax+0xd0]
    0x206ef1e: cmp    eax,0x5
    0x206ef21: je     206ef41
    0x206ef23: mov    rdi,QWORD PTR [rbx+0x10]
    0x206ef27: mov    rax,QWORD PTR [rdi]
    0x206ef2a: mov    esi,0x6
    0x206ef2f: call   QWORD PTR [rax+0xf8]
    0x206ef35: add    eax,0xffffffff
    0x206ef38: cmp    eax,r13d
    0x206ef3b: jg     206efd6
    0x206ef41: mov    rdi,QWORD PTR [rbx+0x10]
    0x206ef45: mov    rax,QWORD PTR [rdi]
    0x206ef48: mov    esi,0x7
    0x206ef4d: call   QWORD PTR [rax+0xd0]
    0x206ef53: cmp    eax,0x5
    0x206ef56: je     206ef6f
    0x206ef58: mov    rdi,QWORD PTR [rbx+0x10]
    0x206ef5c: mov    rax,QWORD PTR [rdi]
    0x206ef5f: mov    esi,0x7
    0x206ef64: call   QWORD PTR [rax+0xf8]
    0x206ef6a: cmp    eax,r13d
    0x206ef6d: jle    206efd6
    0x206ef6f: mov    rdi,QWORD PTR [rbx+0x10]
    0x206ef73: mov    rax,QWORD PTR [rdi]
    0x206ef76: xor    esi,esi
    0x206ef78: call   QWORD PTR [rax+0xf8]
    0x206ef7e: test   eax,eax
    0x206ef80: jle    206efba
    0x206ef82: mov    rdi,QWORD PTR [rbx+0x10]
    0x206ef86: mov    rax,QWORD PTR [rdi]
    0x206ef89: xor    esi,esi
    0x206ef8b: call   QWORD PTR [rax+0xf8]
    0x206ef91: mov    rdi,r15
    0x206ef94: mov    esi,eax
    0x206ef96: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x206ef9b: mov    rbp,QWORD PTR [rbx+0x10]
    0x206ef9f: movsxd rsi,eax
    0x206efa2: mov    rdi,r14
    0x206efa5: call   1eb94b0 <Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x206efaa: xor    ecx,ecx
    0x206efac: mov    rdi,r12
    0x206efaf: mov    rsi,rbp
    0x206efb2: mov    rdx,rax
    0x206efb5: call   1e6c410 <std::__1::function<void (Database::IDatabaseQuery1*, GameCore::AI::DiplomaticPreference&, bool)>::operator()(Database::IDatabaseQuery1*, GameCore::AI::DiplomaticPreference&, bool) const@plt>
    0x206efba: mov    rdi,QWORD PTR [rbx+0x10]
    0x206efbe: mov    rax,QWORD PTR [rdi]
    0x206efc1: call   QWORD PTR [rax+0x20]
    0x206efc4: mov    rdi,QWORD PTR [rbx+0x10]
    0x206efc8: test   al,al
    0x206efca: jne    206ef10
    0x206efd0: mov    rax,QWORD PTR [rdi]
    0x206efd3: call   QWORD PTR [rax+0x38]
    0x206efd6: add    rsp,0x8
    0x206efda: pop    rbx
    0x206efdb: pop    r12
    0x206efdd: pop    r13
    0x206efdf: pop    r14
    0x206efe1: pop    r15
    0x206efe3: pop    rbp
    0x206efe4: ret
    */
    throw "TODO: reconstruct 0x206ee80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>
// XP2 pending 0x2101740
GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>::~Handler() {
    /* XP2 assembly
    0x2101740: push   rbx
    0x2101741: mov    rbx,rdi
    0x2101744: lea    rdi,[rbx+0x140]
    0x210174b: call   1fa1330 <GameCore::AI::TriggeredTreeInfo::~TriggeredTreeInfo()@plt>
    0x2101750: lea    rdi,[rbx+0x110]
    0x2101757: call   1e87490 <std::__1::function<Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x210175c: lea    rdi,[rbx+0xe0]
    0x2101763: call   1f24b80 <std::__1::function<void (Database::IDatabaseQuery1*, GameCore::AI::TriggeredTreeInfo&, bool)>::~function()@plt>
    0x2101768: lea    rdi,[rbx+0xb0]
    0x210176f: call   1e12980 <std::__1::function<GameCore::AI::TriggeredTreeInfo (Database::IDatabaseQuery1*)>::~function()@plt>
    0x2101774: mov    rdi,rbx
    0x2101777: sub    rdi,0xffffffffffffff80
    0x210177b: call   1f83d80 <std::__1::function<void (Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >&)>::~function()@plt>
    0x2101780: lea    rdi,[rbx+0x50]
    0x2101784: call   1f23a70 <std::__1::function<int (int)>::~function()@plt>
    0x2101789: lea    rdi,[rbx+0x20]
    0x210178d: call   1ea3450 <std::__1::function<int ()>::~function()@plt>
    0x2101792: mov    rdi,QWORD PTR [rbx+0x18]
    0x2101796: mov    QWORD PTR [rbx+0x18],0x0
    0x210179e: test   rdi,rdi
    0x21017a1: je     21017a8
    0x21017a3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21017a8: mov    rdi,QWORD PTR [rbx+0x10]
    0x21017ac: mov    QWORD PTR [rbx+0x10],0x0
    0x21017b4: test   rdi,rdi
    0x21017b7: je     21017be
    0x21017b9: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21017be: mov    rdi,QWORD PTR [rbx+0x8]
    0x21017c2: mov    QWORD PTR [rbx+0x8],0x0
    0x21017ca: test   rdi,rdi
    0x21017cd: je     21017d4
    0x21017cf: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21017d4: mov    rdi,QWORD PTR [rbx]
    0x21017d7: mov    QWORD PTR [rbx],0x0
    0x21017de: test   rdi,rdi
    0x21017e1: je     21017e9
    0x21017e3: pop    rbx
    0x21017e4: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21017e9: pop    rbx
    0x21017ea: ret
    */
    throw "TODO: reconstruct 0x2101740";
}
// XP2 pending 0x2100de0
GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>::Handler() {
    /* XP2 assembly
    0x2100de0: push   rbp
    0x2100de1: push   r15
    0x2100de3: push   r14
    0x2100de5: push   r13
    0x2100de7: push   r12
    0x2100de9: push   rbx
    0x2100dea: push   rax
    0x2100deb: mov    rbx,rdi
    0x2100dee: mov    QWORD PTR [rbx+0x40],0x0
    0x2100df6: mov    QWORD PTR [rbx+0x70],0x0
    0x2100dfe: mov    QWORD PTR [rbx+0xa0],0x0
    0x2100e09: mov    QWORD PTR [rbx+0xd0],0x0
    0x2100e14: mov    QWORD PTR [rbx+0x100],0x0
    0x2100e1f: mov    QWORD PTR [rbx+0x130],0x0
    0x2100e2a: lea    rdi,[rbx+0x140]
    0x2100e31: xorps  xmm0,xmm0
    0x2100e34: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2100e38: movups XMMWORD PTR [rbx],xmm0
    0x2100e3b: call   1f2f500 <GameCore::AI::TriggeredTreeInfo::TriggeredTreeInfo()@plt>
    0x2100e40: add    rsp,0x8
    0x2100e44: pop    rbx
    0x2100e45: pop    r12
    0x2100e47: pop    r13
    0x2100e49: pop    r14
    0x2100e4b: pop    r15
    0x2100e4d: pop    rbp
    0x2100e4e: ret
    0x2100e4f: mov    QWORD PTR [rsp],rax
    0x2100e53: lea    rdi,[rbx+0x110]
    0x2100e5a: lea    r15,[rbx+0xe0]
    0x2100e61: lea    r12,[rbx+0xb0]
    0x2100e68: mov    r13,rbx
    0x2100e6b: sub    r13,0xffffffffffffff80
    0x2100e6f: lea    rbp,[rbx+0x50]
    0x2100e73: lea    r14,[rbx+0x20]
    0x2100e77: call   1e87490 <std::__1::function<Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x2100e7c: mov    rdi,r15
    0x2100e7f: call   1f24b80 <std::__1::function<void (Database::IDatabaseQuery1*, GameCore::AI::TriggeredTreeInfo&, bool)>::~function()@plt>
    0x2100e84: mov    rdi,r12
    0x2100e87: call   1e12980 <std::__1::function<GameCore::AI::TriggeredTreeInfo (Database::IDatabaseQuery1*)>::~function()@plt>
    0x2100e8c: mov    rdi,r13
    0x2100e8f: call   1f83d80 <std::__1::function<void (Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >&)>::~function()@plt>
    0x2100e94: mov    rdi,rbp
    0x2100e97: call   1f23a70 <std::__1::function<int (int)>::~function()@plt>
    0x2100e9c: mov    rdi,r14
    0x2100e9f: call   1ea3450 <std::__1::function<int ()>::~function()@plt>
    0x2100ea4: mov    rdi,QWORD PTR [rbx+0x18]
    0x2100ea8: mov    QWORD PTR [rbx+0x18],0x0
    0x2100eb0: test   rdi,rdi
    0x2100eb3: je     2100eba
    0x2100eb5: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2100eba: mov    rdi,QWORD PTR [rbx+0x10]
    0x2100ebe: mov    QWORD PTR [rbx+0x10],0x0
    0x2100ec6: test   rdi,rdi
    0x2100ec9: je     2100ed0
    0x2100ecb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2100ed0: mov    rdi,QWORD PTR [rbx+0x8]
    0x2100ed4: mov    QWORD PTR [rbx+0x8],0x0
    0x2100edc: test   rdi,rdi
    0x2100edf: je     2100ee6
    0x2100ee1: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2100ee6: mov    rdi,QWORD PTR [rbx]
    0x2100ee9: mov    QWORD PTR [rbx],0x0
    0x2100ef0: test   rdi,rdi
    0x2100ef3: je     2100efa
    0x2100ef5: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2100efa: mov    rdi,QWORD PTR [rsp]
    0x2100efe: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2100de0";
}
// XP2 pending 0x2103db0
void GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>::Uninitialize() {
    /* XP2 assembly
    0x2103db0: push   rbx
    0x2103db1: mov    rbx,rdi
    0x2103db4: mov    rdi,QWORD PTR [rbx]
    0x2103db7: mov    QWORD PTR [rbx],0x0
    0x2103dbe: test   rdi,rdi
    0x2103dc1: je     2103dc8
    0x2103dc3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103dc8: mov    rdi,QWORD PTR [rbx+0x8]
    0x2103dcc: mov    QWORD PTR [rbx+0x8],0x0
    0x2103dd4: test   rdi,rdi
    0x2103dd7: je     2103dde
    0x2103dd9: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103dde: mov    rdi,QWORD PTR [rbx+0x10]
    0x2103de2: mov    QWORD PTR [rbx+0x10],0x0
    0x2103dea: test   rdi,rdi
    0x2103ded: je     2103df5
    0x2103def: pop    rbx
    0x2103df0: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103df5: pop    rbx
    0x2103df6: ret
    */
    throw "TODO: reconstruct 0x2103db0";
}
// XP2 pending 0x26e5c30
void GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>::ExecuteLeaderQuery(GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>::LIST & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap) {
    /* XP2 assembly
    0x26e5c30: push   rbp
    0x26e5c31: push   r15
    0x26e5c33: push   r14
    0x26e5c35: push   r13
    0x26e5c37: push   r12
    0x26e5c39: push   rbx
    0x26e5c3a: push   rax
    0x26e5c3b: mov    r14d,r8d
    0x26e5c3e: mov    r12,rdx
    0x26e5c41: mov    QWORD PTR [rsp],rsi
    0x26e5c45: mov    rbx,rdi
    0x26e5c48: mov    rdi,QWORD PTR [rbx]
    0x26e5c4b: test   rdi,rdi
    0x26e5c4e: je     26e5ec7
    0x26e5c54: mov    r15d,ecx
    0x26e5c57: mov    rax,QWORD PTR [rdi]
    0x26e5c5a: call   QWORD PTR [rax+0x38]
    0x26e5c5d: mov    rdi,QWORD PTR [rbx]
    0x26e5c60: mov    rax,QWORD PTR [rdi]
    0x26e5c63: mov    esi,0x1
    0x26e5c68: mov    ecx,0xffffffff
    0x26e5c6d: mov    rdx,r12
    0x26e5c70: call   QWORD PTR [rax+0x90]
    0x26e5c76: mov    rbp,QWORD PTR [rsp]
    0x26e5c7a: mov    rdi,rbp
    0x26e5c7d: call   1fa8eb0 <Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26e5c82: lea    rdi,[rbx+0x20]
    0x26e5c86: call   1fb1ba0 <std::__1::function<int ()>::operator()() const@plt>
    0x26e5c8b: lea    rdx,[rbx+0x140]
    0x26e5c92: mov    rdi,rbp
    0x26e5c95: mov    esi,eax
    0x26e5c97: call   1f19fa0 <Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned int, GameCore::AI::TriggeredTreeInfo const&)@plt>
    0x26e5c9c: mov    rdi,rbx
    0x26e5c9f: sub    rdi,0xffffffffffffff80
    0x26e5ca3: mov    rsi,rbp
    0x26e5ca6: call   1e69fd0 <std::__1::function<void (Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >&)>::operator()(Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26e5cab: mov    rdi,QWORD PTR [rbx]
    0x26e5cae: mov    rax,QWORD PTR [rdi]
    0x26e5cb1: call   QWORD PTR [rax+0x20]
    0x26e5cb4: mov    rdi,QWORD PTR [rbx]
    0x26e5cb7: test   al,al
    0x26e5cb9: je     26e5d87
    0x26e5cbf: lea    r12,[rbx+0x50]
    0x26e5cc3: lea    r13,[rbx+0xe0]
    0x26e5cca: mov    ebp,r15d
    0x26e5ccd: nop    DWORD PTR [rax]
    0x26e5cd0: mov    rax,QWORD PTR [rdi]
    0x26e5cd3: mov    esi,0x6
    0x26e5cd8: call   QWORD PTR [rax+0xd0]
    0x26e5cde: cmp    eax,0x5
    0x26e5ce1: je     26e5cfc
    0x26e5ce3: mov    rdi,QWORD PTR [rbx]
    0x26e5ce6: mov    rax,QWORD PTR [rdi]
    0x26e5ce9: mov    esi,0x6
    0x26e5cee: call   QWORD PTR [rax+0xf8]
    0x26e5cf4: add    eax,0xffffffff
    0x26e5cf7: cmp    eax,r14d
    0x26e5cfa: jg     26e5d71
    0x26e5cfc: mov    rdi,QWORD PTR [rbx]
    0x26e5cff: mov    rax,QWORD PTR [rdi]
    0x26e5d02: mov    esi,0x7
    0x26e5d07: call   QWORD PTR [rax+0xd0]
    0x26e5d0d: cmp    eax,0x5
    0x26e5d10: je     26e5d28
    0x26e5d12: mov    rdi,QWORD PTR [rbx]
    0x26e5d15: mov    rax,QWORD PTR [rdi]
    0x26e5d18: mov    esi,0x7
    0x26e5d1d: call   QWORD PTR [rax+0xf8]
    0x26e5d23: cmp    eax,r14d
    0x26e5d26: jle    26e5d71
    0x26e5d28: mov    rdi,QWORD PTR [rbx]
    0x26e5d2b: mov    rax,QWORD PTR [rdi]
    0x26e5d2e: xor    esi,esi
    0x26e5d30: call   QWORD PTR [rax+0xf8]
    0x26e5d36: test   eax,eax
    0x26e5d38: jle    26e5d71
    0x26e5d3a: mov    rdi,QWORD PTR [rbx]
    0x26e5d3d: mov    rax,QWORD PTR [rdi]
    0x26e5d40: xor    esi,esi
    0x26e5d42: call   QWORD PTR [rax+0xf8]
    0x26e5d48: mov    rdi,r12
    0x26e5d4b: mov    esi,eax
    0x26e5d4d: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x26e5d52: mov    r15,QWORD PTR [rbx]
    0x26e5d55: movsxd rsi,eax
    0x26e5d58: mov    rdi,QWORD PTR [rsp]
    0x26e5d5c: call   1f60240 <Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e5d61: xor    ecx,ecx
    0x26e5d63: mov    rdi,r13
    0x26e5d66: mov    rsi,r15
    0x26e5d69: mov    rdx,rax
    0x26e5d6c: call   1e284f0 <std::__1::function<void (Database::IDatabaseQuery1*, GameCore::AI::TriggeredTreeInfo&, bool)>::operator()(Database::IDatabaseQuery1*, GameCore::AI::TriggeredTreeInfo&, bool) const@plt>
    0x26e5d71: mov    rdi,QWORD PTR [rbx]
    0x26e5d74: mov    rax,QWORD PTR [rdi]
    0x26e5d77: call   QWORD PTR [rax+0x20]
    0x26e5d7a: mov    rdi,QWORD PTR [rbx]
    0x26e5d7d: test   al,al
    0x26e5d7f: jne    26e5cd0
    0x26e5d85: jmp    26e5d8a
    0x26e5d87: mov    ebp,r15d
    0x26e5d8a: mov    rax,QWORD PTR [rdi]
    0x26e5d8d: call   QWORD PTR [rax+0x38]
    0x26e5d90: call   1ec8e20 <GameCore::Definitions::GetCivilizationDefinitions()@plt>
    0x26e5d95: mov    rdi,rax
    0x26e5d98: mov    esi,ebp
    0x26e5d9a: call   1fa2d70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::Find(unsigned int) const@plt>
    0x26e5d9f: test   rax,rax
    0x26e5da2: je     26e5ec7
    0x26e5da8: mov    rdi,rax
    0x26e5dab: call   1f72720 <GameCore::Definition::Civilization::GetCivilizationType() const@plt>
    0x26e5db0: mov    r15,rax
    0x26e5db3: mov    rdi,QWORD PTR [rbx+0x8]
    0x26e5db7: mov    rax,QWORD PTR [rdi]
    0x26e5dba: call   QWORD PTR [rax+0x38]
    0x26e5dbd: mov    rdi,QWORD PTR [rbx+0x8]
    0x26e5dc1: mov    rax,QWORD PTR [rdi]
    0x26e5dc4: mov    esi,0x1
    0x26e5dc9: mov    ecx,0xffffffff
    0x26e5dce: mov    rdx,r15
    0x26e5dd1: call   QWORD PTR [rax+0x90]
    0x26e5dd7: mov    rdi,QWORD PTR [rbx+0x8]
    0x26e5ddb: mov    rax,QWORD PTR [rdi]
    0x26e5dde: call   QWORD PTR [rax+0x20]
    0x26e5de1: mov    rdi,QWORD PTR [rbx+0x8]
    0x26e5de5: test   al,al
    0x26e5de7: je     26e5ec1
    0x26e5ded: lea    r15,[rbx+0x50]
    0x26e5df1: lea    r12,[rbx+0xe0]
    0x26e5df8: nop    DWORD PTR [rax+rax*1+0x0]
    0x26e5e00: mov    rax,QWORD PTR [rdi]
    0x26e5e03: mov    esi,0x6
    0x26e5e08: call   QWORD PTR [rax+0xd0]
    0x26e5e0e: cmp    eax,0x5
    0x26e5e11: je     26e5e31
    0x26e5e13: mov    rdi,QWORD PTR [rbx+0x8]
    0x26e5e17: mov    rax,QWORD PTR [rdi]
    0x26e5e1a: mov    esi,0x6
    0x26e5e1f: call   QWORD PTR [rax+0xf8]
    0x26e5e25: add    eax,0xffffffff
    0x26e5e28: cmp    eax,r14d
    0x26e5e2b: jg     26e5ec7
    0x26e5e31: mov    rdi,QWORD PTR [rbx+0x8]
    0x26e5e35: mov    rax,QWORD PTR [rdi]
    0x26e5e38: mov    esi,0x7
    0x26e5e3d: call   QWORD PTR [rax+0xd0]
    0x26e5e43: cmp    eax,0x5
    0x26e5e46: je     26e5e5f
    0x26e5e48: mov    rdi,QWORD PTR [rbx+0x8]
    0x26e5e4c: mov    rax,QWORD PTR [rdi]
    0x26e5e4f: mov    esi,0x7
    0x26e5e54: call   QWORD PTR [rax+0xf8]
    0x26e5e5a: cmp    eax,r14d
    0x26e5e5d: jle    26e5ec7
    0x26e5e5f: mov    rdi,QWORD PTR [rbx+0x8]
    0x26e5e63: mov    rax,QWORD PTR [rdi]
    0x26e5e66: xor    esi,esi
    0x26e5e68: call   QWORD PTR [rax+0xf8]
    0x26e5e6e: test   eax,eax
    0x26e5e70: jle    26e5eab
    0x26e5e72: mov    rdi,QWORD PTR [rbx+0x8]
    0x26e5e76: mov    rax,QWORD PTR [rdi]
    0x26e5e79: xor    esi,esi
    0x26e5e7b: call   QWORD PTR [rax+0xf8]
    0x26e5e81: mov    rdi,r15
    0x26e5e84: mov    esi,eax
    0x26e5e86: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x26e5e8b: mov    rbp,QWORD PTR [rbx+0x8]
    0x26e5e8f: movsxd rsi,eax
    0x26e5e92: mov    rdi,QWORD PTR [rsp]
    0x26e5e96: call   1f60240 <Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e5e9b: xor    ecx,ecx
    0x26e5e9d: mov    rdi,r12
    0x26e5ea0: mov    rsi,rbp
    0x26e5ea3: mov    rdx,rax
    0x26e5ea6: call   1e284f0 <std::__1::function<void (Database::IDatabaseQuery1*, GameCore::AI::TriggeredTreeInfo&, bool)>::operator()(Database::IDatabaseQuery1*, GameCore::AI::TriggeredTreeInfo&, bool) const@plt>
    0x26e5eab: mov    rdi,QWORD PTR [rbx+0x8]
    0x26e5eaf: mov    rax,QWORD PTR [rdi]
    0x26e5eb2: call   QWORD PTR [rax+0x20]
    0x26e5eb5: mov    rdi,QWORD PTR [rbx+0x8]
    0x26e5eb9: test   al,al
    0x26e5ebb: jne    26e5e00
    0x26e5ec1: mov    rax,QWORD PTR [rdi]
    0x26e5ec4: call   QWORD PTR [rax+0x38]
    0x26e5ec7: add    rsp,0x8
    0x26e5ecb: pop    rbx
    0x26e5ecc: pop    r12
    0x26e5ece: pop    r13
    0x26e5ed0: pop    r14
    0x26e5ed2: pop    r15
    0x26e5ed4: pop    rbp
    0x26e5ed5: ret
    */
    throw "TODO: reconstruct 0x26e5c30";
}
// XP2 pending 0x26e5fe0
void GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>::ExecuteAgendaQuery(GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>::LIST & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap) {
    /* XP2 assembly
    0x26e5fe0: push   rbp
    0x26e5fe1: push   r15
    0x26e5fe3: push   r14
    0x26e5fe5: push   r13
    0x26e5fe7: push   r12
    0x26e5fe9: push   rbx
    0x26e5fea: push   rax
    0x26e5feb: mov    r13d,ecx
    0x26e5fee: mov    ebp,edx
    0x26e5ff0: mov    r14,rsi
    0x26e5ff3: mov    rbx,rdi
    0x26e5ff6: cmp    ebp,0xffffffff
    0x26e5ff9: je     26e6136
    0x26e5fff: mov    rax,QWORD PTR [rbx+0x10]
    0x26e6003: test   rax,rax
    0x26e6006: je     26e6136
    0x26e600c: call   1ef1980 <GameCore::Definitions::GetAgendaDefinitions()@plt>
    0x26e6011: mov    rdi,rax
    0x26e6014: mov    esi,ebp
    0x26e6016: call   1eeb8a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::At(unsigned int) const@plt>
    0x26e601b: mov    rdi,rax
    0x26e601e: call   1f2f490 <GameCore::Definition::Agenda::GetAgendaType() const@plt>
    0x26e6023: mov    rbp,rax
    0x26e6026: mov    rdi,QWORD PTR [rbx+0x10]
    0x26e602a: mov    rax,QWORD PTR [rdi]
    0x26e602d: call   QWORD PTR [rax+0x38]
    0x26e6030: mov    rdi,QWORD PTR [rbx+0x10]
    0x26e6034: mov    rax,QWORD PTR [rdi]
    0x26e6037: mov    esi,0x1
    0x26e603c: mov    ecx,0xffffffff
    0x26e6041: mov    rdx,rbp
    0x26e6044: call   QWORD PTR [rax+0x90]
    0x26e604a: mov    rdi,QWORD PTR [rbx+0x10]
    0x26e604e: mov    rax,QWORD PTR [rdi]
    0x26e6051: call   QWORD PTR [rax+0x20]
    0x26e6054: mov    rdi,QWORD PTR [rbx+0x10]
    0x26e6058: test   al,al
    0x26e605a: je     26e6130
    0x26e6060: lea    r15,[rbx+0x50]
    0x26e6064: lea    r12,[rbx+0xe0]
    0x26e606b: nop    DWORD PTR [rax+rax*1+0x0]
    0x26e6070: mov    rax,QWORD PTR [rdi]
    0x26e6073: mov    esi,0x6
    0x26e6078: call   QWORD PTR [rax+0xd0]
    0x26e607e: cmp    eax,0x5
    0x26e6081: je     26e60a1
    0x26e6083: mov    rdi,QWORD PTR [rbx+0x10]
    0x26e6087: mov    rax,QWORD PTR [rdi]
    0x26e608a: mov    esi,0x6
    0x26e608f: call   QWORD PTR [rax+0xf8]
    0x26e6095: add    eax,0xffffffff
    0x26e6098: cmp    eax,r13d
    0x26e609b: jg     26e6136
    0x26e60a1: mov    rdi,QWORD PTR [rbx+0x10]
    0x26e60a5: mov    rax,QWORD PTR [rdi]
    0x26e60a8: mov    esi,0x7
    0x26e60ad: call   QWORD PTR [rax+0xd0]
    0x26e60b3: cmp    eax,0x5
    0x26e60b6: je     26e60cf
    0x26e60b8: mov    rdi,QWORD PTR [rbx+0x10]
    0x26e60bc: mov    rax,QWORD PTR [rdi]
    0x26e60bf: mov    esi,0x7
    0x26e60c4: call   QWORD PTR [rax+0xf8]
    0x26e60ca: cmp    eax,r13d
    0x26e60cd: jle    26e6136
    0x26e60cf: mov    rdi,QWORD PTR [rbx+0x10]
    0x26e60d3: mov    rax,QWORD PTR [rdi]
    0x26e60d6: xor    esi,esi
    0x26e60d8: call   QWORD PTR [rax+0xf8]
    0x26e60de: test   eax,eax
    0x26e60e0: jle    26e611a
    0x26e60e2: mov    rdi,QWORD PTR [rbx+0x10]
    0x26e60e6: mov    rax,QWORD PTR [rdi]
    0x26e60e9: xor    esi,esi
    0x26e60eb: call   QWORD PTR [rax+0xf8]
    0x26e60f1: mov    rdi,r15
    0x26e60f4: mov    esi,eax
    0x26e60f6: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x26e60fb: mov    rbp,QWORD PTR [rbx+0x10]
    0x26e60ff: movsxd rsi,eax
    0x26e6102: mov    rdi,r14
    0x26e6105: call   1f60240 <Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e610a: xor    ecx,ecx
    0x26e610c: mov    rdi,r12
    0x26e610f: mov    rsi,rbp
    0x26e6112: mov    rdx,rax
    0x26e6115: call   1e284f0 <std::__1::function<void (Database::IDatabaseQuery1*, GameCore::AI::TriggeredTreeInfo&, bool)>::operator()(Database::IDatabaseQuery1*, GameCore::AI::TriggeredTreeInfo&, bool) const@plt>
    0x26e611a: mov    rdi,QWORD PTR [rbx+0x10]
    0x26e611e: mov    rax,QWORD PTR [rdi]
    0x26e6121: call   QWORD PTR [rax+0x20]
    0x26e6124: mov    rdi,QWORD PTR [rbx+0x10]
    0x26e6128: test   al,al
    0x26e612a: jne    26e6070
    0x26e6130: mov    rax,QWORD PTR [rdi]
    0x26e6133: call   QWORD PTR [rax+0x38]
    0x26e6136: add    rsp,0x8
    0x26e613a: pop    rbx
    0x26e613b: pop    r12
    0x26e613d: pop    r13
    0x26e613f: pop    r14
    0x26e6141: pop    r15
    0x26e6143: pop    rbp
    0x26e6144: ret
    */
    throw "TODO: reconstruct 0x26e5fe0";
}
// XP2 pending 0x21ddae0
void GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>::AddListDirectly(const char * listName, GameCore::Player::Instance & player, GameCore::HandicapTypes handicap, bool removeValue) {
    /* XP2 assembly
    0x21ddae0: push   rbp
    0x21ddae1: push   r15
    0x21ddae3: push   r14
    0x21ddae5: push   r13
    0x21ddae7: push   r12
    0x21ddae9: push   rbx
    0x21ddaea: push   rax
    0x21ddaeb: mov    r13d,r8d
    0x21ddaee: mov    r15d,ecx
    0x21ddaf1: mov    rbp,rsi
    0x21ddaf4: mov    rbx,rdi
    0x21ddaf7: cmp    QWORD PTR [rbx+0x130],0x0
    0x21ddaff: je     21ddc54
    0x21ddb05: test   rbp,rbp
    0x21ddb08: je     21ddc54
    0x21ddb0e: mov    rax,QWORD PTR [rbx+0x18]
    0x21ddb12: test   rax,rax
    0x21ddb15: je     21ddc54
    0x21ddb1b: lea    rdi,[rbx+0x110]
    0x21ddb22: mov    rsi,rdx
    0x21ddb25: call   1dffd80 <std::__1::function<Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::operator()(GameCore::Player::Instance&) const@plt>
    0x21ddb2a: mov    r14,rax
    0x21ddb2d: mov    rdi,r14
    0x21ddb30: call   1ebcfe0 <Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21ddb35: test   eax,eax
    0x21ddb37: je     21ddc54
    0x21ddb3d: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddb41: mov    rax,QWORD PTR [rdi]
    0x21ddb44: call   QWORD PTR [rax+0x38]
    0x21ddb47: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddb4b: mov    rax,QWORD PTR [rdi]
    0x21ddb4e: mov    esi,0x1
    0x21ddb53: mov    ecx,0xffffffff
    0x21ddb58: mov    rdx,rbp
    0x21ddb5b: call   QWORD PTR [rax+0x90]
    0x21ddb61: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddb65: mov    rax,QWORD PTR [rdi]
    0x21ddb68: call   QWORD PTR [rax+0x20]
    0x21ddb6b: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddb6f: test   al,al
    0x21ddb71: je     21ddc4e
    0x21ddb77: lea    rax,[rbx+0x50]
    0x21ddb7b: mov    QWORD PTR [rsp],rax
    0x21ddb7f: lea    r12,[rbx+0xe0]
    0x21ddb86: movzx  r13d,r13b
    0x21ddb8a: nop    WORD PTR [rax+rax*1+0x0]
    0x21ddb90: mov    rax,QWORD PTR [rdi]
    0x21ddb93: mov    esi,0x6
    0x21ddb98: call   QWORD PTR [rax+0xd0]
    0x21ddb9e: cmp    eax,0x5
    0x21ddba1: je     21ddbbd
    0x21ddba3: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddba7: mov    rax,QWORD PTR [rdi]
    0x21ddbaa: mov    esi,0x6
    0x21ddbaf: call   QWORD PTR [rax+0xf8]
    0x21ddbb5: add    eax,0xffffffff
    0x21ddbb8: cmp    eax,r15d
    0x21ddbbb: jg     21ddc38
    0x21ddbbd: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddbc1: mov    rax,QWORD PTR [rdi]
    0x21ddbc4: mov    esi,0x7
    0x21ddbc9: call   QWORD PTR [rax+0xd0]
    0x21ddbcf: cmp    eax,0x5
    0x21ddbd2: je     21ddbeb
    0x21ddbd4: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddbd8: mov    rax,QWORD PTR [rdi]
    0x21ddbdb: mov    esi,0x7
    0x21ddbe0: call   QWORD PTR [rax+0xf8]
    0x21ddbe6: cmp    eax,r15d
    0x21ddbe9: jle    21ddc38
    0x21ddbeb: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddbef: mov    rax,QWORD PTR [rdi]
    0x21ddbf2: xor    esi,esi
    0x21ddbf4: call   QWORD PTR [rax+0xf8]
    0x21ddbfa: test   eax,eax
    0x21ddbfc: jle    21ddc38
    0x21ddbfe: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddc02: mov    rax,QWORD PTR [rdi]
    0x21ddc05: xor    esi,esi
    0x21ddc07: call   QWORD PTR [rax+0xf8]
    0x21ddc0d: mov    rdi,QWORD PTR [rsp]
    0x21ddc11: mov    esi,eax
    0x21ddc13: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x21ddc18: mov    rbp,QWORD PTR [rbx+0x18]
    0x21ddc1c: movsxd rsi,eax
    0x21ddc1f: mov    rdi,r14
    0x21ddc22: call   1f60240 <Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21ddc27: mov    rdi,r12
    0x21ddc2a: mov    rsi,rbp
    0x21ddc2d: mov    rdx,rax
    0x21ddc30: mov    ecx,r13d
    0x21ddc33: call   1e284f0 <std::__1::function<void (Database::IDatabaseQuery1*, GameCore::AI::TriggeredTreeInfo&, bool)>::operator()(Database::IDatabaseQuery1*, GameCore::AI::TriggeredTreeInfo&, bool) const@plt>
    0x21ddc38: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddc3c: mov    rax,QWORD PTR [rdi]
    0x21ddc3f: call   QWORD PTR [rax+0x20]
    0x21ddc42: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddc46: test   al,al
    0x21ddc48: jne    21ddb90
    0x21ddc4e: mov    rax,QWORD PTR [rdi]
    0x21ddc51: call   QWORD PTR [rax+0x38]
    0x21ddc54: add    rsp,0x8
    0x21ddc58: pop    rbx
    0x21ddc59: pop    r12
    0x21ddc5b: pop    r13
    0x21ddc5d: pop    r14
    0x21ddc5f: pop    r15
    0x21ddc61: pop    rbp
    0x21ddc62: ret
    */
    throw "TODO: reconstruct 0x21ddae0";
}
// XP2 pending 0x21124a0
int GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>::GetIndexRow(Database::IDatabaseQuery1 * query) {
    /* XP2 assembly
    0x21124a0: mov    rax,QWORD PTR [rdi]
    0x21124a3: mov    rax,QWORD PTR [rax+0xf8]
    0x21124aa: xor    esi,esi
    0x21124ac: jmp    rax
    */
    throw "TODO: reconstruct 0x21124a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Lists::Handler<String::BasicT<String::BasicStringAlloc, ASCII> >
// XP2 pending 0x2101350
GameCore::AI::Lists::Handler<String::BasicT<String::BasicStringAlloc, ASCII> >::~Handler() {
    /* XP2 assembly
    0x2101350: push   rbx
    0x2101351: mov    rbx,rdi
    0x2101354: lea    rdi,[rbx+0x140]
    0x210135b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2101360: lea    rdi,[rbx+0x110]
    0x2101367: call   1e25300 <std::__1::function<Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x210136c: lea    rdi,[rbx+0xe0]
    0x2101373: call   1f2b250 <std::__1::function<void (Database::IDatabaseQuery1*, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&, bool)>::~function()@plt>
    0x2101378: lea    rdi,[rbx+0xb0]
    0x210137f: call   1f8ca40 <std::__1::function<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> (Database::IDatabaseQuery1*)>::~function()@plt>
    0x2101384: mov    rdi,rbx
    0x2101387: sub    rdi,0xffffffffffffff80
    0x210138b: call   1fabb20 <std::__1::function<void (Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&)>::~function()@plt>
    0x2101390: lea    rdi,[rbx+0x50]
    0x2101394: call   1f23a70 <std::__1::function<int (int)>::~function()@plt>
    0x2101399: lea    rdi,[rbx+0x20]
    0x210139d: call   1ea3450 <std::__1::function<int ()>::~function()@plt>
    0x21013a2: mov    rdi,QWORD PTR [rbx+0x18]
    0x21013a6: mov    QWORD PTR [rbx+0x18],0x0
    0x21013ae: test   rdi,rdi
    0x21013b1: je     21013b8
    0x21013b3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21013b8: mov    rdi,QWORD PTR [rbx+0x10]
    0x21013bc: mov    QWORD PTR [rbx+0x10],0x0
    0x21013c4: test   rdi,rdi
    0x21013c7: je     21013ce
    0x21013c9: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21013ce: mov    rdi,QWORD PTR [rbx+0x8]
    0x21013d2: mov    QWORD PTR [rbx+0x8],0x0
    0x21013da: test   rdi,rdi
    0x21013dd: je     21013e4
    0x21013df: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21013e4: mov    rdi,QWORD PTR [rbx]
    0x21013e7: mov    QWORD PTR [rbx],0x0
    0x21013ee: test   rdi,rdi
    0x21013f1: je     21013f9
    0x21013f3: pop    rbx
    0x21013f4: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21013f9: pop    rbx
    0x21013fa: ret
    */
    throw "TODO: reconstruct 0x2101350";
}
// XP2 pending 0x2101220
GameCore::AI::Lists::Handler<String::BasicT<String::BasicStringAlloc, ASCII> >::Handler() {
    /* XP2 assembly
    0x2101220: push   rbp
    0x2101221: push   r15
    0x2101223: push   r14
    0x2101225: push   r13
    0x2101227: push   r12
    0x2101229: push   rbx
    0x210122a: push   rax
    0x210122b: mov    rbx,rdi
    0x210122e: mov    QWORD PTR [rbx+0x40],0x0
    0x2101236: mov    QWORD PTR [rbx+0x70],0x0
    0x210123e: mov    QWORD PTR [rbx+0xa0],0x0
    0x2101249: mov    QWORD PTR [rbx+0xd0],0x0
    0x2101254: mov    QWORD PTR [rbx+0x100],0x0
    0x210125f: mov    QWORD PTR [rbx+0x130],0x0
    0x210126a: lea    rdi,[rbx+0x140]
    0x2101271: xorps  xmm0,xmm0
    0x2101274: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2101278: movups XMMWORD PTR [rbx],xmm0
    0x210127b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2101280: add    rsp,0x8
    0x2101284: pop    rbx
    0x2101285: pop    r12
    0x2101287: pop    r13
    0x2101289: pop    r14
    0x210128b: pop    r15
    0x210128d: pop    rbp
    0x210128e: ret
    0x210128f: mov    QWORD PTR [rsp],rax
    0x2101293: lea    rdi,[rbx+0x110]
    0x210129a: lea    r15,[rbx+0xe0]
    0x21012a1: lea    r12,[rbx+0xb0]
    0x21012a8: mov    r13,rbx
    0x21012ab: sub    r13,0xffffffffffffff80
    0x21012af: lea    rbp,[rbx+0x50]
    0x21012b3: lea    r14,[rbx+0x20]
    0x21012b7: call   1e25300 <std::__1::function<Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x21012bc: mov    rdi,r15
    0x21012bf: call   1f2b250 <std::__1::function<void (Database::IDatabaseQuery1*, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&, bool)>::~function()@plt>
    0x21012c4: mov    rdi,r12
    0x21012c7: call   1f8ca40 <std::__1::function<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> (Database::IDatabaseQuery1*)>::~function()@plt>
    0x21012cc: mov    rdi,r13
    0x21012cf: call   1fabb20 <std::__1::function<void (Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&)>::~function()@plt>
    0x21012d4: mov    rdi,rbp
    0x21012d7: call   1f23a70 <std::__1::function<int (int)>::~function()@plt>
    0x21012dc: mov    rdi,r14
    0x21012df: call   1ea3450 <std::__1::function<int ()>::~function()@plt>
    0x21012e4: mov    rdi,QWORD PTR [rbx+0x18]
    0x21012e8: mov    QWORD PTR [rbx+0x18],0x0
    0x21012f0: test   rdi,rdi
    0x21012f3: je     21012fa
    0x21012f5: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21012fa: mov    rdi,QWORD PTR [rbx+0x10]
    0x21012fe: mov    QWORD PTR [rbx+0x10],0x0
    0x2101306: test   rdi,rdi
    0x2101309: je     2101310
    0x210130b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101310: mov    rdi,QWORD PTR [rbx+0x8]
    0x2101314: mov    QWORD PTR [rbx+0x8],0x0
    0x210131c: test   rdi,rdi
    0x210131f: je     2101326
    0x2101321: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101326: mov    rdi,QWORD PTR [rbx]
    0x2101329: mov    QWORD PTR [rbx],0x0
    0x2101330: test   rdi,rdi
    0x2101333: je     210133a
    0x2101335: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210133a: mov    rdi,QWORD PTR [rsp]
    0x210133e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2101220";
}
// XP2 pending 0x2102850
void GameCore::AI::Lists::Handler<String::BasicT<String::BasicStringAlloc, ASCII> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> >(const char * itemTable, const char * itemColumn, const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> & repository, GameCore::AI::Lists::Handler<String::BasicT<String::BasicStringAlloc, ASCII> >::LISTFUNC && list) {
    /* XP2 assembly
    0x2102850: push   rbp
    0x2102851: push   r15
    0x2102853: push   r14
    0x2102855: push   r13
    0x2102857: push   r12
    0x2102859: push   rbx
    0x210285a: push   rax
    0x210285b: mov    r14,r9
    0x210285e: mov    r15,r8
    0x2102861: mov    r12,rcx
    0x2102864: mov    rbp,rdx
    0x2102867: mov    r13,rsi
    0x210286a: mov    rbx,rdi
    0x210286d: mov    rdi,rsp
    0x2102870: mov    rcx,r13
    0x2102873: call   1f4ead0 <GameCore::AI::Lists::Factory::MakeLeaderQuery(char const*, char const*, char const*)@plt>
    0x2102878: mov    rax,QWORD PTR [rsp]
    0x210287c: mov    QWORD PTR [rsp],0x0
    0x2102884: mov    rdi,QWORD PTR [rbx]
    0x2102887: mov    QWORD PTR [rbx],rax
    0x210288a: test   rdi,rdi
    0x210288d: je     2102894
    0x210288f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102894: mov    rdi,QWORD PTR [rsp]
    0x2102898: mov    QWORD PTR [rsp],0x0
    0x21028a0: test   rdi,rdi
    0x21028a3: je     21028aa
    0x21028a5: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21028aa: mov    rdi,rsp
    0x21028ad: mov    rsi,r13
    0x21028b0: mov    rdx,rbp
    0x21028b3: mov    rcx,r13
    0x21028b6: call   1ed6eb0 <GameCore::AI::Lists::Factory::MakeCivilizationQuery(char const*, char const*, char const*)@plt>
    0x21028bb: mov    rax,QWORD PTR [rsp]
    0x21028bf: mov    QWORD PTR [rsp],0x0
    0x21028c7: mov    rdi,QWORD PTR [rbx+0x8]
    0x21028cb: mov    QWORD PTR [rbx+0x8],rax
    0x21028cf: test   rdi,rdi
    0x21028d2: je     21028d9
    0x21028d4: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21028d9: mov    rdi,QWORD PTR [rsp]
    0x21028dd: mov    QWORD PTR [rsp],0x0
    0x21028e5: test   rdi,rdi
    0x21028e8: je     21028ef
    0x21028ea: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21028ef: mov    rdi,rsp
    0x21028f2: mov    rsi,r13
    0x21028f5: mov    rdx,rbp
    0x21028f8: mov    rcx,r13
    0x21028fb: call   1e88ff0 <GameCore::AI::Lists::Factory::MakeAgendaQuery(char const*, char const*, char const*)@plt>
    0x2102900: mov    rax,QWORD PTR [rsp]
    0x2102904: mov    QWORD PTR [rsp],0x0
    0x210290c: mov    rdi,QWORD PTR [rbx+0x10]
    0x2102910: mov    QWORD PTR [rbx+0x10],rax
    0x2102914: test   rdi,rdi
    0x2102917: je     210291e
    0x2102919: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210291e: mov    rdi,QWORD PTR [rsp]
    0x2102922: mov    QWORD PTR [rsp],0x0
    0x210292a: test   rdi,rdi
    0x210292d: je     2102934
    0x210292f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102934: mov    rdi,rsp
    0x2102937: mov    rsi,r13
    0x210293a: mov    rdx,rbp
    0x210293d: mov    rcx,r13
    0x2102940: call   1e9b210 <GameCore::AI::Lists::Factory::MakeListQuery(char const*, char const*, char const*)@plt>
    0x2102945: mov    rax,QWORD PTR [rsp]
    0x2102949: mov    QWORD PTR [rsp],0x0
    0x2102951: mov    rdi,QWORD PTR [rbx+0x18]
    0x2102955: mov    QWORD PTR [rbx+0x18],rax
    0x2102959: test   rdi,rdi
    0x210295c: je     2102963
    0x210295e: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102963: mov    rdi,QWORD PTR [rsp]
    0x2102967: mov    QWORD PTR [rsp],0x0
    0x210296f: test   rdi,rdi
    0x2102972: je     2102979
    0x2102974: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102979: lea    rdi,[rbx+0x140]
    0x2102980: mov    rsi,r12
    0x2102983: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2102988: mov    rdi,rbx
    0x210298b: sub    rdi,0xffffffffffffff80
    0x210298f: mov    rsi,rsp
    0x2102992: call   1fb4400 <std::__1::function<void (Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&)>& std::__1::function<void (Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&)>::operator=<GameCore::AI::Lists::Handler<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> >(char const*, char const*, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> const&, std::__1::function<Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&)#1}, void>(GameCore::AI::Lists::Handler<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> >(char const*, char const*, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> const&, std::__1::function<Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&)#1}&&)@plt>
    0x2102997: lea    rdi,[rbx+0xb0]
    0x210299e: mov    rsi,rsp
    0x21029a1: call   1f2ec50 <std::__1::function<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> (Database::IDatabaseQuery1*)>& std::__1::function<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> (Database::IDatabaseQuery1*)>::operator=<GameCore::AI::Lists::Handler<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> >(char const*, char const*, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> const&, std::__1::function<Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}, void>(GameCore::AI::Lists::Handler<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> >(char const*, char const*, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> const&, std::__1::function<Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}&&)@plt>
    0x21029a6: lea    rdi,[rbx+0xe0]
    0x21029ad: mov    rsi,rsp
    0x21029b0: call   1e6a3c0 <std::__1::function<void (Database::IDatabaseQuery1*, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&, bool)>& std::__1::function<void (Database::IDatabaseQuery1*, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&, bool)>::operator=<GameCore::AI::Lists::Handler<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> >(char const*, char const*, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> const&, std::__1::function<Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&, bool)#1}, void>(GameCore::AI::Lists::Handler<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> >(char const*, char const*, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> const&, std::__1::function<Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&, bool)#1}&&)@plt>
    0x21029b5: mov    QWORD PTR [rsp],r15
    0x21029b9: lea    rdi,[rbx+0x20]
    0x21029bd: mov    rsi,rsp
    0x21029c0: call   1f00f50 <std::__1::function<int ()>& std::__1::function<int ()>::operator=<GameCore::AI::Lists::Handler<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> >(char const*, char const*, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> const&, std::__1::function<Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}, void>(GameCore::AI::Lists::Handler<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> >(char const*, char const*, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> const&, std::__1::function<Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}&&)@plt>
    0x21029c5: mov    QWORD PTR [rsp],r15
    0x21029c9: lea    rdi,[rbx+0x50]
    0x21029cd: mov    rsi,rsp
    0x21029d0: call   1e49260 <std::__1::function<int (int)>& std::__1::function<int (int)>::operator=<GameCore::AI::Lists::Handler<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> >(char const*, char const*, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> const&, std::__1::function<Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}, void>(GameCore::AI::Lists::Handler<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> >(char const*, char const*, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> const&, std::__1::function<Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}&&)@plt>
    0x21029d5: add    rbx,0x110
    0x21029dc: mov    rdi,rbx
    0x21029df: mov    rsi,r14
    0x21029e2: call   1fa1130 <std::__1::function<Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::operator=(std::__1::function<Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)> const&)@plt>
    0x21029e7: add    rsp,0x8
    0x21029eb: pop    rbx
    0x21029ec: pop    r12
    0x21029ee: pop    r13
    0x21029f0: pop    r14
    0x21029f2: pop    r15
    0x21029f4: pop    rbp
    0x21029f5: ret
    */
    throw "TODO: reconstruct 0x2102850";
}
// XP2 pending 0x2103e50
void GameCore::AI::Lists::Handler<String::BasicT<String::BasicStringAlloc, ASCII> >::Uninitialize() {
    /* XP2 assembly
    0x2103e50: push   rbx
    0x2103e51: mov    rbx,rdi
    0x2103e54: mov    rdi,QWORD PTR [rbx]
    0x2103e57: mov    QWORD PTR [rbx],0x0
    0x2103e5e: test   rdi,rdi
    0x2103e61: je     2103e68
    0x2103e63: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103e68: mov    rdi,QWORD PTR [rbx+0x8]
    0x2103e6c: mov    QWORD PTR [rbx+0x8],0x0
    0x2103e74: test   rdi,rdi
    0x2103e77: je     2103e7e
    0x2103e79: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103e7e: mov    rdi,QWORD PTR [rbx+0x10]
    0x2103e82: mov    QWORD PTR [rbx+0x10],0x0
    0x2103e8a: test   rdi,rdi
    0x2103e8d: je     2103e95
    0x2103e8f: pop    rbx
    0x2103e90: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103e95: pop    rbx
    0x2103e96: ret
    */
    throw "TODO: reconstruct 0x2103e50";
}
// XP2 pending 0x1fe4280
void GameCore::AI::Lists::Handler<String::BasicT<String::BasicStringAlloc, ASCII> >::ExecuteLeaderQuery(GameCore::AI::Lists::Handler<String::BasicT<String::BasicStringAlloc, ASCII> >::LIST & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap) {
    /* XP2 assembly
    0x1fe4280: push   rbp
    0x1fe4281: push   r15
    0x1fe4283: push   r14
    0x1fe4285: push   r13
    0x1fe4287: push   r12
    0x1fe4289: push   rbx
    0x1fe428a: push   rax
    0x1fe428b: mov    r14d,r8d
    0x1fe428e: mov    r12,rdx
    0x1fe4291: mov    QWORD PTR [rsp],rsi
    0x1fe4295: mov    rbx,rdi
    0x1fe4298: mov    rdi,QWORD PTR [rbx]
    0x1fe429b: test   rdi,rdi
    0x1fe429e: je     1fe4517
    0x1fe42a4: mov    r15d,ecx
    0x1fe42a7: mov    rax,QWORD PTR [rdi]
    0x1fe42aa: call   QWORD PTR [rax+0x38]
    0x1fe42ad: mov    rdi,QWORD PTR [rbx]
    0x1fe42b0: mov    rax,QWORD PTR [rdi]
    0x1fe42b3: mov    esi,0x1
    0x1fe42b8: mov    ecx,0xffffffff
    0x1fe42bd: mov    rdx,r12
    0x1fe42c0: call   QWORD PTR [rax+0x90]
    0x1fe42c6: mov    rbp,QWORD PTR [rsp]
    0x1fe42ca: mov    rdi,rbp
    0x1fe42cd: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x1fe42d2: lea    rdi,[rbx+0x20]
    0x1fe42d6: call   1fb1ba0 <std::__1::function<int ()>::operator()() const@plt>
    0x1fe42db: lea    rdx,[rbx+0x140]
    0x1fe42e2: mov    rdi,rbp
    0x1fe42e5: mov    esi,eax
    0x1fe42e7: call   1e226a0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x1fe42ec: mov    rdi,rbx
    0x1fe42ef: sub    rdi,0xffffffffffffff80
    0x1fe42f3: mov    rsi,rbp
    0x1fe42f6: call   1e53280 <std::__1::function<void (Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&)>::operator()(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x1fe42fb: mov    rdi,QWORD PTR [rbx]
    0x1fe42fe: mov    rax,QWORD PTR [rdi]
    0x1fe4301: call   QWORD PTR [rax+0x20]
    0x1fe4304: mov    rdi,QWORD PTR [rbx]
    0x1fe4307: test   al,al
    0x1fe4309: je     1fe43d7
    0x1fe430f: lea    r12,[rbx+0x50]
    0x1fe4313: lea    r13,[rbx+0xe0]
    0x1fe431a: mov    ebp,r15d
    0x1fe431d: nop    DWORD PTR [rax]
    0x1fe4320: mov    rax,QWORD PTR [rdi]
    0x1fe4323: mov    esi,0x6
    0x1fe4328: call   QWORD PTR [rax+0xd0]
    0x1fe432e: cmp    eax,0x5
    0x1fe4331: je     1fe434c
    0x1fe4333: mov    rdi,QWORD PTR [rbx]
    0x1fe4336: mov    rax,QWORD PTR [rdi]
    0x1fe4339: mov    esi,0x6
    0x1fe433e: call   QWORD PTR [rax+0xf8]
    0x1fe4344: add    eax,0xffffffff
    0x1fe4347: cmp    eax,r14d
    0x1fe434a: jg     1fe43c1
    0x1fe434c: mov    rdi,QWORD PTR [rbx]
    0x1fe434f: mov    rax,QWORD PTR [rdi]
    0x1fe4352: mov    esi,0x7
    0x1fe4357: call   QWORD PTR [rax+0xd0]
    0x1fe435d: cmp    eax,0x5
    0x1fe4360: je     1fe4378
    0x1fe4362: mov    rdi,QWORD PTR [rbx]
    0x1fe4365: mov    rax,QWORD PTR [rdi]
    0x1fe4368: mov    esi,0x7
    0x1fe436d: call   QWORD PTR [rax+0xf8]
    0x1fe4373: cmp    eax,r14d
    0x1fe4376: jle    1fe43c1
    0x1fe4378: mov    rdi,QWORD PTR [rbx]
    0x1fe437b: mov    rax,QWORD PTR [rdi]
    0x1fe437e: xor    esi,esi
    0x1fe4380: call   QWORD PTR [rax+0xf8]
    0x1fe4386: test   eax,eax
    0x1fe4388: jle    1fe43c1
    0x1fe438a: mov    rdi,QWORD PTR [rbx]
    0x1fe438d: mov    rax,QWORD PTR [rdi]
    0x1fe4390: xor    esi,esi
    0x1fe4392: call   QWORD PTR [rax+0xf8]
    0x1fe4398: mov    rdi,r12
    0x1fe439b: mov    esi,eax
    0x1fe439d: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x1fe43a2: mov    r15,QWORD PTR [rbx]
    0x1fe43a5: movsxd rsi,eax
    0x1fe43a8: mov    rdi,QWORD PTR [rsp]
    0x1fe43ac: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1fe43b1: xor    ecx,ecx
    0x1fe43b3: mov    rdi,r13
    0x1fe43b6: mov    rsi,r15
    0x1fe43b9: mov    rdx,rax
    0x1fe43bc: call   1f54250 <std::__1::function<void (Database::IDatabaseQuery1*, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&, bool)>::operator()(Database::IDatabaseQuery1*, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&, bool) const@plt>
    0x1fe43c1: mov    rdi,QWORD PTR [rbx]
    0x1fe43c4: mov    rax,QWORD PTR [rdi]
    0x1fe43c7: call   QWORD PTR [rax+0x20]
    0x1fe43ca: mov    rdi,QWORD PTR [rbx]
    0x1fe43cd: test   al,al
    0x1fe43cf: jne    1fe4320
    0x1fe43d5: jmp    1fe43da
    0x1fe43d7: mov    ebp,r15d
    0x1fe43da: mov    rax,QWORD PTR [rdi]
    0x1fe43dd: call   QWORD PTR [rax+0x38]
    0x1fe43e0: call   1ec8e20 <GameCore::Definitions::GetCivilizationDefinitions()@plt>
    0x1fe43e5: mov    rdi,rax
    0x1fe43e8: mov    esi,ebp
    0x1fe43ea: call   1fa2d70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::Find(unsigned int) const@plt>
    0x1fe43ef: test   rax,rax
    0x1fe43f2: je     1fe4517
    0x1fe43f8: mov    rdi,rax
    0x1fe43fb: call   1f72720 <GameCore::Definition::Civilization::GetCivilizationType() const@plt>
    0x1fe4400: mov    r15,rax
    0x1fe4403: mov    rdi,QWORD PTR [rbx+0x8]
    0x1fe4407: mov    rax,QWORD PTR [rdi]
    0x1fe440a: call   QWORD PTR [rax+0x38]
    0x1fe440d: mov    rdi,QWORD PTR [rbx+0x8]
    0x1fe4411: mov    rax,QWORD PTR [rdi]
    0x1fe4414: mov    esi,0x1
    0x1fe4419: mov    ecx,0xffffffff
    0x1fe441e: mov    rdx,r15
    0x1fe4421: call   QWORD PTR [rax+0x90]
    0x1fe4427: mov    rdi,QWORD PTR [rbx+0x8]
    0x1fe442b: mov    rax,QWORD PTR [rdi]
    0x1fe442e: call   QWORD PTR [rax+0x20]
    0x1fe4431: mov    rdi,QWORD PTR [rbx+0x8]
    0x1fe4435: test   al,al
    0x1fe4437: je     1fe4511
    0x1fe443d: lea    r15,[rbx+0x50]
    0x1fe4441: lea    r12,[rbx+0xe0]
    0x1fe4448: nop    DWORD PTR [rax+rax*1+0x0]
    0x1fe4450: mov    rax,QWORD PTR [rdi]
    0x1fe4453: mov    esi,0x6
    0x1fe4458: call   QWORD PTR [rax+0xd0]
    0x1fe445e: cmp    eax,0x5
    0x1fe4461: je     1fe4481
    0x1fe4463: mov    rdi,QWORD PTR [rbx+0x8]
    0x1fe4467: mov    rax,QWORD PTR [rdi]
    0x1fe446a: mov    esi,0x6
    0x1fe446f: call   QWORD PTR [rax+0xf8]
    0x1fe4475: add    eax,0xffffffff
    0x1fe4478: cmp    eax,r14d
    0x1fe447b: jg     1fe4517
    0x1fe4481: mov    rdi,QWORD PTR [rbx+0x8]
    0x1fe4485: mov    rax,QWORD PTR [rdi]
    0x1fe4488: mov    esi,0x7
    0x1fe448d: call   QWORD PTR [rax+0xd0]
    0x1fe4493: cmp    eax,0x5
    0x1fe4496: je     1fe44af
    0x1fe4498: mov    rdi,QWORD PTR [rbx+0x8]
    0x1fe449c: mov    rax,QWORD PTR [rdi]
    0x1fe449f: mov    esi,0x7
    0x1fe44a4: call   QWORD PTR [rax+0xf8]
    0x1fe44aa: cmp    eax,r14d
    0x1fe44ad: jle    1fe4517
    0x1fe44af: mov    rdi,QWORD PTR [rbx+0x8]
    0x1fe44b3: mov    rax,QWORD PTR [rdi]
    0x1fe44b6: xor    esi,esi
    0x1fe44b8: call   QWORD PTR [rax+0xf8]
    0x1fe44be: test   eax,eax
    0x1fe44c0: jle    1fe44fb
    0x1fe44c2: mov    rdi,QWORD PTR [rbx+0x8]
    0x1fe44c6: mov    rax,QWORD PTR [rdi]
    0x1fe44c9: xor    esi,esi
    0x1fe44cb: call   QWORD PTR [rax+0xf8]
    0x1fe44d1: mov    rdi,r15
    0x1fe44d4: mov    esi,eax
    0x1fe44d6: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x1fe44db: mov    rbp,QWORD PTR [rbx+0x8]
    0x1fe44df: movsxd rsi,eax
    0x1fe44e2: mov    rdi,QWORD PTR [rsp]
    0x1fe44e6: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1fe44eb: xor    ecx,ecx
    0x1fe44ed: mov    rdi,r12
    0x1fe44f0: mov    rsi,rbp
    0x1fe44f3: mov    rdx,rax
    0x1fe44f6: call   1f54250 <std::__1::function<void (Database::IDatabaseQuery1*, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&, bool)>::operator()(Database::IDatabaseQuery1*, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&, bool) const@plt>
    0x1fe44fb: mov    rdi,QWORD PTR [rbx+0x8]
    0x1fe44ff: mov    rax,QWORD PTR [rdi]
    0x1fe4502: call   QWORD PTR [rax+0x20]
    0x1fe4505: mov    rdi,QWORD PTR [rbx+0x8]
    0x1fe4509: test   al,al
    0x1fe450b: jne    1fe4450
    0x1fe4511: mov    rax,QWORD PTR [rdi]
    0x1fe4514: call   QWORD PTR [rax+0x38]
    0x1fe4517: add    rsp,0x8
    0x1fe451b: pop    rbx
    0x1fe451c: pop    r12
    0x1fe451e: pop    r13
    0x1fe4520: pop    r14
    0x1fe4522: pop    r15
    0x1fe4524: pop    rbp
    0x1fe4525: ret
    */
    throw "TODO: reconstruct 0x1fe4280";
}
// XP2 pending 0x1fe4530
void GameCore::AI::Lists::Handler<String::BasicT<String::BasicStringAlloc, ASCII> >::ExecuteAgendaQuery(GameCore::AI::Lists::Handler<String::BasicT<String::BasicStringAlloc, ASCII> >::LIST & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap) {
    /* XP2 assembly
    0x1fe4530: push   rbp
    0x1fe4531: push   r15
    0x1fe4533: push   r14
    0x1fe4535: push   r13
    0x1fe4537: push   r12
    0x1fe4539: push   rbx
    0x1fe453a: push   rax
    0x1fe453b: mov    r13d,ecx
    0x1fe453e: mov    ebp,edx
    0x1fe4540: mov    r14,rsi
    0x1fe4543: mov    rbx,rdi
    0x1fe4546: cmp    ebp,0xffffffff
    0x1fe4549: je     1fe4686
    0x1fe454f: mov    rax,QWORD PTR [rbx+0x10]
    0x1fe4553: test   rax,rax
    0x1fe4556: je     1fe4686
    0x1fe455c: call   1ef1980 <GameCore::Definitions::GetAgendaDefinitions()@plt>
    0x1fe4561: mov    rdi,rax
    0x1fe4564: mov    esi,ebp
    0x1fe4566: call   1eeb8a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::At(unsigned int) const@plt>
    0x1fe456b: mov    rdi,rax
    0x1fe456e: call   1f2f490 <GameCore::Definition::Agenda::GetAgendaType() const@plt>
    0x1fe4573: mov    rbp,rax
    0x1fe4576: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fe457a: mov    rax,QWORD PTR [rdi]
    0x1fe457d: call   QWORD PTR [rax+0x38]
    0x1fe4580: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fe4584: mov    rax,QWORD PTR [rdi]
    0x1fe4587: mov    esi,0x1
    0x1fe458c: mov    ecx,0xffffffff
    0x1fe4591: mov    rdx,rbp
    0x1fe4594: call   QWORD PTR [rax+0x90]
    0x1fe459a: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fe459e: mov    rax,QWORD PTR [rdi]
    0x1fe45a1: call   QWORD PTR [rax+0x20]
    0x1fe45a4: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fe45a8: test   al,al
    0x1fe45aa: je     1fe4680
    0x1fe45b0: lea    r15,[rbx+0x50]
    0x1fe45b4: lea    r12,[rbx+0xe0]
    0x1fe45bb: nop    DWORD PTR [rax+rax*1+0x0]
    0x1fe45c0: mov    rax,QWORD PTR [rdi]
    0x1fe45c3: mov    esi,0x6
    0x1fe45c8: call   QWORD PTR [rax+0xd0]
    0x1fe45ce: cmp    eax,0x5
    0x1fe45d1: je     1fe45f1
    0x1fe45d3: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fe45d7: mov    rax,QWORD PTR [rdi]
    0x1fe45da: mov    esi,0x6
    0x1fe45df: call   QWORD PTR [rax+0xf8]
    0x1fe45e5: add    eax,0xffffffff
    0x1fe45e8: cmp    eax,r13d
    0x1fe45eb: jg     1fe4686
    0x1fe45f1: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fe45f5: mov    rax,QWORD PTR [rdi]
    0x1fe45f8: mov    esi,0x7
    0x1fe45fd: call   QWORD PTR [rax+0xd0]
    0x1fe4603: cmp    eax,0x5
    0x1fe4606: je     1fe461f
    0x1fe4608: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fe460c: mov    rax,QWORD PTR [rdi]
    0x1fe460f: mov    esi,0x7
    0x1fe4614: call   QWORD PTR [rax+0xf8]
    0x1fe461a: cmp    eax,r13d
    0x1fe461d: jle    1fe4686
    0x1fe461f: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fe4623: mov    rax,QWORD PTR [rdi]
    0x1fe4626: xor    esi,esi
    0x1fe4628: call   QWORD PTR [rax+0xf8]
    0x1fe462e: test   eax,eax
    0x1fe4630: jle    1fe466a
    0x1fe4632: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fe4636: mov    rax,QWORD PTR [rdi]
    0x1fe4639: xor    esi,esi
    0x1fe463b: call   QWORD PTR [rax+0xf8]
    0x1fe4641: mov    rdi,r15
    0x1fe4644: mov    esi,eax
    0x1fe4646: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x1fe464b: mov    rbp,QWORD PTR [rbx+0x10]
    0x1fe464f: movsxd rsi,eax
    0x1fe4652: mov    rdi,r14
    0x1fe4655: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1fe465a: xor    ecx,ecx
    0x1fe465c: mov    rdi,r12
    0x1fe465f: mov    rsi,rbp
    0x1fe4662: mov    rdx,rax
    0x1fe4665: call   1f54250 <std::__1::function<void (Database::IDatabaseQuery1*, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&, bool)>::operator()(Database::IDatabaseQuery1*, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&, bool) const@plt>
    0x1fe466a: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fe466e: mov    rax,QWORD PTR [rdi]
    0x1fe4671: call   QWORD PTR [rax+0x20]
    0x1fe4674: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fe4678: test   al,al
    0x1fe467a: jne    1fe45c0
    0x1fe4680: mov    rax,QWORD PTR [rdi]
    0x1fe4683: call   QWORD PTR [rax+0x38]
    0x1fe4686: add    rsp,0x8
    0x1fe468a: pop    rbx
    0x1fe468b: pop    r12
    0x1fe468d: pop    r13
    0x1fe468f: pop    r14
    0x1fe4691: pop    r15
    0x1fe4693: pop    rbp
    0x1fe4694: ret
    */
    throw "TODO: reconstruct 0x1fe4530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Lists::Handler<bool>
// XP2 pending 0x21017f0
GameCore::AI::Lists::Handler<bool>::~Handler() {
    /* XP2 assembly
    0x21017f0: push   rbx
    0x21017f1: mov    rbx,rdi
    0x21017f4: lea    rdi,[rbx+0x110]
    0x21017fb: call   1e06020 <std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x2101800: lea    rdi,[rbx+0xe0]
    0x2101807: call   1f772b0 <std::__1::function<void (Database::IDatabaseQuery1*, bool&, bool)>::~function()@plt>
    0x210180c: lea    rdi,[rbx+0xb0]
    0x2101813: call   1eae270 <std::__1::function<bool (Database::IDatabaseQuery1*)>::~function()@plt>
    0x2101818: mov    rdi,rbx
    0x210181b: sub    rdi,0xffffffffffffff80
    0x210181f: call   1ef6630 <std::__1::function<void (Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&)>::~function()@plt>
    0x2101824: lea    rdi,[rbx+0x50]
    0x2101828: call   1f23a70 <std::__1::function<int (int)>::~function()@plt>
    0x210182d: lea    rdi,[rbx+0x20]
    0x2101831: call   1ea3450 <std::__1::function<int ()>::~function()@plt>
    0x2101836: mov    rdi,QWORD PTR [rbx+0x18]
    0x210183a: mov    QWORD PTR [rbx+0x18],0x0
    0x2101842: test   rdi,rdi
    0x2101845: je     210184c
    0x2101847: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210184c: mov    rdi,QWORD PTR [rbx+0x10]
    0x2101850: mov    QWORD PTR [rbx+0x10],0x0
    0x2101858: test   rdi,rdi
    0x210185b: je     2101862
    0x210185d: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101862: mov    rdi,QWORD PTR [rbx+0x8]
    0x2101866: mov    QWORD PTR [rbx+0x8],0x0
    0x210186e: test   rdi,rdi
    0x2101871: je     2101878
    0x2101873: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101878: mov    rdi,QWORD PTR [rbx]
    0x210187b: mov    QWORD PTR [rbx],0x0
    0x2101882: test   rdi,rdi
    0x2101885: je     210188d
    0x2101887: pop    rbx
    0x2101888: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210188d: pop    rbx
    0x210188e: ret
    */
    throw "TODO: reconstruct 0x21017f0";
}
// XP2 pending 0x2100d90
GameCore::AI::Lists::Handler<bool>::Handler() {
    /* XP2 assembly
    0x2100d90: mov    QWORD PTR [rdi+0x40],0x0
    0x2100d98: mov    QWORD PTR [rdi+0x70],0x0
    0x2100da0: mov    QWORD PTR [rdi+0xa0],0x0
    0x2100dab: mov    QWORD PTR [rdi+0xd0],0x0
    0x2100db6: mov    QWORD PTR [rdi+0x100],0x0
    0x2100dc1: mov    QWORD PTR [rdi+0x130],0x0
    0x2100dcc: xorps  xmm0,xmm0
    0x2100dcf: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2100dd3: movups XMMWORD PTR [rdi],xmm0
    0x2100dd6: ret
    */
    throw "TODO: reconstruct 0x2100d90";
}
// XP2 pending 0x2102170
void GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(const char * itemTable, const char * itemColumn, const bool && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & repository, GameCore::AI::Lists::Handler<bool>::LISTFUNC && list) {
    /* XP2 assembly
    0x2102170: push   rbp
    0x2102171: push   r15
    0x2102173: push   r14
    0x2102175: push   r13
    0x2102177: push   r12
    0x2102179: push   rbx
    0x210217a: push   rax
    0x210217b: mov    r14,r9
    0x210217e: mov    r15,r8
    0x2102181: mov    r12,rcx
    0x2102184: mov    rbp,rdx
    0x2102187: mov    r13,rsi
    0x210218a: mov    rbx,rdi
    0x210218d: mov    rdi,rsp
    0x2102190: mov    rcx,r13
    0x2102193: call   1f4ead0 <GameCore::AI::Lists::Factory::MakeLeaderQuery(char const*, char const*, char const*)@plt>
    0x2102198: mov    rax,QWORD PTR [rsp]
    0x210219c: mov    QWORD PTR [rsp],0x0
    0x21021a4: mov    rdi,QWORD PTR [rbx]
    0x21021a7: mov    QWORD PTR [rbx],rax
    0x21021aa: test   rdi,rdi
    0x21021ad: je     21021b4
    0x21021af: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21021b4: mov    rdi,QWORD PTR [rsp]
    0x21021b8: mov    QWORD PTR [rsp],0x0
    0x21021c0: test   rdi,rdi
    0x21021c3: je     21021ca
    0x21021c5: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21021ca: mov    rdi,rsp
    0x21021cd: mov    rsi,r13
    0x21021d0: mov    rdx,rbp
    0x21021d3: mov    rcx,r13
    0x21021d6: call   1ed6eb0 <GameCore::AI::Lists::Factory::MakeCivilizationQuery(char const*, char const*, char const*)@plt>
    0x21021db: mov    rax,QWORD PTR [rsp]
    0x21021df: mov    QWORD PTR [rsp],0x0
    0x21021e7: mov    rdi,QWORD PTR [rbx+0x8]
    0x21021eb: mov    QWORD PTR [rbx+0x8],rax
    0x21021ef: test   rdi,rdi
    0x21021f2: je     21021f9
    0x21021f4: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21021f9: mov    rdi,QWORD PTR [rsp]
    0x21021fd: mov    QWORD PTR [rsp],0x0
    0x2102205: test   rdi,rdi
    0x2102208: je     210220f
    0x210220a: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210220f: mov    rdi,rsp
    0x2102212: mov    rsi,r13
    0x2102215: mov    rdx,rbp
    0x2102218: mov    rcx,r13
    0x210221b: call   1e88ff0 <GameCore::AI::Lists::Factory::MakeAgendaQuery(char const*, char const*, char const*)@plt>
    0x2102220: mov    rax,QWORD PTR [rsp]
    0x2102224: mov    QWORD PTR [rsp],0x0
    0x210222c: mov    rdi,QWORD PTR [rbx+0x10]
    0x2102230: mov    QWORD PTR [rbx+0x10],rax
    0x2102234: test   rdi,rdi
    0x2102237: je     210223e
    0x2102239: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210223e: mov    rdi,QWORD PTR [rsp]
    0x2102242: mov    QWORD PTR [rsp],0x0
    0x210224a: test   rdi,rdi
    0x210224d: je     2102254
    0x210224f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102254: mov    rdi,rsp
    0x2102257: mov    rsi,r13
    0x210225a: mov    rdx,rbp
    0x210225d: mov    rcx,r13
    0x2102260: call   1e9b210 <GameCore::AI::Lists::Factory::MakeListQuery(char const*, char const*, char const*)@plt>
    0x2102265: mov    rax,QWORD PTR [rsp]
    0x2102269: mov    QWORD PTR [rsp],0x0
    0x2102271: mov    rdi,QWORD PTR [rbx+0x18]
    0x2102275: mov    QWORD PTR [rbx+0x18],rax
    0x2102279: test   rdi,rdi
    0x210227c: je     2102283
    0x210227e: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102283: mov    rdi,QWORD PTR [rsp]
    0x2102287: mov    QWORD PTR [rsp],0x0
    0x210228f: test   rdi,rdi
    0x2102292: je     2102299
    0x2102294: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102299: mov    al,BYTE PTR [r12]
    0x210229d: mov    BYTE PTR [rbx+0x140],al
    0x21022a3: mov    rdi,rbx
    0x21022a6: sub    rdi,0xffffffffffffff80
    0x21022aa: mov    rsi,rsp
    0x21022ad: call   1ee6910 <std::__1::function<void (Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&)>& std::__1::function<void (Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&)>::operator=<GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&)#1}, void>(GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&)#1}&&)@plt>
    0x21022b2: lea    rdi,[rbx+0xb0]
    0x21022b9: mov    rsi,rsp
    0x21022bc: call   1f38630 <std::__1::function<bool (Database::IDatabaseQuery1*)>& std::__1::function<bool (Database::IDatabaseQuery1*)>::operator=<GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}, void>(GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}&&)@plt>
    0x21022c1: lea    rdi,[rbx+0xe0]
    0x21022c8: mov    rsi,rsp
    0x21022cb: call   1ef0c00 <std::__1::function<void (Database::IDatabaseQuery1*, bool&, bool)>& std::__1::function<void (Database::IDatabaseQuery1*, bool&, bool)>::operator=<GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, bool&, bool)#1}, void>(GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, bool&, bool)#1}&&)@plt>
    0x21022d0: mov    QWORD PTR [rsp],r15
    0x21022d4: lea    rdi,[rbx+0x20]
    0x21022d8: mov    rsi,rsp
    0x21022db: call   1e38450 <std::__1::function<int ()>& std::__1::function<int ()>::operator=<GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}, void>(GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}&&)@plt>
    0x21022e0: mov    QWORD PTR [rsp],r15
    0x21022e4: lea    rdi,[rbx+0x50]
    0x21022e8: mov    rsi,rsp
    0x21022eb: call   1eea900 <std::__1::function<int (int)>& std::__1::function<int (int)>::operator=<GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}, void>(GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}&&)@plt>
    0x21022f0: add    rbx,0x110
    0x21022f7: mov    rdi,rbx
    0x21022fa: mov    rsi,r14
    0x21022fd: call   1e5ca50 <std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::operator=(std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)> const&)@plt>
    0x2102302: add    rsp,0x8
    0x2102306: pop    rbx
    0x2102307: pop    r12
    0x2102309: pop    r13
    0x210230b: pop    r14
    0x210230d: pop    r15
    0x210230f: pop    rbp
    0x2102310: ret
    */
    throw "TODO: reconstruct 0x2102170";
}
// XP2 pending 0x2102340
void GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(const char * itemTable, const char * itemColumn, const bool && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> & repository, GameCore::AI::Lists::Handler<bool>::LISTFUNC && list) {
    /* XP2 assembly
    0x2102340: push   rbp
    0x2102341: push   r15
    0x2102343: push   r14
    0x2102345: push   r13
    0x2102347: push   r12
    0x2102349: push   rbx
    0x210234a: push   rax
    0x210234b: mov    r14,r9
    0x210234e: mov    r15,r8
    0x2102351: mov    r12,rcx
    0x2102354: mov    rbp,rdx
    0x2102357: mov    r13,rsi
    0x210235a: mov    rbx,rdi
    0x210235d: mov    rdi,rsp
    0x2102360: mov    rcx,r13
    0x2102363: call   1f4ead0 <GameCore::AI::Lists::Factory::MakeLeaderQuery(char const*, char const*, char const*)@plt>
    0x2102368: mov    rax,QWORD PTR [rsp]
    0x210236c: mov    QWORD PTR [rsp],0x0
    0x2102374: mov    rdi,QWORD PTR [rbx]
    0x2102377: mov    QWORD PTR [rbx],rax
    0x210237a: test   rdi,rdi
    0x210237d: je     2102384
    0x210237f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102384: mov    rdi,QWORD PTR [rsp]
    0x2102388: mov    QWORD PTR [rsp],0x0
    0x2102390: test   rdi,rdi
    0x2102393: je     210239a
    0x2102395: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210239a: mov    rdi,rsp
    0x210239d: mov    rsi,r13
    0x21023a0: mov    rdx,rbp
    0x21023a3: mov    rcx,r13
    0x21023a6: call   1ed6eb0 <GameCore::AI::Lists::Factory::MakeCivilizationQuery(char const*, char const*, char const*)@plt>
    0x21023ab: mov    rax,QWORD PTR [rsp]
    0x21023af: mov    QWORD PTR [rsp],0x0
    0x21023b7: mov    rdi,QWORD PTR [rbx+0x8]
    0x21023bb: mov    QWORD PTR [rbx+0x8],rax
    0x21023bf: test   rdi,rdi
    0x21023c2: je     21023c9
    0x21023c4: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21023c9: mov    rdi,QWORD PTR [rsp]
    0x21023cd: mov    QWORD PTR [rsp],0x0
    0x21023d5: test   rdi,rdi
    0x21023d8: je     21023df
    0x21023da: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21023df: mov    rdi,rsp
    0x21023e2: mov    rsi,r13
    0x21023e5: mov    rdx,rbp
    0x21023e8: mov    rcx,r13
    0x21023eb: call   1e88ff0 <GameCore::AI::Lists::Factory::MakeAgendaQuery(char const*, char const*, char const*)@plt>
    0x21023f0: mov    rax,QWORD PTR [rsp]
    0x21023f4: mov    QWORD PTR [rsp],0x0
    0x21023fc: mov    rdi,QWORD PTR [rbx+0x10]
    0x2102400: mov    QWORD PTR [rbx+0x10],rax
    0x2102404: test   rdi,rdi
    0x2102407: je     210240e
    0x2102409: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210240e: mov    rdi,QWORD PTR [rsp]
    0x2102412: mov    QWORD PTR [rsp],0x0
    0x210241a: test   rdi,rdi
    0x210241d: je     2102424
    0x210241f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102424: mov    rdi,rsp
    0x2102427: mov    rsi,r13
    0x210242a: mov    rdx,rbp
    0x210242d: mov    rcx,r13
    0x2102430: call   1e9b210 <GameCore::AI::Lists::Factory::MakeListQuery(char const*, char const*, char const*)@plt>
    0x2102435: mov    rax,QWORD PTR [rsp]
    0x2102439: mov    QWORD PTR [rsp],0x0
    0x2102441: mov    rdi,QWORD PTR [rbx+0x18]
    0x2102445: mov    QWORD PTR [rbx+0x18],rax
    0x2102449: test   rdi,rdi
    0x210244c: je     2102453
    0x210244e: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102453: mov    rdi,QWORD PTR [rsp]
    0x2102457: mov    QWORD PTR [rsp],0x0
    0x210245f: test   rdi,rdi
    0x2102462: je     2102469
    0x2102464: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102469: mov    al,BYTE PTR [r12]
    0x210246d: mov    BYTE PTR [rbx+0x140],al
    0x2102473: mov    rdi,rbx
    0x2102476: sub    rdi,0xffffffffffffff80
    0x210247a: mov    rsi,rsp
    0x210247d: call   1e75a70 <std::__1::function<void (Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&)>& std::__1::function<void (Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&)>::operator=<GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&)#1}, void>(GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&)#1}&&)@plt>
    0x2102482: lea    rdi,[rbx+0xb0]
    0x2102489: mov    rsi,rsp
    0x210248c: call   1f2e350 <std::__1::function<bool (Database::IDatabaseQuery1*)>& std::__1::function<bool (Database::IDatabaseQuery1*)>::operator=<GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}, void>(GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}&&)@plt>
    0x2102491: lea    rdi,[rbx+0xe0]
    0x2102498: mov    rsi,rsp
    0x210249b: call   1e50830 <std::__1::function<void (Database::IDatabaseQuery1*, bool&, bool)>& std::__1::function<void (Database::IDatabaseQuery1*, bool&, bool)>::operator=<GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, bool&, bool)#1}, void>(GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, bool&, bool)#1}&&)@plt>
    0x21024a0: mov    QWORD PTR [rsp],r15
    0x21024a4: lea    rdi,[rbx+0x20]
    0x21024a8: mov    rsi,rsp
    0x21024ab: call   1f3c920 <std::__1::function<int ()>& std::__1::function<int ()>::operator=<GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}, void>(GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}&&)@plt>
    0x21024b0: mov    QWORD PTR [rsp],r15
    0x21024b4: lea    rdi,[rbx+0x50]
    0x21024b8: mov    rsi,rsp
    0x21024bb: call   1f7b9f0 <std::__1::function<int (int)>& std::__1::function<int (int)>::operator=<GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}, void>(GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}&&)@plt>
    0x21024c0: add    rbx,0x110
    0x21024c7: mov    rdi,rbx
    0x21024ca: mov    rsi,r14
    0x21024cd: call   1e5ca50 <std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::operator=(std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)> const&)@plt>
    0x21024d2: add    rsp,0x8
    0x21024d6: pop    rbx
    0x21024d7: pop    r12
    0x21024d9: pop    r13
    0x21024db: pop    r14
    0x21024dd: pop    r15
    0x21024df: pop    rbp
    0x21024e0: ret
    */
    throw "TODO: reconstruct 0x2102340";
}
// XP2 pending 0x21024f0
void GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(const char * itemTable, const char * itemColumn, const bool && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & repository, GameCore::AI::Lists::Handler<bool>::LISTFUNC && list) {
    /* XP2 assembly
    0x21024f0: push   rbp
    0x21024f1: push   r15
    0x21024f3: push   r14
    0x21024f5: push   r13
    0x21024f7: push   r12
    0x21024f9: push   rbx
    0x21024fa: push   rax
    0x21024fb: mov    r14,r9
    0x21024fe: mov    r15,r8
    0x2102501: mov    r12,rcx
    0x2102504: mov    rbp,rdx
    0x2102507: mov    r13,rsi
    0x210250a: mov    rbx,rdi
    0x210250d: mov    rdi,rsp
    0x2102510: mov    rcx,r13
    0x2102513: call   1f4ead0 <GameCore::AI::Lists::Factory::MakeLeaderQuery(char const*, char const*, char const*)@plt>
    0x2102518: mov    rax,QWORD PTR [rsp]
    0x210251c: mov    QWORD PTR [rsp],0x0
    0x2102524: mov    rdi,QWORD PTR [rbx]
    0x2102527: mov    QWORD PTR [rbx],rax
    0x210252a: test   rdi,rdi
    0x210252d: je     2102534
    0x210252f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102534: mov    rdi,QWORD PTR [rsp]
    0x2102538: mov    QWORD PTR [rsp],0x0
    0x2102540: test   rdi,rdi
    0x2102543: je     210254a
    0x2102545: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210254a: mov    rdi,rsp
    0x210254d: mov    rsi,r13
    0x2102550: mov    rdx,rbp
    0x2102553: mov    rcx,r13
    0x2102556: call   1ed6eb0 <GameCore::AI::Lists::Factory::MakeCivilizationQuery(char const*, char const*, char const*)@plt>
    0x210255b: mov    rax,QWORD PTR [rsp]
    0x210255f: mov    QWORD PTR [rsp],0x0
    0x2102567: mov    rdi,QWORD PTR [rbx+0x8]
    0x210256b: mov    QWORD PTR [rbx+0x8],rax
    0x210256f: test   rdi,rdi
    0x2102572: je     2102579
    0x2102574: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102579: mov    rdi,QWORD PTR [rsp]
    0x210257d: mov    QWORD PTR [rsp],0x0
    0x2102585: test   rdi,rdi
    0x2102588: je     210258f
    0x210258a: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210258f: mov    rdi,rsp
    0x2102592: mov    rsi,r13
    0x2102595: mov    rdx,rbp
    0x2102598: mov    rcx,r13
    0x210259b: call   1e88ff0 <GameCore::AI::Lists::Factory::MakeAgendaQuery(char const*, char const*, char const*)@plt>
    0x21025a0: mov    rax,QWORD PTR [rsp]
    0x21025a4: mov    QWORD PTR [rsp],0x0
    0x21025ac: mov    rdi,QWORD PTR [rbx+0x10]
    0x21025b0: mov    QWORD PTR [rbx+0x10],rax
    0x21025b4: test   rdi,rdi
    0x21025b7: je     21025be
    0x21025b9: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21025be: mov    rdi,QWORD PTR [rsp]
    0x21025c2: mov    QWORD PTR [rsp],0x0
    0x21025ca: test   rdi,rdi
    0x21025cd: je     21025d4
    0x21025cf: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21025d4: mov    rdi,rsp
    0x21025d7: mov    rsi,r13
    0x21025da: mov    rdx,rbp
    0x21025dd: mov    rcx,r13
    0x21025e0: call   1e9b210 <GameCore::AI::Lists::Factory::MakeListQuery(char const*, char const*, char const*)@plt>
    0x21025e5: mov    rax,QWORD PTR [rsp]
    0x21025e9: mov    QWORD PTR [rsp],0x0
    0x21025f1: mov    rdi,QWORD PTR [rbx+0x18]
    0x21025f5: mov    QWORD PTR [rbx+0x18],rax
    0x21025f9: test   rdi,rdi
    0x21025fc: je     2102603
    0x21025fe: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102603: mov    rdi,QWORD PTR [rsp]
    0x2102607: mov    QWORD PTR [rsp],0x0
    0x210260f: test   rdi,rdi
    0x2102612: je     2102619
    0x2102614: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102619: mov    al,BYTE PTR [r12]
    0x210261d: mov    BYTE PTR [rbx+0x140],al
    0x2102623: mov    rdi,rbx
    0x2102626: sub    rdi,0xffffffffffffff80
    0x210262a: mov    rsi,rsp
    0x210262d: call   1f11e20 <std::__1::function<void (Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&)>& std::__1::function<void (Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&)>::operator=<GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&)#1}, void>(GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&)#1}&&)@plt>
    0x2102632: lea    rdi,[rbx+0xb0]
    0x2102639: mov    rsi,rsp
    0x210263c: call   1e9a2c0 <std::__1::function<bool (Database::IDatabaseQuery1*)>& std::__1::function<bool (Database::IDatabaseQuery1*)>::operator=<GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}, void>(GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}&&)@plt>
    0x2102641: lea    rdi,[rbx+0xe0]
    0x2102648: mov    rsi,rsp
    0x210264b: call   1e56620 <std::__1::function<void (Database::IDatabaseQuery1*, bool&, bool)>& std::__1::function<void (Database::IDatabaseQuery1*, bool&, bool)>::operator=<GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, bool&, bool)#1}, void>(GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, bool&, bool)#1}&&)@plt>
    0x2102650: mov    QWORD PTR [rsp],r15
    0x2102654: lea    rdi,[rbx+0x20]
    0x2102658: mov    rsi,rsp
    0x210265b: call   1e9db90 <std::__1::function<int ()>& std::__1::function<int ()>::operator=<GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}, void>(GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}&&)@plt>
    0x2102660: mov    QWORD PTR [rsp],r15
    0x2102664: lea    rdi,[rbx+0x50]
    0x2102668: mov    rsi,rsp
    0x210266b: call   1f0e680 <std::__1::function<int (int)>& std::__1::function<int (int)>::operator=<GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}, void>(GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}&&)@plt>
    0x2102670: add    rbx,0x110
    0x2102677: mov    rdi,rbx
    0x210267a: mov    rsi,r14
    0x210267d: call   1e5ca50 <std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::operator=(std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)> const&)@plt>
    0x2102682: add    rsp,0x8
    0x2102686: pop    rbx
    0x2102687: pop    r12
    0x2102689: pop    r13
    0x210268b: pop    r14
    0x210268d: pop    r15
    0x210268f: pop    rbp
    0x2102690: ret
    */
    throw "TODO: reconstruct 0x21024f0";
}
// XP2 pending 0x2103d10
void GameCore::AI::Lists::Handler<bool>::Uninitialize() {
    /* XP2 assembly
    0x2103d10: push   rbx
    0x2103d11: mov    rbx,rdi
    0x2103d14: mov    rdi,QWORD PTR [rbx]
    0x2103d17: mov    QWORD PTR [rbx],0x0
    0x2103d1e: test   rdi,rdi
    0x2103d21: je     2103d28
    0x2103d23: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103d28: mov    rdi,QWORD PTR [rbx+0x8]
    0x2103d2c: mov    QWORD PTR [rbx+0x8],0x0
    0x2103d34: test   rdi,rdi
    0x2103d37: je     2103d3e
    0x2103d39: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103d3e: mov    rdi,QWORD PTR [rbx+0x10]
    0x2103d42: mov    QWORD PTR [rbx+0x10],0x0
    0x2103d4a: test   rdi,rdi
    0x2103d4d: je     2103d55
    0x2103d4f: pop    rbx
    0x2103d50: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103d55: pop    rbx
    0x2103d56: ret
    */
    throw "TODO: reconstruct 0x2103d10";
}
// XP2 pending 0x203a940
void GameCore::AI::Lists::Handler<bool>::ExecuteLeaderQuery(GameCore::AI::Lists::Handler<bool>::LIST & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap) {
    /* XP2 assembly
    0x203a940: push   rbp
    0x203a941: push   r15
    0x203a943: push   r14
    0x203a945: push   r13
    0x203a947: push   r12
    0x203a949: push   rbx
    0x203a94a: push   rax
    0x203a94b: mov    r14d,r8d
    0x203a94e: mov    r12,rdx
    0x203a951: mov    QWORD PTR [rsp],rsi
    0x203a955: mov    rbx,rdi
    0x203a958: mov    rdi,QWORD PTR [rbx]
    0x203a95b: test   rdi,rdi
    0x203a95e: je     203abd7
    0x203a964: mov    r15d,ecx
    0x203a967: mov    rax,QWORD PTR [rdi]
    0x203a96a: call   QWORD PTR [rax+0x38]
    0x203a96d: mov    rdi,QWORD PTR [rbx]
    0x203a970: mov    rax,QWORD PTR [rdi]
    0x203a973: mov    esi,0x1
    0x203a978: mov    ecx,0xffffffff
    0x203a97d: mov    rdx,r12
    0x203a980: call   QWORD PTR [rax+0x90]
    0x203a986: mov    rbp,QWORD PTR [rsp]
    0x203a98a: mov    rdi,rbp
    0x203a98d: call   1e1d4e0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x203a992: lea    rdi,[rbx+0x20]
    0x203a996: call   1fb1ba0 <std::__1::function<int ()>::operator()() const@plt>
    0x203a99b: lea    rdx,[rbx+0x140]
    0x203a9a2: mov    rdi,rbp
    0x203a9a5: mov    esi,eax
    0x203a9a7: call   1f250d0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned int, bool const&)@plt>
    0x203a9ac: mov    rdi,rbx
    0x203a9af: sub    rdi,0xffffffffffffff80
    0x203a9b3: mov    rsi,rbp
    0x203a9b6: call   1ec44a0 <std::__1::function<void (Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&)>::operator()(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x203a9bb: mov    rdi,QWORD PTR [rbx]
    0x203a9be: mov    rax,QWORD PTR [rdi]
    0x203a9c1: call   QWORD PTR [rax+0x20]
    0x203a9c4: mov    rdi,QWORD PTR [rbx]
    0x203a9c7: test   al,al
    0x203a9c9: je     203aa97
    0x203a9cf: lea    r12,[rbx+0x50]
    0x203a9d3: lea    r13,[rbx+0xe0]
    0x203a9da: mov    ebp,r15d
    0x203a9dd: nop    DWORD PTR [rax]
    0x203a9e0: mov    rax,QWORD PTR [rdi]
    0x203a9e3: mov    esi,0x6
    0x203a9e8: call   QWORD PTR [rax+0xd0]
    0x203a9ee: cmp    eax,0x5
    0x203a9f1: je     203aa0c
    0x203a9f3: mov    rdi,QWORD PTR [rbx]
    0x203a9f6: mov    rax,QWORD PTR [rdi]
    0x203a9f9: mov    esi,0x6
    0x203a9fe: call   QWORD PTR [rax+0xf8]
    0x203aa04: add    eax,0xffffffff
    0x203aa07: cmp    eax,r14d
    0x203aa0a: jg     203aa81
    0x203aa0c: mov    rdi,QWORD PTR [rbx]
    0x203aa0f: mov    rax,QWORD PTR [rdi]
    0x203aa12: mov    esi,0x7
    0x203aa17: call   QWORD PTR [rax+0xd0]
    0x203aa1d: cmp    eax,0x5
    0x203aa20: je     203aa38
    0x203aa22: mov    rdi,QWORD PTR [rbx]
    0x203aa25: mov    rax,QWORD PTR [rdi]
    0x203aa28: mov    esi,0x7
    0x203aa2d: call   QWORD PTR [rax+0xf8]
    0x203aa33: cmp    eax,r14d
    0x203aa36: jle    203aa81
    0x203aa38: mov    rdi,QWORD PTR [rbx]
    0x203aa3b: mov    rax,QWORD PTR [rdi]
    0x203aa3e: xor    esi,esi
    0x203aa40: call   QWORD PTR [rax+0xf8]
    0x203aa46: test   eax,eax
    0x203aa48: jle    203aa81
    0x203aa4a: mov    rdi,QWORD PTR [rbx]
    0x203aa4d: mov    rax,QWORD PTR [rdi]
    0x203aa50: xor    esi,esi
    0x203aa52: call   QWORD PTR [rax+0xf8]
    0x203aa58: mov    rdi,r12
    0x203aa5b: mov    esi,eax
    0x203aa5d: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x203aa62: mov    r15,QWORD PTR [rbx]
    0x203aa65: movsxd rsi,eax
    0x203aa68: mov    rdi,QWORD PTR [rsp]
    0x203aa6c: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x203aa71: xor    ecx,ecx
    0x203aa73: mov    rdi,r13
    0x203aa76: mov    rsi,r15
    0x203aa79: mov    rdx,rax
    0x203aa7c: call   1e1f4f0 <std::__1::function<void (Database::IDatabaseQuery1*, bool&, bool)>::operator()(Database::IDatabaseQuery1*, bool&, bool) const@plt>
    0x203aa81: mov    rdi,QWORD PTR [rbx]
    0x203aa84: mov    rax,QWORD PTR [rdi]
    0x203aa87: call   QWORD PTR [rax+0x20]
    0x203aa8a: mov    rdi,QWORD PTR [rbx]
    0x203aa8d: test   al,al
    0x203aa8f: jne    203a9e0
    0x203aa95: jmp    203aa9a
    0x203aa97: mov    ebp,r15d
    0x203aa9a: mov    rax,QWORD PTR [rdi]
    0x203aa9d: call   QWORD PTR [rax+0x38]
    0x203aaa0: call   1ec8e20 <GameCore::Definitions::GetCivilizationDefinitions()@plt>
    0x203aaa5: mov    rdi,rax
    0x203aaa8: mov    esi,ebp
    0x203aaaa: call   1fa2d70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::Find(unsigned int) const@plt>
    0x203aaaf: test   rax,rax
    0x203aab2: je     203abd7
    0x203aab8: mov    rdi,rax
    0x203aabb: call   1f72720 <GameCore::Definition::Civilization::GetCivilizationType() const@plt>
    0x203aac0: mov    r15,rax
    0x203aac3: mov    rdi,QWORD PTR [rbx+0x8]
    0x203aac7: mov    rax,QWORD PTR [rdi]
    0x203aaca: call   QWORD PTR [rax+0x38]
    0x203aacd: mov    rdi,QWORD PTR [rbx+0x8]
    0x203aad1: mov    rax,QWORD PTR [rdi]
    0x203aad4: mov    esi,0x1
    0x203aad9: mov    ecx,0xffffffff
    0x203aade: mov    rdx,r15
    0x203aae1: call   QWORD PTR [rax+0x90]
    0x203aae7: mov    rdi,QWORD PTR [rbx+0x8]
    0x203aaeb: mov    rax,QWORD PTR [rdi]
    0x203aaee: call   QWORD PTR [rax+0x20]
    0x203aaf1: mov    rdi,QWORD PTR [rbx+0x8]
    0x203aaf5: test   al,al
    0x203aaf7: je     203abd1
    0x203aafd: lea    r15,[rbx+0x50]
    0x203ab01: lea    r12,[rbx+0xe0]
    0x203ab08: nop    DWORD PTR [rax+rax*1+0x0]
    0x203ab10: mov    rax,QWORD PTR [rdi]
    0x203ab13: mov    esi,0x6
    0x203ab18: call   QWORD PTR [rax+0xd0]
    0x203ab1e: cmp    eax,0x5
    0x203ab21: je     203ab41
    0x203ab23: mov    rdi,QWORD PTR [rbx+0x8]
    0x203ab27: mov    rax,QWORD PTR [rdi]
    0x203ab2a: mov    esi,0x6
    0x203ab2f: call   QWORD PTR [rax+0xf8]
    0x203ab35: add    eax,0xffffffff
    0x203ab38: cmp    eax,r14d
    0x203ab3b: jg     203abd7
    0x203ab41: mov    rdi,QWORD PTR [rbx+0x8]
    0x203ab45: mov    rax,QWORD PTR [rdi]
    0x203ab48: mov    esi,0x7
    0x203ab4d: call   QWORD PTR [rax+0xd0]
    0x203ab53: cmp    eax,0x5
    0x203ab56: je     203ab6f
    0x203ab58: mov    rdi,QWORD PTR [rbx+0x8]
    0x203ab5c: mov    rax,QWORD PTR [rdi]
    0x203ab5f: mov    esi,0x7
    0x203ab64: call   QWORD PTR [rax+0xf8]
    0x203ab6a: cmp    eax,r14d
    0x203ab6d: jle    203abd7
    0x203ab6f: mov    rdi,QWORD PTR [rbx+0x8]
    0x203ab73: mov    rax,QWORD PTR [rdi]
    0x203ab76: xor    esi,esi
    0x203ab78: call   QWORD PTR [rax+0xf8]
    0x203ab7e: test   eax,eax
    0x203ab80: jle    203abbb
    0x203ab82: mov    rdi,QWORD PTR [rbx+0x8]
    0x203ab86: mov    rax,QWORD PTR [rdi]
    0x203ab89: xor    esi,esi
    0x203ab8b: call   QWORD PTR [rax+0xf8]
    0x203ab91: mov    rdi,r15
    0x203ab94: mov    esi,eax
    0x203ab96: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x203ab9b: mov    rbp,QWORD PTR [rbx+0x8]
    0x203ab9f: movsxd rsi,eax
    0x203aba2: mov    rdi,QWORD PTR [rsp]
    0x203aba6: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x203abab: xor    ecx,ecx
    0x203abad: mov    rdi,r12
    0x203abb0: mov    rsi,rbp
    0x203abb3: mov    rdx,rax
    0x203abb6: call   1e1f4f0 <std::__1::function<void (Database::IDatabaseQuery1*, bool&, bool)>::operator()(Database::IDatabaseQuery1*, bool&, bool) const@plt>
    0x203abbb: mov    rdi,QWORD PTR [rbx+0x8]
    0x203abbf: mov    rax,QWORD PTR [rdi]
    0x203abc2: call   QWORD PTR [rax+0x20]
    0x203abc5: mov    rdi,QWORD PTR [rbx+0x8]
    0x203abc9: test   al,al
    0x203abcb: jne    203ab10
    0x203abd1: mov    rax,QWORD PTR [rdi]
    0x203abd4: call   QWORD PTR [rax+0x38]
    0x203abd7: add    rsp,0x8
    0x203abdb: pop    rbx
    0x203abdc: pop    r12
    0x203abde: pop    r13
    0x203abe0: pop    r14
    0x203abe2: pop    r15
    0x203abe4: pop    rbp
    0x203abe5: ret
    */
    throw "TODO: reconstruct 0x203a940";
}
// XP2 pending 0x203b170
void GameCore::AI::Lists::Handler<bool>::ExecuteAgendaQuery(GameCore::AI::Lists::Handler<bool>::LIST & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap) {
    /* XP2 assembly
    0x203b170: push   rbp
    0x203b171: push   r15
    0x203b173: push   r14
    0x203b175: push   r13
    0x203b177: push   r12
    0x203b179: push   rbx
    0x203b17a: push   rax
    0x203b17b: mov    r13d,ecx
    0x203b17e: mov    ebp,edx
    0x203b180: mov    r14,rsi
    0x203b183: mov    rbx,rdi
    0x203b186: cmp    ebp,0xffffffff
    0x203b189: je     203b2c6
    0x203b18f: mov    rax,QWORD PTR [rbx+0x10]
    0x203b193: test   rax,rax
    0x203b196: je     203b2c6
    0x203b19c: call   1ef1980 <GameCore::Definitions::GetAgendaDefinitions()@plt>
    0x203b1a1: mov    rdi,rax
    0x203b1a4: mov    esi,ebp
    0x203b1a6: call   1eeb8a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::At(unsigned int) const@plt>
    0x203b1ab: mov    rdi,rax
    0x203b1ae: call   1f2f490 <GameCore::Definition::Agenda::GetAgendaType() const@plt>
    0x203b1b3: mov    rbp,rax
    0x203b1b6: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b1ba: mov    rax,QWORD PTR [rdi]
    0x203b1bd: call   QWORD PTR [rax+0x38]
    0x203b1c0: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b1c4: mov    rax,QWORD PTR [rdi]
    0x203b1c7: mov    esi,0x1
    0x203b1cc: mov    ecx,0xffffffff
    0x203b1d1: mov    rdx,rbp
    0x203b1d4: call   QWORD PTR [rax+0x90]
    0x203b1da: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b1de: mov    rax,QWORD PTR [rdi]
    0x203b1e1: call   QWORD PTR [rax+0x20]
    0x203b1e4: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b1e8: test   al,al
    0x203b1ea: je     203b2c0
    0x203b1f0: lea    r15,[rbx+0x50]
    0x203b1f4: lea    r12,[rbx+0xe0]
    0x203b1fb: nop    DWORD PTR [rax+rax*1+0x0]
    0x203b200: mov    rax,QWORD PTR [rdi]
    0x203b203: mov    esi,0x6
    0x203b208: call   QWORD PTR [rax+0xd0]
    0x203b20e: cmp    eax,0x5
    0x203b211: je     203b231
    0x203b213: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b217: mov    rax,QWORD PTR [rdi]
    0x203b21a: mov    esi,0x6
    0x203b21f: call   QWORD PTR [rax+0xf8]
    0x203b225: add    eax,0xffffffff
    0x203b228: cmp    eax,r13d
    0x203b22b: jg     203b2c6
    0x203b231: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b235: mov    rax,QWORD PTR [rdi]
    0x203b238: mov    esi,0x7
    0x203b23d: call   QWORD PTR [rax+0xd0]
    0x203b243: cmp    eax,0x5
    0x203b246: je     203b25f
    0x203b248: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b24c: mov    rax,QWORD PTR [rdi]
    0x203b24f: mov    esi,0x7
    0x203b254: call   QWORD PTR [rax+0xf8]
    0x203b25a: cmp    eax,r13d
    0x203b25d: jle    203b2c6
    0x203b25f: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b263: mov    rax,QWORD PTR [rdi]
    0x203b266: xor    esi,esi
    0x203b268: call   QWORD PTR [rax+0xf8]
    0x203b26e: test   eax,eax
    0x203b270: jle    203b2aa
    0x203b272: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b276: mov    rax,QWORD PTR [rdi]
    0x203b279: xor    esi,esi
    0x203b27b: call   QWORD PTR [rax+0xf8]
    0x203b281: mov    rdi,r15
    0x203b284: mov    esi,eax
    0x203b286: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x203b28b: mov    rbp,QWORD PTR [rbx+0x10]
    0x203b28f: movsxd rsi,eax
    0x203b292: mov    rdi,r14
    0x203b295: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x203b29a: xor    ecx,ecx
    0x203b29c: mov    rdi,r12
    0x203b29f: mov    rsi,rbp
    0x203b2a2: mov    rdx,rax
    0x203b2a5: call   1e1f4f0 <std::__1::function<void (Database::IDatabaseQuery1*, bool&, bool)>::operator()(Database::IDatabaseQuery1*, bool&, bool) const@plt>
    0x203b2aa: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b2ae: mov    rax,QWORD PTR [rdi]
    0x203b2b1: call   QWORD PTR [rax+0x20]
    0x203b2b4: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b2b8: test   al,al
    0x203b2ba: jne    203b200
    0x203b2c0: mov    rax,QWORD PTR [rdi]
    0x203b2c3: call   QWORD PTR [rax+0x38]
    0x203b2c6: add    rsp,0x8
    0x203b2ca: pop    rbx
    0x203b2cb: pop    r12
    0x203b2cd: pop    r13
    0x203b2cf: pop    r14
    0x203b2d1: pop    r15
    0x203b2d3: pop    rbp
    0x203b2d4: ret
    */
    throw "TODO: reconstruct 0x203b170";
}
// XP2 pending 0x21dd940
void GameCore::AI::Lists::Handler<bool>::AddListDirectly(const char * listName, GameCore::Player::Instance & player, GameCore::HandicapTypes handicap, bool removeValue) {
    /* XP2 assembly
    0x21dd940: push   rbp
    0x21dd941: push   r15
    0x21dd943: push   r14
    0x21dd945: push   r13
    0x21dd947: push   r12
    0x21dd949: push   rbx
    0x21dd94a: push   rax
    0x21dd94b: mov    r13d,r8d
    0x21dd94e: mov    r15d,ecx
    0x21dd951: mov    rbp,rsi
    0x21dd954: mov    rbx,rdi
    0x21dd957: cmp    QWORD PTR [rbx+0x130],0x0
    0x21dd95f: je     21ddab4
    0x21dd965: test   rbp,rbp
    0x21dd968: je     21ddab4
    0x21dd96e: mov    rax,QWORD PTR [rbx+0x18]
    0x21dd972: test   rax,rax
    0x21dd975: je     21ddab4
    0x21dd97b: lea    rdi,[rbx+0x110]
    0x21dd982: mov    rsi,rdx
    0x21dd985: call   1ed9c80 <std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::operator()(GameCore::Player::Instance&) const@plt>
    0x21dd98a: mov    r14,rax
    0x21dd98d: mov    rdi,r14
    0x21dd990: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21dd995: test   eax,eax
    0x21dd997: je     21ddab4
    0x21dd99d: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dd9a1: mov    rax,QWORD PTR [rdi]
    0x21dd9a4: call   QWORD PTR [rax+0x38]
    0x21dd9a7: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dd9ab: mov    rax,QWORD PTR [rdi]
    0x21dd9ae: mov    esi,0x1
    0x21dd9b3: mov    ecx,0xffffffff
    0x21dd9b8: mov    rdx,rbp
    0x21dd9bb: call   QWORD PTR [rax+0x90]
    0x21dd9c1: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dd9c5: mov    rax,QWORD PTR [rdi]
    0x21dd9c8: call   QWORD PTR [rax+0x20]
    0x21dd9cb: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dd9cf: test   al,al
    0x21dd9d1: je     21ddaae
    0x21dd9d7: lea    rax,[rbx+0x50]
    0x21dd9db: mov    QWORD PTR [rsp],rax
    0x21dd9df: lea    r12,[rbx+0xe0]
    0x21dd9e6: movzx  r13d,r13b
    0x21dd9ea: nop    WORD PTR [rax+rax*1+0x0]
    0x21dd9f0: mov    rax,QWORD PTR [rdi]
    0x21dd9f3: mov    esi,0x6
    0x21dd9f8: call   QWORD PTR [rax+0xd0]
    0x21dd9fe: cmp    eax,0x5
    0x21dda01: je     21dda1d
    0x21dda03: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dda07: mov    rax,QWORD PTR [rdi]
    0x21dda0a: mov    esi,0x6
    0x21dda0f: call   QWORD PTR [rax+0xf8]
    0x21dda15: add    eax,0xffffffff
    0x21dda18: cmp    eax,r15d
    0x21dda1b: jg     21dda98
    0x21dda1d: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dda21: mov    rax,QWORD PTR [rdi]
    0x21dda24: mov    esi,0x7
    0x21dda29: call   QWORD PTR [rax+0xd0]
    0x21dda2f: cmp    eax,0x5
    0x21dda32: je     21dda4b
    0x21dda34: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dda38: mov    rax,QWORD PTR [rdi]
    0x21dda3b: mov    esi,0x7
    0x21dda40: call   QWORD PTR [rax+0xf8]
    0x21dda46: cmp    eax,r15d
    0x21dda49: jle    21dda98
    0x21dda4b: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dda4f: mov    rax,QWORD PTR [rdi]
    0x21dda52: xor    esi,esi
    0x21dda54: call   QWORD PTR [rax+0xf8]
    0x21dda5a: test   eax,eax
    0x21dda5c: jle    21dda98
    0x21dda5e: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dda62: mov    rax,QWORD PTR [rdi]
    0x21dda65: xor    esi,esi
    0x21dda67: call   QWORD PTR [rax+0xf8]
    0x21dda6d: mov    rdi,QWORD PTR [rsp]
    0x21dda71: mov    esi,eax
    0x21dda73: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x21dda78: mov    rbp,QWORD PTR [rbx+0x18]
    0x21dda7c: movsxd rsi,eax
    0x21dda7f: mov    rdi,r14
    0x21dda82: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21dda87: mov    rdi,r12
    0x21dda8a: mov    rsi,rbp
    0x21dda8d: mov    rdx,rax
    0x21dda90: mov    ecx,r13d
    0x21dda93: call   1e1f4f0 <std::__1::function<void (Database::IDatabaseQuery1*, bool&, bool)>::operator()(Database::IDatabaseQuery1*, bool&, bool) const@plt>
    0x21dda98: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dda9c: mov    rax,QWORD PTR [rdi]
    0x21dda9f: call   QWORD PTR [rax+0x20]
    0x21ddaa2: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddaa6: test   al,al
    0x21ddaa8: jne    21dd9f0
    0x21ddaae: mov    rax,QWORD PTR [rdi]
    0x21ddab1: call   QWORD PTR [rax+0x38]
    0x21ddab4: add    rsp,0x8
    0x21ddab8: pop    rbx
    0x21ddab9: pop    r12
    0x21ddabb: pop    r13
    0x21ddabd: pop    r14
    0x21ddabf: pop    r15
    0x21ddac1: pop    rbp
    0x21ddac2: ret
    */
    throw "TODO: reconstruct 0x21dd940";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Lists::Handler<int>
// XP2 pending 0x2101400
GameCore::AI::Lists::Handler<int>::~Handler() {
    /* XP2 assembly
    0x2101400: push   rbx
    0x2101401: mov    rbx,rdi
    0x2101404: lea    rdi,[rbx+0x110]
    0x210140b: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x2101410: lea    rdi,[rbx+0xe0]
    0x2101417: call   1f523c0 <std::__1::function<void (Database::IDatabaseQuery1*, int&, bool)>::~function()@plt>
    0x210141c: lea    rdi,[rbx+0xb0]
    0x2101423: call   1e17150 <std::__1::function<int (Database::IDatabaseQuery1*)>::~function()@plt>
    0x2101428: mov    rdi,rbx
    0x210142b: sub    rdi,0xffffffffffffff80
    0x210142f: call   1f72330 <std::__1::function<void (Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)>::~function()@plt>
    0x2101434: lea    rdi,[rbx+0x50]
    0x2101438: call   1f23a70 <std::__1::function<int (int)>::~function()@plt>
    0x210143d: lea    rdi,[rbx+0x20]
    0x2101441: call   1ea3450 <std::__1::function<int ()>::~function()@plt>
    0x2101446: mov    rdi,QWORD PTR [rbx+0x18]
    0x210144a: mov    QWORD PTR [rbx+0x18],0x0
    0x2101452: test   rdi,rdi
    0x2101455: je     210145c
    0x2101457: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210145c: mov    rdi,QWORD PTR [rbx+0x10]
    0x2101460: mov    QWORD PTR [rbx+0x10],0x0
    0x2101468: test   rdi,rdi
    0x210146b: je     2101472
    0x210146d: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101472: mov    rdi,QWORD PTR [rbx+0x8]
    0x2101476: mov    QWORD PTR [rbx+0x8],0x0
    0x210147e: test   rdi,rdi
    0x2101481: je     2101488
    0x2101483: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101488: mov    rdi,QWORD PTR [rbx]
    0x210148b: mov    QWORD PTR [rbx],0x0
    0x2101492: test   rdi,rdi
    0x2101495: je     210149d
    0x2101497: pop    rbx
    0x2101498: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210149d: pop    rbx
    0x210149e: ret
    */
    throw "TODO: reconstruct 0x2101400";
}
// XP2 pending 0x2100d40
GameCore::AI::Lists::Handler<int>::Handler() {
    /* XP2 assembly
    0x2100d40: mov    QWORD PTR [rdi+0x40],0x0
    0x2100d48: mov    QWORD PTR [rdi+0x70],0x0
    0x2100d50: mov    QWORD PTR [rdi+0xa0],0x0
    0x2100d5b: mov    QWORD PTR [rdi+0xd0],0x0
    0x2100d66: mov    QWORD PTR [rdi+0x100],0x0
    0x2100d71: mov    QWORD PTR [rdi+0x130],0x0
    0x2100d7c: xorps  xmm0,xmm0
    0x2100d7f: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2100d83: movups XMMWORD PTR [rdi],xmm0
    0x2100d86: ret
    */
    throw "TODO: reconstruct 0x2100d40";
}
// XP2 pending 0x2103d60
void GameCore::AI::Lists::Handler<int>::Uninitialize() {
    /* XP2 assembly
    0x2103d60: push   rbx
    0x2103d61: mov    rbx,rdi
    0x2103d64: mov    rdi,QWORD PTR [rbx]
    0x2103d67: mov    QWORD PTR [rbx],0x0
    0x2103d6e: test   rdi,rdi
    0x2103d71: je     2103d78
    0x2103d73: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103d78: mov    rdi,QWORD PTR [rbx+0x8]
    0x2103d7c: mov    QWORD PTR [rbx+0x8],0x0
    0x2103d84: test   rdi,rdi
    0x2103d87: je     2103d8e
    0x2103d89: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103d8e: mov    rdi,QWORD PTR [rbx+0x10]
    0x2103d92: mov    QWORD PTR [rbx+0x10],0x0
    0x2103d9a: test   rdi,rdi
    0x2103d9d: je     2103da5
    0x2103d9f: pop    rbx
    0x2103da0: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103da5: pop    rbx
    0x2103da6: ret
    */
    throw "TODO: reconstruct 0x2103d60";
}
// XP2 pending 0x203ac30
void GameCore::AI::Lists::Handler<int>::ExecuteLeaderQuery(GameCore::AI::Lists::Handler<int>::LIST & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap) {
    /* XP2 assembly
    0x203ac30: push   rbp
    0x203ac31: push   r15
    0x203ac33: push   r14
    0x203ac35: push   r13
    0x203ac37: push   r12
    0x203ac39: push   rbx
    0x203ac3a: push   rax
    0x203ac3b: mov    r14d,r8d
    0x203ac3e: mov    r12,rdx
    0x203ac41: mov    QWORD PTR [rsp],rsi
    0x203ac45: mov    rbx,rdi
    0x203ac48: mov    rdi,QWORD PTR [rbx]
    0x203ac4b: test   rdi,rdi
    0x203ac4e: je     203aec7
    0x203ac54: mov    r15d,ecx
    0x203ac57: mov    rax,QWORD PTR [rdi]
    0x203ac5a: call   QWORD PTR [rax+0x38]
    0x203ac5d: mov    rdi,QWORD PTR [rbx]
    0x203ac60: mov    rax,QWORD PTR [rdi]
    0x203ac63: mov    esi,0x1
    0x203ac68: mov    ecx,0xffffffff
    0x203ac6d: mov    rdx,r12
    0x203ac70: call   QWORD PTR [rax+0x90]
    0x203ac76: mov    rbp,QWORD PTR [rsp]
    0x203ac7a: mov    rdi,rbp
    0x203ac7d: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x203ac82: lea    rdi,[rbx+0x20]
    0x203ac86: call   1fb1ba0 <std::__1::function<int ()>::operator()() const@plt>
    0x203ac8b: lea    rdx,[rbx+0x140]
    0x203ac92: mov    rdi,rbp
    0x203ac95: mov    esi,eax
    0x203ac97: call   1f88220 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned int, int const&)@plt>
    0x203ac9c: mov    rdi,rbx
    0x203ac9f: sub    rdi,0xffffffffffffff80
    0x203aca3: mov    rsi,rbp
    0x203aca6: call   1e2f260 <std::__1::function<void (Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)>::operator()(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x203acab: mov    rdi,QWORD PTR [rbx]
    0x203acae: mov    rax,QWORD PTR [rdi]
    0x203acb1: call   QWORD PTR [rax+0x20]
    0x203acb4: mov    rdi,QWORD PTR [rbx]
    0x203acb7: test   al,al
    0x203acb9: je     203ad87
    0x203acbf: lea    r12,[rbx+0x50]
    0x203acc3: lea    r13,[rbx+0xe0]
    0x203acca: mov    ebp,r15d
    0x203accd: nop    DWORD PTR [rax]
    0x203acd0: mov    rax,QWORD PTR [rdi]
    0x203acd3: mov    esi,0x6
    0x203acd8: call   QWORD PTR [rax+0xd0]
    0x203acde: cmp    eax,0x5
    0x203ace1: je     203acfc
    0x203ace3: mov    rdi,QWORD PTR [rbx]
    0x203ace6: mov    rax,QWORD PTR [rdi]
    0x203ace9: mov    esi,0x6
    0x203acee: call   QWORD PTR [rax+0xf8]
    0x203acf4: add    eax,0xffffffff
    0x203acf7: cmp    eax,r14d
    0x203acfa: jg     203ad71
    0x203acfc: mov    rdi,QWORD PTR [rbx]
    0x203acff: mov    rax,QWORD PTR [rdi]
    0x203ad02: mov    esi,0x7
    0x203ad07: call   QWORD PTR [rax+0xd0]
    0x203ad0d: cmp    eax,0x5
    0x203ad10: je     203ad28
    0x203ad12: mov    rdi,QWORD PTR [rbx]
    0x203ad15: mov    rax,QWORD PTR [rdi]
    0x203ad18: mov    esi,0x7
    0x203ad1d: call   QWORD PTR [rax+0xf8]
    0x203ad23: cmp    eax,r14d
    0x203ad26: jle    203ad71
    0x203ad28: mov    rdi,QWORD PTR [rbx]
    0x203ad2b: mov    rax,QWORD PTR [rdi]
    0x203ad2e: xor    esi,esi
    0x203ad30: call   QWORD PTR [rax+0xf8]
    0x203ad36: test   eax,eax
    0x203ad38: jle    203ad71
    0x203ad3a: mov    rdi,QWORD PTR [rbx]
    0x203ad3d: mov    rax,QWORD PTR [rdi]
    0x203ad40: xor    esi,esi
    0x203ad42: call   QWORD PTR [rax+0xf8]
    0x203ad48: mov    rdi,r12
    0x203ad4b: mov    esi,eax
    0x203ad4d: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x203ad52: mov    r15,QWORD PTR [rbx]
    0x203ad55: movsxd rsi,eax
    0x203ad58: mov    rdi,QWORD PTR [rsp]
    0x203ad5c: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x203ad61: xor    ecx,ecx
    0x203ad63: mov    rdi,r13
    0x203ad66: mov    rsi,r15
    0x203ad69: mov    rdx,rax
    0x203ad6c: call   1f02ef0 <std::__1::function<void (Database::IDatabaseQuery1*, int&, bool)>::operator()(Database::IDatabaseQuery1*, int&, bool) const@plt>
    0x203ad71: mov    rdi,QWORD PTR [rbx]
    0x203ad74: mov    rax,QWORD PTR [rdi]
    0x203ad77: call   QWORD PTR [rax+0x20]
    0x203ad7a: mov    rdi,QWORD PTR [rbx]
    0x203ad7d: test   al,al
    0x203ad7f: jne    203acd0
    0x203ad85: jmp    203ad8a
    0x203ad87: mov    ebp,r15d
    0x203ad8a: mov    rax,QWORD PTR [rdi]
    0x203ad8d: call   QWORD PTR [rax+0x38]
    0x203ad90: call   1ec8e20 <GameCore::Definitions::GetCivilizationDefinitions()@plt>
    0x203ad95: mov    rdi,rax
    0x203ad98: mov    esi,ebp
    0x203ad9a: call   1fa2d70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::Find(unsigned int) const@plt>
    0x203ad9f: test   rax,rax
    0x203ada2: je     203aec7
    0x203ada8: mov    rdi,rax
    0x203adab: call   1f72720 <GameCore::Definition::Civilization::GetCivilizationType() const@plt>
    0x203adb0: mov    r15,rax
    0x203adb3: mov    rdi,QWORD PTR [rbx+0x8]
    0x203adb7: mov    rax,QWORD PTR [rdi]
    0x203adba: call   QWORD PTR [rax+0x38]
    0x203adbd: mov    rdi,QWORD PTR [rbx+0x8]
    0x203adc1: mov    rax,QWORD PTR [rdi]
    0x203adc4: mov    esi,0x1
    0x203adc9: mov    ecx,0xffffffff
    0x203adce: mov    rdx,r15
    0x203add1: call   QWORD PTR [rax+0x90]
    0x203add7: mov    rdi,QWORD PTR [rbx+0x8]
    0x203addb: mov    rax,QWORD PTR [rdi]
    0x203adde: call   QWORD PTR [rax+0x20]
    0x203ade1: mov    rdi,QWORD PTR [rbx+0x8]
    0x203ade5: test   al,al
    0x203ade7: je     203aec1
    0x203aded: lea    r15,[rbx+0x50]
    0x203adf1: lea    r12,[rbx+0xe0]
    0x203adf8: nop    DWORD PTR [rax+rax*1+0x0]
    0x203ae00: mov    rax,QWORD PTR [rdi]
    0x203ae03: mov    esi,0x6
    0x203ae08: call   QWORD PTR [rax+0xd0]
    0x203ae0e: cmp    eax,0x5
    0x203ae11: je     203ae31
    0x203ae13: mov    rdi,QWORD PTR [rbx+0x8]
    0x203ae17: mov    rax,QWORD PTR [rdi]
    0x203ae1a: mov    esi,0x6
    0x203ae1f: call   QWORD PTR [rax+0xf8]
    0x203ae25: add    eax,0xffffffff
    0x203ae28: cmp    eax,r14d
    0x203ae2b: jg     203aec7
    0x203ae31: mov    rdi,QWORD PTR [rbx+0x8]
    0x203ae35: mov    rax,QWORD PTR [rdi]
    0x203ae38: mov    esi,0x7
    0x203ae3d: call   QWORD PTR [rax+0xd0]
    0x203ae43: cmp    eax,0x5
    0x203ae46: je     203ae5f
    0x203ae48: mov    rdi,QWORD PTR [rbx+0x8]
    0x203ae4c: mov    rax,QWORD PTR [rdi]
    0x203ae4f: mov    esi,0x7
    0x203ae54: call   QWORD PTR [rax+0xf8]
    0x203ae5a: cmp    eax,r14d
    0x203ae5d: jle    203aec7
    0x203ae5f: mov    rdi,QWORD PTR [rbx+0x8]
    0x203ae63: mov    rax,QWORD PTR [rdi]
    0x203ae66: xor    esi,esi
    0x203ae68: call   QWORD PTR [rax+0xf8]
    0x203ae6e: test   eax,eax
    0x203ae70: jle    203aeab
    0x203ae72: mov    rdi,QWORD PTR [rbx+0x8]
    0x203ae76: mov    rax,QWORD PTR [rdi]
    0x203ae79: xor    esi,esi
    0x203ae7b: call   QWORD PTR [rax+0xf8]
    0x203ae81: mov    rdi,r15
    0x203ae84: mov    esi,eax
    0x203ae86: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x203ae8b: mov    rbp,QWORD PTR [rbx+0x8]
    0x203ae8f: movsxd rsi,eax
    0x203ae92: mov    rdi,QWORD PTR [rsp]
    0x203ae96: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x203ae9b: xor    ecx,ecx
    0x203ae9d: mov    rdi,r12
    0x203aea0: mov    rsi,rbp
    0x203aea3: mov    rdx,rax
    0x203aea6: call   1f02ef0 <std::__1::function<void (Database::IDatabaseQuery1*, int&, bool)>::operator()(Database::IDatabaseQuery1*, int&, bool) const@plt>
    0x203aeab: mov    rdi,QWORD PTR [rbx+0x8]
    0x203aeaf: mov    rax,QWORD PTR [rdi]
    0x203aeb2: call   QWORD PTR [rax+0x20]
    0x203aeb5: mov    rdi,QWORD PTR [rbx+0x8]
    0x203aeb9: test   al,al
    0x203aebb: jne    203ae00
    0x203aec1: mov    rax,QWORD PTR [rdi]
    0x203aec4: call   QWORD PTR [rax+0x38]
    0x203aec7: add    rsp,0x8
    0x203aecb: pop    rbx
    0x203aecc: pop    r12
    0x203aece: pop    r13
    0x203aed0: pop    r14
    0x203aed2: pop    r15
    0x203aed4: pop    rbp
    0x203aed5: ret
    */
    throw "TODO: reconstruct 0x203ac30";
}
// XP2 pending 0x203b2e0
void GameCore::AI::Lists::Handler<int>::ExecuteAgendaQuery(GameCore::AI::Lists::Handler<int>::LIST & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap) {
    /* XP2 assembly
    0x203b2e0: push   rbp
    0x203b2e1: push   r15
    0x203b2e3: push   r14
    0x203b2e5: push   r13
    0x203b2e7: push   r12
    0x203b2e9: push   rbx
    0x203b2ea: push   rax
    0x203b2eb: mov    r13d,ecx
    0x203b2ee: mov    ebp,edx
    0x203b2f0: mov    r14,rsi
    0x203b2f3: mov    rbx,rdi
    0x203b2f6: cmp    ebp,0xffffffff
    0x203b2f9: je     203b436
    0x203b2ff: mov    rax,QWORD PTR [rbx+0x10]
    0x203b303: test   rax,rax
    0x203b306: je     203b436
    0x203b30c: call   1ef1980 <GameCore::Definitions::GetAgendaDefinitions()@plt>
    0x203b311: mov    rdi,rax
    0x203b314: mov    esi,ebp
    0x203b316: call   1eeb8a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::At(unsigned int) const@plt>
    0x203b31b: mov    rdi,rax
    0x203b31e: call   1f2f490 <GameCore::Definition::Agenda::GetAgendaType() const@plt>
    0x203b323: mov    rbp,rax
    0x203b326: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b32a: mov    rax,QWORD PTR [rdi]
    0x203b32d: call   QWORD PTR [rax+0x38]
    0x203b330: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b334: mov    rax,QWORD PTR [rdi]
    0x203b337: mov    esi,0x1
    0x203b33c: mov    ecx,0xffffffff
    0x203b341: mov    rdx,rbp
    0x203b344: call   QWORD PTR [rax+0x90]
    0x203b34a: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b34e: mov    rax,QWORD PTR [rdi]
    0x203b351: call   QWORD PTR [rax+0x20]
    0x203b354: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b358: test   al,al
    0x203b35a: je     203b430
    0x203b360: lea    r15,[rbx+0x50]
    0x203b364: lea    r12,[rbx+0xe0]
    0x203b36b: nop    DWORD PTR [rax+rax*1+0x0]
    0x203b370: mov    rax,QWORD PTR [rdi]
    0x203b373: mov    esi,0x6
    0x203b378: call   QWORD PTR [rax+0xd0]
    0x203b37e: cmp    eax,0x5
    0x203b381: je     203b3a1
    0x203b383: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b387: mov    rax,QWORD PTR [rdi]
    0x203b38a: mov    esi,0x6
    0x203b38f: call   QWORD PTR [rax+0xf8]
    0x203b395: add    eax,0xffffffff
    0x203b398: cmp    eax,r13d
    0x203b39b: jg     203b436
    0x203b3a1: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b3a5: mov    rax,QWORD PTR [rdi]
    0x203b3a8: mov    esi,0x7
    0x203b3ad: call   QWORD PTR [rax+0xd0]
    0x203b3b3: cmp    eax,0x5
    0x203b3b6: je     203b3cf
    0x203b3b8: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b3bc: mov    rax,QWORD PTR [rdi]
    0x203b3bf: mov    esi,0x7
    0x203b3c4: call   QWORD PTR [rax+0xf8]
    0x203b3ca: cmp    eax,r13d
    0x203b3cd: jle    203b436
    0x203b3cf: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b3d3: mov    rax,QWORD PTR [rdi]
    0x203b3d6: xor    esi,esi
    0x203b3d8: call   QWORD PTR [rax+0xf8]
    0x203b3de: test   eax,eax
    0x203b3e0: jle    203b41a
    0x203b3e2: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b3e6: mov    rax,QWORD PTR [rdi]
    0x203b3e9: xor    esi,esi
    0x203b3eb: call   QWORD PTR [rax+0xf8]
    0x203b3f1: mov    rdi,r15
    0x203b3f4: mov    esi,eax
    0x203b3f6: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x203b3fb: mov    rbp,QWORD PTR [rbx+0x10]
    0x203b3ff: movsxd rsi,eax
    0x203b402: mov    rdi,r14
    0x203b405: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x203b40a: xor    ecx,ecx
    0x203b40c: mov    rdi,r12
    0x203b40f: mov    rsi,rbp
    0x203b412: mov    rdx,rax
    0x203b415: call   1f02ef0 <std::__1::function<void (Database::IDatabaseQuery1*, int&, bool)>::operator()(Database::IDatabaseQuery1*, int&, bool) const@plt>
    0x203b41a: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b41e: mov    rax,QWORD PTR [rdi]
    0x203b421: call   QWORD PTR [rax+0x20]
    0x203b424: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b428: test   al,al
    0x203b42a: jne    203b370
    0x203b430: mov    rax,QWORD PTR [rdi]
    0x203b433: call   QWORD PTR [rax+0x38]
    0x203b436: add    rsp,0x8
    0x203b43a: pop    rbx
    0x203b43b: pop    r12
    0x203b43d: pop    r13
    0x203b43f: pop    r14
    0x203b441: pop    r15
    0x203b443: pop    rbp
    0x203b444: ret
    */
    throw "TODO: reconstruct 0x203b2e0";
}
// XP2 pending 0x21ddc70
void GameCore::AI::Lists::Handler<int>::AddListDirectly(const char * listName, GameCore::Player::Instance & player, GameCore::HandicapTypes handicap, bool removeValue) {
    /* XP2 assembly
    0x21ddc70: push   rbp
    0x21ddc71: push   r15
    0x21ddc73: push   r14
    0x21ddc75: push   r13
    0x21ddc77: push   r12
    0x21ddc79: push   rbx
    0x21ddc7a: push   rax
    0x21ddc7b: mov    r13d,r8d
    0x21ddc7e: mov    r15d,ecx
    0x21ddc81: mov    rbp,rsi
    0x21ddc84: mov    rbx,rdi
    0x21ddc87: cmp    QWORD PTR [rbx+0x130],0x0
    0x21ddc8f: je     21ddde4
    0x21ddc95: test   rbp,rbp
    0x21ddc98: je     21ddde4
    0x21ddc9e: mov    rax,QWORD PTR [rbx+0x18]
    0x21ddca2: test   rax,rax
    0x21ddca5: je     21ddde4
    0x21ddcab: lea    rdi,[rbx+0x110]
    0x21ddcb2: mov    rsi,rdx
    0x21ddcb5: call   1eda9b0 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::operator()(GameCore::Player::Instance&) const@plt>
    0x21ddcba: mov    r14,rax
    0x21ddcbd: mov    rdi,r14
    0x21ddcc0: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21ddcc5: test   eax,eax
    0x21ddcc7: je     21ddde4
    0x21ddccd: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddcd1: mov    rax,QWORD PTR [rdi]
    0x21ddcd4: call   QWORD PTR [rax+0x38]
    0x21ddcd7: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddcdb: mov    rax,QWORD PTR [rdi]
    0x21ddcde: mov    esi,0x1
    0x21ddce3: mov    ecx,0xffffffff
    0x21ddce8: mov    rdx,rbp
    0x21ddceb: call   QWORD PTR [rax+0x90]
    0x21ddcf1: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddcf5: mov    rax,QWORD PTR [rdi]
    0x21ddcf8: call   QWORD PTR [rax+0x20]
    0x21ddcfb: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddcff: test   al,al
    0x21ddd01: je     21dddde
    0x21ddd07: lea    rax,[rbx+0x50]
    0x21ddd0b: mov    QWORD PTR [rsp],rax
    0x21ddd0f: lea    r12,[rbx+0xe0]
    0x21ddd16: movzx  r13d,r13b
    0x21ddd1a: nop    WORD PTR [rax+rax*1+0x0]
    0x21ddd20: mov    rax,QWORD PTR [rdi]
    0x21ddd23: mov    esi,0x6
    0x21ddd28: call   QWORD PTR [rax+0xd0]
    0x21ddd2e: cmp    eax,0x5
    0x21ddd31: je     21ddd4d
    0x21ddd33: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddd37: mov    rax,QWORD PTR [rdi]
    0x21ddd3a: mov    esi,0x6
    0x21ddd3f: call   QWORD PTR [rax+0xf8]
    0x21ddd45: add    eax,0xffffffff
    0x21ddd48: cmp    eax,r15d
    0x21ddd4b: jg     21dddc8
    0x21ddd4d: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddd51: mov    rax,QWORD PTR [rdi]
    0x21ddd54: mov    esi,0x7
    0x21ddd59: call   QWORD PTR [rax+0xd0]
    0x21ddd5f: cmp    eax,0x5
    0x21ddd62: je     21ddd7b
    0x21ddd64: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddd68: mov    rax,QWORD PTR [rdi]
    0x21ddd6b: mov    esi,0x7
    0x21ddd70: call   QWORD PTR [rax+0xf8]
    0x21ddd76: cmp    eax,r15d
    0x21ddd79: jle    21dddc8
    0x21ddd7b: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddd7f: mov    rax,QWORD PTR [rdi]
    0x21ddd82: xor    esi,esi
    0x21ddd84: call   QWORD PTR [rax+0xf8]
    0x21ddd8a: test   eax,eax
    0x21ddd8c: jle    21dddc8
    0x21ddd8e: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddd92: mov    rax,QWORD PTR [rdi]
    0x21ddd95: xor    esi,esi
    0x21ddd97: call   QWORD PTR [rax+0xf8]
    0x21ddd9d: mov    rdi,QWORD PTR [rsp]
    0x21ddda1: mov    esi,eax
    0x21ddda3: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x21ddda8: mov    rbp,QWORD PTR [rbx+0x18]
    0x21dddac: movsxd rsi,eax
    0x21dddaf: mov    rdi,r14
    0x21dddb2: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21dddb7: mov    rdi,r12
    0x21dddba: mov    rsi,rbp
    0x21dddbd: mov    rdx,rax
    0x21dddc0: mov    ecx,r13d
    0x21dddc3: call   1f02ef0 <std::__1::function<void (Database::IDatabaseQuery1*, int&, bool)>::operator()(Database::IDatabaseQuery1*, int&, bool) const@plt>
    0x21dddc8: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dddcc: mov    rax,QWORD PTR [rdi]
    0x21dddcf: call   QWORD PTR [rax+0x20]
    0x21dddd2: mov    rdi,QWORD PTR [rbx+0x18]
    0x21dddd6: test   al,al
    0x21dddd8: jne    21ddd20
    0x21dddde: mov    rax,QWORD PTR [rdi]
    0x21ddde1: call   QWORD PTR [rax+0x38]
    0x21ddde4: add    rsp,0x8
    0x21ddde8: pop    rbx
    0x21ddde9: pop    r12
    0x21dddeb: pop    r13
    0x21ddded: pop    r14
    0x21dddef: pop    r15
    0x21dddf1: pop    rbp
    0x21dddf2: ret
    */
    throw "TODO: reconstruct 0x21ddc70";
}
// XP2 pending 0x2113d00
int GameCore::AI::Lists::Handler<int>::GetRow(Database::IDatabaseQuery1 * query) {
    /* XP2 assembly
    0x2113d00: mov    rax,QWORD PTR [rdi]
    0x2113d03: mov    rax,QWORD PTR [rax+0xf8]
    0x2113d0a: mov    esi,0x5
    0x2113d0f: jmp    rax
    */
    throw "TODO: reconstruct 0x2113d00";
}
// XP2 pending 0x2101c40
void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> >(const char * itemTable, const char * itemColumn, const int && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> & repository, GameCore::AI::Lists::Handler<int>::LISTFUNC && list) {
    /* XP2 assembly
    0x2101c40: push   rbp
    0x2101c41: push   r15
    0x2101c43: push   r14
    0x2101c45: push   r13
    0x2101c47: push   r12
    0x2101c49: push   rbx
    0x2101c4a: push   rax
    0x2101c4b: mov    r14,r9
    0x2101c4e: mov    r15,r8
    0x2101c51: mov    r12,rcx
    0x2101c54: mov    rbp,rdx
    0x2101c57: mov    r13,rsi
    0x2101c5a: mov    rbx,rdi
    0x2101c5d: mov    rdi,rsp
    0x2101c60: mov    rcx,r13
    0x2101c63: call   1f4ead0 <GameCore::AI::Lists::Factory::MakeLeaderQuery(char const*, char const*, char const*)@plt>
    0x2101c68: mov    rax,QWORD PTR [rsp]
    0x2101c6c: mov    QWORD PTR [rsp],0x0
    0x2101c74: mov    rdi,QWORD PTR [rbx]
    0x2101c77: mov    QWORD PTR [rbx],rax
    0x2101c7a: test   rdi,rdi
    0x2101c7d: je     2101c84
    0x2101c7f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101c84: mov    rdi,QWORD PTR [rsp]
    0x2101c88: mov    QWORD PTR [rsp],0x0
    0x2101c90: test   rdi,rdi
    0x2101c93: je     2101c9a
    0x2101c95: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101c9a: mov    rdi,rsp
    0x2101c9d: mov    rsi,r13
    0x2101ca0: mov    rdx,rbp
    0x2101ca3: mov    rcx,r13
    0x2101ca6: call   1ed6eb0 <GameCore::AI::Lists::Factory::MakeCivilizationQuery(char const*, char const*, char const*)@plt>
    0x2101cab: mov    rax,QWORD PTR [rsp]
    0x2101caf: mov    QWORD PTR [rsp],0x0
    0x2101cb7: mov    rdi,QWORD PTR [rbx+0x8]
    0x2101cbb: mov    QWORD PTR [rbx+0x8],rax
    0x2101cbf: test   rdi,rdi
    0x2101cc2: je     2101cc9
    0x2101cc4: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101cc9: mov    rdi,QWORD PTR [rsp]
    0x2101ccd: mov    QWORD PTR [rsp],0x0
    0x2101cd5: test   rdi,rdi
    0x2101cd8: je     2101cdf
    0x2101cda: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101cdf: mov    rdi,rsp
    0x2101ce2: mov    rsi,r13
    0x2101ce5: mov    rdx,rbp
    0x2101ce8: mov    rcx,r13
    0x2101ceb: call   1e88ff0 <GameCore::AI::Lists::Factory::MakeAgendaQuery(char const*, char const*, char const*)@plt>
    0x2101cf0: mov    rax,QWORD PTR [rsp]
    0x2101cf4: mov    QWORD PTR [rsp],0x0
    0x2101cfc: mov    rdi,QWORD PTR [rbx+0x10]
    0x2101d00: mov    QWORD PTR [rbx+0x10],rax
    0x2101d04: test   rdi,rdi
    0x2101d07: je     2101d0e
    0x2101d09: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101d0e: mov    rdi,QWORD PTR [rsp]
    0x2101d12: mov    QWORD PTR [rsp],0x0
    0x2101d1a: test   rdi,rdi
    0x2101d1d: je     2101d24
    0x2101d1f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101d24: mov    rdi,rsp
    0x2101d27: mov    rsi,r13
    0x2101d2a: mov    rdx,rbp
    0x2101d2d: mov    rcx,r13
    0x2101d30: call   1e9b210 <GameCore::AI::Lists::Factory::MakeListQuery(char const*, char const*, char const*)@plt>
    0x2101d35: mov    rax,QWORD PTR [rsp]
    0x2101d39: mov    QWORD PTR [rsp],0x0
    0x2101d41: mov    rdi,QWORD PTR [rbx+0x18]
    0x2101d45: mov    QWORD PTR [rbx+0x18],rax
    0x2101d49: test   rdi,rdi
    0x2101d4c: je     2101d53
    0x2101d4e: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101d53: mov    rdi,QWORD PTR [rsp]
    0x2101d57: mov    QWORD PTR [rsp],0x0
    0x2101d5f: test   rdi,rdi
    0x2101d62: je     2101d69
    0x2101d64: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101d69: mov    eax,DWORD PTR [r12]
    0x2101d6d: mov    DWORD PTR [rbx+0x140],eax
    0x2101d73: mov    rdi,rbx
    0x2101d76: sub    rdi,0xffffffffffffff80
    0x2101d7a: mov    rsi,rsp
    0x2101d7d: call   1e34e20 <std::__1::function<void (Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)>& std::__1::function<void (Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)#1}&&)@plt>
    0x2101d82: lea    rdi,[rbx+0xb0]
    0x2101d89: mov    rsi,rsp
    0x2101d8c: call   1e11c90 <std::__1::function<int (Database::IDatabaseQuery1*)>& std::__1::function<int (Database::IDatabaseQuery1*)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}&&)@plt>
    0x2101d91: lea    rdi,[rbx+0xe0]
    0x2101d98: mov    rsi,rsp
    0x2101d9b: call   1eb6500 <std::__1::function<void (Database::IDatabaseQuery1*, int&, bool)>& std::__1::function<void (Database::IDatabaseQuery1*, int&, bool)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, int&, bool)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, int&, bool)#1}&&)@plt>
    0x2101da0: mov    QWORD PTR [rsp],r15
    0x2101da4: lea    rdi,[rbx+0x20]
    0x2101da8: mov    rsi,rsp
    0x2101dab: call   1e89500 <std::__1::function<int ()>& std::__1::function<int ()>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}&&)@plt>
    0x2101db0: mov    QWORD PTR [rsp],r15
    0x2101db4: lea    rdi,[rbx+0x50]
    0x2101db8: mov    rsi,rsp
    0x2101dbb: call   1f312a0 <std::__1::function<int (int)>& std::__1::function<int (int)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}&&)@plt>
    0x2101dc0: add    rbx,0x110
    0x2101dc7: mov    rdi,rbx
    0x2101dca: mov    rsi,r14
    0x2101dcd: call   1f09370 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::operator=(std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)> const&)@plt>
    0x2101dd2: add    rsp,0x8
    0x2101dd6: pop    rbx
    0x2101dd7: pop    r12
    0x2101dd9: pop    r13
    0x2101ddb: pop    r14
    0x2101ddd: pop    r15
    0x2101ddf: pop    rbp
    0x2101de0: ret
    */
    throw "TODO: reconstruct 0x2101c40";
}
// XP2 pending 0x2101e10
void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> >(const char * itemTable, const char * itemColumn, const int && defaultVal, const GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> & repository, GameCore::AI::Lists::Handler<int>::LISTFUNC && list) {
    /* XP2 assembly
    0x2101e10: push   rbp
    0x2101e11: push   r15
    0x2101e13: push   r14
    0x2101e15: push   r13
    0x2101e17: push   r12
    0x2101e19: push   rbx
    0x2101e1a: push   rax
    0x2101e1b: mov    r14,r9
    0x2101e1e: mov    r15,r8
    0x2101e21: mov    r12,rcx
    0x2101e24: mov    rbp,rdx
    0x2101e27: mov    r13,rsi
    0x2101e2a: mov    rbx,rdi
    0x2101e2d: mov    rdi,rsp
    0x2101e30: mov    rcx,r13
    0x2101e33: call   1f4ead0 <GameCore::AI::Lists::Factory::MakeLeaderQuery(char const*, char const*, char const*)@plt>
    0x2101e38: mov    rax,QWORD PTR [rsp]
    0x2101e3c: mov    QWORD PTR [rsp],0x0
    0x2101e44: mov    rdi,QWORD PTR [rbx]
    0x2101e47: mov    QWORD PTR [rbx],rax
    0x2101e4a: test   rdi,rdi
    0x2101e4d: je     2101e54
    0x2101e4f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101e54: mov    rdi,QWORD PTR [rsp]
    0x2101e58: mov    QWORD PTR [rsp],0x0
    0x2101e60: test   rdi,rdi
    0x2101e63: je     2101e6a
    0x2101e65: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101e6a: mov    rdi,rsp
    0x2101e6d: mov    rsi,r13
    0x2101e70: mov    rdx,rbp
    0x2101e73: mov    rcx,r13
    0x2101e76: call   1ed6eb0 <GameCore::AI::Lists::Factory::MakeCivilizationQuery(char const*, char const*, char const*)@plt>
    0x2101e7b: mov    rax,QWORD PTR [rsp]
    0x2101e7f: mov    QWORD PTR [rsp],0x0
    0x2101e87: mov    rdi,QWORD PTR [rbx+0x8]
    0x2101e8b: mov    QWORD PTR [rbx+0x8],rax
    0x2101e8f: test   rdi,rdi
    0x2101e92: je     2101e99
    0x2101e94: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101e99: mov    rdi,QWORD PTR [rsp]
    0x2101e9d: mov    QWORD PTR [rsp],0x0
    0x2101ea5: test   rdi,rdi
    0x2101ea8: je     2101eaf
    0x2101eaa: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101eaf: mov    rdi,rsp
    0x2101eb2: mov    rsi,r13
    0x2101eb5: mov    rdx,rbp
    0x2101eb8: mov    rcx,r13
    0x2101ebb: call   1e88ff0 <GameCore::AI::Lists::Factory::MakeAgendaQuery(char const*, char const*, char const*)@plt>
    0x2101ec0: mov    rax,QWORD PTR [rsp]
    0x2101ec4: mov    QWORD PTR [rsp],0x0
    0x2101ecc: mov    rdi,QWORD PTR [rbx+0x10]
    0x2101ed0: mov    QWORD PTR [rbx+0x10],rax
    0x2101ed4: test   rdi,rdi
    0x2101ed7: je     2101ede
    0x2101ed9: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101ede: mov    rdi,QWORD PTR [rsp]
    0x2101ee2: mov    QWORD PTR [rsp],0x0
    0x2101eea: test   rdi,rdi
    0x2101eed: je     2101ef4
    0x2101eef: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101ef4: mov    rdi,rsp
    0x2101ef7: mov    rsi,r13
    0x2101efa: mov    rdx,rbp
    0x2101efd: mov    rcx,r13
    0x2101f00: call   1e9b210 <GameCore::AI::Lists::Factory::MakeListQuery(char const*, char const*, char const*)@plt>
    0x2101f05: mov    rax,QWORD PTR [rsp]
    0x2101f09: mov    QWORD PTR [rsp],0x0
    0x2101f11: mov    rdi,QWORD PTR [rbx+0x18]
    0x2101f15: mov    QWORD PTR [rbx+0x18],rax
    0x2101f19: test   rdi,rdi
    0x2101f1c: je     2101f23
    0x2101f1e: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101f23: mov    rdi,QWORD PTR [rsp]
    0x2101f27: mov    QWORD PTR [rsp],0x0
    0x2101f2f: test   rdi,rdi
    0x2101f32: je     2101f39
    0x2101f34: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2101f39: mov    eax,DWORD PTR [r12]
    0x2101f3d: mov    DWORD PTR [rbx+0x140],eax
    0x2101f43: mov    rdi,rbx
    0x2101f46: sub    rdi,0xffffffffffffff80
    0x2101f4a: mov    rsi,rsp
    0x2101f4d: call   1e49f20 <std::__1::function<void (Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)>& std::__1::function<void (Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)#1}&&)@plt>
    0x2101f52: lea    rdi,[rbx+0xb0]
    0x2101f59: mov    rsi,rsp
    0x2101f5c: call   1e44ce0 <std::__1::function<int (Database::IDatabaseQuery1*)>& std::__1::function<int (Database::IDatabaseQuery1*)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}&&)@plt>
    0x2101f61: lea    rdi,[rbx+0xe0]
    0x2101f68: mov    rsi,rsp
    0x2101f6b: call   1f7beb0 <std::__1::function<void (Database::IDatabaseQuery1*, int&, bool)>& std::__1::function<void (Database::IDatabaseQuery1*, int&, bool)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, int&, bool)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, int&, bool)#1}&&)@plt>
    0x2101f70: mov    QWORD PTR [rsp],r15
    0x2101f74: lea    rdi,[rbx+0x20]
    0x2101f78: mov    rsi,rsp
    0x2101f7b: call   1e20230 <std::__1::function<int ()>& std::__1::function<int ()>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}&&)@plt>
    0x2101f80: mov    QWORD PTR [rsp],r15
    0x2101f84: lea    rdi,[rbx+0x50]
    0x2101f88: mov    rsi,rsp
    0x2101f8b: call   1f4d9a0 <std::__1::function<int (int)>& std::__1::function<int (int)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}&&)@plt>
    0x2101f90: add    rbx,0x110
    0x2101f97: mov    rdi,rbx
    0x2101f9a: mov    rsi,r14
    0x2101f9d: call   1f09370 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::operator=(std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)> const&)@plt>
    0x2101fa2: add    rsp,0x8
    0x2101fa6: pop    rbx
    0x2101fa7: pop    r12
    0x2101fa9: pop    r13
    0x2101fab: pop    r14
    0x2101fad: pop    r15
    0x2101faf: pop    rbp
    0x2101fb0: ret
    */
    throw "TODO: reconstruct 0x2101e10";
}
// XP2 pending 0x2101fc0
void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(const char * itemTable, const char * itemColumn, const int && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> & repository, GameCore::AI::Lists::Handler<int>::LISTFUNC && list) {
    /* XP2 assembly
    0x2101fc0: push   rbp
    0x2101fc1: push   r15
    0x2101fc3: push   r14
    0x2101fc5: push   r13
    0x2101fc7: push   r12
    0x2101fc9: push   rbx
    0x2101fca: push   rax
    0x2101fcb: mov    r14,r9
    0x2101fce: mov    r15,r8
    0x2101fd1: mov    r12,rcx
    0x2101fd4: mov    rbp,rdx
    0x2101fd7: mov    r13,rsi
    0x2101fda: mov    rbx,rdi
    0x2101fdd: mov    rdi,rsp
    0x2101fe0: mov    rcx,r13
    0x2101fe3: call   1f4ead0 <GameCore::AI::Lists::Factory::MakeLeaderQuery(char const*, char const*, char const*)@plt>
    0x2101fe8: mov    rax,QWORD PTR [rsp]
    0x2101fec: mov    QWORD PTR [rsp],0x0
    0x2101ff4: mov    rdi,QWORD PTR [rbx]
    0x2101ff7: mov    QWORD PTR [rbx],rax
    0x2101ffa: test   rdi,rdi
    0x2101ffd: je     2102004
    0x2101fff: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102004: mov    rdi,QWORD PTR [rsp]
    0x2102008: mov    QWORD PTR [rsp],0x0
    0x2102010: test   rdi,rdi
    0x2102013: je     210201a
    0x2102015: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210201a: mov    rdi,rsp
    0x210201d: mov    rsi,r13
    0x2102020: mov    rdx,rbp
    0x2102023: mov    rcx,r13
    0x2102026: call   1ed6eb0 <GameCore::AI::Lists::Factory::MakeCivilizationQuery(char const*, char const*, char const*)@plt>
    0x210202b: mov    rax,QWORD PTR [rsp]
    0x210202f: mov    QWORD PTR [rsp],0x0
    0x2102037: mov    rdi,QWORD PTR [rbx+0x8]
    0x210203b: mov    QWORD PTR [rbx+0x8],rax
    0x210203f: test   rdi,rdi
    0x2102042: je     2102049
    0x2102044: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102049: mov    rdi,QWORD PTR [rsp]
    0x210204d: mov    QWORD PTR [rsp],0x0
    0x2102055: test   rdi,rdi
    0x2102058: je     210205f
    0x210205a: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210205f: mov    rdi,rsp
    0x2102062: mov    rsi,r13
    0x2102065: mov    rdx,rbp
    0x2102068: mov    rcx,r13
    0x210206b: call   1e88ff0 <GameCore::AI::Lists::Factory::MakeAgendaQuery(char const*, char const*, char const*)@plt>
    0x2102070: mov    rax,QWORD PTR [rsp]
    0x2102074: mov    QWORD PTR [rsp],0x0
    0x210207c: mov    rdi,QWORD PTR [rbx+0x10]
    0x2102080: mov    QWORD PTR [rbx+0x10],rax
    0x2102084: test   rdi,rdi
    0x2102087: je     210208e
    0x2102089: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210208e: mov    rdi,QWORD PTR [rsp]
    0x2102092: mov    QWORD PTR [rsp],0x0
    0x210209a: test   rdi,rdi
    0x210209d: je     21020a4
    0x210209f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21020a4: mov    rdi,rsp
    0x21020a7: mov    rsi,r13
    0x21020aa: mov    rdx,rbp
    0x21020ad: mov    rcx,r13
    0x21020b0: call   1e9b210 <GameCore::AI::Lists::Factory::MakeListQuery(char const*, char const*, char const*)@plt>
    0x21020b5: mov    rax,QWORD PTR [rsp]
    0x21020b9: mov    QWORD PTR [rsp],0x0
    0x21020c1: mov    rdi,QWORD PTR [rbx+0x18]
    0x21020c5: mov    QWORD PTR [rbx+0x18],rax
    0x21020c9: test   rdi,rdi
    0x21020cc: je     21020d3
    0x21020ce: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21020d3: mov    rdi,QWORD PTR [rsp]
    0x21020d7: mov    QWORD PTR [rsp],0x0
    0x21020df: test   rdi,rdi
    0x21020e2: je     21020e9
    0x21020e4: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21020e9: mov    eax,DWORD PTR [r12]
    0x21020ed: mov    DWORD PTR [rbx+0x140],eax
    0x21020f3: mov    rdi,rbx
    0x21020f6: sub    rdi,0xffffffffffffff80
    0x21020fa: mov    rsi,rsp
    0x21020fd: call   1eda580 <std::__1::function<void (Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)>& std::__1::function<void (Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)#1}&&)@plt>
    0x2102102: lea    rdi,[rbx+0xb0]
    0x2102109: mov    rsi,rsp
    0x210210c: call   1e4f9b0 <std::__1::function<int (Database::IDatabaseQuery1*)>& std::__1::function<int (Database::IDatabaseQuery1*)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}&&)@plt>
    0x2102111: lea    rdi,[rbx+0xe0]
    0x2102118: mov    rsi,rsp
    0x210211b: call   1e391d0 <std::__1::function<void (Database::IDatabaseQuery1*, int&, bool)>& std::__1::function<void (Database::IDatabaseQuery1*, int&, bool)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, int&, bool)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, int&, bool)#1}&&)@plt>
    0x2102120: mov    QWORD PTR [rsp],r15
    0x2102124: lea    rdi,[rbx+0x20]
    0x2102128: mov    rsi,rsp
    0x210212b: call   1ebb920 <std::__1::function<int ()>& std::__1::function<int ()>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}&&)@plt>
    0x2102130: mov    QWORD PTR [rsp],r15
    0x2102134: lea    rdi,[rbx+0x50]
    0x2102138: mov    rsi,rsp
    0x210213b: call   1f722a0 <std::__1::function<int (int)>& std::__1::function<int (int)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}&&)@plt>
    0x2102140: add    rbx,0x110
    0x2102147: mov    rdi,rbx
    0x210214a: mov    rsi,r14
    0x210214d: call   1f09370 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::operator=(std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)> const&)@plt>
    0x2102152: add    rsp,0x8
    0x2102156: pop    rbx
    0x2102157: pop    r12
    0x2102159: pop    r13
    0x210215b: pop    r14
    0x210215d: pop    r15
    0x210215f: pop    rbp
    0x2102160: ret
    */
    throw "TODO: reconstruct 0x2101fc0";
}
// XP2 pending 0x21026a0
void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(const char * itemTable, const char * itemColumn, const int && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> & repository, GameCore::AI::Lists::Handler<int>::LISTFUNC && list) {
    /* XP2 assembly
    0x21026a0: push   rbp
    0x21026a1: push   r15
    0x21026a3: push   r14
    0x21026a5: push   r13
    0x21026a7: push   r12
    0x21026a9: push   rbx
    0x21026aa: push   rax
    0x21026ab: mov    r14,r9
    0x21026ae: mov    r15,r8
    0x21026b1: mov    r12,rcx
    0x21026b4: mov    rbp,rdx
    0x21026b7: mov    r13,rsi
    0x21026ba: mov    rbx,rdi
    0x21026bd: mov    rdi,rsp
    0x21026c0: mov    rcx,r13
    0x21026c3: call   1f4ead0 <GameCore::AI::Lists::Factory::MakeLeaderQuery(char const*, char const*, char const*)@plt>
    0x21026c8: mov    rax,QWORD PTR [rsp]
    0x21026cc: mov    QWORD PTR [rsp],0x0
    0x21026d4: mov    rdi,QWORD PTR [rbx]
    0x21026d7: mov    QWORD PTR [rbx],rax
    0x21026da: test   rdi,rdi
    0x21026dd: je     21026e4
    0x21026df: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21026e4: mov    rdi,QWORD PTR [rsp]
    0x21026e8: mov    QWORD PTR [rsp],0x0
    0x21026f0: test   rdi,rdi
    0x21026f3: je     21026fa
    0x21026f5: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21026fa: mov    rdi,rsp
    0x21026fd: mov    rsi,r13
    0x2102700: mov    rdx,rbp
    0x2102703: mov    rcx,r13
    0x2102706: call   1ed6eb0 <GameCore::AI::Lists::Factory::MakeCivilizationQuery(char const*, char const*, char const*)@plt>
    0x210270b: mov    rax,QWORD PTR [rsp]
    0x210270f: mov    QWORD PTR [rsp],0x0
    0x2102717: mov    rdi,QWORD PTR [rbx+0x8]
    0x210271b: mov    QWORD PTR [rbx+0x8],rax
    0x210271f: test   rdi,rdi
    0x2102722: je     2102729
    0x2102724: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102729: mov    rdi,QWORD PTR [rsp]
    0x210272d: mov    QWORD PTR [rsp],0x0
    0x2102735: test   rdi,rdi
    0x2102738: je     210273f
    0x210273a: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210273f: mov    rdi,rsp
    0x2102742: mov    rsi,r13
    0x2102745: mov    rdx,rbp
    0x2102748: mov    rcx,r13
    0x210274b: call   1e88ff0 <GameCore::AI::Lists::Factory::MakeAgendaQuery(char const*, char const*, char const*)@plt>
    0x2102750: mov    rax,QWORD PTR [rsp]
    0x2102754: mov    QWORD PTR [rsp],0x0
    0x210275c: mov    rdi,QWORD PTR [rbx+0x10]
    0x2102760: mov    QWORD PTR [rbx+0x10],rax
    0x2102764: test   rdi,rdi
    0x2102767: je     210276e
    0x2102769: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210276e: mov    rdi,QWORD PTR [rsp]
    0x2102772: mov    QWORD PTR [rsp],0x0
    0x210277a: test   rdi,rdi
    0x210277d: je     2102784
    0x210277f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102784: mov    rdi,rsp
    0x2102787: mov    rsi,r13
    0x210278a: mov    rdx,rbp
    0x210278d: mov    rcx,r13
    0x2102790: call   1e9b210 <GameCore::AI::Lists::Factory::MakeListQuery(char const*, char const*, char const*)@plt>
    0x2102795: mov    rax,QWORD PTR [rsp]
    0x2102799: mov    QWORD PTR [rsp],0x0
    0x21027a1: mov    rdi,QWORD PTR [rbx+0x18]
    0x21027a5: mov    QWORD PTR [rbx+0x18],rax
    0x21027a9: test   rdi,rdi
    0x21027ac: je     21027b3
    0x21027ae: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21027b3: mov    rdi,QWORD PTR [rsp]
    0x21027b7: mov    QWORD PTR [rsp],0x0
    0x21027bf: test   rdi,rdi
    0x21027c2: je     21027c9
    0x21027c4: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21027c9: mov    eax,DWORD PTR [r12]
    0x21027cd: mov    DWORD PTR [rbx+0x140],eax
    0x21027d3: mov    rdi,rbx
    0x21027d6: sub    rdi,0xffffffffffffff80
    0x21027da: mov    rsi,rsp
    0x21027dd: call   1f722d0 <std::__1::function<void (Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)>& std::__1::function<void (Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)#1}&&)@plt>
    0x21027e2: lea    rdi,[rbx+0xb0]
    0x21027e9: mov    rsi,rsp
    0x21027ec: call   1f56d70 <std::__1::function<int (Database::IDatabaseQuery1*)>& std::__1::function<int (Database::IDatabaseQuery1*)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}&&)@plt>
    0x21027f1: lea    rdi,[rbx+0xe0]
    0x21027f8: mov    rsi,rsp
    0x21027fb: call   1f27180 <std::__1::function<void (Database::IDatabaseQuery1*, int&, bool)>& std::__1::function<void (Database::IDatabaseQuery1*, int&, bool)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, int&, bool)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, int&, bool)#1}&&)@plt>
    0x2102800: mov    QWORD PTR [rsp],r15
    0x2102804: lea    rdi,[rbx+0x20]
    0x2102808: mov    rsi,rsp
    0x210280b: call   1e346e0 <std::__1::function<int ()>& std::__1::function<int ()>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}&&)@plt>
    0x2102810: mov    QWORD PTR [rsp],r15
    0x2102814: lea    rdi,[rbx+0x50]
    0x2102818: mov    rsi,rsp
    0x210281b: call   1f1e9c0 <std::__1::function<int (int)>& std::__1::function<int (int)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}&&)@plt>
    0x2102820: add    rbx,0x110
    0x2102827: mov    rdi,rbx
    0x210282a: mov    rsi,r14
    0x210282d: call   1f09370 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::operator=(std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)> const&)@plt>
    0x2102832: add    rsp,0x8
    0x2102836: pop    rbx
    0x2102837: pop    r12
    0x2102839: pop    r13
    0x210283b: pop    r14
    0x210283d: pop    r15
    0x210283f: pop    rbp
    0x2102840: ret
    */
    throw "TODO: reconstruct 0x21026a0";
}
// XP2 pending 0x2103800
void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> >(const char * itemTable, const char * itemColumn, const int && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> & repository, GameCore::AI::Lists::Handler<int>::LISTFUNC && list) {
    /* XP2 assembly
    0x2103800: push   rbp
    0x2103801: push   r15
    0x2103803: push   r14
    0x2103805: push   r13
    0x2103807: push   r12
    0x2103809: push   rbx
    0x210380a: push   rax
    0x210380b: mov    r14,r9
    0x210380e: mov    r15,r8
    0x2103811: mov    r12,rcx
    0x2103814: mov    rbp,rdx
    0x2103817: mov    r13,rsi
    0x210381a: mov    rbx,rdi
    0x210381d: mov    rdi,rsp
    0x2103820: mov    rcx,r13
    0x2103823: call   1f4ead0 <GameCore::AI::Lists::Factory::MakeLeaderQuery(char const*, char const*, char const*)@plt>
    0x2103828: mov    rax,QWORD PTR [rsp]
    0x210382c: mov    QWORD PTR [rsp],0x0
    0x2103834: mov    rdi,QWORD PTR [rbx]
    0x2103837: mov    QWORD PTR [rbx],rax
    0x210383a: test   rdi,rdi
    0x210383d: je     2103844
    0x210383f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103844: mov    rdi,QWORD PTR [rsp]
    0x2103848: mov    QWORD PTR [rsp],0x0
    0x2103850: test   rdi,rdi
    0x2103853: je     210385a
    0x2103855: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210385a: mov    rdi,rsp
    0x210385d: mov    rsi,r13
    0x2103860: mov    rdx,rbp
    0x2103863: mov    rcx,r13
    0x2103866: call   1ed6eb0 <GameCore::AI::Lists::Factory::MakeCivilizationQuery(char const*, char const*, char const*)@plt>
    0x210386b: mov    rax,QWORD PTR [rsp]
    0x210386f: mov    QWORD PTR [rsp],0x0
    0x2103877: mov    rdi,QWORD PTR [rbx+0x8]
    0x210387b: mov    QWORD PTR [rbx+0x8],rax
    0x210387f: test   rdi,rdi
    0x2103882: je     2103889
    0x2103884: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103889: mov    rdi,QWORD PTR [rsp]
    0x210388d: mov    QWORD PTR [rsp],0x0
    0x2103895: test   rdi,rdi
    0x2103898: je     210389f
    0x210389a: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210389f: mov    rdi,rsp
    0x21038a2: mov    rsi,r13
    0x21038a5: mov    rdx,rbp
    0x21038a8: mov    rcx,r13
    0x21038ab: call   1e88ff0 <GameCore::AI::Lists::Factory::MakeAgendaQuery(char const*, char const*, char const*)@plt>
    0x21038b0: mov    rax,QWORD PTR [rsp]
    0x21038b4: mov    QWORD PTR [rsp],0x0
    0x21038bc: mov    rdi,QWORD PTR [rbx+0x10]
    0x21038c0: mov    QWORD PTR [rbx+0x10],rax
    0x21038c4: test   rdi,rdi
    0x21038c7: je     21038ce
    0x21038c9: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21038ce: mov    rdi,QWORD PTR [rsp]
    0x21038d2: mov    QWORD PTR [rsp],0x0
    0x21038da: test   rdi,rdi
    0x21038dd: je     21038e4
    0x21038df: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21038e4: mov    rdi,rsp
    0x21038e7: mov    rsi,r13
    0x21038ea: mov    rdx,rbp
    0x21038ed: mov    rcx,r13
    0x21038f0: call   1e9b210 <GameCore::AI::Lists::Factory::MakeListQuery(char const*, char const*, char const*)@plt>
    0x21038f5: mov    rax,QWORD PTR [rsp]
    0x21038f9: mov    QWORD PTR [rsp],0x0
    0x2103901: mov    rdi,QWORD PTR [rbx+0x18]
    0x2103905: mov    QWORD PTR [rbx+0x18],rax
    0x2103909: test   rdi,rdi
    0x210390c: je     2103913
    0x210390e: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103913: mov    rdi,QWORD PTR [rsp]
    0x2103917: mov    QWORD PTR [rsp],0x0
    0x210391f: test   rdi,rdi
    0x2103922: je     2103929
    0x2103924: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103929: mov    eax,DWORD PTR [r12]
    0x210392d: mov    DWORD PTR [rbx+0x140],eax
    0x2103933: mov    rdi,rbx
    0x2103936: sub    rdi,0xffffffffffffff80
    0x210393a: mov    rsi,rsp
    0x210393d: call   1e9e630 <std::__1::function<void (Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)>& std::__1::function<void (Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)#1}&&)@plt>
    0x2103942: lea    rdi,[rbx+0xb0]
    0x2103949: mov    rsi,rsp
    0x210394c: call   1e15070 <std::__1::function<int (Database::IDatabaseQuery1*)>& std::__1::function<int (Database::IDatabaseQuery1*)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}&&)@plt>
    0x2103951: lea    rdi,[rbx+0xe0]
    0x2103958: mov    rsi,rsp
    0x210395b: call   1f74830 <std::__1::function<void (Database::IDatabaseQuery1*, int&, bool)>& std::__1::function<void (Database::IDatabaseQuery1*, int&, bool)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, int&, bool)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, int&, bool)#1}&&)@plt>
    0x2103960: mov    QWORD PTR [rsp],r15
    0x2103964: lea    rdi,[rbx+0x20]
    0x2103968: mov    rsi,rsp
    0x210396b: call   1f35a50 <std::__1::function<int ()>& std::__1::function<int ()>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}&&)@plt>
    0x2103970: mov    QWORD PTR [rsp],r15
    0x2103974: lea    rdi,[rbx+0x50]
    0x2103978: mov    rsi,rsp
    0x210397b: call   1f68c40 <std::__1::function<int (int)>& std::__1::function<int (int)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}&&)@plt>
    0x2103980: add    rbx,0x110
    0x2103987: mov    rdi,rbx
    0x210398a: mov    rsi,r14
    0x210398d: call   1f09370 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::operator=(std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)> const&)@plt>
    0x2103992: add    rsp,0x8
    0x2103996: pop    rbx
    0x2103997: pop    r12
    0x2103999: pop    r13
    0x210399b: pop    r14
    0x210399d: pop    r15
    0x210399f: pop    rbp
    0x21039a0: ret
    */
    throw "TODO: reconstruct 0x2103800";
}
// XP2 pending 0x21039b0
void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(const char * itemTable, const char * itemColumn, const int && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & repository, GameCore::AI::Lists::Handler<int>::LISTFUNC && list) {
    /* XP2 assembly
    0x21039b0: push   rbp
    0x21039b1: push   r15
    0x21039b3: push   r14
    0x21039b5: push   r13
    0x21039b7: push   r12
    0x21039b9: push   rbx
    0x21039ba: push   rax
    0x21039bb: mov    r14,r9
    0x21039be: mov    r15,r8
    0x21039c1: mov    r12,rcx
    0x21039c4: mov    rbp,rdx
    0x21039c7: mov    r13,rsi
    0x21039ca: mov    rbx,rdi
    0x21039cd: mov    rdi,rsp
    0x21039d0: mov    rcx,r13
    0x21039d3: call   1f4ead0 <GameCore::AI::Lists::Factory::MakeLeaderQuery(char const*, char const*, char const*)@plt>
    0x21039d8: mov    rax,QWORD PTR [rsp]
    0x21039dc: mov    QWORD PTR [rsp],0x0
    0x21039e4: mov    rdi,QWORD PTR [rbx]
    0x21039e7: mov    QWORD PTR [rbx],rax
    0x21039ea: test   rdi,rdi
    0x21039ed: je     21039f4
    0x21039ef: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21039f4: mov    rdi,QWORD PTR [rsp]
    0x21039f8: mov    QWORD PTR [rsp],0x0
    0x2103a00: test   rdi,rdi
    0x2103a03: je     2103a0a
    0x2103a05: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103a0a: mov    rdi,rsp
    0x2103a0d: mov    rsi,r13
    0x2103a10: mov    rdx,rbp
    0x2103a13: mov    rcx,r13
    0x2103a16: call   1ed6eb0 <GameCore::AI::Lists::Factory::MakeCivilizationQuery(char const*, char const*, char const*)@plt>
    0x2103a1b: mov    rax,QWORD PTR [rsp]
    0x2103a1f: mov    QWORD PTR [rsp],0x0
    0x2103a27: mov    rdi,QWORD PTR [rbx+0x8]
    0x2103a2b: mov    QWORD PTR [rbx+0x8],rax
    0x2103a2f: test   rdi,rdi
    0x2103a32: je     2103a39
    0x2103a34: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103a39: mov    rdi,QWORD PTR [rsp]
    0x2103a3d: mov    QWORD PTR [rsp],0x0
    0x2103a45: test   rdi,rdi
    0x2103a48: je     2103a4f
    0x2103a4a: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103a4f: mov    rdi,rsp
    0x2103a52: mov    rsi,r13
    0x2103a55: mov    rdx,rbp
    0x2103a58: mov    rcx,r13
    0x2103a5b: call   1e88ff0 <GameCore::AI::Lists::Factory::MakeAgendaQuery(char const*, char const*, char const*)@plt>
    0x2103a60: mov    rax,QWORD PTR [rsp]
    0x2103a64: mov    QWORD PTR [rsp],0x0
    0x2103a6c: mov    rdi,QWORD PTR [rbx+0x10]
    0x2103a70: mov    QWORD PTR [rbx+0x10],rax
    0x2103a74: test   rdi,rdi
    0x2103a77: je     2103a7e
    0x2103a79: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103a7e: mov    rdi,QWORD PTR [rsp]
    0x2103a82: mov    QWORD PTR [rsp],0x0
    0x2103a8a: test   rdi,rdi
    0x2103a8d: je     2103a94
    0x2103a8f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103a94: mov    rdi,rsp
    0x2103a97: mov    rsi,r13
    0x2103a9a: mov    rdx,rbp
    0x2103a9d: mov    rcx,r13
    0x2103aa0: call   1e9b210 <GameCore::AI::Lists::Factory::MakeListQuery(char const*, char const*, char const*)@plt>
    0x2103aa5: mov    rax,QWORD PTR [rsp]
    0x2103aa9: mov    QWORD PTR [rsp],0x0
    0x2103ab1: mov    rdi,QWORD PTR [rbx+0x18]
    0x2103ab5: mov    QWORD PTR [rbx+0x18],rax
    0x2103ab9: test   rdi,rdi
    0x2103abc: je     2103ac3
    0x2103abe: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103ac3: mov    rdi,QWORD PTR [rsp]
    0x2103ac7: mov    QWORD PTR [rsp],0x0
    0x2103acf: test   rdi,rdi
    0x2103ad2: je     2103ad9
    0x2103ad4: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103ad9: mov    eax,DWORD PTR [r12]
    0x2103add: mov    DWORD PTR [rbx+0x140],eax
    0x2103ae3: mov    rdi,rbx
    0x2103ae6: sub    rdi,0xffffffffffffff80
    0x2103aea: mov    rsi,rsp
    0x2103aed: call   1f11570 <std::__1::function<void (Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)>& std::__1::function<void (Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)#1}&&)@plt>
    0x2103af2: lea    rdi,[rbx+0xb0]
    0x2103af9: mov    rsi,rsp
    0x2103afc: call   1e5c610 <std::__1::function<int (Database::IDatabaseQuery1*)>& std::__1::function<int (Database::IDatabaseQuery1*)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}&&)@plt>
    0x2103b01: lea    rdi,[rbx+0xe0]
    0x2103b08: mov    rsi,rsp
    0x2103b0b: call   1ef7ed0 <std::__1::function<void (Database::IDatabaseQuery1*, int&, bool)>& std::__1::function<void (Database::IDatabaseQuery1*, int&, bool)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, int&, bool)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, int&, bool)#1}&&)@plt>
    0x2103b10: mov    QWORD PTR [rsp],r15
    0x2103b14: lea    rdi,[rbx+0x20]
    0x2103b18: mov    rsi,rsp
    0x2103b1b: call   1e0aae0 <std::__1::function<int ()>& std::__1::function<int ()>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}&&)@plt>
    0x2103b20: mov    QWORD PTR [rsp],r15
    0x2103b24: lea    rdi,[rbx+0x50]
    0x2103b28: mov    rsi,rsp
    0x2103b2b: call   1eead40 <std::__1::function<int (int)>& std::__1::function<int (int)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}&&)@plt>
    0x2103b30: add    rbx,0x110
    0x2103b37: mov    rdi,rbx
    0x2103b3a: mov    rsi,r14
    0x2103b3d: call   1f09370 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::operator=(std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)> const&)@plt>
    0x2103b42: add    rsp,0x8
    0x2103b46: pop    rbx
    0x2103b47: pop    r12
    0x2103b49: pop    r13
    0x2103b4b: pop    r14
    0x2103b4d: pop    r15
    0x2103b4f: pop    rbp
    0x2103b50: ret
    */
    throw "TODO: reconstruct 0x21039b0";
}
// XP2 pending 0x2103b60
void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> >(const char * itemTable, const char * itemColumn, const int && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> & repository, GameCore::AI::Lists::Handler<int>::LISTFUNC && list) {
    /* XP2 assembly
    0x2103b60: push   rbp
    0x2103b61: push   r15
    0x2103b63: push   r14
    0x2103b65: push   r13
    0x2103b67: push   r12
    0x2103b69: push   rbx
    0x2103b6a: push   rax
    0x2103b6b: mov    r14,r9
    0x2103b6e: mov    r15,r8
    0x2103b71: mov    r12,rcx
    0x2103b74: mov    rbp,rdx
    0x2103b77: mov    r13,rsi
    0x2103b7a: mov    rbx,rdi
    0x2103b7d: mov    rdi,rsp
    0x2103b80: mov    rcx,r13
    0x2103b83: call   1f4ead0 <GameCore::AI::Lists::Factory::MakeLeaderQuery(char const*, char const*, char const*)@plt>
    0x2103b88: mov    rax,QWORD PTR [rsp]
    0x2103b8c: mov    QWORD PTR [rsp],0x0
    0x2103b94: mov    rdi,QWORD PTR [rbx]
    0x2103b97: mov    QWORD PTR [rbx],rax
    0x2103b9a: test   rdi,rdi
    0x2103b9d: je     2103ba4
    0x2103b9f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103ba4: mov    rdi,QWORD PTR [rsp]
    0x2103ba8: mov    QWORD PTR [rsp],0x0
    0x2103bb0: test   rdi,rdi
    0x2103bb3: je     2103bba
    0x2103bb5: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103bba: mov    rdi,rsp
    0x2103bbd: mov    rsi,r13
    0x2103bc0: mov    rdx,rbp
    0x2103bc3: mov    rcx,r13
    0x2103bc6: call   1ed6eb0 <GameCore::AI::Lists::Factory::MakeCivilizationQuery(char const*, char const*, char const*)@plt>
    0x2103bcb: mov    rax,QWORD PTR [rsp]
    0x2103bcf: mov    QWORD PTR [rsp],0x0
    0x2103bd7: mov    rdi,QWORD PTR [rbx+0x8]
    0x2103bdb: mov    QWORD PTR [rbx+0x8],rax
    0x2103bdf: test   rdi,rdi
    0x2103be2: je     2103be9
    0x2103be4: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103be9: mov    rdi,QWORD PTR [rsp]
    0x2103bed: mov    QWORD PTR [rsp],0x0
    0x2103bf5: test   rdi,rdi
    0x2103bf8: je     2103bff
    0x2103bfa: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103bff: mov    rdi,rsp
    0x2103c02: mov    rsi,r13
    0x2103c05: mov    rdx,rbp
    0x2103c08: mov    rcx,r13
    0x2103c0b: call   1e88ff0 <GameCore::AI::Lists::Factory::MakeAgendaQuery(char const*, char const*, char const*)@plt>
    0x2103c10: mov    rax,QWORD PTR [rsp]
    0x2103c14: mov    QWORD PTR [rsp],0x0
    0x2103c1c: mov    rdi,QWORD PTR [rbx+0x10]
    0x2103c20: mov    QWORD PTR [rbx+0x10],rax
    0x2103c24: test   rdi,rdi
    0x2103c27: je     2103c2e
    0x2103c29: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103c2e: mov    rdi,QWORD PTR [rsp]
    0x2103c32: mov    QWORD PTR [rsp],0x0
    0x2103c3a: test   rdi,rdi
    0x2103c3d: je     2103c44
    0x2103c3f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103c44: mov    rdi,rsp
    0x2103c47: mov    rsi,r13
    0x2103c4a: mov    rdx,rbp
    0x2103c4d: mov    rcx,r13
    0x2103c50: call   1e9b210 <GameCore::AI::Lists::Factory::MakeListQuery(char const*, char const*, char const*)@plt>
    0x2103c55: mov    rax,QWORD PTR [rsp]
    0x2103c59: mov    QWORD PTR [rsp],0x0
    0x2103c61: mov    rdi,QWORD PTR [rbx+0x18]
    0x2103c65: mov    QWORD PTR [rbx+0x18],rax
    0x2103c69: test   rdi,rdi
    0x2103c6c: je     2103c73
    0x2103c6e: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103c73: mov    rdi,QWORD PTR [rsp]
    0x2103c77: mov    QWORD PTR [rsp],0x0
    0x2103c7f: test   rdi,rdi
    0x2103c82: je     2103c89
    0x2103c84: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103c89: mov    eax,DWORD PTR [r12]
    0x2103c8d: mov    DWORD PTR [rbx+0x140],eax
    0x2103c93: mov    rdi,rbx
    0x2103c96: sub    rdi,0xffffffffffffff80
    0x2103c9a: mov    rsi,rsp
    0x2103c9d: call   1ed0fe0 <std::__1::function<void (Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)>& std::__1::function<void (Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)#1}&&)@plt>
    0x2103ca2: lea    rdi,[rbx+0xb0]
    0x2103ca9: mov    rsi,rsp
    0x2103cac: call   1e0c7e0 <std::__1::function<int (Database::IDatabaseQuery1*)>& std::__1::function<int (Database::IDatabaseQuery1*)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}&&)@plt>
    0x2103cb1: lea    rdi,[rbx+0xe0]
    0x2103cb8: mov    rsi,rsp
    0x2103cbb: call   1efa370 <std::__1::function<void (Database::IDatabaseQuery1*, int&, bool)>& std::__1::function<void (Database::IDatabaseQuery1*, int&, bool)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, int&, bool)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, int&, bool)#1}&&)@plt>
    0x2103cc0: mov    QWORD PTR [rsp],r15
    0x2103cc4: lea    rdi,[rbx+0x20]
    0x2103cc8: mov    rsi,rsp
    0x2103ccb: call   1f03560 <std::__1::function<int ()>& std::__1::function<int ()>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}&&)@plt>
    0x2103cd0: mov    QWORD PTR [rsp],r15
    0x2103cd4: lea    rdi,[rbx+0x50]
    0x2103cd8: mov    rsi,rsp
    0x2103cdb: call   1f85a60 <std::__1::function<int (int)>& std::__1::function<int (int)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}&&)@plt>
    0x2103ce0: add    rbx,0x110
    0x2103ce7: mov    rdi,rbx
    0x2103cea: mov    rsi,r14
    0x2103ced: call   1f09370 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::operator=(std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)> const&)@plt>
    0x2103cf2: add    rsp,0x8
    0x2103cf6: pop    rbx
    0x2103cf7: pop    r12
    0x2103cf9: pop    r13
    0x2103cfb: pop    r14
    0x2103cfd: pop    r15
    0x2103cff: pop    rbp
    0x2103d00: ret
    */
    throw "TODO: reconstruct 0x2103b60";
}
#endif // XP2 scaffold
