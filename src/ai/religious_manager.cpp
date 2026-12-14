
#if 0 // XP2 scaffold
// GameCore::AI::ReligiousManager
// XP2 pending 0x2182a40
GameCore::AI::ReligiousManager::ReligiousManager() {
    /* XP2 assembly
    0x2182a40: jmp    1eb8330 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::vector()@plt>
    */
    throw "TODO: reconstruct 0x2182a40";
}
// XP2 pending 0x2182a50
GameCore::AI::ReligiousManager::~ReligiousManager() {
    /* XP2 assembly
    0x2182a50: jmp    1dfedf0 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x2182a50";
}
// XP2 pending 0x2182a60
GameCore::AI::ReligiousManager::ReligiousManager(GameCore::AI::ReligiousManager && rhs) {
    /* XP2 assembly
    0x2182a60: push   r14
    0x2182a62: push   rbx
    0x2182a63: push   rax
    0x2182a64: mov    r14,rsi
    0x2182a67: mov    rbx,rdi
    0x2182a6a: call   1eb8330 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::vector()@plt>
    0x2182a6f: mov    rdi,rbx
    0x2182a72: mov    rsi,r14
    0x2182a75: call   1e31380 <GameCore::AI::ReligiousManager::operator=(GameCore::AI::ReligiousManager&&)@plt>
    0x2182a7a: add    rsp,0x8
    0x2182a7e: pop    rbx
    0x2182a7f: pop    r14
    0x2182a81: ret
    0x2182a82: mov    r14,rax
    0x2182a85: mov    rdi,rbx
    0x2182a88: call   1dfedf0 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::~vector()@plt>
    0x2182a8d: mov    rdi,r14
    0x2182a90: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2182a60";
}
// XP2 pending 0x2182aa0
GameCore::AI::ReligiousManager & GameCore::AI::ReligiousManager::operator=(GameCore::AI::ReligiousManager && rhs) {
    /* XP2 assembly
    0x2182aa0: push   r14
    0x2182aa2: push   rbx
    0x2182aa3: sub    rsp,0x28
    0x2182aa7: mov    r14,rsi
    0x2182aaa: mov    rbx,rdi
    0x2182aad: lea    rdi,[rsp+0x8]
    0x2182ab2: mov    rsi,rbx
    0x2182ab5: call   1f47820 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::vector(eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>&&)@plt>
    0x2182aba: mov    rdi,rbx
    0x2182abd: mov    rsi,r14
    0x2182ac0: call   1f93c60 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::operator=(eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>&&)@plt>
    0x2182ac5: lea    rsi,[rsp+0x8]
    0x2182aca: mov    rdi,r14
    0x2182acd: call   1f93c60 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::operator=(eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>&&)@plt>
    0x2182ad2: lea    rdi,[rsp+0x8]
    0x2182ad7: call   1dfedf0 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::~vector()@plt>
    0x2182adc: mov    rax,rbx
    0x2182adf: add    rsp,0x28
    0x2182ae3: pop    rbx
    0x2182ae4: pop    r14
    0x2182ae6: ret
    0x2182ae7: mov    rbx,rax
    0x2182aea: lea    rdi,[rsp+0x8]
    0x2182aef: call   1dfedf0 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::~vector()@plt>
    0x2182af4: mov    rdi,rbx
    0x2182af7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2182aa0";
}
// XP2 pending 0x2182b00
void GameCore::AI::ReligiousManager::Initialize() {
    /* XP2 assembly
    0x2182b00: push   rbp
    0x2182b01: push   r15
    0x2182b03: push   r14
    0x2182b05: push   r13
    0x2182b07: push   r12
    0x2182b09: push   rbx
    0x2182b0a: push   rax
    0x2182b0b: mov    r14,rdi
    0x2182b0e: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2182b13: mov    rdi,rax
    0x2182b16: call   1fb96c8 <GameCore::Player::Manager::GetWasEverAliveCount() const@plt>
    0x2182b1b: mov    rdi,r14
    0x2182b1e: mov    esi,eax
    0x2182b20: call   1ed8f20 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::reserve(unsigned int)@plt>
    0x2182b25: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2182b2a: mov    rdi,rax
    0x2182b2d: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2182b32: mov    rbp,rax
    0x2182b35: mov    rdi,rbp
    0x2182b38: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2182b3d: mov    rbx,rax
    0x2182b40: mov    rdi,rbp
    0x2182b43: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2182b48: mov    r15,rax
    0x2182b4b: cmp    rbx,r15
    0x2182b4e: je     2182bd5
    0x2182b54: mov    r13,rsp
    0x2182b57: nop    WORD PTR [rax+rax*1+0x0]
    0x2182b60: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2182b65: mov    ebp,eax
    0x2182b67: mov    edi,0x2c8
    0x2182b6c: mov    ecx,0x5f
    0x2182b71: mov    r8d,0x33
    0x2182b77: xor    r9d,r9d
    0x2182b7a: mov    esi,ebp
    0x2182b7c: lea    rdx,[rip+0xcabccb]        # 2e2e84e <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x8e>
    0x2182b83: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2182b88: mov    r12,rax
    0x2182b8b: mov    rdi,r12
    0x2182b8e: call   1e34f00 <GameCore::AI::Religious::Religious()@plt>
    0x2182b93: mov    QWORD PTR [rsp],r12
    0x2182b97: mov    rdi,r14
    0x2182b9a: mov    rsi,r13
    0x2182b9d: call   1e63710 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::push_back(std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >&&)@plt>
    0x2182ba2: mov    rdi,QWORD PTR [rsp]
    0x2182ba6: mov    QWORD PTR [rsp],0x0
    0x2182bae: test   rdi,rdi
    0x2182bb1: je     2182bb9
    0x2182bb3: mov    rax,QWORD PTR [rdi]
    0x2182bb6: call   QWORD PTR [rax+0x8]
    0x2182bb9: mov    rdi,r14
    0x2182bbc: call   1e26bd0 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::back()@plt>
    0x2182bc1: mov    rdi,QWORD PTR [rax]
    0x2182bc4: mov    rsi,QWORD PTR [rbx]
    0x2182bc7: call   1f31930 <GameCore::AI::Religious::Initialize(GameCore::Player::Instance*)@plt>
    0x2182bcc: add    rbx,0x8
    0x2182bd0: cmp    r15,rbx
    0x2182bd3: jne    2182b60
    0x2182bd5: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2182bda: mov    rdi,rax
    0x2182bdd: call   1f089d0 <GameCore::Player::Manager::GetAliveMinors() const@plt>
    0x2182be2: mov    rbp,rax
    0x2182be5: mov    rdi,rbp
    0x2182be8: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2182bed: mov    rbx,rax
    0x2182bf0: mov    rdi,rbp
    0x2182bf3: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2182bf8: mov    r15,rax
    0x2182bfb: cmp    rbx,r15
    0x2182bfe: je     2182c85
    0x2182c04: mov    r13,rsp
    0x2182c07: nop    WORD PTR [rax+rax*1+0x0]
    0x2182c10: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2182c15: mov    ebp,eax
    0x2182c17: mov    edi,0x2c8
    0x2182c1c: mov    ecx,0x65
    0x2182c21: mov    r8d,0x33
    0x2182c27: xor    r9d,r9d
    0x2182c2a: mov    esi,ebp
    0x2182c2c: lea    rdx,[rip+0xcabc1b]        # 2e2e84e <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x8e>
    0x2182c33: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2182c38: mov    r12,rax
    0x2182c3b: mov    rdi,r12
    0x2182c3e: call   1e34f00 <GameCore::AI::Religious::Religious()@plt>
    0x2182c43: mov    QWORD PTR [rsp],r12
    0x2182c47: mov    rdi,r14
    0x2182c4a: mov    rsi,r13
    0x2182c4d: call   1e63710 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::push_back(std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >&&)@plt>
    0x2182c52: mov    rdi,QWORD PTR [rsp]
    0x2182c56: mov    QWORD PTR [rsp],0x0
    0x2182c5e: test   rdi,rdi
    0x2182c61: je     2182c69
    0x2182c63: mov    rax,QWORD PTR [rdi]
    0x2182c66: call   QWORD PTR [rax+0x8]
    0x2182c69: mov    rdi,r14
    0x2182c6c: call   1e26bd0 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::back()@plt>
    0x2182c71: mov    rdi,QWORD PTR [rax]
    0x2182c74: mov    rsi,QWORD PTR [rbx]
    0x2182c77: call   1f31930 <GameCore::AI::Religious::Initialize(GameCore::Player::Instance*)@plt>
    0x2182c7c: add    rbx,0x8
    0x2182c80: cmp    r15,rbx
    0x2182c83: jne    2182c10
    0x2182c85: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2182c8a: mov    rdi,rax
    0x2182c8d: call   1ea2870 <GameCore::Player::Manager::GetAliveFreeCities() const@plt>
    0x2182c92: mov    rbp,rax
    0x2182c95: mov    rdi,rbp
    0x2182c98: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2182c9d: mov    rbx,rax
    0x2182ca0: mov    rdi,rbp
    0x2182ca3: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2182ca8: mov    r15,rax
    0x2182cab: cmp    rbx,r15
    0x2182cae: je     2182d35
    0x2182cb4: mov    r13,rsp
    0x2182cb7: nop    WORD PTR [rax+rax*1+0x0]
    0x2182cc0: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2182cc5: mov    ebp,eax
    0x2182cc7: mov    edi,0x2c8
    0x2182ccc: mov    ecx,0x6b
    0x2182cd1: mov    r8d,0x33
    0x2182cd7: xor    r9d,r9d
    0x2182cda: mov    esi,ebp
    0x2182cdc: lea    rdx,[rip+0xcabb6b]        # 2e2e84e <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x8e>
    0x2182ce3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2182ce8: mov    r12,rax
    0x2182ceb: mov    rdi,r12
    0x2182cee: call   1e34f00 <GameCore::AI::Religious::Religious()@plt>
    0x2182cf3: mov    QWORD PTR [rsp],r12
    0x2182cf7: mov    rdi,r14
    0x2182cfa: mov    rsi,r13
    0x2182cfd: call   1e63710 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::push_back(std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >&&)@plt>
    0x2182d02: mov    rdi,QWORD PTR [rsp]
    0x2182d06: mov    QWORD PTR [rsp],0x0
    0x2182d0e: test   rdi,rdi
    0x2182d11: je     2182d19
    0x2182d13: mov    rax,QWORD PTR [rdi]
    0x2182d16: call   QWORD PTR [rax+0x8]
    0x2182d19: mov    rdi,r14
    0x2182d1c: call   1e26bd0 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::back()@plt>
    0x2182d21: mov    rdi,QWORD PTR [rax]
    0x2182d24: mov    rsi,QWORD PTR [rbx]
    0x2182d27: call   1f31930 <GameCore::AI::Religious::Initialize(GameCore::Player::Instance*)@plt>
    0x2182d2c: add    rbx,0x8
    0x2182d30: cmp    r15,rbx
    0x2182d33: jne    2182cc0
    0x2182d35: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2182d3a: mov    rdi,rax
    0x2182d3d: call   1f6f490 <GameCore::Player::Manager::GetAliveBarbarians() const@plt>
    0x2182d42: mov    rbp,rax
    0x2182d45: mov    rdi,rbp
    0x2182d48: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2182d4d: mov    rbx,rax
    0x2182d50: mov    rdi,rbp
    0x2182d53: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2182d58: mov    r15,rax
    0x2182d5b: cmp    rbx,r15
    0x2182d5e: je     2182de5
    0x2182d64: mov    r13,rsp
    0x2182d67: nop    WORD PTR [rax+rax*1+0x0]
    0x2182d70: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2182d75: mov    ebp,eax
    0x2182d77: mov    edi,0x2c8
    0x2182d7c: mov    ecx,0x71
    0x2182d81: mov    r8d,0x33
    0x2182d87: xor    r9d,r9d
    0x2182d8a: mov    esi,ebp
    0x2182d8c: lea    rdx,[rip+0xcababb]        # 2e2e84e <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x8e>
    0x2182d93: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2182d98: mov    r12,rax
    0x2182d9b: mov    rdi,r12
    0x2182d9e: call   1e34f00 <GameCore::AI::Religious::Religious()@plt>
    0x2182da3: mov    QWORD PTR [rsp],r12
    0x2182da7: mov    rdi,r14
    0x2182daa: mov    rsi,r13
    0x2182dad: call   1e63710 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::push_back(std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >&&)@plt>
    0x2182db2: mov    rdi,QWORD PTR [rsp]
    0x2182db6: mov    QWORD PTR [rsp],0x0
    0x2182dbe: test   rdi,rdi
    0x2182dc1: je     2182dc9
    0x2182dc3: mov    rax,QWORD PTR [rdi]
    0x2182dc6: call   QWORD PTR [rax+0x8]
    0x2182dc9: mov    rdi,r14
    0x2182dcc: call   1e26bd0 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::back()@plt>
    0x2182dd1: mov    rdi,QWORD PTR [rax]
    0x2182dd4: mov    rsi,QWORD PTR [rbx]
    0x2182dd7: call   1f31930 <GameCore::AI::Religious::Initialize(GameCore::Player::Instance*)@plt>
    0x2182ddc: add    rbx,0x8
    0x2182de0: cmp    r15,rbx
    0x2182de3: jne    2182d70
    0x2182de5: add    rsp,0x8
    0x2182de9: pop    rbx
    0x2182dea: pop    r12
    0x2182dec: pop    r13
    0x2182dee: pop    r14
    0x2182df0: pop    r15
    0x2182df2: pop    rbp
    0x2182df3: ret
    0x2182df4: jmp    2182e2d
    0x2182df6: mov    rbx,rax
    0x2182df9: lea    rdx,[rip+0xcaba4e]        # 2e2e84e <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x8e>
    0x2182e00: mov    ecx,0x71
    0x2182e05: jmp    2182e5e
    0x2182e07: jmp    2182e2d
    0x2182e09: mov    rbx,rax
    0x2182e0c: lea    rdx,[rip+0xcaba3b]        # 2e2e84e <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x8e>
    0x2182e13: mov    ecx,0x6b
    0x2182e18: jmp    2182e5e
    0x2182e1a: jmp    2182e2d
    0x2182e1c: mov    rbx,rax
    0x2182e1f: lea    rdx,[rip+0xcaba28]        # 2e2e84e <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x8e>
    0x2182e26: mov    ecx,0x65
    0x2182e2b: jmp    2182e5e
    0x2182e2d: mov    rbx,rax
    0x2182e30: mov    rdi,QWORD PTR [rsp]
    0x2182e34: mov    QWORD PTR [rsp],0x0
    0x2182e3c: test   rdi,rdi
    0x2182e3f: je     2182e47
    0x2182e41: mov    rax,QWORD PTR [rdi]
    0x2182e44: call   QWORD PTR [rax+0x8]
    0x2182e47: mov    rdi,rbx
    0x2182e4a: call   1f76d40 <_Unwind_Resume@plt>
    0x2182e4f: mov    rbx,rax
    0x2182e52: lea    rdx,[rip+0xcab9f5]        # 2e2e84e <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x8e>
    0x2182e59: mov    ecx,0x5f
    0x2182e5e: mov    r8d,0x33
    0x2182e64: xor    r9d,r9d
    0x2182e67: mov    rdi,r12
    0x2182e6a: mov    esi,ebp
    0x2182e6c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2182e71: mov    rdi,rbx
    0x2182e74: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2182b00";
}
// XP2 pending 0x2182e80
void GameCore::AI::ReligiousManager::Destroy() {
    /* XP2 assembly
    0x2182e80: push   r15
    0x2182e82: push   r14
    0x2182e84: push   rbx
    0x2182e85: mov    r14,rdi
    0x2182e88: call   1f90ae0 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::begin()@plt>
    0x2182e8d: mov    rbx,rax
    0x2182e90: mov    rdi,r14
    0x2182e93: call   1e9ab20 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::end()@plt>
    0x2182e98: mov    r15,rax
    0x2182e9b: cmp    rbx,r15
    0x2182e9e: je     2182eb1
    0x2182ea0: mov    rdi,QWORD PTR [rbx]
    0x2182ea3: call   1e18250 <GameCore::AI::Religious::Uninitialize()@plt>
    0x2182ea8: add    rbx,0x8
    0x2182eac: cmp    r15,rbx
    0x2182eaf: jne    2182ea0
    0x2182eb1: mov    rdi,r14
    0x2182eb4: pop    rbx
    0x2182eb5: pop    r14
    0x2182eb7: pop    r15
    0x2182eb9: jmp    1e16170 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::clear()@plt>
    */
    throw "TODO: reconstruct 0x2182e80";
}
// XP2 pending 0x2182ec0
GameCore::AI::Religious & GameCore::AI::ReligiousManager::GetReligiousAi(GameCore::PlayerTypes player) {
    /* XP2 assembly
    0x2182ec0: push   rbp
    0x2182ec1: push   r15
    0x2182ec3: push   r14
    0x2182ec5: push   rbx
    0x2182ec6: push   rax
    0x2182ec7: mov    r15d,esi
    0x2182eca: mov    r14,rdi
    0x2182ecd: call   1f90ae0 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::begin()@plt>
    0x2182ed2: mov    rbx,rax
    0x2182ed5: mov    rdi,r14
    0x2182ed8: call   1e9ab20 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::end()@plt>
    0x2182edd: mov    rbp,rax
    0x2182ee0: cmp    rbx,rbp
    0x2182ee3: je     2182f06
    0x2182ee5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2182ef0: mov    rdi,QWORD PTR [rbx]
    0x2182ef3: call   1edbd40 <GameCore::AI::Religious::GetOwner() const@plt>
    0x2182ef8: cmp    eax,r15d
    0x2182efb: je     2182f13
    0x2182efd: add    rbx,0x8
    0x2182f01: cmp    rbp,rbx
    0x2182f04: jne    2182ef0
    0x2182f06: xor    esi,esi
    0x2182f08: mov    rdi,r14
    0x2182f0b: call   1f9f720 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::operator[](unsigned int)@plt>
    0x2182f10: mov    rbx,rax
    0x2182f13: mov    rax,QWORD PTR [rbx]
    0x2182f16: add    rsp,0x8
    0x2182f1a: pop    rbx
    0x2182f1b: pop    r14
    0x2182f1d: pop    r15
    0x2182f1f: pop    rbp
    0x2182f20: ret
    */
    throw "TODO: reconstruct 0x2182ec0";
}
// XP2 pending 0x2182f30
const GameCore::AI::Religious & GameCore::AI::ReligiousManager::GetReligiousAi(GameCore::PlayerTypes player) const {
    /* XP2 assembly
    0x2182f30: push   rbp
    0x2182f31: push   r15
    0x2182f33: push   r14
    0x2182f35: push   rbx
    0x2182f36: push   rax
    0x2182f37: mov    r15d,esi
    0x2182f3a: mov    r14,rdi
    0x2182f3d: call   1f4ab70 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::begin() const@plt>
    0x2182f42: mov    rbx,rax
    0x2182f45: mov    rdi,r14
    0x2182f48: call   1f622f0 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::end() const@plt>
    0x2182f4d: mov    rbp,rax
    0x2182f50: cmp    rbx,rbp
    0x2182f53: je     2182f76
    0x2182f55: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2182f60: mov    rdi,QWORD PTR [rbx]
    0x2182f63: call   1edbd40 <GameCore::AI::Religious::GetOwner() const@plt>
    0x2182f68: cmp    eax,r15d
    0x2182f6b: je     2182f83
    0x2182f6d: add    rbx,0x8
    0x2182f71: cmp    rbp,rbx
    0x2182f74: jne    2182f60
    0x2182f76: xor    esi,esi
    0x2182f78: mov    rdi,r14
    0x2182f7b: call   1e3e230 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2182f80: mov    rbx,rax
    0x2182f83: mov    rax,QWORD PTR [rbx]
    0x2182f86: add    rsp,0x8
    0x2182f8a: pop    rbx
    0x2182f8b: pop    r14
    0x2182f8d: pop    r15
    0x2182f8f: pop    rbp
    0x2182f90: ret
    */
    throw "TODO: reconstruct 0x2182f30";
}
// XP2 pending 0x2182fa0
void GameCore::AI::ReligiousManager::OnPlayerIntroduced(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2182fa0: push   rax
    0x2182fa1: cmp    esi,0xffffffff
    0x2182fa4: je     2182fab
    0x2182fa6: call   1ed45e0 <GameCore::AI::ReligiousManager::AddReligiousAi(GameCore::PlayerTypes)@plt>
    0x2182fab: pop    rax
    0x2182fac: ret
    */
    throw "TODO: reconstruct 0x2182fa0";
}
// XP2 pending 0x2182a20
AutoVariableString GameCore::AI::ReligiousManager::toString() const {
    /* XP2 assembly
    0x2182a20: push   rbx
    0x2182a21: mov    rbx,rdi
    0x2182a24: lea    rsi,[rip+0xc7a327]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2182a2b: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2182a30: mov    rax,rbx
    0x2182a33: pop    rbx
    0x2182a34: ret
    */
    throw "TODO: reconstruct 0x2182a20";
}
// XP2 pending 0x2183190
FAutoArchive * GameCore::AI::ReligiousManager::CreateMajorCivReligious(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData) {
    /* XP2 assembly
    0x2183190: push   r15
    0x2183192: push   r14
    0x2183194: push   rbx
    0x2183195: sub    rsp,0x10
    0x2183199: mov    r14,rsi
    0x218319c: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x21831a1: lea    rbx,[rsp+0x8]
    0x21831a6: mov    rdi,rbx
    0x21831a9: mov    rsi,rax
    0x21831ac: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x21831b1: mov    rdi,rbx
    0x21831b4: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x21831b9: mov    edi,eax
    0x21831bb: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21831c0: mov    r15,rax
    0x21831c3: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21831c8: mov    rdi,rax
    0x21831cb: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21831d0: mov    rdi,rax
    0x21831d3: call   1e267a0 <GameCore::AI::GlobalAi::GetReligiousManager()@plt>
    0x21831d8: mov    rbx,rax
    0x21831db: mov    rdi,r15
    0x21831de: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21831e3: mov    rdi,rbx
    0x21831e6: mov    esi,eax
    0x21831e8: call   1ed45e0 <GameCore::AI::ReligiousManager::AddReligiousAi(GameCore::PlayerTypes)@plt>
    0x21831ed: mov    rbx,rax
    0x21831f0: mov    rdi,rbx
    0x21831f3: call   1f49ee0 <GameCore::AI::Religious::GetAutoArchive()@plt>
    0x21831f8: mov    rdi,rax
    0x21831fb: mov    rsi,r14
    0x21831fe: call   1f9a130 <FAutoArchive::load(Serialization::IStream&)@plt>
    0x2183203: mov    rdi,rbx
    0x2183206: mov    rsi,r15
    0x2183209: call   1f2d480 <GameCore::AI::Religious::PostAutoArchiveCreate(GameCore::Player::Instance*)@plt>
    0x218320e: mov    rdi,rbx
    0x2183211: call   1f49ee0 <GameCore::AI::Religious::GetAutoArchive()@plt>
    0x2183216: add    rsp,0x10
    0x218321a: pop    rbx
    0x218321b: pop    r14
    0x218321d: pop    r15
    0x218321f: ret
    */
    throw "TODO: reconstruct 0x2183190";
}
// XP2 pending 0x2183220
bool GameCore::AI::ReligiousManager::DestroyMajorCivReligious(FAutoArchiveHeader & destroyArchive) {
    /* XP2 assembly
    0x2183220: push   r14
    0x2183222: push   rbx
    0x2183223: push   rax
    0x2183224: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x2183229: mov    rbx,rsp
    0x218322c: mov    rdi,rbx
    0x218322f: mov    rsi,rax
    0x2183232: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x2183237: mov    rdi,rbx
    0x218323a: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x218323f: mov    edi,eax
    0x2183241: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2183246: mov    r14,rax
    0x2183249: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x218324e: mov    rdi,rax
    0x2183251: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2183256: mov    rdi,rax
    0x2183259: call   1e267a0 <GameCore::AI::GlobalAi::GetReligiousManager()@plt>
    0x218325e: mov    rbx,rax
    0x2183261: mov    rdi,r14
    0x2183264: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2183269: mov    rdi,rbx
    0x218326c: mov    esi,eax
    0x218326e: call   1e9b8f0 <GameCore::AI::ReligiousManager::RemoveReligiousAi(GameCore::PlayerTypes)@plt>
    0x2183273: mov    al,0x1
    0x2183275: add    rsp,0x8
    0x2183279: pop    rbx
    0x218327a: pop    r14
    0x218327c: ret
    */
    throw "TODO: reconstruct 0x2183220";
}
// XP2 pending 0x2182fb0
GameCore::AI::Religious & GameCore::AI::ReligiousManager::AddReligiousAi(GameCore::PlayerTypes player) {
    /* XP2 assembly
    0x2182fb0: push   rbp
    0x2182fb1: push   r15
    0x2182fb3: push   r14
    0x2182fb5: push   r12
    0x2182fb7: push   rbx
    0x2182fb8: sub    rsp,0x10
    0x2182fbc: mov    r12d,esi
    0x2182fbf: mov    r15,rdi
    0x2182fc2: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2182fc7: mov    rdi,rax
    0x2182fca: mov    esi,r12d
    0x2182fcd: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2182fd2: test   al,al
    0x2182fd4: je     21830aa
    0x2182fda: mov    rdi,r15
    0x2182fdd: call   1f90ae0 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::begin()@plt>
    0x2182fe2: mov    rbx,rax
    0x2182fe5: mov    rdi,r15
    0x2182fe8: call   1e9ab20 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::end()@plt>
    0x2182fed: mov    rbp,rax
    0x2182ff0: cmp    rbx,rbp
    0x2182ff3: je     218301a
    0x2182ff5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2183000: mov    rdi,QWORD PTR [rbx]
    0x2183003: call   1edbd40 <GameCore::AI::Religious::GetOwner() const@plt>
    0x2183008: cmp    eax,r12d
    0x218300b: je     21830b7
    0x2183011: add    rbx,0x8
    0x2183015: cmp    rbp,rbx
    0x2183018: jne    2183000
    0x218301a: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x218301f: mov    r14d,eax
    0x2183022: lea    rdx,[rip+0xcab825]        # 2e2e84e <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x8e>
    0x2183029: mov    edi,0x2c8
    0x218302e: mov    ecx,0xab
    0x2183033: mov    r8d,0x33
    0x2183039: xor    r9d,r9d
    0x218303c: mov    esi,r14d
    0x218303f: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2183044: mov    rbx,rax
    0x2183047: mov    rdi,rbx
    0x218304a: call   1e34f00 <GameCore::AI::Religious::Religious()@plt>
    0x218304f: mov    QWORD PTR [rsp+0x8],rbx
    0x2183054: lea    rsi,[rsp+0x8]
    0x2183059: mov    rdi,r15
    0x218305c: call   1e63710 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::push_back(std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >&&)@plt>
    0x2183061: mov    rdi,QWORD PTR [rsp+0x8]
    0x2183066: mov    QWORD PTR [rsp+0x8],0x0
    0x218306f: test   rdi,rdi
    0x2183072: je     218307a
    0x2183074: mov    rax,QWORD PTR [rdi]
    0x2183077: call   QWORD PTR [rax+0x8]
    0x218307a: mov    rdi,r15
    0x218307d: call   1e26bd0 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::back()@plt>
    0x2183082: mov    rbx,QWORD PTR [rax]
    0x2183085: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x218308a: mov    rdi,rax
    0x218308d: mov    esi,r12d
    0x2183090: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2183095: mov    rdi,rbx
    0x2183098: mov    rsi,rax
    0x218309b: call   1f31930 <GameCore::AI::Religious::Initialize(GameCore::Player::Instance*)@plt>
    0x21830a0: mov    rdi,r15
    0x21830a3: call   1e26bd0 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::back()@plt>
    0x21830a8: jmp    21830b4
    0x21830aa: xor    esi,esi
    0x21830ac: mov    rdi,r15
    0x21830af: call   1f9f720 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::operator[](unsigned int)@plt>
    0x21830b4: mov    rbx,rax
    0x21830b7: mov    rax,QWORD PTR [rbx]
    0x21830ba: add    rsp,0x10
    0x21830be: pop    rbx
    0x21830bf: pop    r12
    0x21830c1: pop    r14
    0x21830c3: pop    r15
    0x21830c5: pop    rbp
    0x21830c6: ret
    0x21830c7: mov    rbp,rax
    0x21830ca: mov    rdi,QWORD PTR [rsp+0x8]
    0x21830cf: mov    QWORD PTR [rsp+0x8],0x0
    0x21830d8: test   rdi,rdi
    0x21830db: je     21830e3
    0x21830dd: mov    rax,QWORD PTR [rdi]
    0x21830e0: call   QWORD PTR [rax+0x8]
    0x21830e3: mov    rdi,rbp
    0x21830e6: call   1f76d40 <_Unwind_Resume@plt>
    0x21830eb: mov    rbp,rax
    0x21830ee: lea    rdx,[rip+0xcab759]        # 2e2e84e <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x8e>
    0x21830f5: mov    ecx,0xab
    0x21830fa: mov    r8d,0x33
    0x2183100: xor    r9d,r9d
    0x2183103: mov    rdi,rbx
    0x2183106: mov    esi,r14d
    0x2183109: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x218310e: mov    rdi,rbp
    0x2183111: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2182fb0";
}
// XP2 pending 0x2183120
void GameCore::AI::ReligiousManager::RemoveReligiousAi(GameCore::PlayerTypes player) {
    /* XP2 assembly
    0x2183120: push   rbp
    0x2183121: push   r14
    0x2183123: push   rbx
    0x2183124: mov    ebp,esi
    0x2183126: mov    r14,rdi
    0x2183129: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x218312e: mov    rdi,rax
    0x2183131: mov    esi,ebp
    0x2183133: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2183138: test   al,al
    0x218313a: je     2183184
    0x218313c: mov    rdi,r14
    0x218313f: call   1f90ae0 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::begin()@plt>
    0x2183144: mov    rbx,rax
    0x2183147: jmp    2183154
    0x2183149: nop    DWORD PTR [rax+0x0]
    0x2183150: add    rbx,0x8
    0x2183154: mov    rdi,r14
    0x2183157: call   1e9ab20 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::end()@plt>
    0x218315c: cmp    rbx,rax
    0x218315f: je     2183184
    0x2183161: mov    rdi,QWORD PTR [rbx]
    0x2183164: call   1edbd40 <GameCore::AI::Religious::GetOwner() const@plt>
    0x2183169: cmp    eax,ebp
    0x218316b: jne    2183150
    0x218316d: mov    rdi,QWORD PTR [rbx]
    0x2183170: call   1e18250 <GameCore::AI::Religious::Uninitialize()@plt>
    0x2183175: mov    rdi,r14
    0x2183178: mov    rsi,rbx
    0x218317b: pop    rbx
    0x218317c: pop    r14
    0x218317e: pop    rbp
    0x218317f: jmp    1f55f50 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::erase(std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >*)@plt>
    0x2183184: pop    rbx
    0x2183185: pop    r14
    0x2183187: pop    rbp
    0x2183188: ret
    */
    throw "TODO: reconstruct 0x2183120";
}
#endif // XP2 scaffold
