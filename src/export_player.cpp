
#if 0 // XP2 scaffold
// GameCore::Exports::Player
// XP2 pending 0x2c8c2e0
GameCore::Exports::Player::Player(GameCore::Player::Instance * pkPlayer) {
    /* XP2 assembly
    0x2c8c2e0: push   r14
    0x2c8c2e2: push   rbx
    0x2c8c2e3: push   rax
    0x2c8c2e4: mov    r14,rsi
    0x2c8c2e7: mov    rbx,rdi
    0x2c8c2ea: call   1f38180 <GameCore::Interfaces::IPlayer1::IPlayer1()@plt>
    0x2c8c2ef: mov    rax,QWORD PTR [rip+0xe85cca]        # 3b11fc0 <vtable for GameCore::Exports::Player+0x23600>
    0x2c8c2f6: add    rax,0x10
    0x2c8c2fa: mov    QWORD PTR [rbx],rax
    0x2c8c2fd: mov    QWORD PTR [rbx+0x8],r14
    0x2c8c301: mov    QWORD PTR [rbx+0x10],0x0
    0x2c8c309: mov    DWORD PTR [rbx+0x18],0x1
    0x2c8c310: test   r14,r14
    0x2c8c313: je     2c8c334
    0x2c8c315: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2c8c31a: test   rax,rax
    0x2c8c31d: je     2c8c334
    0x2c8c31f: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2c8c324: mov    rcx,QWORD PTR [rax]
    0x2c8c327: mov    rdi,rax
    0x2c8c32a: add    rsp,0x8
    0x2c8c32e: pop    rbx
    0x2c8c32f: pop    r14
    0x2c8c331: jmp    QWORD PTR [rcx+0x40]
    0x2c8c334: add    rsp,0x8
    0x2c8c338: pop    rbx
    0x2c8c339: pop    r14
    0x2c8c33b: ret
    */
    throw "TODO: reconstruct 0x2c8c2e0";
}
// XP2 pending 0x2c8c340
GameCore::Exports::Player::Player(const GameCore::Cache::Player::Instance * pkPlayer) {
    /* XP2 assembly
    0x2c8c340: push   r14
    0x2c8c342: push   rbx
    0x2c8c343: push   rax
    0x2c8c344: mov    r14,rsi
    0x2c8c347: mov    rbx,rdi
    0x2c8c34a: call   1f38180 <GameCore::Interfaces::IPlayer1::IPlayer1()@plt>
    0x2c8c34f: mov    rax,QWORD PTR [rip+0xe85c6a]        # 3b11fc0 <vtable for GameCore::Exports::Player+0x23600>
    0x2c8c356: add    rax,0x10
    0x2c8c35a: mov    QWORD PTR [rbx],rax
    0x2c8c35d: mov    QWORD PTR [rbx+0x8],0x0
    0x2c8c365: mov    QWORD PTR [rbx+0x10],r14
    0x2c8c369: mov    DWORD PTR [rbx+0x18],0x1
    0x2c8c370: add    rsp,0x8
    0x2c8c374: pop    rbx
    0x2c8c375: pop    r14
    0x2c8c377: ret
    */
    throw "TODO: reconstruct 0x2c8c340";
}
// XP2 pending 0x2c8c380
GameCore::Exports::Player::~Player() {
    /* XP2 assembly
    0x2c8c380: push   rax
    0x2c8c381: mov    rax,QWORD PTR [rip+0xe85c38]        # 3b11fc0 <vtable for GameCore::Exports::Player+0x23600>
    0x2c8c388: add    rax,0x10
    0x2c8c38c: mov    QWORD PTR [rdi],rax
    0x2c8c38f: cmp    QWORD PTR [rdi+0x8],0x0
    0x2c8c394: je     2c8c3ae
    0x2c8c396: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2c8c39b: test   rax,rax
    0x2c8c39e: je     2c8c3ae
    0x2c8c3a0: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2c8c3a5: mov    rcx,QWORD PTR [rax]
    0x2c8c3a8: mov    rdi,rax
    0x2c8c3ab: call   QWORD PTR [rcx+0x38]
    0x2c8c3ae: pop    rax
    0x2c8c3af: ret
    0x2c8c3b0: mov    rdi,rax
    0x2c8c3b3: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c8c380";
}
// XP2 pending 0x2c8c3c0
void * GameCore::Exports::Player::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c8c3c0: push   r15
    0x2c8c3c2: push   r14
    0x2c8c3c4: push   rbx
    0x2c8c3c5: mov    r14,rdx
    0x2c8c3c8: mov    rbx,rsi
    0x2c8c3cb: mov    r15,rdi
    0x2c8c3ce: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c8c3d3: mov    rcx,rdx
    0x2c8c3d6: mov    rdi,rbx
    0x2c8c3d9: mov    rsi,r14
    0x2c8c3dc: mov    rdx,rax
    0x2c8c3df: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8c3e4: test   al,al
    0x2c8c3e6: jne    2c8c402
    0x2c8c3e8: call   1ed8400 <GameCore::Interfaces::IPlayer1::GetInterfaceId()@plt>
    0x2c8c3ed: mov    rcx,rdx
    0x2c8c3f0: mov    rdi,rbx
    0x2c8c3f3: mov    rsi,r14
    0x2c8c3f6: mov    rdx,rax
    0x2c8c3f9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8c3fe: test   al,al
    0x2c8c400: je     2c8c416
    0x2c8c402: mov    rdi,r15
    0x2c8c405: call   1e10120 <GameCore::Exports::Player::IncrementReference()@plt>
    0x2c8c40a: mov    r14,r15
    0x2c8c40d: mov    rax,r14
    0x2c8c410: pop    rbx
    0x2c8c411: pop    r14
    0x2c8c413: pop    r15
    0x2c8c415: ret
    0x2c8c416: call   1e097f0 <GameCore::Interfaces::IPlayerCulturalIdentity1::GetInterfaceId()@plt>
    0x2c8c41b: mov    rcx,rdx
    0x2c8c41e: mov    rdi,rbx
    0x2c8c421: mov    rsi,r14
    0x2c8c424: mov    rdx,rax
    0x2c8c427: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8c42c: test   al,al
    0x2c8c42e: je     2c8c456
    0x2c8c430: cmp    QWORD PTR [r15+0x8],0x0
    0x2c8c435: je     2c8c500
    0x2c8c43b: mov    edi,0x18
    0x2c8c440: call   1f54470 <GameCore::Exports::PlayerCulturalIdentity::operator new(unsigned long)@plt>
    0x2c8c445: mov    r14,rax
    0x2c8c448: mov    rsi,QWORD PTR [r15+0x8]
    0x2c8c44c: mov    rdi,r14
    0x2c8c44f: call   1e25590 <GameCore::Exports::PlayerCulturalIdentity::PlayerCulturalIdentity(GameCore::Player::Instance const&)@plt>
    0x2c8c454: jmp    2c8c40d
    0x2c8c456: call   1f67630 <GameCore::Interfaces::IPlayerGovernors1::GetInterfaceId()@plt>
    0x2c8c45b: mov    rcx,rdx
    0x2c8c45e: mov    rdi,rbx
    0x2c8c461: mov    rsi,r14
    0x2c8c464: mov    rdx,rax
    0x2c8c467: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8c46c: test   al,al
    0x2c8c46e: je     2c8c480
    0x2c8c470: mov    rdi,QWORD PTR [r15+0x8]
    0x2c8c474: test   rdi,rdi
    0x2c8c477: je     2c8c4c7
    0x2c8c479: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2c8c47e: jmp    2c8c4d5
    0x2c8c480: call   1fb21e0 <GameCore::Interfaces::IPlayerStats1::GetInterfaceId()@plt>
    0x2c8c485: mov    rcx,rdx
    0x2c8c488: mov    rdi,rbx
    0x2c8c48b: mov    rsi,r14
    0x2c8c48e: mov    rdx,rax
    0x2c8c491: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8c496: test   al,al
    0x2c8c498: je     2c8c500
    0x2c8c49a: cmp    QWORD PTR [r15+0x8],0x0
    0x2c8c49f: je     2c8c500
    0x2c8c4a1: mov    edi,0x18
    0x2c8c4a6: call   1f7ade0 <GameCore::Exports::PlayerStats::operator new(unsigned long)@plt>
    0x2c8c4ab: mov    r14,rax
    0x2c8c4ae: mov    rdi,QWORD PTR [r15+0x8]
    0x2c8c4b2: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2c8c4b7: mov    rdi,r14
    0x2c8c4ba: mov    rsi,rax
    0x2c8c4bd: call   1e41720 <GameCore::Exports::PlayerStats::PlayerStats(GameCore::Player::Stats const&)@plt>
    0x2c8c4c2: jmp    2c8c40d
    0x2c8c4c7: mov    rdi,QWORD PTR [r15+0x10]
    0x2c8c4cb: test   rdi,rdi
    0x2c8c4ce: je     2c8c500
    0x2c8c4d0: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x2c8c4d5: mov    ebx,eax
    0x2c8c4d7: cmp    ebx,0xffffffff
    0x2c8c4da: je     2c8c500
    0x2c8c4dc: mov    edi,0x18
    0x2c8c4e1: call   1f1ddd0 <GameCore::Exports::PlayerGovernors::operator new(unsigned long)@plt>
    0x2c8c4e6: mov    r14,rax
    0x2c8c4e9: mov    edi,ebx
    0x2c8c4eb: call   1fa9db0 <GameCore::Player::Governors::Get(GameCore::PlayerTypes)@plt>
    0x2c8c4f0: mov    rdi,r14
    0x2c8c4f3: mov    rsi,rax
    0x2c8c4f6: call   1ea3ce0 <GameCore::Exports::PlayerGovernors::PlayerGovernors(GameCore::Player::Governors const&)@plt>
    0x2c8c4fb: jmp    2c8c40d
    0x2c8c500: xor    r14d,r14d
    0x2c8c503: jmp    2c8c40d
    0x2c8c508: mov    rbx,rax
    0x2c8c50b: mov    rdi,r14
    0x2c8c50e: call   1e9b920 <GameCore::Exports::PlayerStats::operator delete(void*)@plt>
    0x2c8c513: mov    rdi,rbx
    0x2c8c516: call   1f76d40 <_Unwind_Resume@plt>
    0x2c8c51b: mov    rbx,rax
    0x2c8c51e: mov    rdi,r14
    0x2c8c521: call   1ef4100 <GameCore::Exports::PlayerGovernors::operator delete(void*)@plt>
    0x2c8c526: mov    rdi,rbx
    0x2c8c529: call   1f76d40 <_Unwind_Resume@plt>
    0x2c8c52e: mov    rbx,rax
    0x2c8c531: mov    rdi,r14
    0x2c8c534: call   1e411b0 <GameCore::Exports::PlayerCulturalIdentity::operator delete(void*)@plt>
    0x2c8c539: mov    rdi,rbx
    0x2c8c53c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8c3c0";
}
// XP2 pending 0x2c8c560
int GameCore::Exports::Player::GetScore() const {
    /* XP2 assembly
    0x2c8c560: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8c564: test   rax,rax
    0x2c8c567: je     2c8c571
    0x2c8c569: mov    rdi,rax
    0x2c8c56c: jmp    1e3d8c0 <GameCore::Player::Instance::GetScore() const@plt>
    0x2c8c571: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8c575: jmp    1e9faf0 <GameCore::Cache::Player::Instance::GetScore() const@plt>
    */
    throw "TODO: reconstruct 0x2c8c560";
}
// XP2 pending 0x2c8c580
GameCore::EraTypes GameCore::Exports::Player::GetEra() const {
    /* XP2 assembly
    0x2c8c580: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8c584: test   rax,rax
    0x2c8c587: je     2c8c591
    0x2c8c589: mov    rdi,rax
    0x2c8c58c: jmp    1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x2c8c591: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8c595: jmp    1f9be70 <GameCore::Cache::Player::Instance::GetEra() const@plt>
    */
    throw "TODO: reconstruct 0x2c8c580";
}
// XP2 pending 0x2c8c5a0
GameCore::CivilizationTypes GameCore::Exports::Player::GetCivilization() const {
    /* XP2 assembly
    0x2c8c5a0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8c5a4: test   rax,rax
    0x2c8c5a7: je     2c8c5b1
    0x2c8c5a9: mov    rdi,rax
    0x2c8c5ac: jmp    1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x2c8c5b1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8c5b5: jmp    1ec26f0 <GameCore::Cache::Player::Instance::GetCivilization() const@plt>
    */
    throw "TODO: reconstruct 0x2c8c5a0";
}
// XP2 pending 0x2c8c5c0
GameCore::PlayerTypes GameCore::Exports::Player::GetID() const {
    /* XP2 assembly
    0x2c8c5c0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8c5c4: test   rax,rax
    0x2c8c5c7: je     2c8c5d1
    0x2c8c5c9: mov    rdi,rax
    0x2c8c5cc: jmp    1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2c8c5d1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8c5d5: jmp    1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    */
    throw "TODO: reconstruct 0x2c8c5c0";
}
// XP2 pending 0x2c8c5e0
GameCore::TeamTypes GameCore::Exports::Player::GetTeam() const {
    /* XP2 assembly
    0x2c8c5e0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8c5e4: test   rax,rax
    0x2c8c5e7: je     2c8c5f1
    0x2c8c5e9: mov    rdi,rax
    0x2c8c5ec: jmp    1eb03c0 <GameCore::Player::Instance::GetTeam() const@plt>
    0x2c8c5f1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8c5f5: jmp    1f5f0c0 <GameCore::Cache::Player::Instance::GetTeam() const@plt>
    */
    throw "TODO: reconstruct 0x2c8c5e0";
}
// XP2 pending 0x2c8c600
bool GameCore::Exports::Player::IsTurnActive() const {
    /* XP2 assembly
    0x2c8c600: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8c604: test   rax,rax
    0x2c8c607: je     2c8c611
    0x2c8c609: mov    rdi,rax
    0x2c8c60c: jmp    1e317a0 <GameCore::Player::Instance::IsTurnActive() const@plt>
    0x2c8c611: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8c615: jmp    1ee11f0 <GameCore::Cache::Player::Instance::IsTurnActive() const@plt>
    */
    throw "TODO: reconstruct 0x2c8c600";
}
// XP2 pending 0x2c8c620
bool GameCore::Exports::Player::IsSimultaneousTurns() const {
    /* XP2 assembly
    0x2c8c620: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8c624: test   rax,rax
    0x2c8c627: je     2c8c631
    0x2c8c629: mov    rdi,rax
    0x2c8c62c: jmp    1e2b1a0 <GameCore::Player::Instance::IsSimultaneousTurns() const@plt>
    0x2c8c631: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8c635: jmp    1eb3070 <GameCore::Cache::Player::Instance::IsSimultaneousTurns() const@plt>
    */
    throw "TODO: reconstruct 0x2c8c620";
}
// XP2 pending 0x2c8c640
bool GameCore::Exports::Player::NeedsTurnActiveUpdate() const {
    /* XP2 assembly
    0x2c8c640: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8c644: test   rax,rax
    0x2c8c647: je     2c8c651
    0x2c8c649: mov    rdi,rax
    0x2c8c64c: jmp    1f86740 <GameCore::Player::Processor::NeedsTurnActivateUpdate(GameCore::Player::Instance const&)@plt>
    0x2c8c651: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8c655: jmp    1e65480 <GameCore::Cache::Player::Instance::NeedsTurnActiveUpdate() const@plt>
    */
    throw "TODO: reconstruct 0x2c8c640";
}
// XP2 pending 0x2c8c660
bool GameCore::Exports::Player::PreviouslyActiveThisTurn() const {
    /* XP2 assembly
    0x2c8c660: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c8c664: test   rdi,rdi
    0x2c8c667: je     2c8c66e
    0x2c8c669: jmp    1e4d870 <GameCore::Player::Processor::PreviouslyActiveThisTurn(GameCore::Player::Instance&)@plt>
    0x2c8c66e: xor    eax,eax
    0x2c8c670: ret
    */
    throw "TODO: reconstruct 0x2c8c660";
}
// XP2 pending 0x2c8c680
bool GameCore::Exports::Player::IsAlive() const {
    /* XP2 assembly
    0x2c8c680: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8c684: test   rax,rax
    0x2c8c687: je     2c8c691
    0x2c8c689: mov    rdi,rax
    0x2c8c68c: jmp    1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x2c8c691: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8c695: jmp    1f16a70 <GameCore::Cache::Player::Instance::IsAlive() const@plt>
    */
    throw "TODO: reconstruct 0x2c8c680";
}
// XP2 pending 0x2c8c6a0
bool GameCore::Exports::Player::WasEverAlive() const {
    /* XP2 assembly
    0x2c8c6a0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8c6a4: test   rax,rax
    0x2c8c6a7: je     2c8c6b1
    0x2c8c6a9: mov    rdi,rax
    0x2c8c6ac: jmp    1e29dc0 <GameCore::Player::Instance::WasEverAlive() const@plt>
    0x2c8c6b1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8c6b5: jmp    1f6b0a0 <GameCore::Cache::Player::Instance::WasEverAlive() const@plt>
    */
    throw "TODO: reconstruct 0x2c8c6a0";
}
// XP2 pending 0x2c8c6c0
bool GameCore::Exports::Player::IsMajor() const {
    /* XP2 assembly
    0x2c8c6c0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8c6c4: test   rax,rax
    0x2c8c6c7: je     2c8c6d1
    0x2c8c6c9: mov    rdi,rax
    0x2c8c6cc: jmp    1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2c8c6d1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8c6d5: jmp    1eea110 <GameCore::Cache::Player::Instance::IsMajor() const@plt>
    */
    throw "TODO: reconstruct 0x2c8c6c0";
}
// XP2 pending 0x2c8c6e0
bool GameCore::Exports::Player::IsMinor() const {
    /* XP2 assembly
    0x2c8c6e0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8c6e4: test   rax,rax
    0x2c8c6e7: je     2c8c6f1
    0x2c8c6e9: mov    rdi,rax
    0x2c8c6ec: jmp    1f68370 <GameCore::Player::Instance::IsMinor() const@plt>
    0x2c8c6f1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8c6f5: jmp    1f6a960 <GameCore::Cache::Player::Instance::IsMinor() const@plt>
    */
    throw "TODO: reconstruct 0x2c8c6e0";
}
// XP2 pending 0x2c8c700
bool GameCore::Exports::Player::IsHuman() const {
    /* XP2 assembly
    0x2c8c700: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8c704: test   rax,rax
    0x2c8c707: je     2c8c711
    0x2c8c709: mov    rdi,rax
    0x2c8c70c: jmp    1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2c8c711: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8c715: jmp    1f6d1d0 <GameCore::Cache::Player::Instance::IsHuman() const@plt>
    */
    throw "TODO: reconstruct 0x2c8c700";
}
// XP2 pending 0x2c8c720
bool GameCore::Exports::Player::IsBarbarian() const {
    /* XP2 assembly
    0x2c8c720: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8c724: test   rax,rax
    0x2c8c727: je     2c8c731
    0x2c8c729: mov    rdi,rax
    0x2c8c72c: jmp    1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x2c8c731: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8c735: jmp    1ef3490 <GameCore::Cache::Player::Instance::IsBarbarian() const@plt>
    */
    throw "TODO: reconstruct 0x2c8c720";
}
// XP2 pending 0x2c8c740
GameCore::FixedPoint GameCore::Exports::Player::GetYieldRate(GameCore::YieldTypes eYield) const {
    /* XP2 assembly
    0x2c8c740: push   rbx
    0x2c8c741: mov    rbx,rdi
    0x2c8c744: mov    rax,QWORD PTR [rsi+0x8]
    0x2c8c748: test   rax,rax
    0x2c8c74b: je     2c8c75a
    0x2c8c74d: mov    rdi,rbx
    0x2c8c750: mov    rsi,rax
    0x2c8c753: call   1f16aa0 <GameCore::Player::Instance::GetYieldRate(GameCore::YieldTypes) const@plt>
    0x2c8c758: jmp    2c8c766
    0x2c8c75a: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c8c75e: mov    rdi,rbx
    0x2c8c761: call   1f5ca00 <GameCore::Cache::Player::Instance::GetYieldRate(GameCore::YieldTypes) const@plt>
    0x2c8c766: mov    rax,rbx
    0x2c8c769: pop    rbx
    0x2c8c76a: ret
    */
    throw "TODO: reconstruct 0x2c8c740";
}
// XP2 pending 0x2c8c770
GameCore::FixedPoint GameCore::Exports::Player::GetGoldBalance() const {
    /* XP2 assembly
    0x2c8c770: push   rbx
    0x2c8c771: mov    rbx,rdi
    0x2c8c774: mov    rdi,QWORD PTR [rsi+0x8]
    0x2c8c778: test   rdi,rdi
    0x2c8c77b: je     2c8c78f
    0x2c8c77d: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x2c8c782: mov    rdi,rbx
    0x2c8c785: mov    rsi,rax
    0x2c8c788: call   1fb8cb0 <GameCore::Player::Treasury::GetGoldBalance() const@plt>
    0x2c8c78d: jmp    2c8c7a3
    0x2c8c78f: mov    rdi,QWORD PTR [rsi+0x10]
    0x2c8c793: call   1e76890 <GameCore::Cache::Player::Instance::GetTreasury() const@plt>
    0x2c8c798: mov    rdi,rbx
    0x2c8c79b: mov    rsi,rax
    0x2c8c79e: call   1fb8b80 <GameCore::Cache::Player::Treasury::GetGoldBalance() const@plt>
    0x2c8c7a3: mov    rax,rbx
    0x2c8c7a6: pop    rbx
    0x2c8c7a7: ret
    */
    throw "TODO: reconstruct 0x2c8c770";
}
// XP2 pending 0x2c8c7b0
GameCore::FixedPoint GameCore::Exports::Player::GetFaithBalance() const {
    /* XP2 assembly
    0x2c8c7b0: push   rbx
    0x2c8c7b1: mov    rbx,rdi
    0x2c8c7b4: mov    rdi,QWORD PTR [rsi+0x8]
    0x2c8c7b8: test   rdi,rdi
    0x2c8c7bb: je     2c8c7cf
    0x2c8c7bd: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2c8c7c2: mov    rdi,rbx
    0x2c8c7c5: mov    rsi,rax
    0x2c8c7c8: call   1fb9728 <GameCore::Player::Religion::GetFaithBalance() const@plt>
    0x2c8c7cd: jmp    2c8c7e3
    0x2c8c7cf: mov    rdi,QWORD PTR [rsi+0x10]
    0x2c8c7d3: call   1e53480 <GameCore::Cache::Player::Instance::GetReligion() const@plt>
    0x2c8c7d8: mov    rdi,rbx
    0x2c8c7db: mov    rsi,rax
    0x2c8c7de: call   1fb8dc8 <GameCore::Cache::Player::Religion::GetFaithBalance() const@plt>
    0x2c8c7e3: mov    rax,rbx
    0x2c8c7e6: pop    rbx
    0x2c8c7e7: ret
    */
    throw "TODO: reconstruct 0x2c8c7b0";
}
// XP2 pending 0x2c8c7f0
int GameCore::Exports::Player::GetFavor() const {
    /* XP2 assembly
    0x2c8c7f0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8c7f4: test   rax,rax
    0x2c8c7f7: je     2c8c801
    0x2c8c7f9: mov    rdi,rax
    0x2c8c7fc: jmp    1f4f870 <GameCore::Player::Instance::GetFavor() const@plt>
    0x2c8c801: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8c805: jmp    1e905d0 <GameCore::Cache::Player::Instance::GetFavor() const@plt>
    */
    throw "TODO: reconstruct 0x2c8c7f0";
}
// XP2 pending 0x2c8c810
GameCore::Interfaces::IPlayerTechs1 * GameCore::Exports::Player::EditTechs() {
    /* XP2 assembly
    0x2c8c810: push   r14
    0x2c8c812: push   rbx
    0x2c8c813: push   rax
    0x2c8c814: mov    r14,rdi
    0x2c8c817: mov    edi,0x20
    0x2c8c81c: call   1ed9910 <GameCore::Exports::PlayerTechs::operator new(unsigned long)@plt>
    0x2c8c821: mov    rbx,rax
    0x2c8c824: mov    rdi,QWORD PTR [r14+0x8]
    0x2c8c828: call   1e764c0 <GameCore::Player::Instance::EditTechs()@plt>
    0x2c8c82d: mov    rdi,rbx
    0x2c8c830: mov    rsi,rax
    0x2c8c833: call   1e8ddd0 <GameCore::Exports::PlayerTechs::PlayerTechs(GameCore::Player::Techs*)@plt>
    0x2c8c838: mov    rax,rbx
    0x2c8c83b: add    rsp,0x8
    0x2c8c83f: pop    rbx
    0x2c8c840: pop    r14
    0x2c8c842: ret
    0x2c8c843: mov    r14,rax
    0x2c8c846: mov    rdi,rbx
    0x2c8c849: call   1f7a0e0 <GameCore::Exports::PlayerTechs::operator delete(void*)@plt>
    0x2c8c84e: mov    rdi,r14
    0x2c8c851: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8c810";
}
// XP2 pending 0x2c8c860
const GameCore::Interfaces::IPlayerTechs1 * GameCore::Exports::Player::GetTechs() const {
    /* XP2 assembly
    0x2c8c860: push   r15
    0x2c8c862: push   r14
    0x2c8c864: push   rbx
    0x2c8c865: mov    rbx,rdi
    0x2c8c868: mov    r14,QWORD PTR [rbx+0x8]
    0x2c8c86c: mov    edi,0x20
    0x2c8c871: call   1ed9910 <GameCore::Exports::PlayerTechs::operator new(unsigned long)@plt>
    0x2c8c876: mov    r15,rax
    0x2c8c879: cmp    r14,0x0
    0x2c8c87d: je     2c8c895
    0x2c8c87f: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c8c883: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2c8c888: mov    rdi,r15
    0x2c8c88b: mov    rsi,rax
    0x2c8c88e: call   1e8ddd0 <GameCore::Exports::PlayerTechs::PlayerTechs(GameCore::Player::Techs*)@plt>
    0x2c8c893: jmp    2c8c8a9
    0x2c8c895: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8c899: call   1f5c850 <GameCore::Cache::Player::Instance::GetTechs() const@plt>
    0x2c8c89e: mov    rdi,r15
    0x2c8c8a1: mov    rsi,rax
    0x2c8c8a4: call   1f74030 <GameCore::Exports::PlayerTechs::PlayerTechs(GameCore::Cache::Player::Techs const*)@plt>
    0x2c8c8a9: mov    rax,r15
    0x2c8c8ac: pop    rbx
    0x2c8c8ad: pop    r14
    0x2c8c8af: pop    r15
    0x2c8c8b1: ret
    0x2c8c8b2: jmp    2c8c8b4
    0x2c8c8b4: mov    r14,rax
    0x2c8c8b7: mov    rdi,r15
    0x2c8c8ba: call   1f7a0e0 <GameCore::Exports::PlayerTechs::operator delete(void*)@plt>
    0x2c8c8bf: mov    rdi,r14
    0x2c8c8c2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8c860";
}
// XP2 pending 0x2c8c8d0
GameCore::Interfaces::IPlayerCulture1 * GameCore::Exports::Player::EditCulture() {
    /* XP2 assembly
    0x2c8c8d0: push   r14
    0x2c8c8d2: push   rbx
    0x2c8c8d3: push   rax
    0x2c8c8d4: mov    r14,rdi
    0x2c8c8d7: mov    edi,0x20
    0x2c8c8dc: call   1f8e9c0 <GameCore::Exports::PlayerCulture::operator new(unsigned long)@plt>
    0x2c8c8e1: mov    rbx,rax
    0x2c8c8e4: mov    rdi,QWORD PTR [r14+0x8]
    0x2c8c8e8: call   1ebd660 <GameCore::Player::Instance::EditCulture()@plt>
    0x2c8c8ed: mov    rdi,rbx
    0x2c8c8f0: mov    rsi,rax
    0x2c8c8f3: call   1e79f80 <GameCore::Exports::PlayerCulture::PlayerCulture(GameCore::Player::Culture*)@plt>
    0x2c8c8f8: mov    rax,rbx
    0x2c8c8fb: add    rsp,0x8
    0x2c8c8ff: pop    rbx
    0x2c8c900: pop    r14
    0x2c8c902: ret
    0x2c8c903: mov    r14,rax
    0x2c8c906: mov    rdi,rbx
    0x2c8c909: call   1e3a1a0 <GameCore::Exports::PlayerCulture::operator delete(void*)@plt>
    0x2c8c90e: mov    rdi,r14
    0x2c8c911: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8c8d0";
}
// XP2 pending 0x2c8c920
const GameCore::Interfaces::IPlayerCulture1 * GameCore::Exports::Player::GetCulture() const {
    /* XP2 assembly
    0x2c8c920: push   r15
    0x2c8c922: push   r14
    0x2c8c924: push   rbx
    0x2c8c925: mov    rbx,rdi
    0x2c8c928: mov    r14,QWORD PTR [rbx+0x8]
    0x2c8c92c: mov    edi,0x20
    0x2c8c931: call   1f8e9c0 <GameCore::Exports::PlayerCulture::operator new(unsigned long)@plt>
    0x2c8c936: mov    r15,rax
    0x2c8c939: cmp    r14,0x0
    0x2c8c93d: je     2c8c955
    0x2c8c93f: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c8c943: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2c8c948: mov    rdi,r15
    0x2c8c94b: mov    rsi,rax
    0x2c8c94e: call   1e79f80 <GameCore::Exports::PlayerCulture::PlayerCulture(GameCore::Player::Culture*)@plt>
    0x2c8c953: jmp    2c8c969
    0x2c8c955: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8c959: call   1e16380 <GameCore::Cache::Player::Instance::GetCulture() const@plt>
    0x2c8c95e: mov    rdi,r15
    0x2c8c961: mov    rsi,rax
    0x2c8c964: call   1e090a0 <GameCore::Exports::PlayerCulture::PlayerCulture(GameCore::Cache::Player::Culture const*)@plt>
    0x2c8c969: mov    rax,r15
    0x2c8c96c: pop    rbx
    0x2c8c96d: pop    r14
    0x2c8c96f: pop    r15
    0x2c8c971: ret
    0x2c8c972: jmp    2c8c974
    0x2c8c974: mov    r14,rax
    0x2c8c977: mov    rdi,r15
    0x2c8c97a: call   1e3a1a0 <GameCore::Exports::PlayerCulture::operator delete(void*)@plt>
    0x2c8c97f: mov    rdi,r14
    0x2c8c982: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8c920";
}
// XP2 pending 0x2c8c990
GameCore::Interfaces::IPlayerDiplomacy1 * GameCore::Exports::Player::EditDiplomacy() {
    /* XP2 assembly
    0x2c8c990: push   r14
    0x2c8c992: push   rbx
    0x2c8c993: push   rax
    0x2c8c994: mov    r14,rdi
    0x2c8c997: mov    edi,0x28
    0x2c8c99c: call   1e904a0 <GameCore::Exports::PlayerDiplomacy::operator new(unsigned long)@plt>
    0x2c8c9a1: mov    rbx,rax
    0x2c8c9a4: mov    rdi,QWORD PTR [r14+0x8]
    0x2c8c9a8: call   1e9d610 <GameCore::Player::Instance::EditDiplomacy()@plt>
    0x2c8c9ad: mov    rdi,rbx
    0x2c8c9b0: mov    rsi,rax
    0x2c8c9b3: call   1f9a140 <GameCore::Exports::PlayerDiplomacy::PlayerDiplomacy(GameCore::Player::Diplomacy*)@plt>
    0x2c8c9b8: mov    rax,rbx
    0x2c8c9bb: add    rsp,0x8
    0x2c8c9bf: pop    rbx
    0x2c8c9c0: pop    r14
    0x2c8c9c2: ret
    0x2c8c9c3: mov    r14,rax
    0x2c8c9c6: mov    rdi,rbx
    0x2c8c9c9: call   1f7a5b0 <GameCore::Exports::PlayerDiplomacy::operator delete(void*)@plt>
    0x2c8c9ce: mov    rdi,r14
    0x2c8c9d1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8c990";
}
// XP2 pending 0x2c8c9e0
const GameCore::Interfaces::IPlayerDiplomacy1 * GameCore::Exports::Player::GetDiplomacy() const {
    /* XP2 assembly
    0x2c8c9e0: push   r15
    0x2c8c9e2: push   r14
    0x2c8c9e4: push   rbx
    0x2c8c9e5: mov    rbx,rdi
    0x2c8c9e8: mov    r14,QWORD PTR [rbx+0x8]
    0x2c8c9ec: mov    edi,0x28
    0x2c8c9f1: call   1e904a0 <GameCore::Exports::PlayerDiplomacy::operator new(unsigned long)@plt>
    0x2c8c9f6: mov    r15,rax
    0x2c8c9f9: cmp    r14,0x0
    0x2c8c9fd: je     2c8ca15
    0x2c8c9ff: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c8ca03: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2c8ca08: mov    rdi,r15
    0x2c8ca0b: mov    rsi,rax
    0x2c8ca0e: call   1f9a140 <GameCore::Exports::PlayerDiplomacy::PlayerDiplomacy(GameCore::Player::Diplomacy*)@plt>
    0x2c8ca13: jmp    2c8ca29
    0x2c8ca15: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8ca19: call   1f99ca0 <GameCore::Cache::Player::Instance::GetDiplomacy() const@plt>
    0x2c8ca1e: mov    rdi,r15
    0x2c8ca21: mov    rsi,rax
    0x2c8ca24: call   1fada30 <GameCore::Exports::PlayerDiplomacy::PlayerDiplomacy(GameCore::Cache::Player::Diplomacy const*)@plt>
    0x2c8ca29: mov    rax,r15
    0x2c8ca2c: pop    rbx
    0x2c8ca2d: pop    r14
    0x2c8ca2f: pop    r15
    0x2c8ca31: ret
    0x2c8ca32: jmp    2c8ca34
    0x2c8ca34: mov    r14,rax
    0x2c8ca37: mov    rdi,r15
    0x2c8ca3a: call   1f7a5b0 <GameCore::Exports::PlayerDiplomacy::operator delete(void*)@plt>
    0x2c8ca3f: mov    rdi,r14
    0x2c8ca42: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8c9e0";
}
// XP2 pending 0x2c8cbd0
GameCore::Interfaces::IPlayerReligion1 * GameCore::Exports::Player::EditReligion() {
    /* XP2 assembly
    0x2c8cbd0: push   r14
    0x2c8cbd2: push   rbx
    0x2c8cbd3: push   rax
    0x2c8cbd4: mov    r14,rdi
    0x2c8cbd7: mov    edi,0x20
    0x2c8cbdc: call   1f499d0 <GameCore::Exports::PlayerReligion::operator new(unsigned long)@plt>
    0x2c8cbe1: mov    rbx,rax
    0x2c8cbe4: mov    rdi,QWORD PTR [r14+0x8]
    0x2c8cbe8: call   1e6e590 <GameCore::Player::Instance::EditReligion()@plt>
    0x2c8cbed: mov    rdi,rbx
    0x2c8cbf0: mov    rsi,rax
    0x2c8cbf3: call   1f52840 <GameCore::Exports::PlayerReligion::PlayerReligion(GameCore::Player::Religion*)@plt>
    0x2c8cbf8: mov    rax,rbx
    0x2c8cbfb: add    rsp,0x8
    0x2c8cbff: pop    rbx
    0x2c8cc00: pop    r14
    0x2c8cc02: ret
    0x2c8cc03: mov    r14,rax
    0x2c8cc06: mov    rdi,rbx
    0x2c8cc09: call   1f5d630 <GameCore::Exports::PlayerReligion::operator delete(void*)@plt>
    0x2c8cc0e: mov    rdi,r14
    0x2c8cc11: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8cbd0";
}
// XP2 pending 0x2c8cc20
const GameCore::Interfaces::IPlayerReligion1 * GameCore::Exports::Player::GetReligion() const {
    /* XP2 assembly
    0x2c8cc20: push   r15
    0x2c8cc22: push   r14
    0x2c8cc24: push   rbx
    0x2c8cc25: mov    rbx,rdi
    0x2c8cc28: mov    r14,QWORD PTR [rbx+0x8]
    0x2c8cc2c: mov    edi,0x20
    0x2c8cc31: call   1f499d0 <GameCore::Exports::PlayerReligion::operator new(unsigned long)@plt>
    0x2c8cc36: mov    r15,rax
    0x2c8cc39: cmp    r14,0x0
    0x2c8cc3d: je     2c8cc55
    0x2c8cc3f: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c8cc43: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2c8cc48: mov    rdi,r15
    0x2c8cc4b: mov    rsi,rax
    0x2c8cc4e: call   1f52840 <GameCore::Exports::PlayerReligion::PlayerReligion(GameCore::Player::Religion*)@plt>
    0x2c8cc53: jmp    2c8cc69
    0x2c8cc55: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8cc59: call   1e53480 <GameCore::Cache::Player::Instance::GetReligion() const@plt>
    0x2c8cc5e: mov    rdi,r15
    0x2c8cc61: mov    rsi,rax
    0x2c8cc64: call   1ea7d90 <GameCore::Exports::PlayerReligion::PlayerReligion(GameCore::Cache::Player::Religion const*)@plt>
    0x2c8cc69: mov    rax,r15
    0x2c8cc6c: pop    rbx
    0x2c8cc6d: pop    r14
    0x2c8cc6f: pop    r15
    0x2c8cc71: ret
    0x2c8cc72: jmp    2c8cc74
    0x2c8cc74: mov    r14,rax
    0x2c8cc77: mov    rdi,r15
    0x2c8cc7a: call   1f5d630 <GameCore::Exports::PlayerReligion::operator delete(void*)@plt>
    0x2c8cc7f: mov    rdi,r14
    0x2c8cc82: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8cc20";
}
// XP2 pending 0x2c8ca50
GameCore::Interfaces::IPlayerTrade1 * GameCore::Exports::Player::EditTrade() {
    /* XP2 assembly
    0x2c8ca50: push   r14
    0x2c8ca52: push   rbx
    0x2c8ca53: push   rax
    0x2c8ca54: mov    r14,rdi
    0x2c8ca57: mov    edi,0x20
    0x2c8ca5c: call   1e69390 <GameCore::Exports::PlayerTrade::operator new(unsigned long)@plt>
    0x2c8ca61: mov    rbx,rax
    0x2c8ca64: mov    rdi,QWORD PTR [r14+0x8]
    0x2c8ca68: call   1e6dc60 <GameCore::Player::Instance::EditTrade()@plt>
    0x2c8ca6d: mov    rdi,rbx
    0x2c8ca70: mov    rsi,rax
    0x2c8ca73: call   1e60040 <GameCore::Exports::PlayerTrade::PlayerTrade(GameCore::Player::Trade*)@plt>
    0x2c8ca78: mov    rax,rbx
    0x2c8ca7b: add    rsp,0x8
    0x2c8ca7f: pop    rbx
    0x2c8ca80: pop    r14
    0x2c8ca82: ret
    0x2c8ca83: mov    r14,rax
    0x2c8ca86: mov    rdi,rbx
    0x2c8ca89: call   1eda570 <GameCore::Exports::PlayerTrade::operator delete(void*)@plt>
    0x2c8ca8e: mov    rdi,r14
    0x2c8ca91: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8ca50";
}
// XP2 pending 0x2c8caa0
const GameCore::Interfaces::IPlayerTrade1 * GameCore::Exports::Player::GetTrade() const {
    /* XP2 assembly
    0x2c8caa0: push   r15
    0x2c8caa2: push   r14
    0x2c8caa4: push   rbx
    0x2c8caa5: mov    rbx,rdi
    0x2c8caa8: mov    r14,QWORD PTR [rbx+0x8]
    0x2c8caac: mov    edi,0x20
    0x2c8cab1: call   1e69390 <GameCore::Exports::PlayerTrade::operator new(unsigned long)@plt>
    0x2c8cab6: mov    r15,rax
    0x2c8cab9: cmp    r14,0x0
    0x2c8cabd: je     2c8cad5
    0x2c8cabf: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c8cac3: call   1f6db60 <GameCore::Player::Instance::GetTrade() const@plt>
    0x2c8cac8: mov    rdi,r15
    0x2c8cacb: mov    rsi,rax
    0x2c8cace: call   1e60040 <GameCore::Exports::PlayerTrade::PlayerTrade(GameCore::Player::Trade*)@plt>
    0x2c8cad3: jmp    2c8cae9
    0x2c8cad5: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8cad9: call   1e5ce50 <GameCore::Cache::Player::Instance::GetTrade() const@plt>
    0x2c8cade: mov    rdi,r15
    0x2c8cae1: mov    rsi,rax
    0x2c8cae4: call   1f24730 <GameCore::Exports::PlayerTrade::PlayerTrade(GameCore::Cache::Player::Trade const*)@plt>
    0x2c8cae9: mov    rax,r15
    0x2c8caec: pop    rbx
    0x2c8caed: pop    r14
    0x2c8caef: pop    r15
    0x2c8caf1: ret
    0x2c8caf2: jmp    2c8caf4
    0x2c8caf4: mov    r14,rax
    0x2c8caf7: mov    rdi,r15
    0x2c8cafa: call   1eda570 <GameCore::Exports::PlayerTrade::operator delete(void*)@plt>
    0x2c8caff: mov    rdi,r14
    0x2c8cb02: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8caa0";
}
// XP2 pending 0x2c8cb10
GameCore::Interfaces::IPlayerTreasury1 * GameCore::Exports::Player::EditTreasury() {
    /* XP2 assembly
    0x2c8cb10: push   r14
    0x2c8cb12: push   rbx
    0x2c8cb13: push   rax
    0x2c8cb14: mov    r14,rdi
    0x2c8cb17: mov    edi,0x20
    0x2c8cb1c: call   1efa920 <GameCore::Exports::PlayerTreasury::operator new(unsigned long)@plt>
    0x2c8cb21: mov    rbx,rax
    0x2c8cb24: mov    rdi,QWORD PTR [r14+0x8]
    0x2c8cb28: call   1f48ff0 <GameCore::Player::Instance::EditTreasury()@plt>
    0x2c8cb2d: mov    rdi,rbx
    0x2c8cb30: mov    rsi,rax
    0x2c8cb33: call   1e65360 <GameCore::Exports::PlayerTreasury::PlayerTreasury(GameCore::Player::Treasury*)@plt>
    0x2c8cb38: mov    rax,rbx
    0x2c8cb3b: add    rsp,0x8
    0x2c8cb3f: pop    rbx
    0x2c8cb40: pop    r14
    0x2c8cb42: ret
    0x2c8cb43: mov    r14,rax
    0x2c8cb46: mov    rdi,rbx
    0x2c8cb49: call   1e50930 <GameCore::Exports::PlayerTreasury::operator delete(void*)@plt>
    0x2c8cb4e: mov    rdi,r14
    0x2c8cb51: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8cb10";
}
// XP2 pending 0x2c8cb60
const GameCore::Interfaces::IPlayerTreasury1 * GameCore::Exports::Player::GetTreasury() const {
    /* XP2 assembly
    0x2c8cb60: push   r15
    0x2c8cb62: push   r14
    0x2c8cb64: push   rbx
    0x2c8cb65: mov    rbx,rdi
    0x2c8cb68: mov    r14,QWORD PTR [rbx+0x8]
    0x2c8cb6c: mov    edi,0x20
    0x2c8cb71: call   1efa920 <GameCore::Exports::PlayerTreasury::operator new(unsigned long)@plt>
    0x2c8cb76: mov    r15,rax
    0x2c8cb79: cmp    r14,0x0
    0x2c8cb7d: je     2c8cb95
    0x2c8cb7f: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c8cb83: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x2c8cb88: mov    rdi,r15
    0x2c8cb8b: mov    rsi,rax
    0x2c8cb8e: call   1e65360 <GameCore::Exports::PlayerTreasury::PlayerTreasury(GameCore::Player::Treasury*)@plt>
    0x2c8cb93: jmp    2c8cba9
    0x2c8cb95: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8cb99: call   1e76890 <GameCore::Cache::Player::Instance::GetTreasury() const@plt>
    0x2c8cb9e: mov    rdi,r15
    0x2c8cba1: mov    rsi,rax
    0x2c8cba4: call   1fb76e0 <GameCore::Exports::PlayerTreasury::PlayerTreasury(GameCore::Cache::Player::Treasury const*)@plt>
    0x2c8cba9: mov    rax,r15
    0x2c8cbac: pop    rbx
    0x2c8cbad: pop    r14
    0x2c8cbaf: pop    r15
    0x2c8cbb1: ret
    0x2c8cbb2: jmp    2c8cbb4
    0x2c8cbb4: mov    r14,rax
    0x2c8cbb7: mov    rdi,r15
    0x2c8cbba: call   1e50930 <GameCore::Exports::PlayerTreasury::operator delete(void*)@plt>
    0x2c8cbbf: mov    rdi,r14
    0x2c8cbc2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8cb60";
}
// XP2 pending 0x2c8cc90
GameCore::Interfaces::IPlayerUnits1 * GameCore::Exports::Player::EditUnits() {
    /* XP2 assembly
    0x2c8cc90: push   r14
    0x2c8cc92: push   rbx
    0x2c8cc93: push   rax
    0x2c8cc94: mov    r14,rdi
    0x2c8cc97: mov    edi,0x20
    0x2c8cc9c: call   1ee9e10 <GameCore::Exports::PlayerUnits::operator new(unsigned long)@plt>
    0x2c8cca1: mov    rbx,rax
    0x2c8cca4: mov    rdi,QWORD PTR [r14+0x8]
    0x2c8cca8: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2c8ccad: mov    rdi,rbx
    0x2c8ccb0: mov    rsi,rax
    0x2c8ccb3: call   1f2d490 <GameCore::Exports::PlayerUnits::PlayerUnits(GameCore::Player::Units*)@plt>
    0x2c8ccb8: mov    rax,rbx
    0x2c8ccbb: add    rsp,0x8
    0x2c8ccbf: pop    rbx
    0x2c8ccc0: pop    r14
    0x2c8ccc2: ret
    0x2c8ccc3: mov    r14,rax
    0x2c8ccc6: mov    rdi,rbx
    0x2c8ccc9: call   1f116c0 <GameCore::Exports::PlayerUnits::operator delete(void*)@plt>
    0x2c8ccce: mov    rdi,r14
    0x2c8ccd1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8cc90";
}
// XP2 pending 0x2c8cce0
const GameCore::Interfaces::IPlayerUnits1 * GameCore::Exports::Player::GetUnits() const {
    /* XP2 assembly
    0x2c8cce0: push   r15
    0x2c8cce2: push   r14
    0x2c8cce4: push   rbx
    0x2c8cce5: mov    rbx,rdi
    0x2c8cce8: mov    r14,QWORD PTR [rbx+0x8]
    0x2c8ccec: mov    edi,0x20
    0x2c8ccf1: call   1ee9e10 <GameCore::Exports::PlayerUnits::operator new(unsigned long)@plt>
    0x2c8ccf6: mov    r15,rax
    0x2c8ccf9: cmp    r14,0x0
    0x2c8ccfd: je     2c8cd15
    0x2c8ccff: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c8cd03: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2c8cd08: mov    rdi,r15
    0x2c8cd0b: mov    rsi,rax
    0x2c8cd0e: call   1f2d490 <GameCore::Exports::PlayerUnits::PlayerUnits(GameCore::Player::Units*)@plt>
    0x2c8cd13: jmp    2c8cd29
    0x2c8cd15: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8cd19: call   1e5f520 <GameCore::Cache::Player::Instance::GetUnits() const@plt>
    0x2c8cd1e: mov    rdi,r15
    0x2c8cd21: mov    rsi,rax
    0x2c8cd24: call   1e7eed0 <GameCore::Exports::PlayerUnits::PlayerUnits(GameCore::Cache::Player::Units const*)@plt>
    0x2c8cd29: mov    rax,r15
    0x2c8cd2c: pop    rbx
    0x2c8cd2d: pop    r14
    0x2c8cd2f: pop    r15
    0x2c8cd31: ret
    0x2c8cd32: jmp    2c8cd34
    0x2c8cd34: mov    r14,rax
    0x2c8cd37: mov    rdi,r15
    0x2c8cd3a: call   1f116c0 <GameCore::Exports::PlayerUnits::operator delete(void*)@plt>
    0x2c8cd3f: mov    rdi,r14
    0x2c8cd42: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8cce0";
}
// XP2 pending 0x2c8cd50
GameCore::Interfaces::IPlayerCities1 * GameCore::Exports::Player::EditCities() {
    /* XP2 assembly
    0x2c8cd50: push   r14
    0x2c8cd52: push   rbx
    0x2c8cd53: push   rax
    0x2c8cd54: mov    r14,rdi
    0x2c8cd57: mov    edi,0x20
    0x2c8cd5c: call   1f0c1c0 <GameCore::Exports::PlayerCities::operator new(unsigned long)@plt>
    0x2c8cd61: mov    rbx,rax
    0x2c8cd64: mov    rdi,QWORD PTR [r14+0x8]
    0x2c8cd68: call   1f4d190 <GameCore::Player::Instance::EditCities()@plt>
    0x2c8cd6d: mov    rdi,rbx
    0x2c8cd70: mov    rsi,rax
    0x2c8cd73: call   1f5b370 <GameCore::Exports::PlayerCities::PlayerCities(GameCore::Player::Cities*)@plt>
    0x2c8cd78: mov    rax,rbx
    0x2c8cd7b: add    rsp,0x8
    0x2c8cd7f: pop    rbx
    0x2c8cd80: pop    r14
    0x2c8cd82: ret
    0x2c8cd83: mov    r14,rax
    0x2c8cd86: mov    rdi,rbx
    0x2c8cd89: call   1f7c5e0 <GameCore::Exports::PlayerCities::operator delete(void*)@plt>
    0x2c8cd8e: mov    rdi,r14
    0x2c8cd91: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8cd50";
}
// XP2 pending 0x2c8cda0
const GameCore::Interfaces::IPlayerCities1 * GameCore::Exports::Player::GetCities() const {
    /* XP2 assembly
    0x2c8cda0: push   r15
    0x2c8cda2: push   r14
    0x2c8cda4: push   rbx
    0x2c8cda5: mov    rbx,rdi
    0x2c8cda8: mov    r14,QWORD PTR [rbx+0x8]
    0x2c8cdac: mov    edi,0x20
    0x2c8cdb1: call   1f0c1c0 <GameCore::Exports::PlayerCities::operator new(unsigned long)@plt>
    0x2c8cdb6: mov    r15,rax
    0x2c8cdb9: cmp    r14,0x0
    0x2c8cdbd: je     2c8cdd5
    0x2c8cdbf: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c8cdc3: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2c8cdc8: mov    rdi,r15
    0x2c8cdcb: mov    rsi,rax
    0x2c8cdce: call   1f5b370 <GameCore::Exports::PlayerCities::PlayerCities(GameCore::Player::Cities*)@plt>
    0x2c8cdd3: jmp    2c8cde9
    0x2c8cdd5: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8cdd9: call   1e060e0 <GameCore::Cache::Player::Instance::GetCities() const@plt>
    0x2c8cdde: mov    rdi,r15
    0x2c8cde1: mov    rsi,rax
    0x2c8cde4: call   1fa74c0 <GameCore::Exports::PlayerCities::PlayerCities(GameCore::Cache::Player::Cities const*)@plt>
    0x2c8cde9: mov    rax,r15
    0x2c8cdec: pop    rbx
    0x2c8cded: pop    r14
    0x2c8cdef: pop    r15
    0x2c8cdf1: ret
    0x2c8cdf2: jmp    2c8cdf4
    0x2c8cdf4: mov    r14,rax
    0x2c8cdf7: mov    rdi,r15
    0x2c8cdfa: call   1f7c5e0 <GameCore::Exports::PlayerCities::operator delete(void*)@plt>
    0x2c8cdff: mov    rdi,r14
    0x2c8ce02: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8cda0";
}
// XP2 pending 0x2c8ce10
GameCore::Interfaces::IPlayerDistricts1 * GameCore::Exports::Player::EditDistricts() {
    /* XP2 assembly
    0x2c8ce10: push   r14
    0x2c8ce12: push   rbx
    0x2c8ce13: push   rax
    0x2c8ce14: mov    r14,rdi
    0x2c8ce17: mov    edi,0x20
    0x2c8ce1c: call   1e2e1e0 <GameCore::Exports::PlayerDistricts::operator new(unsigned long)@plt>
    0x2c8ce21: mov    rbx,rax
    0x2c8ce24: mov    rdi,QWORD PTR [r14+0x8]
    0x2c8ce28: call   1f4cde0 <GameCore::Player::Instance::EditDistricts()@plt>
    0x2c8ce2d: mov    rdi,rbx
    0x2c8ce30: mov    rsi,rax
    0x2c8ce33: call   1ee4360 <GameCore::Exports::PlayerDistricts::PlayerDistricts(GameCore::Player::Districts*)@plt>
    0x2c8ce38: mov    rax,rbx
    0x2c8ce3b: add    rsp,0x8
    0x2c8ce3f: pop    rbx
    0x2c8ce40: pop    r14
    0x2c8ce42: ret
    0x2c8ce43: mov    r14,rax
    0x2c8ce46: mov    rdi,rbx
    0x2c8ce49: call   1f19dd0 <GameCore::Exports::PlayerDistricts::operator delete(void*)@plt>
    0x2c8ce4e: mov    rdi,r14
    0x2c8ce51: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8ce10";
}
// XP2 pending 0x2c8ce60
const GameCore::Interfaces::IPlayerDistricts1 * GameCore::Exports::Player::GetDistricts() const {
    /* XP2 assembly
    0x2c8ce60: push   r15
    0x2c8ce62: push   r14
    0x2c8ce64: push   rbx
    0x2c8ce65: mov    rbx,rdi
    0x2c8ce68: mov    r14,QWORD PTR [rbx+0x8]
    0x2c8ce6c: mov    edi,0x20
    0x2c8ce71: call   1e2e1e0 <GameCore::Exports::PlayerDistricts::operator new(unsigned long)@plt>
    0x2c8ce76: mov    r15,rax
    0x2c8ce79: cmp    r14,0x0
    0x2c8ce7d: je     2c8ce95
    0x2c8ce7f: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c8ce83: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x2c8ce88: mov    rdi,r15
    0x2c8ce8b: mov    rsi,rax
    0x2c8ce8e: call   1ee4360 <GameCore::Exports::PlayerDistricts::PlayerDistricts(GameCore::Player::Districts*)@plt>
    0x2c8ce93: jmp    2c8cea9
    0x2c8ce95: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8ce99: call   1ede8c0 <GameCore::Cache::Player::Instance::GetDistricts() const@plt>
    0x2c8ce9e: mov    rdi,r15
    0x2c8cea1: mov    rsi,rax
    0x2c8cea4: call   1fae650 <GameCore::Exports::PlayerDistricts::PlayerDistricts(GameCore::Cache::Player::Districts const*)@plt>
    0x2c8cea9: mov    rax,r15
    0x2c8ceac: pop    rbx
    0x2c8cead: pop    r14
    0x2c8ceaf: pop    r15
    0x2c8ceb1: ret
    0x2c8ceb2: jmp    2c8ceb4
    0x2c8ceb4: mov    r14,rax
    0x2c8ceb7: mov    rdi,r15
    0x2c8ceba: call   1f19dd0 <GameCore::Exports::PlayerDistricts::operator delete(void*)@plt>
    0x2c8cebf: mov    rdi,r14
    0x2c8cec2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8ce60";
}
// XP2 pending 0x2c8ced0
GameCore::Interfaces::IPlayerGreatPeoplePoints1 * GameCore::Exports::Player::EditGreatPeoplePoints() {
    /* XP2 assembly
    0x2c8ced0: push   r14
    0x2c8ced2: push   rbx
    0x2c8ced3: push   rax
    0x2c8ced4: mov    r14,rdi
    0x2c8ced7: mov    edi,0x20
    0x2c8cedc: call   1f46a50 <GameCore::Exports::PlayerGreatPeoplePoints::operator new(unsigned long)@plt>
    0x2c8cee1: mov    rbx,rax
    0x2c8cee4: mov    rdi,QWORD PTR [r14+0x8]
    0x2c8cee8: call   1fb7c30 <GameCore::Player::Instance::EditGreatPeoplePoints()@plt>
    0x2c8ceed: mov    rdi,rbx
    0x2c8cef0: mov    rsi,rax
    0x2c8cef3: call   1f1c8a0 <GameCore::Exports::PlayerGreatPeoplePoints::PlayerGreatPeoplePoints(GameCore::Player::GreatPeoplePoints*)@plt>
    0x2c8cef8: mov    rax,rbx
    0x2c8cefb: add    rsp,0x8
    0x2c8ceff: pop    rbx
    0x2c8cf00: pop    r14
    0x2c8cf02: ret
    0x2c8cf03: mov    r14,rax
    0x2c8cf06: mov    rdi,rbx
    0x2c8cf09: call   1ec1850 <GameCore::Exports::PlayerGreatPeoplePoints::operator delete(void*)@plt>
    0x2c8cf0e: mov    rdi,r14
    0x2c8cf11: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8ced0";
}
// XP2 pending 0x2c8cf20
const GameCore::Interfaces::IPlayerGreatPeoplePoints1 * GameCore::Exports::Player::GetGreatPeoplePoints() const {
    /* XP2 assembly
    0x2c8cf20: push   r15
    0x2c8cf22: push   r14
    0x2c8cf24: push   rbx
    0x2c8cf25: mov    rbx,rdi
    0x2c8cf28: mov    r14,QWORD PTR [rbx+0x8]
    0x2c8cf2c: mov    edi,0x20
    0x2c8cf31: call   1f46a50 <GameCore::Exports::PlayerGreatPeoplePoints::operator new(unsigned long)@plt>
    0x2c8cf36: mov    r15,rax
    0x2c8cf39: cmp    r14,0x0
    0x2c8cf3d: je     2c8cf55
    0x2c8cf3f: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c8cf43: call   1f7fe50 <GameCore::Player::Instance::GetGreatPeoplePoints() const@plt>
    0x2c8cf48: mov    rdi,r15
    0x2c8cf4b: mov    rsi,rax
    0x2c8cf4e: call   1f1c8a0 <GameCore::Exports::PlayerGreatPeoplePoints::PlayerGreatPeoplePoints(GameCore::Player::GreatPeoplePoints*)@plt>
    0x2c8cf53: jmp    2c8cf69
    0x2c8cf55: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8cf59: call   1f08540 <GameCore::Cache::Player::Instance::GetGreatPeoplePoints() const@plt>
    0x2c8cf5e: mov    rdi,r15
    0x2c8cf61: mov    rsi,rax
    0x2c8cf64: call   1f0f8b0 <GameCore::Exports::PlayerGreatPeoplePoints::PlayerGreatPeoplePoints(GameCore::Cache::Player::GreatPeoplePoints const*)@plt>
    0x2c8cf69: mov    rax,r15
    0x2c8cf6c: pop    rbx
    0x2c8cf6d: pop    r14
    0x2c8cf6f: pop    r15
    0x2c8cf71: ret
    0x2c8cf72: jmp    2c8cf74
    0x2c8cf74: mov    r14,rax
    0x2c8cf77: mov    rdi,r15
    0x2c8cf7a: call   1ec1850 <GameCore::Exports::PlayerGreatPeoplePoints::operator delete(void*)@plt>
    0x2c8cf7f: mov    rdi,r14
    0x2c8cf82: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8cf20";
}
// XP2 pending 0x2c8cf90
GameCore::Interfaces::IPlayerInfluence1 * GameCore::Exports::Player::EditInfluence() {
    /* XP2 assembly
    0x2c8cf90: push   r14
    0x2c8cf92: push   rbx
    0x2c8cf93: push   rax
    0x2c8cf94: mov    r14,rdi
    0x2c8cf97: mov    edi,0x20
    0x2c8cf9c: call   1e43bb0 <GameCore::Exports::PlayerInfluence::operator new(unsigned long)@plt>
    0x2c8cfa1: mov    rbx,rax
    0x2c8cfa4: mov    rdi,QWORD PTR [r14+0x8]
    0x2c8cfa8: call   1fb6a90 <GameCore::Player::Instance::EditInfluence()@plt>
    0x2c8cfad: mov    rdi,rbx
    0x2c8cfb0: mov    rsi,rax
    0x2c8cfb3: call   1f35a00 <GameCore::Exports::PlayerInfluence::PlayerInfluence(GameCore::Player::Influence*)@plt>
    0x2c8cfb8: mov    rax,rbx
    0x2c8cfbb: add    rsp,0x8
    0x2c8cfbf: pop    rbx
    0x2c8cfc0: pop    r14
    0x2c8cfc2: ret
    0x2c8cfc3: mov    r14,rax
    0x2c8cfc6: mov    rdi,rbx
    0x2c8cfc9: call   1e175d0 <GameCore::Exports::PlayerInfluence::operator delete(void*)@plt>
    0x2c8cfce: mov    rdi,r14
    0x2c8cfd1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8cf90";
}
// XP2 pending 0x2c8cfe0
const GameCore::Interfaces::IPlayerInfluence1 * GameCore::Exports::Player::GetInfluence() const {
    /* XP2 assembly
    0x2c8cfe0: push   r15
    0x2c8cfe2: push   r14
    0x2c8cfe4: push   rbx
    0x2c8cfe5: mov    rbx,rdi
    0x2c8cfe8: mov    r14,QWORD PTR [rbx+0x8]
    0x2c8cfec: mov    edi,0x20
    0x2c8cff1: call   1e43bb0 <GameCore::Exports::PlayerInfluence::operator new(unsigned long)@plt>
    0x2c8cff6: mov    r15,rax
    0x2c8cff9: cmp    r14,0x0
    0x2c8cffd: je     2c8d015
    0x2c8cfff: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c8d003: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x2c8d008: mov    rdi,r15
    0x2c8d00b: mov    rsi,rax
    0x2c8d00e: call   1f35a00 <GameCore::Exports::PlayerInfluence::PlayerInfluence(GameCore::Player::Influence*)@plt>
    0x2c8d013: jmp    2c8d029
    0x2c8d015: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8d019: call   1eed4f0 <GameCore::Cache::Player::Instance::GetInfluence() const@plt>
    0x2c8d01e: mov    rdi,r15
    0x2c8d021: mov    rsi,rax
    0x2c8d024: call   1f540d0 <GameCore::Exports::PlayerInfluence::PlayerInfluence(GameCore::Cache::Player::Influence const*)@plt>
    0x2c8d029: mov    rax,r15
    0x2c8d02c: pop    rbx
    0x2c8d02d: pop    r14
    0x2c8d02f: pop    r15
    0x2c8d031: ret
    0x2c8d032: jmp    2c8d034
    0x2c8d034: mov    r14,rax
    0x2c8d037: mov    rdi,r15
    0x2c8d03a: call   1e175d0 <GameCore::Exports::PlayerInfluence::operator delete(void*)@plt>
    0x2c8d03f: mov    rdi,r14
    0x2c8d042: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8cfe0";
}
// XP2 pending 0x2c8d050
GameCore::Interfaces::IInfluenceMap1 * GameCore::Exports::Player::EditInfluenceMap() {
    /* XP2 assembly
    0x2c8d050: push   r14
    0x2c8d052: push   rbx
    0x2c8d053: push   rax
    0x2c8d054: mov    r14,rdi
    0x2c8d057: mov    edi,0x20
    0x2c8d05c: call   1f9c4b0 <GameCore::Exports::InfluenceMap::operator new(unsigned long)@plt>
    0x2c8d061: mov    rbx,rax
    0x2c8d064: mov    rax,QWORD PTR [r14+0x8]
    0x2c8d068: mov    rsi,QWORD PTR [rax+0x6c0]
    0x2c8d06f: mov    rdi,rbx
    0x2c8d072: call   1eaa610 <GameCore::Exports::InfluenceMap::InfluenceMap(GameCore::AI::InfluenceMap*)@plt>
    0x2c8d077: mov    rax,rbx
    0x2c8d07a: add    rsp,0x8
    0x2c8d07e: pop    rbx
    0x2c8d07f: pop    r14
    0x2c8d081: ret
    0x2c8d082: mov    r14,rax
    0x2c8d085: mov    rdi,rbx
    0x2c8d088: call   1e954f0 <GameCore::Exports::InfluenceMap::operator delete(void*)@plt>
    0x2c8d08d: mov    rdi,r14
    0x2c8d090: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8d050";
}
// XP2 pending 0x2c8d0a0
const GameCore::Interfaces::IInfluenceMap1 * GameCore::Exports::Player::GetInfluenceMap() const {
    /* XP2 assembly
    0x2c8d0a0: push   r15
    0x2c8d0a2: push   r14
    0x2c8d0a4: push   rbx
    0x2c8d0a5: mov    rbx,rdi
    0x2c8d0a8: mov    r14,QWORD PTR [rbx+0x8]
    0x2c8d0ac: mov    edi,0x20
    0x2c8d0b1: call   1f9c4b0 <GameCore::Exports::InfluenceMap::operator new(unsigned long)@plt>
    0x2c8d0b6: mov    r15,rax
    0x2c8d0b9: cmp    r14,0x0
    0x2c8d0bd: je     2c8d0d4
    0x2c8d0bf: mov    rax,QWORD PTR [rbx+0x8]
    0x2c8d0c3: mov    rsi,QWORD PTR [rax+0x6c0]
    0x2c8d0ca: mov    rdi,r15
    0x2c8d0cd: call   1eaa610 <GameCore::Exports::InfluenceMap::InfluenceMap(GameCore::AI::InfluenceMap*)@plt>
    0x2c8d0d2: jmp    2c8d0e8
    0x2c8d0d4: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8d0d8: call   1f29100 <GameCore::Cache::Player::Instance::GetInfluenceMap() const@plt>
    0x2c8d0dd: mov    rdi,r15
    0x2c8d0e0: mov    rsi,rax
    0x2c8d0e3: call   1f1d690 <GameCore::Exports::InfluenceMap::InfluenceMap(GameCore::Cache::AI::InfluenceMap const*)@plt>
    0x2c8d0e8: mov    rax,r15
    0x2c8d0eb: pop    rbx
    0x2c8d0ec: pop    r14
    0x2c8d0ee: pop    r15
    0x2c8d0f0: ret
    0x2c8d0f1: jmp    2c8d0f3
    0x2c8d0f3: mov    r14,rax
    0x2c8d0f6: mov    rdi,r15
    0x2c8d0f9: call   1e954f0 <GameCore::Exports::InfluenceMap::operator delete(void*)@plt>
    0x2c8d0fe: mov    rdi,r14
    0x2c8d101: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8d0a0";
}
// XP2 pending 0x2c8d110
void GameCore::Exports::Player::FillCache(GameCore::Player::Reflection::Constants1 * pkData) const {
    /* XP2 assembly
    0x2c8d110: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c8d114: jmp    1e88e50 <GameCore::Cache::Player::Instance::Fill(GameCore::Player::Instance const*, GameCore::Player::Reflection::Constants1*)@plt>
    */
    throw "TODO: reconstruct 0x2c8d110";
}
// XP2 pending 0x2c8d120
void GameCore::Exports::Player::FillCache(GameCore::Player::Reflection::Variants1 * pkData, bool bOnlyChanged) const {
    /* XP2 assembly
    0x2c8d120: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c8d124: xor    edx,edx
    0x2c8d126: jmp    1f0ffa0 <GameCore::Cache::Player::Instance::Fill(GameCore::Player::Instance const*, GameCore::Player::Reflection::Variants1*, bool)@plt>
    */
    throw "TODO: reconstruct 0x2c8d120";
}
// XP2 pending 0x2c8d130
void GameCore::Exports::Player::Push(lua_State * L) const {
    /* XP2 assembly
    0x2c8d130: push   rbx
    0x2c8d131: mov    rbx,rsi
    0x2c8d134: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8d138: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x2c8d13d: mov    rdi,rbx
    0x2c8d140: mov    esi,eax
    0x2c8d142: pop    rbx
    0x2c8d143: jmp    1f38b20 <GameCore::Cache::Lua::IPlayer::PushPlayer(lua_State*, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x2c8d130";
}
// XP2 pending 0x2c8c550
void GameCore::Exports::Player::Destroy() {
    /* XP2 assembly
    0x2c8c550: jmp    1edc1b0 <GameCore::Exports::Player::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c8c550";
}
// XP2 pending 0x2c8d190
unsigned int GameCore::Exports::Player::IncrementReference() {
    /* XP2 assembly
    0x2c8d190: mov    eax,DWORD PTR [rdi+0x18]
    0x2c8d193: add    eax,0x1
    0x2c8d196: mov    DWORD PTR [rdi+0x18],eax
    0x2c8d199: ret
    */
    throw "TODO: reconstruct 0x2c8d190";
}
// XP2 pending 0x2c8d200
unsigned int GameCore::Exports::Player::DecrementReference() {
    /* XP2 assembly
    0x2c8d200: push   rbx
    0x2c8d201: mov    rbx,rdi
    0x2c8d204: mov    eax,DWORD PTR [rbx+0x18]
    0x2c8d207: cmp    eax,0x1
    0x2c8d20a: jne    2c8d220
    0x2c8d20c: mov    rdi,rbx
    0x2c8d20f: call   1eb4f50 <GameCore::Exports::Player::~Player()@plt>
    0x2c8d214: mov    rdi,rbx
    0x2c8d217: call   1f0efa0 <GameCore::Exports::Player::operator delete(void*)@plt>
    0x2c8d21c: xor    eax,eax
    0x2c8d21e: pop    rbx
    0x2c8d21f: ret
    0x2c8d220: add    eax,0xffffffff
    0x2c8d223: mov    DWORD PTR [rbx+0x18],eax
    0x2c8d226: pop    rbx
    0x2c8d227: ret
    */
    throw "TODO: reconstruct 0x2c8d200";
}
// XP2 pending 0x2c8c2c0
void GameCore::Exports::Player::operator delete(void * p) {
    /* XP2 assembly
    0x2c8c2c0: push   rax
    0x2c8c2c1: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c8c2c6: pop    rax
    0x2c8c2c7: ret
    0x2c8c2c8: mov    rdi,rax
    0x2c8c2cb: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c8c2c0";
}
// XP2 pending 0x2c8c2d0
void * GameCore::Exports::Player::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c8c2d0: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c8c2d0";
}
#endif // XP2 scaffold
