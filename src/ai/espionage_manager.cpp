
#if 0 // XP2 scaffold
// GameCore::AI::EspionageManager
// XP2 pending 0x20b9440
GameCore::AI::EspionageManager::EspionageManager() {
    /* XP2 assembly
    0x20b9440: jmp    1e38540 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::vector()@plt>
    */
    throw "TODO: reconstruct 0x20b9440";
}
// XP2 pending 0x20b9450
GameCore::AI::EspionageManager::~EspionageManager() {
    /* XP2 assembly
    0x20b9450: jmp    1e2ff20 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x20b9450";
}
// XP2 pending 0x20b9460
GameCore::AI::EspionageManager::EspionageManager(GameCore::AI::EspionageManager && rhs) {
    /* XP2 assembly
    0x20b9460: push   r14
    0x20b9462: push   rbx
    0x20b9463: push   rax
    0x20b9464: mov    r14,rsi
    0x20b9467: mov    rbx,rdi
    0x20b946a: call   1e38540 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::vector()@plt>
    0x20b946f: mov    rdi,rbx
    0x20b9472: mov    rsi,r14
    0x20b9475: call   1f47d10 <GameCore::AI::EspionageManager::operator=(GameCore::AI::EspionageManager&&)@plt>
    0x20b947a: add    rsp,0x8
    0x20b947e: pop    rbx
    0x20b947f: pop    r14
    0x20b9481: ret
    0x20b9482: mov    r14,rax
    0x20b9485: mov    rdi,rbx
    0x20b9488: call   1e2ff20 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::~vector()@plt>
    0x20b948d: mov    rdi,r14
    0x20b9490: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20b9460";
}
// XP2 pending 0x20b94a0
GameCore::AI::EspionageManager & GameCore::AI::EspionageManager::operator=(GameCore::AI::EspionageManager && rhs) {
    /* XP2 assembly
    0x20b94a0: push   r14
    0x20b94a2: push   rbx
    0x20b94a3: sub    rsp,0x28
    0x20b94a7: mov    r14,rsi
    0x20b94aa: mov    rbx,rdi
    0x20b94ad: lea    rdi,[rsp+0x8]
    0x20b94b2: mov    rsi,rbx
    0x20b94b5: call   1ed15f0 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::vector(eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>&&)@plt>
    0x20b94ba: mov    rdi,rbx
    0x20b94bd: mov    rsi,r14
    0x20b94c0: call   1e8b170 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::operator=(eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>&&)@plt>
    0x20b94c5: lea    rsi,[rsp+0x8]
    0x20b94ca: mov    rdi,r14
    0x20b94cd: call   1e8b170 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::operator=(eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>&&)@plt>
    0x20b94d2: lea    rdi,[rsp+0x8]
    0x20b94d7: call   1e2ff20 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::~vector()@plt>
    0x20b94dc: mov    rax,rbx
    0x20b94df: add    rsp,0x28
    0x20b94e3: pop    rbx
    0x20b94e4: pop    r14
    0x20b94e6: ret
    0x20b94e7: mov    rbx,rax
    0x20b94ea: lea    rdi,[rsp+0x8]
    0x20b94ef: call   1e2ff20 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::~vector()@plt>
    0x20b94f4: mov    rdi,rbx
    0x20b94f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20b94a0";
}
// XP2 pending 0x20b9500
void GameCore::AI::EspionageManager::Initialize() {
    /* XP2 assembly
    0x20b9500: push   rbp
    0x20b9501: push   r15
    0x20b9503: push   r14
    0x20b9505: push   r13
    0x20b9507: push   r12
    0x20b9509: push   rbx
    0x20b950a: push   rax
    0x20b950b: mov    r14,rdi
    0x20b950e: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20b9513: mov    rdi,rax
    0x20b9516: call   1fb96c8 <GameCore::Player::Manager::GetWasEverAliveCount() const@plt>
    0x20b951b: mov    rdi,r14
    0x20b951e: mov    esi,eax
    0x20b9520: call   1f5fe10 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::reserve(unsigned int)@plt>
    0x20b9525: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20b952a: mov    rdi,rax
    0x20b952d: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x20b9532: mov    rbp,rax
    0x20b9535: mov    rdi,rbp
    0x20b9538: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20b953d: mov    rbx,rax
    0x20b9540: mov    rdi,rbp
    0x20b9543: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20b9548: mov    r15,rax
    0x20b954b: cmp    rbx,r15
    0x20b954e: je     20b95df
    0x20b9554: mov    r13,rsp
    0x20b9557: nop    WORD PTR [rax+rax*1+0x0]
    0x20b9560: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20b9565: mov    ebp,eax
    0x20b9567: mov    edi,0x2a8
    0x20b956c: mov    ecx,0x5a
    0x20b9571: mov    r8d,0x33
    0x20b9577: xor    r9d,r9d
    0x20b957a: mov    esi,ebp
    0x20b957c: lea    rdx,[rip+0xd5118b]        # 2e0a70e <typeinfo name for std::__1::__function::__base<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>+0x4e>
    0x20b9583: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20b9588: mov    r12,rax
    0x20b958b: mov    rdi,r12
    0x20b958e: call   1f961f0 <GameCore::AI::Espionage::Espionage()@plt>
    0x20b9593: mov    QWORD PTR [rsp],r12
    0x20b9597: mov    rdi,r14
    0x20b959a: mov    rsi,r13
    0x20b959d: call   1e36300 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::push_back(std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >&&)@plt>
    0x20b95a2: mov    rbp,QWORD PTR [rsp]
    0x20b95a6: mov    QWORD PTR [rsp],0x0
    0x20b95ae: test   rbp,rbp
    0x20b95b1: je     20b95c3
    0x20b95b3: mov    rdi,rbp
    0x20b95b6: call   1f59f60 <GameCore::AI::Espionage::~Espionage()@plt>
    0x20b95bb: mov    rdi,rbp
    0x20b95be: call   1e79f60 <operator delete(void*)@plt>
    0x20b95c3: mov    rdi,r14
    0x20b95c6: call   1f39130 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::back()@plt>
    0x20b95cb: mov    rdi,QWORD PTR [rax]
    0x20b95ce: mov    rsi,QWORD PTR [rbx]
    0x20b95d1: call   1e3a940 <GameCore::AI::Espionage::Initialize(GameCore::Player::Instance*)@plt>
    0x20b95d6: add    rbx,0x8
    0x20b95da: cmp    r15,rbx
    0x20b95dd: jne    20b9560
    0x20b95df: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20b95e4: mov    rdi,rax
    0x20b95e7: call   1f089d0 <GameCore::Player::Manager::GetAliveMinors() const@plt>
    0x20b95ec: mov    rbp,rax
    0x20b95ef: mov    rdi,rbp
    0x20b95f2: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20b95f7: mov    rbx,rax
    0x20b95fa: mov    rdi,rbp
    0x20b95fd: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20b9602: mov    r15,rax
    0x20b9605: cmp    rbx,r15
    0x20b9608: je     20b969f
    0x20b960e: mov    r13,rsp
    0x20b9611: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20b9620: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20b9625: mov    ebp,eax
    0x20b9627: mov    edi,0x2a8
    0x20b962c: mov    ecx,0x60
    0x20b9631: mov    r8d,0x33
    0x20b9637: xor    r9d,r9d
    0x20b963a: mov    esi,ebp
    0x20b963c: lea    rdx,[rip+0xd510cb]        # 2e0a70e <typeinfo name for std::__1::__function::__base<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>+0x4e>
    0x20b9643: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20b9648: mov    r12,rax
    0x20b964b: mov    rdi,r12
    0x20b964e: call   1f961f0 <GameCore::AI::Espionage::Espionage()@plt>
    0x20b9653: mov    QWORD PTR [rsp],r12
    0x20b9657: mov    rdi,r14
    0x20b965a: mov    rsi,r13
    0x20b965d: call   1e36300 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::push_back(std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >&&)@plt>
    0x20b9662: mov    rbp,QWORD PTR [rsp]
    0x20b9666: mov    QWORD PTR [rsp],0x0
    0x20b966e: test   rbp,rbp
    0x20b9671: je     20b9683
    0x20b9673: mov    rdi,rbp
    0x20b9676: call   1f59f60 <GameCore::AI::Espionage::~Espionage()@plt>
    0x20b967b: mov    rdi,rbp
    0x20b967e: call   1e79f60 <operator delete(void*)@plt>
    0x20b9683: mov    rdi,r14
    0x20b9686: call   1f39130 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::back()@plt>
    0x20b968b: mov    rdi,QWORD PTR [rax]
    0x20b968e: mov    rsi,QWORD PTR [rbx]
    0x20b9691: call   1e3a940 <GameCore::AI::Espionage::Initialize(GameCore::Player::Instance*)@plt>
    0x20b9696: add    rbx,0x8
    0x20b969a: cmp    r15,rbx
    0x20b969d: jne    20b9620
    0x20b969f: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20b96a4: mov    rdi,rax
    0x20b96a7: call   1ea2870 <GameCore::Player::Manager::GetAliveFreeCities() const@plt>
    0x20b96ac: mov    rbp,rax
    0x20b96af: mov    rdi,rbp
    0x20b96b2: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20b96b7: mov    rbx,rax
    0x20b96ba: mov    rdi,rbp
    0x20b96bd: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20b96c2: mov    r15,rax
    0x20b96c5: cmp    rbx,r15
    0x20b96c8: je     20b975f
    0x20b96ce: mov    r13,rsp
    0x20b96d1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20b96e0: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20b96e5: mov    ebp,eax
    0x20b96e7: mov    edi,0x2a8
    0x20b96ec: mov    ecx,0x66
    0x20b96f1: mov    r8d,0x33
    0x20b96f7: xor    r9d,r9d
    0x20b96fa: mov    esi,ebp
    0x20b96fc: lea    rdx,[rip+0xd5100b]        # 2e0a70e <typeinfo name for std::__1::__function::__base<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>+0x4e>
    0x20b9703: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20b9708: mov    r12,rax
    0x20b970b: mov    rdi,r12
    0x20b970e: call   1f961f0 <GameCore::AI::Espionage::Espionage()@plt>
    0x20b9713: mov    QWORD PTR [rsp],r12
    0x20b9717: mov    rdi,r14
    0x20b971a: mov    rsi,r13
    0x20b971d: call   1e36300 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::push_back(std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >&&)@plt>
    0x20b9722: mov    rbp,QWORD PTR [rsp]
    0x20b9726: mov    QWORD PTR [rsp],0x0
    0x20b972e: test   rbp,rbp
    0x20b9731: je     20b9743
    0x20b9733: mov    rdi,rbp
    0x20b9736: call   1f59f60 <GameCore::AI::Espionage::~Espionage()@plt>
    0x20b973b: mov    rdi,rbp
    0x20b973e: call   1e79f60 <operator delete(void*)@plt>
    0x20b9743: mov    rdi,r14
    0x20b9746: call   1f39130 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::back()@plt>
    0x20b974b: mov    rdi,QWORD PTR [rax]
    0x20b974e: mov    rsi,QWORD PTR [rbx]
    0x20b9751: call   1e3a940 <GameCore::AI::Espionage::Initialize(GameCore::Player::Instance*)@plt>
    0x20b9756: add    rbx,0x8
    0x20b975a: cmp    r15,rbx
    0x20b975d: jne    20b96e0
    0x20b975f: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20b9764: mov    rdi,rax
    0x20b9767: call   1f6f490 <GameCore::Player::Manager::GetAliveBarbarians() const@plt>
    0x20b976c: mov    rbp,rax
    0x20b976f: mov    rdi,rbp
    0x20b9772: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20b9777: mov    rbx,rax
    0x20b977a: mov    rdi,rbp
    0x20b977d: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20b9782: mov    r15,rax
    0x20b9785: cmp    rbx,r15
    0x20b9788: je     20b981f
    0x20b978e: mov    r13,rsp
    0x20b9791: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20b97a0: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20b97a5: mov    ebp,eax
    0x20b97a7: mov    edi,0x2a8
    0x20b97ac: mov    ecx,0x6c
    0x20b97b1: mov    r8d,0x33
    0x20b97b7: xor    r9d,r9d
    0x20b97ba: mov    esi,ebp
    0x20b97bc: lea    rdx,[rip+0xd50f4b]        # 2e0a70e <typeinfo name for std::__1::__function::__base<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>+0x4e>
    0x20b97c3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20b97c8: mov    r12,rax
    0x20b97cb: mov    rdi,r12
    0x20b97ce: call   1f961f0 <GameCore::AI::Espionage::Espionage()@plt>
    0x20b97d3: mov    QWORD PTR [rsp],r12
    0x20b97d7: mov    rdi,r14
    0x20b97da: mov    rsi,r13
    0x20b97dd: call   1e36300 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::push_back(std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >&&)@plt>
    0x20b97e2: mov    rbp,QWORD PTR [rsp]
    0x20b97e6: mov    QWORD PTR [rsp],0x0
    0x20b97ee: test   rbp,rbp
    0x20b97f1: je     20b9803
    0x20b97f3: mov    rdi,rbp
    0x20b97f6: call   1f59f60 <GameCore::AI::Espionage::~Espionage()@plt>
    0x20b97fb: mov    rdi,rbp
    0x20b97fe: call   1e79f60 <operator delete(void*)@plt>
    0x20b9803: mov    rdi,r14
    0x20b9806: call   1f39130 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::back()@plt>
    0x20b980b: mov    rdi,QWORD PTR [rax]
    0x20b980e: mov    rsi,QWORD PTR [rbx]
    0x20b9811: call   1e3a940 <GameCore::AI::Espionage::Initialize(GameCore::Player::Instance*)@plt>
    0x20b9816: add    rbx,0x8
    0x20b981a: cmp    r15,rbx
    0x20b981d: jne    20b97a0
    0x20b981f: add    rsp,0x8
    0x20b9823: pop    rbx
    0x20b9824: pop    r12
    0x20b9826: pop    r13
    0x20b9828: pop    r14
    0x20b982a: pop    r15
    0x20b982c: pop    rbp
    0x20b982d: ret
    0x20b982e: jmp    20b9867
    0x20b9830: mov    rbx,rax
    0x20b9833: lea    rdx,[rip+0xd50ed4]        # 2e0a70e <typeinfo name for std::__1::__function::__base<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>+0x4e>
    0x20b983a: mov    ecx,0x6c
    0x20b983f: jmp    20b98a2
    0x20b9841: jmp    20b9867
    0x20b9843: mov    rbx,rax
    0x20b9846: lea    rdx,[rip+0xd50ec1]        # 2e0a70e <typeinfo name for std::__1::__function::__base<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>+0x4e>
    0x20b984d: mov    ecx,0x66
    0x20b9852: jmp    20b98a2
    0x20b9854: jmp    20b9867
    0x20b9856: mov    rbx,rax
    0x20b9859: lea    rdx,[rip+0xd50eae]        # 2e0a70e <typeinfo name for std::__1::__function::__base<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>+0x4e>
    0x20b9860: mov    ecx,0x60
    0x20b9865: jmp    20b98a2
    0x20b9867: mov    rbx,rax
    0x20b986a: mov    rbp,QWORD PTR [rsp]
    0x20b986e: mov    QWORD PTR [rsp],0x0
    0x20b9876: test   rbp,rbp
    0x20b9879: je     20b988b
    0x20b987b: mov    rdi,rbp
    0x20b987e: call   1f59f60 <GameCore::AI::Espionage::~Espionage()@plt>
    0x20b9883: mov    rdi,rbp
    0x20b9886: call   1e79f60 <operator delete(void*)@plt>
    0x20b988b: mov    rdi,rbx
    0x20b988e: call   1f76d40 <_Unwind_Resume@plt>
    0x20b9893: mov    rbx,rax
    0x20b9896: lea    rdx,[rip+0xd50e71]        # 2e0a70e <typeinfo name for std::__1::__function::__base<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>+0x4e>
    0x20b989d: mov    ecx,0x5a
    0x20b98a2: mov    r8d,0x33
    0x20b98a8: xor    r9d,r9d
    0x20b98ab: mov    rdi,r12
    0x20b98ae: mov    esi,ebp
    0x20b98b0: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20b98b5: mov    rdi,rbx
    0x20b98b8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20b9500";
}
// XP2 pending 0x20b98c0
void GameCore::AI::EspionageManager::Destroy() {
    /* XP2 assembly
    0x20b98c0: push   r15
    0x20b98c2: push   r14
    0x20b98c4: push   rbx
    0x20b98c5: mov    r14,rdi
    0x20b98c8: call   1f0e190 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::begin()@plt>
    0x20b98cd: mov    rbx,rax
    0x20b98d0: mov    rdi,r14
    0x20b98d3: call   1e95b20 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::end()@plt>
    0x20b98d8: mov    r15,rax
    0x20b98db: cmp    rbx,r15
    0x20b98de: je     20b98f1
    0x20b98e0: mov    rdi,QWORD PTR [rbx]
    0x20b98e3: call   1f40500 <GameCore::AI::Espionage::Uninitialize()@plt>
    0x20b98e8: add    rbx,0x8
    0x20b98ec: cmp    r15,rbx
    0x20b98ef: jne    20b98e0
    0x20b98f1: mov    rdi,r14
    0x20b98f4: pop    rbx
    0x20b98f5: pop    r14
    0x20b98f7: pop    r15
    0x20b98f9: jmp    1f2c4d0 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::clear()@plt>
    */
    throw "TODO: reconstruct 0x20b98c0";
}
// XP2 pending 0x20b9900
GameCore::AI::Espionage & GameCore::AI::EspionageManager::GetEspionageAi(GameCore::PlayerTypes player) {
    /* XP2 assembly
    0x20b9900: push   rbp
    0x20b9901: push   r15
    0x20b9903: push   r14
    0x20b9905: push   rbx
    0x20b9906: push   rax
    0x20b9907: mov    r15d,esi
    0x20b990a: mov    r14,rdi
    0x20b990d: call   1f0e190 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::begin()@plt>
    0x20b9912: mov    rbx,rax
    0x20b9915: mov    rdi,r14
    0x20b9918: call   1e95b20 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::end()@plt>
    0x20b991d: mov    rbp,rax
    0x20b9920: cmp    rbx,rbp
    0x20b9923: je     20b9946
    0x20b9925: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20b9930: mov    rdi,QWORD PTR [rbx]
    0x20b9933: call   1f35770 <GameCore::AI::Espionage::GetOwner() const@plt>
    0x20b9938: cmp    eax,r15d
    0x20b993b: je     20b9953
    0x20b993d: add    rbx,0x8
    0x20b9941: cmp    rbp,rbx
    0x20b9944: jne    20b9930
    0x20b9946: xor    esi,esi
    0x20b9948: mov    rdi,r14
    0x20b994b: call   1f45230 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::operator[](unsigned int)@plt>
    0x20b9950: mov    rbx,rax
    0x20b9953: mov    rax,QWORD PTR [rbx]
    0x20b9956: add    rsp,0x8
    0x20b995a: pop    rbx
    0x20b995b: pop    r14
    0x20b995d: pop    r15
    0x20b995f: pop    rbp
    0x20b9960: ret
    */
    throw "TODO: reconstruct 0x20b9900";
}
// XP2 pending 0x20b9970
const GameCore::AI::Espionage & GameCore::AI::EspionageManager::GetEspionageAi(GameCore::PlayerTypes player) const {
    /* XP2 assembly
    0x20b9970: push   rbp
    0x20b9971: push   r15
    0x20b9973: push   r14
    0x20b9975: push   rbx
    0x20b9976: push   rax
    0x20b9977: mov    r15d,esi
    0x20b997a: mov    r14,rdi
    0x20b997d: call   1e750c0 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::begin() const@plt>
    0x20b9982: mov    rbx,rax
    0x20b9985: mov    rdi,r14
    0x20b9988: call   1e7fcf0 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::end() const@plt>
    0x20b998d: mov    rbp,rax
    0x20b9990: cmp    rbx,rbp
    0x20b9993: je     20b99b6
    0x20b9995: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20b99a0: mov    rdi,QWORD PTR [rbx]
    0x20b99a3: call   1f35770 <GameCore::AI::Espionage::GetOwner() const@plt>
    0x20b99a8: cmp    eax,r15d
    0x20b99ab: je     20b99c3
    0x20b99ad: add    rbx,0x8
    0x20b99b1: cmp    rbp,rbx
    0x20b99b4: jne    20b99a0
    0x20b99b6: xor    esi,esi
    0x20b99b8: mov    rdi,r14
    0x20b99bb: call   1f4f0a0 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::operator[](unsigned int) const@plt>
    0x20b99c0: mov    rbx,rax
    0x20b99c3: mov    rax,QWORD PTR [rbx]
    0x20b99c6: add    rsp,0x8
    0x20b99ca: pop    rbx
    0x20b99cb: pop    r14
    0x20b99cd: pop    r15
    0x20b99cf: pop    rbp
    0x20b99d0: ret
    */
    throw "TODO: reconstruct 0x20b9970";
}
// XP2 pending 0x20b9bd0
void GameCore::AI::EspionageManager::OnPlayerIntroduced(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x20b9bd0: push   rax
    0x20b9bd1: cmp    esi,0xffffffff
    0x20b9bd4: je     20b9bdb
    0x20b9bd6: call   1e35b90 <GameCore::AI::EspionageManager::AddEspionageAi(GameCore::PlayerTypes)@plt>
    0x20b9bdb: pop    rax
    0x20b9bdc: ret
    */
    throw "TODO: reconstruct 0x20b9bd0";
}
// XP2 pending 0x20b9420
AutoVariableString GameCore::AI::EspionageManager::toString() const {
    /* XP2 assembly
    0x20b9420: push   rbx
    0x20b9421: mov    rbx,rdi
    0x20b9424: lea    rsi,[rip+0xd43927]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x20b942b: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20b9430: mov    rax,rbx
    0x20b9433: pop    rbx
    0x20b9434: ret
    */
    throw "TODO: reconstruct 0x20b9420";
}
// XP2 pending 0x20b9be0
FAutoArchive * GameCore::AI::EspionageManager::CreateMajorCivEspionage(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData) {
    /* XP2 assembly
    0x20b9be0: push   r15
    0x20b9be2: push   r14
    0x20b9be4: push   rbx
    0x20b9be5: sub    rsp,0x10
    0x20b9be9: mov    r14,rsi
    0x20b9bec: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x20b9bf1: lea    rbx,[rsp+0x8]
    0x20b9bf6: mov    rdi,rbx
    0x20b9bf9: mov    rsi,rax
    0x20b9bfc: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x20b9c01: mov    rdi,rbx
    0x20b9c04: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x20b9c09: mov    edi,eax
    0x20b9c0b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20b9c10: mov    r15,rax
    0x20b9c13: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20b9c18: mov    rdi,rax
    0x20b9c1b: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x20b9c20: mov    rdi,rax
    0x20b9c23: call   1f34de0 <GameCore::AI::GlobalAi::GetEspionageManager()@plt>
    0x20b9c28: mov    rbx,rax
    0x20b9c2b: mov    rdi,r15
    0x20b9c2e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b9c33: mov    rdi,rbx
    0x20b9c36: mov    esi,eax
    0x20b9c38: call   1e35b90 <GameCore::AI::EspionageManager::AddEspionageAi(GameCore::PlayerTypes)@plt>
    0x20b9c3d: mov    rbx,rax
    0x20b9c40: mov    rdi,rbx
    0x20b9c43: call   1f87aa0 <GameCore::AI::Espionage::GetAutoArchive()@plt>
    0x20b9c48: mov    rdi,rax
    0x20b9c4b: mov    rsi,r14
    0x20b9c4e: call   1f9a130 <FAutoArchive::load(Serialization::IStream&)@plt>
    0x20b9c53: mov    rdi,rbx
    0x20b9c56: call   1f87aa0 <GameCore::AI::Espionage::GetAutoArchive()@plt>
    0x20b9c5b: add    rsp,0x10
    0x20b9c5f: pop    rbx
    0x20b9c60: pop    r14
    0x20b9c62: pop    r15
    0x20b9c64: ret
    */
    throw "TODO: reconstruct 0x20b9be0";
}
// XP2 pending 0x20b9c70
bool GameCore::AI::EspionageManager::DestroyMajorCivEspionage(FAutoArchiveHeader & destroyArchive) {
    /* XP2 assembly
    0x20b9c70: push   r14
    0x20b9c72: push   rbx
    0x20b9c73: push   rax
    0x20b9c74: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x20b9c79: mov    rbx,rsp
    0x20b9c7c: mov    rdi,rbx
    0x20b9c7f: mov    rsi,rax
    0x20b9c82: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x20b9c87: mov    rdi,rbx
    0x20b9c8a: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x20b9c8f: mov    edi,eax
    0x20b9c91: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20b9c96: mov    r14,rax
    0x20b9c99: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20b9c9e: mov    rdi,rax
    0x20b9ca1: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x20b9ca6: mov    rdi,rax
    0x20b9ca9: call   1f34de0 <GameCore::AI::GlobalAi::GetEspionageManager()@plt>
    0x20b9cae: mov    rbx,rax
    0x20b9cb1: mov    rdi,r14
    0x20b9cb4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b9cb9: mov    rdi,rbx
    0x20b9cbc: mov    esi,eax
    0x20b9cbe: call   1e0f650 <GameCore::AI::EspionageManager::RemoveEspionageAi(GameCore::PlayerTypes)@plt>
    0x20b9cc3: mov    al,0x1
    0x20b9cc5: add    rsp,0x8
    0x20b9cc9: pop    rbx
    0x20b9cca: pop    r14
    0x20b9ccc: ret
    */
    throw "TODO: reconstruct 0x20b9c70";
}
// XP2 pending 0x20b99e0
GameCore::AI::Espionage & GameCore::AI::EspionageManager::AddEspionageAi(GameCore::PlayerTypes player) {
    /* XP2 assembly
    0x20b99e0: push   rbp
    0x20b99e1: push   r15
    0x20b99e3: push   r14
    0x20b99e5: push   r12
    0x20b99e7: push   rbx
    0x20b99e8: sub    rsp,0x10
    0x20b99ec: mov    r12d,esi
    0x20b99ef: mov    r15,rdi
    0x20b99f2: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20b99f7: mov    rdi,rax
    0x20b99fa: mov    esi,r12d
    0x20b99fd: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x20b9a02: test   al,al
    0x20b9a04: je     20b9ae4
    0x20b9a0a: mov    rdi,r15
    0x20b9a0d: call   1f0e190 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::begin()@plt>
    0x20b9a12: mov    rbx,rax
    0x20b9a15: mov    rdi,r15
    0x20b9a18: call   1e95b20 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::end()@plt>
    0x20b9a1d: mov    rbp,rax
    0x20b9a20: cmp    rbx,rbp
    0x20b9a23: je     20b9a4a
    0x20b9a25: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20b9a30: mov    rdi,QWORD PTR [rbx]
    0x20b9a33: call   1f35770 <GameCore::AI::Espionage::GetOwner() const@plt>
    0x20b9a38: cmp    eax,r12d
    0x20b9a3b: je     20b9af1
    0x20b9a41: add    rbx,0x8
    0x20b9a45: cmp    rbp,rbx
    0x20b9a48: jne    20b9a30
    0x20b9a4a: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20b9a4f: mov    r14d,eax
    0x20b9a52: lea    rdx,[rip+0xd50cb5]        # 2e0a70e <typeinfo name for std::__1::__function::__base<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>+0x4e>
    0x20b9a59: mov    edi,0x2a8
    0x20b9a5e: mov    ecx,0x9d
    0x20b9a63: mov    r8d,0x33
    0x20b9a69: xor    r9d,r9d
    0x20b9a6c: mov    esi,r14d
    0x20b9a6f: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20b9a74: mov    rbx,rax
    0x20b9a77: mov    rdi,rbx
    0x20b9a7a: call   1f961f0 <GameCore::AI::Espionage::Espionage()@plt>
    0x20b9a7f: mov    QWORD PTR [rsp+0x8],rbx
    0x20b9a84: lea    rsi,[rsp+0x8]
    0x20b9a89: mov    rdi,r15
    0x20b9a8c: call   1e36300 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::push_back(std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >&&)@plt>
    0x20b9a91: mov    rbx,QWORD PTR [rsp+0x8]
    0x20b9a96: mov    QWORD PTR [rsp+0x8],0x0
    0x20b9a9f: test   rbx,rbx
    0x20b9aa2: je     20b9ab4
    0x20b9aa4: mov    rdi,rbx
    0x20b9aa7: call   1f59f60 <GameCore::AI::Espionage::~Espionage()@plt>
    0x20b9aac: mov    rdi,rbx
    0x20b9aaf: call   1e79f60 <operator delete(void*)@plt>
    0x20b9ab4: mov    rdi,r15
    0x20b9ab7: call   1f39130 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::back()@plt>
    0x20b9abc: mov    rbx,QWORD PTR [rax]
    0x20b9abf: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20b9ac4: mov    rdi,rax
    0x20b9ac7: mov    esi,r12d
    0x20b9aca: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20b9acf: mov    rdi,rbx
    0x20b9ad2: mov    rsi,rax
    0x20b9ad5: call   1e3a940 <GameCore::AI::Espionage::Initialize(GameCore::Player::Instance*)@plt>
    0x20b9ada: mov    rdi,r15
    0x20b9add: call   1f39130 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::back()@plt>
    0x20b9ae2: jmp    20b9aee
    0x20b9ae4: xor    esi,esi
    0x20b9ae6: mov    rdi,r15
    0x20b9ae9: call   1f45230 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::operator[](unsigned int)@plt>
    0x20b9aee: mov    rbx,rax
    0x20b9af1: mov    rax,QWORD PTR [rbx]
    0x20b9af4: add    rsp,0x10
    0x20b9af8: pop    rbx
    0x20b9af9: pop    r12
    0x20b9afb: pop    r14
    0x20b9afd: pop    r15
    0x20b9aff: pop    rbp
    0x20b9b00: ret
    0x20b9b01: mov    rbp,rax
    0x20b9b04: mov    rbx,QWORD PTR [rsp+0x8]
    0x20b9b09: mov    QWORD PTR [rsp+0x8],0x0
    0x20b9b12: test   rbx,rbx
    0x20b9b15: je     20b9b27
    0x20b9b17: mov    rdi,rbx
    0x20b9b1a: call   1f59f60 <GameCore::AI::Espionage::~Espionage()@plt>
    0x20b9b1f: mov    rdi,rbx
    0x20b9b22: call   1e79f60 <operator delete(void*)@plt>
    0x20b9b27: mov    rdi,rbp
    0x20b9b2a: call   1f76d40 <_Unwind_Resume@plt>
    0x20b9b2f: mov    rbp,rax
    0x20b9b32: lea    rdx,[rip+0xd50bd5]        # 2e0a70e <typeinfo name for std::__1::__function::__base<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>+0x4e>
    0x20b9b39: mov    ecx,0x9d
    0x20b9b3e: mov    r8d,0x33
    0x20b9b44: xor    r9d,r9d
    0x20b9b47: mov    rdi,rbx
    0x20b9b4a: mov    esi,r14d
    0x20b9b4d: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20b9b52: mov    rdi,rbp
    0x20b9b55: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20b99e0";
}
// XP2 pending 0x20b9b60
void GameCore::AI::EspionageManager::RemoveEspionageAi(GameCore::PlayerTypes player) {
    /* XP2 assembly
    0x20b9b60: push   rbp
    0x20b9b61: push   r14
    0x20b9b63: push   rbx
    0x20b9b64: mov    ebp,esi
    0x20b9b66: mov    r14,rdi
    0x20b9b69: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20b9b6e: mov    rdi,rax
    0x20b9b71: mov    esi,ebp
    0x20b9b73: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x20b9b78: test   al,al
    0x20b9b7a: je     20b9bc4
    0x20b9b7c: mov    rdi,r14
    0x20b9b7f: call   1f0e190 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::begin()@plt>
    0x20b9b84: mov    rbx,rax
    0x20b9b87: jmp    20b9b94
    0x20b9b89: nop    DWORD PTR [rax+0x0]
    0x20b9b90: add    rbx,0x8
    0x20b9b94: mov    rdi,r14
    0x20b9b97: call   1e95b20 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::end()@plt>
    0x20b9b9c: cmp    rbx,rax
    0x20b9b9f: je     20b9bc4
    0x20b9ba1: mov    rdi,QWORD PTR [rbx]
    0x20b9ba4: call   1f35770 <GameCore::AI::Espionage::GetOwner() const@plt>
    0x20b9ba9: cmp    eax,ebp
    0x20b9bab: jne    20b9b90
    0x20b9bad: mov    rdi,QWORD PTR [rbx]
    0x20b9bb0: call   1f40500 <GameCore::AI::Espionage::Uninitialize()@plt>
    0x20b9bb5: mov    rdi,r14
    0x20b9bb8: mov    rsi,rbx
    0x20b9bbb: pop    rbx
    0x20b9bbc: pop    r14
    0x20b9bbe: pop    rbp
    0x20b9bbf: jmp    1f1d620 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::erase(std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >*)@plt>
    0x20b9bc4: pop    rbx
    0x20b9bc5: pop    r14
    0x20b9bc7: pop    rbp
    0x20b9bc8: ret
    */
    throw "TODO: reconstruct 0x20b9b60";
}
#endif // XP2 scaffold
