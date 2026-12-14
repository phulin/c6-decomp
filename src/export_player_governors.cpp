
#if 0 // XP2 scaffold
// GameCore::Exports::PlayerGovernors
// XP2 pending 0x2c8f6b0
GameCore::Exports::PlayerGovernors::PlayerGovernors(const GameCore::Player::Governors & governors) {
    /* XP2 assembly
    0x2c8f6b0: push   r14
    0x2c8f6b2: push   rbx
    0x2c8f6b3: push   rax
    0x2c8f6b4: mov    r14,rsi
    0x2c8f6b7: mov    rbx,rdi
    0x2c8f6ba: call   1e8d120 <GameCore::Interfaces::IPlayerGovernors1::IPlayerGovernors1()@plt>
    0x2c8f6bf: mov    rax,QWORD PTR [rip+0xe88332]        # 3b179f8 <vtable for GameCore::Exports::PlayerGovernors+0x285a8>
    0x2c8f6c6: add    rax,0x10
    0x2c8f6ca: mov    QWORD PTR [rbx],rax
    0x2c8f6cd: mov    DWORD PTR [rbx+0x8],0x1
    0x2c8f6d4: mov    QWORD PTR [rbx+0x10],r14
    0x2c8f6d8: add    rsp,0x8
    0x2c8f6dc: pop    rbx
    0x2c8f6dd: pop    r14
    0x2c8f6df: ret
    */
    throw "TODO: reconstruct 0x2c8f6b0";
}
// XP2 pending 0x2c8f6e0
void * GameCore::Exports::PlayerGovernors::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c8f6e0: push   r15
    0x2c8f6e2: push   r14
    0x2c8f6e4: push   rbx
    0x2c8f6e5: mov    r15,rdx
    0x2c8f6e8: mov    rbx,rsi
    0x2c8f6eb: mov    r14,rdi
    0x2c8f6ee: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c8f6f3: mov    rcx,rdx
    0x2c8f6f6: mov    rdi,rbx
    0x2c8f6f9: mov    rsi,r15
    0x2c8f6fc: mov    rdx,rax
    0x2c8f6ff: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8f704: test   al,al
    0x2c8f706: jne    2c8f722
    0x2c8f708: call   1f67630 <GameCore::Interfaces::IPlayerGovernors1::GetInterfaceId()@plt>
    0x2c8f70d: mov    rcx,rdx
    0x2c8f710: mov    rdi,rbx
    0x2c8f713: mov    rsi,r15
    0x2c8f716: mov    rdx,rax
    0x2c8f719: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8f71e: test   al,al
    0x2c8f720: je     2c8f72c
    0x2c8f722: mov    rdi,r14
    0x2c8f725: call   1f011c0 <GameCore::Exports::PlayerGovernors::IncrementReference()@plt>
    0x2c8f72a: jmp    2c8f72f
    0x2c8f72c: xor    r14d,r14d
    0x2c8f72f: mov    rax,r14
    0x2c8f732: pop    rbx
    0x2c8f733: pop    r14
    0x2c8f735: pop    r15
    0x2c8f737: ret
    */
    throw "TODO: reconstruct 0x2c8f6e0";
}
// XP2 pending 0x2c8f750
int GameCore::Exports::PlayerGovernors::GetMinGovernorPromotionsEarned() const {
    /* XP2 assembly
    0x2c8f750: push   r15
    0x2c8f752: push   r14
    0x2c8f754: push   r13
    0x2c8f756: push   r12
    0x2c8f758: push   rbx
    0x2c8f759: sub    rsp,0x20
    0x2c8f75d: mov    DWORD PTR [rsp+0x8],0x0
    0x2c8f765: mov    rbx,QWORD PTR [rdi+0x10]
    0x2c8f769: mov    rdi,rbx
    0x2c8f76c: call   1e32540 <GameCore::Player::Governors::begin() const@plt>
    0x2c8f771: mov    QWORD PTR [rsp+0x18],rax
    0x2c8f776: mov    rdi,rbx
    0x2c8f779: call   1fb2090 <GameCore::Player::Governors::end() const@plt>
    0x2c8f77e: mov    QWORD PTR [rsp+0x10],rax
    0x2c8f783: lea    rdi,[rsp+0x18]
    0x2c8f788: lea    rsi,[rsp+0x10]
    0x2c8f78d: call   1fa57d0 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2c8f792: test   al,al
    0x2c8f794: je     2c8f802
    0x2c8f796: lea    r13,[rsp+0x18]
    0x2c8f79b: lea    r14,[rsp+0xc]
    0x2c8f7a0: lea    r15,[rsp+0x8]
    0x2c8f7a5: lea    r12,[rsp+0x10]
    0x2c8f7aa: nop    WORD PTR [rax+rax*1+0x0]
    0x2c8f7b0: mov    rdi,r13
    0x2c8f7b3: call   1f3bb00 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2c8f7b8: mov    rbx,rax
    0x2c8f7bb: mov    rdi,rbx
    0x2c8f7be: call   1e0e080 <GameCore::Governor::Instance::IsEstablished() const@plt>
    0x2c8f7c3: test   al,al
    0x2c8f7c5: je     2c8f7eb
    0x2c8f7c7: mov    rdi,rbx
    0x2c8f7ca: call   1f0c510 <GameCore::Governor::Instance::GetNumTitles() const@plt>
    0x2c8f7cf: mov    DWORD PTR [rsp+0xc],eax
    0x2c8f7d3: cmp    DWORD PTR [rsp+0x8],0x0
    0x2c8f7d8: je     2c8f7e7
    0x2c8f7da: mov    rdi,r14
    0x2c8f7dd: mov    rsi,r15
    0x2c8f7e0: call   1e25dd0 <int const& Platform::Min<int>(int const&, int const&)@plt>
    0x2c8f7e5: mov    eax,DWORD PTR [rax]
    0x2c8f7e7: mov    DWORD PTR [rsp+0x8],eax
    0x2c8f7eb: mov    rdi,r13
    0x2c8f7ee: call   1e92570 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2c8f7f3: mov    rdi,r13
    0x2c8f7f6: mov    rsi,r12
    0x2c8f7f9: call   1fa57d0 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2c8f7fe: test   al,al
    0x2c8f800: jne    2c8f7b0
    0x2c8f802: mov    eax,DWORD PTR [rsp+0x8]
    0x2c8f806: add    rsp,0x20
    0x2c8f80a: pop    rbx
    0x2c8f80b: pop    r12
    0x2c8f80d: pop    r13
    0x2c8f80f: pop    r14
    0x2c8f811: pop    r15
    0x2c8f813: ret
    */
    throw "TODO: reconstruct 0x2c8f750";
}
// XP2 pending 0x2c8f820
int GameCore::Exports::PlayerGovernors::GetMaxGovernorPromotionsEarned() const {
    /* XP2 assembly
    0x2c8f820: push   r15
    0x2c8f822: push   r14
    0x2c8f824: push   r13
    0x2c8f826: push   r12
    0x2c8f828: push   rbx
    0x2c8f829: sub    rsp,0x20
    0x2c8f82d: mov    DWORD PTR [rsp+0x8],0x0
    0x2c8f835: mov    rbx,QWORD PTR [rdi+0x10]
    0x2c8f839: mov    rdi,rbx
    0x2c8f83c: call   1e32540 <GameCore::Player::Governors::begin() const@plt>
    0x2c8f841: mov    QWORD PTR [rsp+0x18],rax
    0x2c8f846: mov    rdi,rbx
    0x2c8f849: call   1fb2090 <GameCore::Player::Governors::end() const@plt>
    0x2c8f84e: mov    QWORD PTR [rsp+0x10],rax
    0x2c8f853: lea    rdi,[rsp+0x18]
    0x2c8f858: lea    rsi,[rsp+0x10]
    0x2c8f85d: call   1fa57d0 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2c8f862: test   al,al
    0x2c8f864: je     2c8f8d2
    0x2c8f866: lea    r13,[rsp+0x18]
    0x2c8f86b: lea    r14,[rsp+0xc]
    0x2c8f870: lea    r15,[rsp+0x8]
    0x2c8f875: lea    r12,[rsp+0x10]
    0x2c8f87a: nop    WORD PTR [rax+rax*1+0x0]
    0x2c8f880: mov    rdi,r13
    0x2c8f883: call   1f3bb00 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2c8f888: mov    rbx,rax
    0x2c8f88b: mov    rdi,rbx
    0x2c8f88e: call   1e0e080 <GameCore::Governor::Instance::IsEstablished() const@plt>
    0x2c8f893: test   al,al
    0x2c8f895: je     2c8f8bb
    0x2c8f897: mov    rdi,rbx
    0x2c8f89a: call   1f0c510 <GameCore::Governor::Instance::GetNumTitles() const@plt>
    0x2c8f89f: mov    DWORD PTR [rsp+0xc],eax
    0x2c8f8a3: cmp    DWORD PTR [rsp+0x8],0x0
    0x2c8f8a8: je     2c8f8b7
    0x2c8f8aa: mov    rdi,r14
    0x2c8f8ad: mov    rsi,r15
    0x2c8f8b0: call   1f3f3a0 <int const& Platform::Max<int>(int const&, int const&)@plt>
    0x2c8f8b5: mov    eax,DWORD PTR [rax]
    0x2c8f8b7: mov    DWORD PTR [rsp+0x8],eax
    0x2c8f8bb: mov    rdi,r13
    0x2c8f8be: call   1e92570 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2c8f8c3: mov    rdi,r13
    0x2c8f8c6: mov    rsi,r12
    0x2c8f8c9: call   1fa57d0 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2c8f8ce: test   al,al
    0x2c8f8d0: jne    2c8f880
    0x2c8f8d2: mov    eax,DWORD PTR [rsp+0x8]
    0x2c8f8d6: add    rsp,0x20
    0x2c8f8da: pop    rbx
    0x2c8f8db: pop    r12
    0x2c8f8dd: pop    r13
    0x2c8f8df: pop    r14
    0x2c8f8e1: pop    r15
    0x2c8f8e3: ret
    */
    throw "TODO: reconstruct 0x2c8f820";
}
// XP2 pending 0x2c8f8f0
float GameCore::Exports::PlayerGovernors::GetAverageGovernorPromotionsEarned() const {
    /* XP2 assembly
    0x2c8f8f0: push   rbp
    0x2c8f8f1: push   r15
    0x2c8f8f3: push   r14
    0x2c8f8f5: push   rbx
    0x2c8f8f6: sub    rsp,0x18
    0x2c8f8fa: mov    rbx,QWORD PTR [rdi+0x10]
    0x2c8f8fe: mov    rdi,rbx
    0x2c8f901: call   1e32540 <GameCore::Player::Governors::begin() const@plt>
    0x2c8f906: mov    QWORD PTR [rsp+0x10],rax
    0x2c8f90b: mov    rdi,rbx
    0x2c8f90e: call   1fb2090 <GameCore::Player::Governors::end() const@plt>
    0x2c8f913: mov    QWORD PTR [rsp+0x8],rax
    0x2c8f918: lea    rdi,[rsp+0x10]
    0x2c8f91d: lea    rsi,[rsp+0x8]
    0x2c8f922: call   1fa57d0 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2c8f927: test   al,al
    0x2c8f929: je     2c8f9a9
    0x2c8f92b: xor    ebp,ebp
    0x2c8f92d: xorps  xmm0,xmm0
    0x2c8f930: movss  DWORD PTR [rsp+0x4],xmm0
    0x2c8f936: lea    r15,[rsp+0x10]
    0x2c8f93b: lea    r14,[rsp+0x8]
    0x2c8f940: mov    rdi,r15
    0x2c8f943: call   1f3bb00 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2c8f948: mov    rbx,rax
    0x2c8f94b: mov    rdi,rbx
    0x2c8f94e: call   1e0e080 <GameCore::Governor::Instance::IsEstablished() const@plt>
    0x2c8f953: test   al,al
    0x2c8f955: je     2c8f975
    0x2c8f957: mov    rdi,rbx
    0x2c8f95a: call   1f0c510 <GameCore::Governor::Instance::GetNumTitles() const@plt>
    0x2c8f95f: add    ebp,eax
    0x2c8f961: movss  xmm0,DWORD PTR [rsp+0x4]
    0x2c8f967: addss  xmm0,DWORD PTR [rip+0x16b2fd]        # 2dfac6c <_fini+0xc98>
    0x2c8f96f: movss  DWORD PTR [rsp+0x4],xmm0
    0x2c8f975: mov    rdi,r15
    0x2c8f978: call   1e92570 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2c8f97d: mov    rdi,r15
    0x2c8f980: mov    rsi,r14
    0x2c8f983: call   1fa57d0 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2c8f988: test   al,al
    0x2c8f98a: jne    2c8f940
    0x2c8f98c: xorps  xmm0,xmm0
    0x2c8f98f: movss  xmm1,DWORD PTR [rsp+0x4]
    0x2c8f995: ucomiss xmm1,xmm0
    0x2c8f998: jne    2c8f99c
    0x2c8f99a: jnp    2c8f9ac
    0x2c8f99c: xorps  xmm0,xmm0
    0x2c8f99f: cvtsi2ss xmm0,ebp
    0x2c8f9a3: divss  xmm0,xmm1
    0x2c8f9a7: jmp    2c8f9ac
    0x2c8f9a9: xorps  xmm0,xmm0
    0x2c8f9ac: add    rsp,0x18
    0x2c8f9b0: pop    rbx
    0x2c8f9b1: pop    r14
    0x2c8f9b3: pop    r15
    0x2c8f9b5: pop    rbp
    0x2c8f9b6: ret
    */
    throw "TODO: reconstruct 0x2c8f8f0";
}
// XP2 pending 0x2c8f740
void GameCore::Exports::PlayerGovernors::Destroy() {
    /* XP2 assembly
    0x2c8f740: jmp    1ee8240 <GameCore::Exports::PlayerGovernors::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c8f740";
}
// XP2 pending 0x2c8f9e0
unsigned int GameCore::Exports::PlayerGovernors::IncrementReference() {
    /* XP2 assembly
    0x2c8f9e0: mov    eax,DWORD PTR [rdi+0x8]
    0x2c8f9e3: add    eax,0x1
    0x2c8f9e6: mov    DWORD PTR [rdi+0x8],eax
    0x2c8f9e9: ret
    */
    throw "TODO: reconstruct 0x2c8f9e0";
}
// XP2 pending 0x2c8f9f0
unsigned int GameCore::Exports::PlayerGovernors::DecrementReference() {
    /* XP2 assembly
    0x2c8f9f0: mov    eax,DWORD PTR [rdi+0x8]
    0x2c8f9f3: cmp    eax,0x1
    0x2c8f9f6: jne    2c8fa05
    0x2c8f9f8: push   rax
    0x2c8f9f9: call   1ef4100 <GameCore::Exports::PlayerGovernors::operator delete(void*)@plt>
    0x2c8f9fe: xor    eax,eax
    0x2c8fa00: add    rsp,0x8
    0x2c8fa04: ret
    0x2c8fa05: add    eax,0xffffffff
    0x2c8fa08: mov    DWORD PTR [rdi+0x8],eax
    0x2c8fa0b: ret
    */
    throw "TODO: reconstruct 0x2c8f9f0";
}
// XP2 pending 0x2c8f690
void GameCore::Exports::PlayerGovernors::operator delete(void * p) {
    /* XP2 assembly
    0x2c8f690: push   rax
    0x2c8f691: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c8f696: pop    rax
    0x2c8f697: ret
    0x2c8f698: mov    rdi,rax
    0x2c8f69b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c8f690";
}
// XP2 pending 0x2c8f6a0
void * GameCore::Exports::PlayerGovernors::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c8f6a0: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c8f6a0";
}
#endif // XP2 scaffold
