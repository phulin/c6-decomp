
#if 0 // XP2 scaffold
// GameCore::Cache::Game::Climate::EventStream::DroughtEntry
// XP2 pending 0x273e0d0
GameCore::Cache::Game::Climate::EventStream::DroughtEntry::DroughtEntry() {
    /* XP2 assembly
    0x273e0d0: add    rdi,0x8
    0x273e0d4: jmp    1e80db0 <GameCore::Cache::Game::Climate::DroughtUpdateData::DroughtUpdateData()@plt>
    */
    throw "TODO: reconstruct 0x273e0d0";
}
// XP2 pending 0x273e150
GameCore::Cache::Game::Climate::EventStream::DroughtEntry::~DroughtEntry() {
    /* XP2 assembly
    0x273e150: add    rdi,0x8
    0x273e154: jmp    1e7c8d0 <GameCore::Cache::Game::Climate::DroughtUpdateData::~DroughtUpdateData()@plt>
    */
    throw "TODO: reconstruct 0x273e150";
}
// XP2 pending 0x2743190
GameCore::Cache::Game::Climate::EventStream::DroughtEntry::DroughtEntry(GameCore::Cache::Game::Climate::EventStream::DroughtEntry &&) {
    /* XP2 assembly
    0x2743190: mov    eax,DWORD PTR [rsi]
    0x2743192: mov    DWORD PTR [rdi],eax
    0x2743194: add    rdi,0x8
    0x2743198: add    rsi,0x8
    0x274319c: jmp    1e17ec0 <GameCore::Cache::Game::Climate::DroughtUpdateData::DroughtUpdateData(GameCore::Cache::Game::Climate::DroughtUpdateData&&)@plt>
    */
    throw "TODO: reconstruct 0x2743190";
}
// XP2 pending 0x27435a0
GameCore::Cache::Game::Climate::EventStream::DroughtEntry::DroughtEntry(const GameCore::Cache::Game::Climate::EventStream::DroughtEntry &) {
    /* XP2 assembly
    0x27435a0: mov    eax,DWORD PTR [rsi]
    0x27435a2: mov    DWORD PTR [rdi],eax
    0x27435a4: add    rdi,0x8
    0x27435a8: add    rsi,0x8
    0x27435ac: jmp    1f48780 <GameCore::Cache::Game::Climate::DroughtUpdateData::DroughtUpdateData(GameCore::Cache::Game::Climate::DroughtUpdateData const&)@plt>
    */
    throw "TODO: reconstruct 0x27435a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Climate::EventStream::Manager
// XP2 pending 0x273dd50
GameCore::Cache::Game::Climate::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x273dd50: push   rbx
    0x273dd51: mov    rbx,rdi
    0x273dd54: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x273dd59: mov    rax,QWORD PTR [rip+0x13c8a38]        # 3b06798 <vtable for GameCore::Cache::Game::Climate::EventStream::Manager+0x50e18>
    0x273dd60: add    rax,0x10
    0x273dd64: mov    QWORD PTR [rbx],rax
    0x273dd67: pop    rbx
    0x273dd68: ret
    */
    throw "TODO: reconstruct 0x273dd50";
}
// XP2 pending 0x273d1b0
uint GameCore::Cache::Game::Climate::EventStream::Manager::Add(uint hEvent, GameCore::Cache::Game::Climate::EventStream::Type eType, GameCore::Cache::Game::Climate::EventStream::Command eCommand, uint uiID, bool bChildObjects) {
    /* XP2 assembly
    0x273d1b0: push   rbp
    0x273d1b1: push   r15
    0x273d1b3: push   r14
    0x273d1b5: push   r13
    0x273d1b7: push   r12
    0x273d1b9: push   rbx
    0x273d1ba: sub    rsp,0x108
    0x273d1c1: mov    ebx,ecx
    0x273d1c3: mov    r12d,edx
    0x273d1c6: mov    r14d,esi
    0x273d1c9: mov    r13d,edi
    0x273d1cc: mov    r15d,0xffffffff
    0x273d1d2: cmp    r14d,0x4513ea09
    0x273d1d9: jg     273d251
    0x273d1db: cmp    r14d,0xbca973df
    0x273d1e2: je     273d2fa
    0x273d1e8: cmp    r14d,0x1d4a884
    0x273d1ef: je     273d33c
    0x273d1f5: cmp    r14d,0xbf3e8b4
    0x273d1fc: jne    273d3c9
    0x273d202: cmp    r12d,0x1
    0x273d206: ja     273d3c9
    0x273d20c: call   1f40590 <GameCore::Cache::Game::Climate::Manager::Get()@plt>
    0x273d211: mov    rdi,rax
    0x273d214: call   1f97990 <GameCore::Cache::Game::Climate::Manager::GetClimateHandler() const@plt>
    0x273d219: lea    rsi,[rsp+0x4]
    0x273d21e: mov    rdi,rax
    0x273d221: call   1f9bb60 <GameCore::Cache::Game::Climate::ClimateDataHandler::Fill(GameCore::Game::Climate::CarbonSequestered*) const@plt>
    0x273d226: mov    DWORD PTR [rsp],r12d
    0x273d22a: lea    rbx,[rsp+0x80]
    0x273d232: mov    rsi,rsp
    0x273d235: mov    rdi,rbx
    0x273d238: call   1e979b0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>::BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry const&)@plt>
    0x273d23d: lea    rdi,[rip+0x14c4e4c]        # 3c02090 <GameCore::Cache::Game::Climate::EventStream::ms_aCarbonSequesteredInstances>
    0x273d244: mov    rsi,rbx
    0x273d247: call   1ece570 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>&&)@plt>
    0x273d24c: jmp    273d38d
    0x273d251: cmp    r14d,0x4513ea0a
    0x273d258: je     273d3de
    0x273d25e: cmp    r14d,0x752489ab
    0x273d265: je     273d459
    0x273d26b: cmp    r14d,0x768ba93d
    0x273d272: jne    273d3c9
    0x273d278: mov    rdi,rsp
    0x273d27b: call   1f9b210 <GameCore::Cache::Game::Climate::EventStream::StormEntry::StormEntry()@plt>
    0x273d280: mov    DWORD PTR [rsp+0x8],ebx
    0x273d284: cmp    r12d,0x1
    0x273d288: ja     273d4df
    0x273d28e: call   1f40590 <GameCore::Cache::Game::Climate::Manager::Get()@plt>
    0x273d293: lea    rbx,[rsp+0x8]
    0x273d298: mov    rdi,rax
    0x273d29b: call   1f97990 <GameCore::Cache::Game::Climate::Manager::GetClimateHandler() const@plt>
    0x273d2a0: mov    rdi,rax
    0x273d2a3: mov    rsi,rbx
    0x273d2a6: call   1efb9e0 <GameCore::Cache::Game::Climate::ClimateDataHandler::Fill(GameCore::Cache::Game::Climate::StormUpdateData*) const@plt>
    0x273d2ab: mov    DWORD PTR [rsp],r12d
    0x273d2af: lea    rdi,[rsp+0x80]
    0x273d2b7: mov    rsi,rsp
    0x273d2ba: call   1eb3ae0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>::BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Game::Climate::EventStream::StormEntry const&)@plt>
    0x273d2bf: lea    rdi,[rip+0x14c4d2a]        # 3c01ff0 <GameCore::Cache::Game::Climate::EventStream::ms_aStormInstances>
    0x273d2c6: lea    rsi,[rsp+0x80]
    0x273d2ce: call   1e7e3e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>&&)@plt>
    0x273d2d3: mov    r12d,eax
    0x273d2d6: lea    rdi,[rsp+0x80]
    0x273d2de: call   1f5f8f0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x273d2e3: mov    rdi,rsp
    0x273d2e6: call   1eb24b0 <GameCore::Cache::Game::Climate::EventStream::StormEntry::~StormEntry()@plt>
    0x273d2eb: cmp    r12d,0xffffffff
    0x273d2ef: jne    273d396
    0x273d2f5: jmp    273d3c9
    0x273d2fa: call   1f40590 <GameCore::Cache::Game::Climate::Manager::Get()@plt>
    0x273d2ff: mov    rdi,rax
    0x273d302: call   1f97990 <GameCore::Cache::Game::Climate::Manager::GetClimateHandler() const@plt>
    0x273d307: lea    rsi,[rsp+0x4]
    0x273d30c: mov    rdi,rax
    0x273d30f: call   1f7a7e0 <GameCore::Cache::Game::Climate::ClimateDataHandler::Fill(GameCore::Cache::Game::Climate::ClimateEventUpdateData*) const@plt>
    0x273d314: mov    DWORD PTR [rsp],r12d
    0x273d318: lea    rbx,[rsp+0x80]
    0x273d320: mov    rsi,rsp
    0x273d323: mov    rdi,rbx
    0x273d326: call   1f5aad0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>::BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry const&)@plt>
    0x273d32b: lea    rdi,[rip+0x14c4c1e]        # 3c01f50 <GameCore::Cache::Game::Climate::EventStream::ms_aClimateEventInstances>
    0x273d332: mov    rsi,rbx
    0x273d335: call   1f9fbd0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>&&)@plt>
    0x273d33a: jmp    273d38d
    0x273d33c: mov    ebp,r13d
    0x273d33f: mov    r13,rsp
    0x273d342: mov    rdi,r13
    0x273d345: call   1e45a70 <GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry::ResourceConsumedEntry()@plt>
    0x273d34a: call   1f40590 <GameCore::Cache::Game::Climate::Manager::Get()@plt>
    0x273d34f: mov    rdi,rax
    0x273d352: call   1f97990 <GameCore::Cache::Game::Climate::Manager::GetClimateHandler() const@plt>
    0x273d357: lea    rsi,[rsp+0x4]
    0x273d35c: mov    rdi,rax
    0x273d35f: call   1e5ed70 <GameCore::Cache::Game::Climate::ClimateDataHandler::Fill(GameCore::Game::Climate::ResourceConsumed*) const@plt>
    0x273d364: mov    DWORD PTR [rsp],r12d
    0x273d368: lea    rbx,[rsp+0x80]
    0x273d370: mov    rdi,rbx
    0x273d373: mov    rsi,r13
    0x273d376: mov    r13d,ebp
    0x273d379: call   1e0a790 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>::BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry const&)@plt>
    0x273d37e: lea    rdi,[rip+0x14c4c1b]        # 3c01fa0 <GameCore::Cache::Game::Climate::EventStream::ms_aResourceConsumedInstances>
    0x273d385: mov    rsi,rbx
    0x273d388: call   1f6e870 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>&&)@plt>
    0x273d38d: mov    r12d,eax
    0x273d390: cmp    r12d,0xffffffff
    0x273d394: je     273d3c9
    0x273d396: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x273d39b: mov    rbp,rax
    0x273d39e: mov    rax,QWORD PTR [rbp+0x0]
    0x273d3a2: mov    rbx,QWORD PTR [rax+0xb8]
    0x273d3a9: lea    rdi,[rsp+0x78]
    0x273d3ae: mov    esi,r14d
    0x273d3b1: mov    edx,r12d
    0x273d3b4: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x273d3b9: mov    rdx,QWORD PTR [rsp+0x78]
    0x273d3be: mov    rdi,rbp
    0x273d3c1: mov    esi,r13d
    0x273d3c4: call   rbx
    0x273d3c6: mov    r15d,r12d
    0x273d3c9: mov    eax,r15d
    0x273d3cc: add    rsp,0x108
    0x273d3d3: pop    rbx
    0x273d3d4: pop    r12
    0x273d3d6: pop    r13
    0x273d3d8: pop    r14
    0x273d3da: pop    r15
    0x273d3dc: pop    rbp
    0x273d3dd: ret
    0x273d3de: mov    rdi,rsp
    0x273d3e1: call   1e2b980 <GameCore::Cache::Game::Climate::EventStream::OneOffEntry::OneOffEntry()@plt>
    0x273d3e6: cmp    r12d,0x1
    0x273d3ea: ja     273d4ec
    0x273d3f0: call   1f40590 <GameCore::Cache::Game::Climate::Manager::Get()@plt>
    0x273d3f5: mov    rdi,rax
    0x273d3f8: call   1f97990 <GameCore::Cache::Game::Climate::Manager::GetClimateHandler() const@plt>
    0x273d3fd: lea    rsi,[rsp+0x8]
    0x273d402: mov    rdi,rax
    0x273d405: call   1f97ef0 <GameCore::Cache::Game::Climate::ClimateDataHandler::Fill(GameCore::Game::Climate::OneOff*) const@plt>
    0x273d40a: mov    DWORD PTR [rsp],r12d
    0x273d40e: lea    rdi,[rsp+0x80]
    0x273d416: mov    rsi,rsp
    0x273d419: call   1e79670 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>::BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Game::Climate::EventStream::OneOffEntry const&)@plt>
    0x273d41e: lea    rdi,[rip+0x14c4cbb]        # 3c020e0 <GameCore::Cache::Game::Climate::EventStream::ms_aOneOffInstances>
    0x273d425: lea    rsi,[rsp+0x80]
    0x273d42d: call   1f7b940 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>&&)@plt>
    0x273d432: mov    r12d,eax
    0x273d435: lea    rdi,[rsp+0x80]
    0x273d43d: call   1fa5580 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x273d442: mov    rdi,rsp
    0x273d445: call   1f2a460 <GameCore::Cache::Game::Climate::EventStream::OneOffEntry::~OneOffEntry()@plt>
    0x273d44a: cmp    r12d,0xffffffff
    0x273d44e: jne    273d396
    0x273d454: jmp    273d3c9
    0x273d459: mov    rdi,rsp
    0x273d45c: call   1ef7700 <GameCore::Cache::Game::Climate::EventStream::DroughtEntry::DroughtEntry()@plt>
    0x273d461: mov    DWORD PTR [rsp+0x8],ebx
    0x273d465: lea    eax,[r12-0x1]
    0x273d46a: cmp    eax,0x1
    0x273d46d: ja     273d4f9
    0x273d473: call   1f40590 <GameCore::Cache::Game::Climate::Manager::Get()@plt>
    0x273d478: lea    rbx,[rsp+0x8]
    0x273d47d: mov    rdi,rax
    0x273d480: call   1f97990 <GameCore::Cache::Game::Climate::Manager::GetClimateHandler() const@plt>
    0x273d485: mov    rdi,rax
    0x273d488: mov    rsi,rbx
    0x273d48b: call   1f89110 <GameCore::Cache::Game::Climate::ClimateDataHandler::Fill(GameCore::Cache::Game::Climate::DroughtUpdateData*) const@plt>
    0x273d490: mov    DWORD PTR [rsp],r12d
    0x273d494: lea    rdi,[rsp+0x80]
    0x273d49c: mov    rsi,rsp
    0x273d49f: call   1e10370 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>::BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Game::Climate::EventStream::DroughtEntry const&)@plt>
    0x273d4a4: lea    rdi,[rip+0x14c4b95]        # 3c02040 <GameCore::Cache::Game::Climate::EventStream::ms_aDroughtInstances>
    0x273d4ab: lea    rsi,[rsp+0x80]
    0x273d4b3: call   1f8f770 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>&&)@plt>
    0x273d4b8: mov    r12d,eax
    0x273d4bb: lea    rdi,[rsp+0x80]
    0x273d4c3: call   1e18020 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x273d4c8: mov    rdi,rsp
    0x273d4cb: call   1ea6390 <GameCore::Cache::Game::Climate::EventStream::DroughtEntry::~DroughtEntry()@plt>
    0x273d4d0: cmp    r12d,0xffffffff
    0x273d4d4: jne    273d396
    0x273d4da: jmp    273d3c9
    0x273d4df: mov    rdi,rsp
    0x273d4e2: call   1eb24b0 <GameCore::Cache::Game::Climate::EventStream::StormEntry::~StormEntry()@plt>
    0x273d4e7: jmp    273d3c9
    0x273d4ec: mov    rdi,rsp
    0x273d4ef: call   1f2a460 <GameCore::Cache::Game::Climate::EventStream::OneOffEntry::~OneOffEntry()@plt>
    0x273d4f4: jmp    273d3c9
    0x273d4f9: mov    rdi,rsp
    0x273d4fc: call   1ea6390 <GameCore::Cache::Game::Climate::EventStream::DroughtEntry::~DroughtEntry()@plt>
    0x273d501: jmp    273d3c9
    0x273d506: mov    rbx,rax
    0x273d509: lea    rdi,[rsp+0x80]
    0x273d511: call   1e18020 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x273d516: jmp    273d545
    0x273d518: jmp    273d542
    0x273d51a: mov    rbx,rax
    0x273d51d: lea    rdi,[rsp+0x80]
    0x273d525: call   1fa5580 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x273d52a: jmp    273d558
    0x273d52c: jmp    273d555
    0x273d52e: mov    rbx,rax
    0x273d531: lea    rdi,[rsp+0x80]
    0x273d539: call   1f5f8f0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x273d53e: jmp    273d56b
    0x273d540: jmp    273d568
    0x273d542: mov    rbx,rax
    0x273d545: mov    rdi,rsp
    0x273d548: call   1ea6390 <GameCore::Cache::Game::Climate::EventStream::DroughtEntry::~DroughtEntry()@plt>
    0x273d54d: mov    rdi,rbx
    0x273d550: call   1f76d40 <_Unwind_Resume@plt>
    0x273d555: mov    rbx,rax
    0x273d558: mov    rdi,rsp
    0x273d55b: call   1f2a460 <GameCore::Cache::Game::Climate::EventStream::OneOffEntry::~OneOffEntry()@plt>
    0x273d560: mov    rdi,rbx
    0x273d563: call   1f76d40 <_Unwind_Resume@plt>
    0x273d568: mov    rbx,rax
    0x273d56b: mov    rdi,rsp
    0x273d56e: call   1eb24b0 <GameCore::Cache::Game::Climate::EventStream::StormEntry::~StormEntry()@plt>
    0x273d573: mov    rdi,rbx
    0x273d576: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x273d1b0";
}
// XP2 pending 0x273d580
void GameCore::Cache::Game::Climate::EventStream::Manager::Process(GameCore::Cache::Game::Climate::EventStream::Type eType, uint uiID) {
    /* XP2 assembly
    0x273d580: push   rbp
    0x273d581: push   r14
    0x273d583: push   rbx
    0x273d584: mov    ebx,esi
    0x273d586: mov    ebp,edi
    0x273d588: cmp    ebp,0x4513ea09
    0x273d58e: jg     273d60b
    0x273d590: cmp    ebp,0xbca973df
    0x273d596: je     273d690
    0x273d59c: cmp    ebp,0x1d4a884
    0x273d5a2: je     273d72c
    0x273d5a8: cmp    ebp,0xbf3e8b4
    0x273d5ae: jne    273d7d6
    0x273d5b4: lea    rdi,[rip+0x14c4ad5]        # 3c02090 <GameCore::Cache::Game::Climate::EventStream::ms_aCarbonSequesteredInstances>
    0x273d5bb: mov    esi,ebx
    0x273d5bd: call   1e41880 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::is_element_valid(unsigned int) const@plt>
    0x273d5c2: test   al,al
    0x273d5c4: je     273d7d6
    0x273d5ca: lea    rdi,[rip+0x14c4abf]        # 3c02090 <GameCore::Cache::Game::Climate::EventStream::ms_aCarbonSequesteredInstances>
    0x273d5d1: mov    esi,ebx
    0x273d5d3: call   1f66c90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::operator[](unsigned int)@plt>
    0x273d5d8: mov    r14,rax
    0x273d5db: call   1e95ed0 <GameCore::Cache::Context::EditMap()@plt>
    0x273d5e0: cmp    DWORD PTR [r14],0x1
    0x273d5e4: ja     273d815
    0x273d5ea: call   1f72460 <GameCore::Cache::Game::Climate::Manager::Edit()@plt>
    0x273d5ef: mov    rdi,rax
    0x273d5f2: call   1f483f0 <GameCore::Cache::Game::Climate::Manager::EditClimateHandler()@plt>
    0x273d5f7: add    r14,0x4
    0x273d5fb: mov    rdi,rax
    0x273d5fe: mov    rsi,r14
    0x273d601: call   1e22a40 <GameCore::Cache::Game::Climate::ClimateDataHandler::Add(GameCore::Game::Climate::CarbonSequestered const&)@plt>
    0x273d606: jmp    273d815
    0x273d60b: cmp    ebp,0x4513ea0a
    0x273d611: je     273d6d5
    0x273d617: cmp    ebp,0x752489ab
    0x273d61d: je     273d783
    0x273d623: cmp    ebp,0x768ba93d
    0x273d629: jne    273d7d6
    0x273d62f: lea    rdi,[rip+0x14c49ba]        # 3c01ff0 <GameCore::Cache::Game::Climate::EventStream::ms_aStormInstances>
    0x273d636: mov    esi,ebx
    0x273d638: call   1ecf230 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::is_element_valid(unsigned int) const@plt>
    0x273d63d: test   al,al
    0x273d63f: je     273d7d6
    0x273d645: lea    rdi,[rip+0x14c49a4]        # 3c01ff0 <GameCore::Cache::Game::Climate::EventStream::ms_aStormInstances>
    0x273d64c: mov    esi,ebx
    0x273d64e: call   1edfdc0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::operator[](unsigned int)@plt>
    0x273d653: mov    r14,rax
    0x273d656: call   1e95ed0 <GameCore::Cache::Context::EditMap()@plt>
    0x273d65b: mov    eax,DWORD PTR [r14]
    0x273d65e: test   eax,eax
    0x273d660: je     273d7db
    0x273d666: cmp    eax,0x1
    0x273d669: jne    273d815
    0x273d66f: call   1f72460 <GameCore::Cache::Game::Climate::Manager::Edit()@plt>
    0x273d674: mov    rdi,rax
    0x273d677: call   1f483f0 <GameCore::Cache::Game::Climate::Manager::EditClimateHandler()@plt>
    0x273d67c: add    r14,0x8
    0x273d680: mov    rdi,rax
    0x273d683: mov    rsi,r14
    0x273d686: call   1f34f40 <GameCore::Cache::Game::Climate::ClimateDataHandler::Add(GameCore::Cache::Game::Climate::StormUpdateData&)@plt>
    0x273d68b: jmp    273d815
    0x273d690: lea    rdi,[rip+0x14c48b9]        # 3c01f50 <GameCore::Cache::Game::Climate::EventStream::ms_aClimateEventInstances>
    0x273d697: mov    esi,ebx
    0x273d699: call   1ea0730 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::is_element_valid(unsigned int) const@plt>
    0x273d69e: test   al,al
    0x273d6a0: je     273d7d6
    0x273d6a6: lea    rdi,[rip+0x14c48a3]        # 3c01f50 <GameCore::Cache::Game::Climate::EventStream::ms_aClimateEventInstances>
    0x273d6ad: mov    esi,ebx
    0x273d6af: call   1ebcad0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::operator[](unsigned int)@plt>
    0x273d6b4: mov    r14,rax
    0x273d6b7: call   1f72460 <GameCore::Cache::Game::Climate::Manager::Edit()@plt>
    0x273d6bc: mov    rdi,rax
    0x273d6bf: call   1f483f0 <GameCore::Cache::Game::Climate::Manager::EditClimateHandler()@plt>
    0x273d6c4: lea    rsi,[r14+0x4]
    0x273d6c8: mov    rdi,rax
    0x273d6cb: call   1e08f20 <GameCore::Cache::Game::Climate::ClimateDataHandler::Update(GameCore::Cache::Game::Climate::ClimateEventUpdateData const&)@plt>
    0x273d6d0: jmp    273d815
    0x273d6d5: lea    rdi,[rip+0x14c4a04]        # 3c020e0 <GameCore::Cache::Game::Climate::EventStream::ms_aOneOffInstances>
    0x273d6dc: mov    esi,ebx
    0x273d6de: call   1f72670 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::is_element_valid(unsigned int) const@plt>
    0x273d6e3: test   al,al
    0x273d6e5: je     273d7d6
    0x273d6eb: lea    rdi,[rip+0x14c49ee]        # 3c020e0 <GameCore::Cache::Game::Climate::EventStream::ms_aOneOffInstances>
    0x273d6f2: mov    esi,ebx
    0x273d6f4: call   1f48160 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::operator[](unsigned int)@plt>
    0x273d6f9: mov    r14,rax
    0x273d6fc: call   1e95ed0 <GameCore::Cache::Context::EditMap()@plt>
    0x273d701: cmp    DWORD PTR [r14],0x1
    0x273d705: ja     273d815
    0x273d70b: call   1f72460 <GameCore::Cache::Game::Climate::Manager::Edit()@plt>
    0x273d710: mov    rdi,rax
    0x273d713: call   1f483f0 <GameCore::Cache::Game::Climate::Manager::EditClimateHandler()@plt>
    0x273d718: add    r14,0x8
    0x273d71c: mov    rdi,rax
    0x273d71f: mov    rsi,r14
    0x273d722: call   1e5b860 <GameCore::Cache::Game::Climate::ClimateDataHandler::Add(GameCore::Game::Climate::OneOff const&)@plt>
    0x273d727: jmp    273d815
    0x273d72c: lea    rdi,[rip+0x14c486d]        # 3c01fa0 <GameCore::Cache::Game::Climate::EventStream::ms_aResourceConsumedInstances>
    0x273d733: mov    esi,ebx
    0x273d735: call   1e287f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::is_element_valid(unsigned int) const@plt>
    0x273d73a: test   al,al
    0x273d73c: je     273d7d6
    0x273d742: lea    rdi,[rip+0x14c4857]        # 3c01fa0 <GameCore::Cache::Game::Climate::EventStream::ms_aResourceConsumedInstances>
    0x273d749: mov    esi,ebx
    0x273d74b: call   1e4b1e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::operator[](unsigned int)@plt>
    0x273d750: mov    r14,rax
    0x273d753: call   1e95ed0 <GameCore::Cache::Context::EditMap()@plt>
    0x273d758: cmp    DWORD PTR [r14],0x1
    0x273d75c: jne    273d815
    0x273d762: call   1f72460 <GameCore::Cache::Game::Climate::Manager::Edit()@plt>
    0x273d767: mov    rdi,rax
    0x273d76a: call   1f483f0 <GameCore::Cache::Game::Climate::Manager::EditClimateHandler()@plt>
    0x273d76f: add    r14,0x4
    0x273d773: mov    rdi,rax
    0x273d776: mov    rsi,r14
    0x273d779: call   1e1a030 <GameCore::Cache::Game::Climate::ClimateDataHandler::Add(GameCore::Game::Climate::ResourceConsumed const&)@plt>
    0x273d77e: jmp    273d815
    0x273d783: lea    rdi,[rip+0x14c48b6]        # 3c02040 <GameCore::Cache::Game::Climate::EventStream::ms_aDroughtInstances>
    0x273d78a: mov    esi,ebx
    0x273d78c: call   1f05650 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::is_element_valid(unsigned int) const@plt>
    0x273d791: test   al,al
    0x273d793: je     273d7d6
    0x273d795: lea    rdi,[rip+0x14c48a4]        # 3c02040 <GameCore::Cache::Game::Climate::EventStream::ms_aDroughtInstances>
    0x273d79c: mov    esi,ebx
    0x273d79e: call   1eacde0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::operator[](unsigned int)@plt>
    0x273d7a3: mov    r14,rax
    0x273d7a6: call   1e95ed0 <GameCore::Cache::Context::EditMap()@plt>
    0x273d7ab: mov    eax,DWORD PTR [r14]
    0x273d7ae: cmp    eax,0x2
    0x273d7b1: je     273d7f9
    0x273d7b3: cmp    eax,0x1
    0x273d7b6: jne    273d815
    0x273d7b8: call   1f72460 <GameCore::Cache::Game::Climate::Manager::Edit()@plt>
    0x273d7bd: mov    rdi,rax
    0x273d7c0: call   1f483f0 <GameCore::Cache::Game::Climate::Manager::EditClimateHandler()@plt>
    0x273d7c5: add    r14,0x8
    0x273d7c9: mov    rdi,rax
    0x273d7cc: mov    rsi,r14
    0x273d7cf: call   1e5a580 <GameCore::Cache::Game::Climate::ClimateDataHandler::Add(GameCore::Cache::Game::Climate::DroughtUpdateData&)@plt>
    0x273d7d4: jmp    273d815
    0x273d7d6: pop    rbx
    0x273d7d7: pop    r14
    0x273d7d9: pop    rbp
    0x273d7da: ret
    0x273d7db: call   1f72460 <GameCore::Cache::Game::Climate::Manager::Edit()@plt>
    0x273d7e0: mov    rdi,rax
    0x273d7e3: call   1f483f0 <GameCore::Cache::Game::Climate::Manager::EditClimateHandler()@plt>
    0x273d7e8: add    r14,0x8
    0x273d7ec: mov    rdi,rax
    0x273d7ef: mov    rsi,r14
    0x273d7f2: call   1f37890 <GameCore::Cache::Game::Climate::ClimateDataHandler::Update(GameCore::Cache::Game::Climate::StormUpdateData&)@plt>
    0x273d7f7: jmp    273d815
    0x273d7f9: call   1f72460 <GameCore::Cache::Game::Climate::Manager::Edit()@plt>
    0x273d7fe: mov    rdi,rax
    0x273d801: call   1f483f0 <GameCore::Cache::Game::Climate::Manager::EditClimateHandler()@plt>
    0x273d806: add    r14,0x8
    0x273d80a: mov    rdi,rax
    0x273d80d: mov    rsi,r14
    0x273d810: call   1edd1e0 <GameCore::Cache::Game::Climate::ClimateDataHandler::Update(GameCore::Cache::Game::Climate::DroughtUpdateData&)@plt>
    0x273d815: mov    edi,ebp
    0x273d817: mov    esi,ebx
    0x273d819: pop    rbx
    0x273d81a: pop    r14
    0x273d81c: pop    rbp
    0x273d81d: jmp    1e958c0 <GameCore::Cache::Game::Climate::EventStream::Manager::Destroy(GameCore::Cache::Game::Climate::EventStream::Type, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x273d580";
}
// XP2 pending 0x273d830
void GameCore::Cache::Game::Climate::EventStream::Manager::Destroy(GameCore::Cache::Game::Climate::EventStream::Type eType, uint uiID) {
    /* XP2 assembly
    0x273d830: cmp    edi,0x4513ea09
    0x273d836: jg     273d85c
    0x273d838: cmp    edi,0xbca973df
    0x273d83e: je     273d880
    0x273d840: cmp    edi,0x1d4a884
    0x273d846: je     273d88c
    0x273d848: cmp    edi,0xbf3e8b4
    0x273d84e: jne    273d8b0
    0x273d850: lea    rdi,[rip+0x14c4839]        # 3c02090 <GameCore::Cache::Game::Climate::EventStream::ms_aCarbonSequesteredInstances>
    0x273d857: jmp    1fb15d0 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>&, unsigned int)@plt>
    0x273d85c: cmp    edi,0x4513ea0a
    0x273d862: je     273d898
    0x273d864: cmp    edi,0x752489ab
    0x273d86a: je     273d8a4
    0x273d86c: cmp    edi,0x768ba93d
    0x273d872: jne    273d8b0
    0x273d874: lea    rdi,[rip+0x14c4775]        # 3c01ff0 <GameCore::Cache::Game::Climate::EventStream::ms_aStormInstances>
    0x273d87b: jmp    1f78d20 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>&, unsigned int)@plt>
    0x273d880: lea    rdi,[rip+0x14c46c9]        # 3c01f50 <GameCore::Cache::Game::Climate::EventStream::ms_aClimateEventInstances>
    0x273d887: jmp    1e4e6d0 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>&, unsigned int)@plt>
    0x273d88c: lea    rdi,[rip+0x14c470d]        # 3c01fa0 <GameCore::Cache::Game::Climate::EventStream::ms_aResourceConsumedInstances>
    0x273d893: jmp    1ee3db0 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>&, unsigned int)@plt>
    0x273d898: lea    rdi,[rip+0x14c4841]        # 3c020e0 <GameCore::Cache::Game::Climate::EventStream::ms_aOneOffInstances>
    0x273d89f: jmp    1f93890 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>&, unsigned int)@plt>
    0x273d8a4: lea    rdi,[rip+0x14c4795]        # 3c02040 <GameCore::Cache::Game::Climate::EventStream::ms_aDroughtInstances>
    0x273d8ab: jmp    1ec9530 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>&, unsigned int)@plt>
    0x273d8b0: ret
    */
    throw "TODO: reconstruct 0x273d830";
}
// XP2 pending 0x273d8c0
void GameCore::Cache::Game::Climate::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x273d8c0: push   rax
    0x273d8c1: lea    rdi,[rip+0x14c4688]        # 3c01f50 <GameCore::Cache::Game::Climate::EventStream::ms_aClimateEventInstances>
    0x273d8c8: call   1eef1b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::clear()@plt>
    0x273d8cd: lea    rdi,[rip+0x14c46cc]        # 3c01fa0 <GameCore::Cache::Game::Climate::EventStream::ms_aResourceConsumedInstances>
    0x273d8d4: pop    rax
    0x273d8d5: jmp    1f78110 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::clear()@plt>
    */
    throw "TODO: reconstruct 0x273d8c0";
}
// XP2 pending 0x273cbc0
void GameCore::Cache::Game::Climate::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x273cbc0: push   rbx
    0x273cbc1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x273cbc6: lea    rdx,[rip+0x7cbc31]        # 2f087fe <typeinfo name for FAutoVariable<eastl::vector<GameCore::Game::Climate::ResourceConsumed, eastl::allocator>, GameCore::Game::Climate::ClimateData>+0x6e>
    0x273cbcd: mov    edi,0x8
    0x273cbd2: mov    ecx,0x30
    0x273cbd7: mov    r8d,0x33
    0x273cbdd: xor    r9d,r9d
    0x273cbe0: mov    esi,eax
    0x273cbe2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x273cbe7: mov    rbx,rax
    0x273cbea: mov    rdi,rbx
    0x273cbed: call   1f23ce0 <GameCore::Cache::Game::Climate::EventStream::Manager::Manager()@plt>
    0x273cbf2: mov    rdi,rbx
    0x273cbf5: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x273cbfa: lea    rdi,[rip+0x7cbc56]        # 2f08857 <typeinfo name for FAutoVariable<eastl::vector<GameCore::Game::Climate::ResourceConsumed, eastl::allocator>, GameCore::Game::Climate::ClimateData>+0xc7>
    0x273cc01: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x273cc06: lea    rdi,[rip+0x7cbc5d]        # 2f0886a <typeinfo name for FAutoVariable<eastl::vector<GameCore::Game::Climate::ResourceConsumed, eastl::allocator>, GameCore::Game::Climate::ClimateData>+0xda>
    0x273cc0d: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x273cc12: lea    rdi,[rip+0x7cbc70]        # 2f08889 <typeinfo name for FAutoVariable<eastl::vector<GameCore::Game::Climate::ResourceConsumed, eastl::allocator>, GameCore::Game::Climate::ClimateData>+0xf9>
    0x273cc19: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x273cc1e: lea    rdi,[rip+0x7cbc77]        # 2f0889c <typeinfo name for FAutoVariable<eastl::vector<GameCore::Game::Climate::ResourceConsumed, eastl::allocator>, GameCore::Game::Climate::ClimateData>+0x10c>
    0x273cc25: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x273cc2a: lea    rdi,[rip+0x7cbc80]        # 2f088b1 <typeinfo name for FAutoVariable<eastl::vector<GameCore::Game::Climate::ResourceConsumed, eastl::allocator>, GameCore::Game::Climate::ClimateData>+0x121>
    0x273cc31: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x273cc36: pop    rbx
    0x273cc37: jmp    1f59830 <GameCore::Cache::Game::Climate::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x273cbc0";
}
// XP2 pending 0x273ce20
void GameCore::Cache::Game::Climate::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x273ce20: push   rax
    0x273ce21: lea    rdi,[rip+0x14c5128]        # 3c01f50 <GameCore::Cache::Game::Climate::EventStream::ms_aClimateEventInstances>
    0x273ce28: call   1fa90e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::destroy()@plt>
    0x273ce2d: lea    rdi,[rip+0x14c516c]        # 3c01fa0 <GameCore::Cache::Game::Climate::EventStream::ms_aResourceConsumedInstances>
    0x273ce34: call   1e6f270 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::destroy()@plt>
    0x273ce39: lea    rdi,[rip+0x14c51b0]        # 3c01ff0 <GameCore::Cache::Game::Climate::EventStream::ms_aStormInstances>
    0x273ce40: call   1f77eb0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::destroy()@plt>
    0x273ce45: lea    rdi,[rip+0x14c51f4]        # 3c02040 <GameCore::Cache::Game::Climate::EventStream::ms_aDroughtInstances>
    0x273ce4c: call   1ef4270 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::destroy()@plt>
    0x273ce51: lea    rdi,[rip+0x14c5238]        # 3c02090 <GameCore::Cache::Game::Climate::EventStream::ms_aCarbonSequesteredInstances>
    0x273ce58: call   1f9b820 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::destroy()@plt>
    0x273ce5d: lea    rdi,[rip+0x14c527c]        # 3c020e0 <GameCore::Cache::Game::Climate::EventStream::ms_aOneOffInstances>
    0x273ce64: pop    rax
    0x273ce65: jmp    1f94eb0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x273ce20";
}
// XP2 pending 0x273ce80
const char * GameCore::Cache::Game::Climate::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x273ce80: lea    rax,[rip+0x7cba4a]        # 2f088d1 <typeinfo name for FAutoVariable<eastl::vector<GameCore::Game::Climate::ResourceConsumed, eastl::allocator>, GameCore::Game::Climate::ClimateData>+0x141>
    0x273ce87: ret
    */
    throw "TODO: reconstruct 0x273ce80";
}
// XP2 pending 0x273ce90
void GameCore::Cache::Game::Climate::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x273ce90: push   rbp
    0x273ce91: push   r14
    0x273ce93: push   rbx
    0x273ce94: sub    rsp,0x20
    0x273ce98: mov    rbx,rsi
    0x273ce9b: lea    r14,[rsp+0x8]
    0x273cea0: mov    rdi,r14
    0x273cea3: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x273cea8: mov    rdi,rbx
    0x273ceab: mov    rsi,r14
    0x273ceae: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x273ceb3: mov    rdi,rbx
    0x273ceb6: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273cebb: mov    DWORD PTR [rax],0xbca973df
    0x273cec1: lea    r14,[rip+0x14c5088]        # 3c01f50 <GameCore::Cache::Game::Climate::EventStream::ms_aClimateEventInstances>
    0x273cec8: mov    rdi,r14
    0x273cecb: call   1f2a2a0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::size() const@plt>
    0x273ced0: mov    ebp,eax
    0x273ced2: mov    rdi,rbx
    0x273ced5: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273ceda: mov    DWORD PTR [rax+0x4],ebp
    0x273cedd: mov    rdi,r14
    0x273cee0: call   1eb9420 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::capacity() const@plt>
    0x273cee5: mov    ebp,eax
    0x273cee7: mov    rdi,rbx
    0x273ceea: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273ceef: mov    DWORD PTR [rax+0x8],ebp
    0x273cef2: mov    rdi,r14
    0x273cef5: call   1ef1c40 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::entry_size() const@plt>
    0x273cefa: mov    ebp,eax
    0x273cefc: mov    rdi,rbx
    0x273ceff: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273cf04: mov    DWORD PTR [rax+0x14],ebp
    0x273cf07: mov    rdi,r14
    0x273cf0a: call   1ec4790 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::max_allocated() const@plt>
    0x273cf0f: mov    ebp,eax
    0x273cf11: mov    rdi,rbx
    0x273cf14: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273cf19: mov    DWORD PTR [rax+0xc],ebp
    0x273cf1c: lea    rbp,[rsp+0x8]
    0x273cf21: mov    rdi,rbp
    0x273cf24: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x273cf29: mov    rdi,rbx
    0x273cf2c: mov    rsi,rbp
    0x273cf2f: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x273cf34: mov    rdi,rbx
    0x273cf37: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273cf3c: mov    DWORD PTR [rax],0x1d4a884
    0x273cf42: lea    r14,[rip+0x14c5057]        # 3c01fa0 <GameCore::Cache::Game::Climate::EventStream::ms_aResourceConsumedInstances>
    0x273cf49: mov    rdi,r14
    0x273cf4c: call   1f7cbf0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::size() const@plt>
    0x273cf51: mov    ebp,eax
    0x273cf53: mov    rdi,rbx
    0x273cf56: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273cf5b: mov    DWORD PTR [rax+0x4],ebp
    0x273cf5e: mov    rdi,r14
    0x273cf61: call   1ed0720 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::capacity() const@plt>
    0x273cf66: mov    ebp,eax
    0x273cf68: mov    rdi,rbx
    0x273cf6b: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273cf70: mov    DWORD PTR [rax+0x8],ebp
    0x273cf73: mov    rdi,r14
    0x273cf76: call   1ecdb70 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::entry_size() const@plt>
    0x273cf7b: mov    ebp,eax
    0x273cf7d: mov    rdi,rbx
    0x273cf80: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273cf85: mov    DWORD PTR [rax+0x14],ebp
    0x273cf88: mov    rdi,r14
    0x273cf8b: call   1ee5400 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::max_allocated() const@plt>
    0x273cf90: mov    ebp,eax
    0x273cf92: mov    rdi,rbx
    0x273cf95: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273cf9a: mov    DWORD PTR [rax+0xc],ebp
    0x273cf9d: lea    rbp,[rsp+0x8]
    0x273cfa2: mov    rdi,rbp
    0x273cfa5: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x273cfaa: mov    rdi,rbx
    0x273cfad: mov    rsi,rbp
    0x273cfb0: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x273cfb5: mov    rdi,rbx
    0x273cfb8: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273cfbd: mov    DWORD PTR [rax],0x768ba93d
    0x273cfc3: lea    r14,[rip+0x14c5026]        # 3c01ff0 <GameCore::Cache::Game::Climate::EventStream::ms_aStormInstances>
    0x273cfca: mov    rdi,r14
    0x273cfcd: call   1e1ba40 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::size() const@plt>
    0x273cfd2: mov    ebp,eax
    0x273cfd4: mov    rdi,rbx
    0x273cfd7: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273cfdc: mov    DWORD PTR [rax+0x4],ebp
    0x273cfdf: mov    rdi,r14
    0x273cfe2: call   1e896e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::capacity() const@plt>
    0x273cfe7: mov    ebp,eax
    0x273cfe9: mov    rdi,rbx
    0x273cfec: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273cff1: mov    DWORD PTR [rax+0x8],ebp
    0x273cff4: mov    rdi,r14
    0x273cff7: call   1f2c920 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::entry_size() const@plt>
    0x273cffc: mov    ebp,eax
    0x273cffe: mov    rdi,rbx
    0x273d001: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273d006: mov    DWORD PTR [rax+0x14],ebp
    0x273d009: mov    rdi,r14
    0x273d00c: call   1ea9870 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::max_allocated() const@plt>
    0x273d011: mov    ebp,eax
    0x273d013: mov    rdi,rbx
    0x273d016: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273d01b: mov    DWORD PTR [rax+0xc],ebp
    0x273d01e: lea    rbp,[rsp+0x8]
    0x273d023: mov    rdi,rbp
    0x273d026: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x273d02b: mov    rdi,rbx
    0x273d02e: mov    rsi,rbp
    0x273d031: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x273d036: mov    rdi,rbx
    0x273d039: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273d03e: mov    DWORD PTR [rax],0x752489ab
    0x273d044: lea    r14,[rip+0x14c4ff5]        # 3c02040 <GameCore::Cache::Game::Climate::EventStream::ms_aDroughtInstances>
    0x273d04b: mov    rdi,r14
    0x273d04e: call   1e94d00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::size() const@plt>
    0x273d053: mov    ebp,eax
    0x273d055: mov    rdi,rbx
    0x273d058: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273d05d: mov    DWORD PTR [rax+0x4],ebp
    0x273d060: mov    rdi,r14
    0x273d063: call   1f4e880 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::capacity() const@plt>
    0x273d068: mov    ebp,eax
    0x273d06a: mov    rdi,rbx
    0x273d06d: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273d072: mov    DWORD PTR [rax+0x8],ebp
    0x273d075: mov    rdi,r14
    0x273d078: call   1f9b2a0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::entry_size() const@plt>
    0x273d07d: mov    ebp,eax
    0x273d07f: mov    rdi,rbx
    0x273d082: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273d087: mov    DWORD PTR [rax+0x14],ebp
    0x273d08a: mov    rdi,r14
    0x273d08d: call   1e494a0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::max_allocated() const@plt>
    0x273d092: mov    ebp,eax
    0x273d094: mov    rdi,rbx
    0x273d097: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273d09c: mov    DWORD PTR [rax+0xc],ebp
    0x273d09f: lea    rbp,[rsp+0x8]
    0x273d0a4: mov    rdi,rbp
    0x273d0a7: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x273d0ac: mov    rdi,rbx
    0x273d0af: mov    rsi,rbp
    0x273d0b2: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x273d0b7: mov    rdi,rbx
    0x273d0ba: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273d0bf: mov    DWORD PTR [rax],0xbf3e8b4
    0x273d0c5: lea    r14,[rip+0x14c4fc4]        # 3c02090 <GameCore::Cache::Game::Climate::EventStream::ms_aCarbonSequesteredInstances>
    0x273d0cc: mov    rdi,r14
    0x273d0cf: call   1f892b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::size() const@plt>
    0x273d0d4: mov    ebp,eax
    0x273d0d6: mov    rdi,rbx
    0x273d0d9: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273d0de: mov    DWORD PTR [rax+0x4],ebp
    0x273d0e1: mov    rdi,r14
    0x273d0e4: call   1e565e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::capacity() const@plt>
    0x273d0e9: mov    ebp,eax
    0x273d0eb: mov    rdi,rbx
    0x273d0ee: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273d0f3: mov    DWORD PTR [rax+0x8],ebp
    0x273d0f6: mov    rdi,r14
    0x273d0f9: call   1f237b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::entry_size() const@plt>
    0x273d0fe: mov    ebp,eax
    0x273d100: mov    rdi,rbx
    0x273d103: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273d108: mov    DWORD PTR [rax+0x14],ebp
    0x273d10b: mov    rdi,r14
    0x273d10e: call   1e613b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::max_allocated() const@plt>
    0x273d113: mov    ebp,eax
    0x273d115: mov    rdi,rbx
    0x273d118: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273d11d: mov    DWORD PTR [rax+0xc],ebp
    0x273d120: lea    rbp,[rsp+0x8]
    0x273d125: mov    rdi,rbp
    0x273d128: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x273d12d: mov    rdi,rbx
    0x273d130: mov    rsi,rbp
    0x273d133: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x273d138: mov    rdi,rbx
    0x273d13b: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273d140: mov    DWORD PTR [rax],0x4513ea0a
    0x273d146: lea    r14,[rip+0x14c4f93]        # 3c020e0 <GameCore::Cache::Game::Climate::EventStream::ms_aOneOffInstances>
    0x273d14d: mov    rdi,r14
    0x273d150: call   1f0df90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::size() const@plt>
    0x273d155: mov    ebp,eax
    0x273d157: mov    rdi,rbx
    0x273d15a: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273d15f: mov    DWORD PTR [rax+0x4],ebp
    0x273d162: mov    rdi,r14
    0x273d165: call   1e6e4e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::capacity() const@plt>
    0x273d16a: mov    ebp,eax
    0x273d16c: mov    rdi,rbx
    0x273d16f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273d174: mov    DWORD PTR [rax+0x8],ebp
    0x273d177: mov    rdi,r14
    0x273d17a: call   1e5af10 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::entry_size() const@plt>
    0x273d17f: mov    ebp,eax
    0x273d181: mov    rdi,rbx
    0x273d184: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273d189: mov    DWORD PTR [rax+0x14],ebp
    0x273d18c: mov    rdi,r14
    0x273d18f: call   1f8b8d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::max_allocated() const@plt>
    0x273d194: mov    ebp,eax
    0x273d196: mov    rdi,rbx
    0x273d199: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x273d19e: mov    DWORD PTR [rax+0xc],ebp
    0x273d1a1: add    rsp,0x20
    0x273d1a5: pop    rbx
    0x273d1a6: pop    r14
    0x273d1a8: pop    rbp
    0x273d1a9: ret
    */
    throw "TODO: reconstruct 0x273ce90";
}
// XP2 pending 0x273cc40
void GameCore::Cache::Game::Climate::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x273cc40: push   r15
    0x273cc42: push   r14
    0x273cc44: push   rbx
    0x273cc45: sub    rsp,0x180
    0x273cc4c: mov    rsi,QWORD PTR [rip+0x13ce9fd]        # 3b0b650 <GameCore::Cache::Game::Climate::EventStream::Manager::OnResourceConsumedToMap(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13cdd70>
    0x273cc53: lea    r15,[rsp+0x168]
    0x273cc5b: mov    rdi,r15
    0x273cc5e: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x273cc63: mov    r14,QWORD PTR [rip+0x13e4516]        # 3b21180 <GameCore::Cache::Game::Climate::EventStream::Manager::OnClimateCacheUpdate(GameCore::Events::CacheEventData const&)+0x13e3880>
    0x273cc6a: lea    rbx,[rsp+0x150]
    0x273cc72: mov    rdi,rbx
    0x273cc75: mov    rsi,r14
    0x273cc78: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x273cc7d: mov    edi,0xd7c38a3
    0x273cc82: mov    rsi,r15
    0x273cc85: mov    rdx,rbx
    0x273cc88: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x273cc8d: mov    rsi,QWORD PTR [rip+0x13ca6bc]        # 3b07350 <GameCore::Cache::Game::Climate::EventStream::Manager::OnClimateEvent(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13c9a40>
    0x273cc94: lea    r15,[rsp+0x138]
    0x273cc9c: mov    rdi,r15
    0x273cc9f: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x273cca4: lea    rbx,[rsp+0x120]
    0x273ccac: mov    rdi,rbx
    0x273ccaf: mov    rsi,r14
    0x273ccb2: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x273ccb7: mov    edi,0x2bea7bcb
    0x273ccbc: mov    rsi,r15
    0x273ccbf: mov    rdx,rbx
    0x273ccc2: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x273ccc7: mov    rsi,QWORD PTR [rip+0x13e1d12]        # 3b1e9e0 <GameCore::Cache::Game::Climate::EventStream::Manager::OnStormAdded(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13e10b0>
    0x273ccce: lea    r15,[rsp+0x108]
    0x273ccd6: mov    rdi,r15
    0x273ccd9: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x273ccde: lea    rbx,[rsp+0xf0]
    0x273cce6: mov    rdi,rbx
    0x273cce9: mov    rsi,r14
    0x273ccec: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x273ccf1: mov    edi,0x13b135e4
    0x273ccf6: mov    rsi,r15
    0x273ccf9: mov    rdx,rbx
    0x273ccfc: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x273cd01: mov    rsi,QWORD PTR [rip+0x13d3990]        # 3b10698 <GameCore::Cache::Game::Climate::EventStream::Manager::OnStormChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13d2d38>
    0x273cd08: lea    r15,[rsp+0xd8]
    0x273cd10: mov    rdi,r15
    0x273cd13: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x273cd18: lea    rbx,[rsp+0xc0]
    0x273cd20: mov    rdi,rbx
    0x273cd23: mov    rsi,r14
    0x273cd26: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x273cd2b: mov    edi,0x21e62149
    0x273cd30: mov    rsi,r15
    0x273cd33: mov    rdx,rbx
    0x273cd36: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x273cd3b: mov    rsi,QWORD PTR [rip+0x13ca29e]        # 3b06fe0 <GameCore::Cache::Game::Climate::EventStream::Manager::OnCarbonSequestered(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13c9650>
    0x273cd42: lea    r15,[rsp+0xa8]
    0x273cd4a: mov    rdi,r15
    0x273cd4d: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x273cd52: lea    rbx,[rsp+0x90]
    0x273cd5a: mov    rdi,rbx
    0x273cd5d: mov    rsi,r14
    0x273cd60: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x273cd65: mov    edi,0xaef5f54f
    0x273cd6a: mov    rsi,r15
    0x273cd6d: mov    rdx,rbx
    0x273cd70: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x273cd75: mov    rsi,QWORD PTR [rip+0x13c9c34]        # 3b069b0 <GameCore::Cache::Game::Climate::EventStream::Manager::OnDroughtAdded(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13c8ff0>
    0x273cd7c: lea    r15,[rsp+0x78]
    0x273cd81: mov    rdi,r15
    0x273cd84: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x273cd89: lea    rbx,[rsp+0x60]
    0x273cd8e: mov    rdi,rbx
    0x273cd91: mov    rsi,r14
    0x273cd94: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x273cd99: mov    edi,0x7f2abd3
    0x273cd9e: mov    rsi,r15
    0x273cda1: mov    rdx,rbx
    0x273cda4: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x273cda9: mov    rsi,QWORD PTR [rip+0x13de6f8]        # 3b1b4a8 <GameCore::Cache::Game::Climate::EventStream::Manager::OnDroughtRemoved(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13ddab8>
    0x273cdb0: lea    r15,[rsp+0x48]
    0x273cdb5: mov    rdi,r15
    0x273cdb8: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x273cdbd: lea    rbx,[rsp+0x30]
    0x273cdc2: mov    rdi,rbx
    0x273cdc5: mov    rsi,r14
    0x273cdc8: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x273cdcd: mov    edi,0xa5168c8e
    0x273cdd2: mov    rsi,r15
    0x273cdd5: mov    rdx,rbx
    0x273cdd8: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x273cddd: mov    rsi,QWORD PTR [rip+0x13cdc9c]        # 3b0aa80 <GameCore::Cache::Game::Climate::EventStream::Manager::OnOneOff(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13cd060>
    0x273cde4: lea    r15,[rsp+0x18]
    0x273cde9: mov    rdi,r15
    0x273cdec: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x273cdf1: mov    rbx,rsp
    0x273cdf4: mov    rdi,rbx
    0x273cdf7: mov    rsi,r14
    0x273cdfa: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x273cdff: mov    edi,0xd548fc58
    0x273ce04: mov    rsi,r15
    0x273ce07: mov    rdx,rbx
    0x273ce0a: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x273ce0f: add    rsp,0x180
    0x273ce16: pop    rbx
    0x273ce17: pop    r14
    0x273ce19: pop    r15
    0x273ce1b: ret
    */
    throw "TODO: reconstruct 0x273cc40";
}
// XP2 pending 0x273ce70
void GameCore::Cache::Game::Climate::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x273ce70: ret
    */
    throw "TODO: reconstruct 0x273ce70";
}
// XP2 pending 0x273d8e0
void GameCore::Cache::Game::Climate::EventStream::Manager::OnResourceConsumedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x273d8e0: mov    esi,0x1d4a884
    0x273d8e5: mov    edx,0x1
    0x273d8ea: mov    ecx,0xffffffff
    0x273d8ef: xor    r8d,r8d
    0x273d8f2: jmp    1efe420 <GameCore::Cache::Game::Climate::EventStream::Manager::Add(unsigned int, GameCore::Cache::Game::Climate::EventStream::Type, GameCore::Cache::Game::Climate::EventStream::Command, unsigned int, bool)@plt>
    */
    throw "TODO: reconstruct 0x273d8e0";
}
// XP2 pending 0x273d910
void GameCore::Cache::Game::Climate::EventStream::Manager::OnClimateEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x273d910: mov    esi,0xbca973df
    0x273d915: xor    edx,edx
    0x273d917: mov    ecx,0xffffffff
    0x273d91c: xor    r8d,r8d
    0x273d91f: jmp    1efe420 <GameCore::Cache::Game::Climate::EventStream::Manager::Add(unsigned int, GameCore::Cache::Game::Climate::EventStream::Type, GameCore::Cache::Game::Climate::EventStream::Command, unsigned int, bool)@plt>
    */
    throw "TODO: reconstruct 0x273d910";
}
// XP2 pending 0x273d930
void GameCore::Cache::Game::Climate::EventStream::Manager::OnStormAdded(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x273d930: push   rbx
    0x273d931: mov    ebx,edi
    0x273d933: mov    rax,QWORD PTR [rdx]
    0x273d936: mov    esi,0x57c6ed
    0x273d93b: mov    rdi,rdx
    0x273d93e: call   QWORD PTR [rax+0x70]
    0x273d941: mov    rdi,rax
    0x273d944: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x273d949: mov    esi,0x768ba93d
    0x273d94e: mov    edx,0x1
    0x273d953: xor    r8d,r8d
    0x273d956: mov    edi,ebx
    0x273d958: mov    ecx,eax
    0x273d95a: pop    rbx
    0x273d95b: jmp    1efe420 <GameCore::Cache::Game::Climate::EventStream::Manager::Add(unsigned int, GameCore::Cache::Game::Climate::EventStream::Type, GameCore::Cache::Game::Climate::EventStream::Command, unsigned int, bool)@plt>
    */
    throw "TODO: reconstruct 0x273d930";
}
// XP2 pending 0x273d960
void GameCore::Cache::Game::Climate::EventStream::Manager::OnStormChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x273d960: push   rbx
    0x273d961: mov    ebx,edi
    0x273d963: mov    rax,QWORD PTR [rdx]
    0x273d966: mov    esi,0x57c6ed
    0x273d96b: mov    rdi,rdx
    0x273d96e: call   QWORD PTR [rax+0x70]
    0x273d971: mov    rdi,rax
    0x273d974: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x273d979: mov    esi,0x768ba93d
    0x273d97e: xor    edx,edx
    0x273d980: xor    r8d,r8d
    0x273d983: mov    edi,ebx
    0x273d985: mov    ecx,eax
    0x273d987: pop    rbx
    0x273d988: jmp    1efe420 <GameCore::Cache::Game::Climate::EventStream::Manager::Add(unsigned int, GameCore::Cache::Game::Climate::EventStream::Type, GameCore::Cache::Game::Climate::EventStream::Command, unsigned int, bool)@plt>
    */
    throw "TODO: reconstruct 0x273d960";
}
// XP2 pending 0x273d9c0
void GameCore::Cache::Game::Climate::EventStream::Manager::OnDroughtAdded(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x273d9c0: push   rbx
    0x273d9c1: mov    ebx,edi
    0x273d9c3: mov    rax,QWORD PTR [rdx]
    0x273d9c6: mov    esi,0x57c6ed
    0x273d9cb: mov    rdi,rdx
    0x273d9ce: call   QWORD PTR [rax+0x70]
    0x273d9d1: mov    rdi,rax
    0x273d9d4: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x273d9d9: mov    esi,0x752489ab
    0x273d9de: mov    edx,0x1
    0x273d9e3: xor    r8d,r8d
    0x273d9e6: mov    edi,ebx
    0x273d9e8: mov    ecx,eax
    0x273d9ea: pop    rbx
    0x273d9eb: jmp    1efe420 <GameCore::Cache::Game::Climate::EventStream::Manager::Add(unsigned int, GameCore::Cache::Game::Climate::EventStream::Type, GameCore::Cache::Game::Climate::EventStream::Command, unsigned int, bool)@plt>
    */
    throw "TODO: reconstruct 0x273d9c0";
}
// XP2 pending 0x273d9f0
void GameCore::Cache::Game::Climate::EventStream::Manager::OnDroughtRemoved(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x273d9f0: push   rbx
    0x273d9f1: mov    ebx,edi
    0x273d9f3: mov    rax,QWORD PTR [rdx]
    0x273d9f6: mov    esi,0x57c6ed
    0x273d9fb: mov    rdi,rdx
    0x273d9fe: call   QWORD PTR [rax+0x70]
    0x273da01: mov    rdi,rax
    0x273da04: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x273da09: mov    esi,0x752489ab
    0x273da0e: mov    edx,0x2
    0x273da13: xor    r8d,r8d
    0x273da16: mov    edi,ebx
    0x273da18: mov    ecx,eax
    0x273da1a: pop    rbx
    0x273da1b: jmp    1efe420 <GameCore::Cache::Game::Climate::EventStream::Manager::Add(unsigned int, GameCore::Cache::Game::Climate::EventStream::Type, GameCore::Cache::Game::Climate::EventStream::Command, unsigned int, bool)@plt>
    */
    throw "TODO: reconstruct 0x273d9f0";
}
// XP2 pending 0x273d990
void GameCore::Cache::Game::Climate::EventStream::Manager::OnCarbonSequestered(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x273d990: push   rbx
    0x273d991: mov    ebx,edi
    0x273d993: mov    rax,QWORD PTR [rdx]
    0x273d996: mov    esi,0x57c6ed
    0x273d99b: mov    rdi,rdx
    0x273d99e: call   QWORD PTR [rax+0x70]
    0x273d9a1: mov    rdi,rax
    0x273d9a4: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x273d9a9: mov    esi,0xbf3e8b4
    0x273d9ae: mov    edx,0x1
    0x273d9b3: xor    r8d,r8d
    0x273d9b6: mov    edi,ebx
    0x273d9b8: mov    ecx,eax
    0x273d9ba: pop    rbx
    0x273d9bb: jmp    1efe420 <GameCore::Cache::Game::Climate::EventStream::Manager::Add(unsigned int, GameCore::Cache::Game::Climate::EventStream::Type, GameCore::Cache::Game::Climate::EventStream::Command, unsigned int, bool)@plt>
    */
    throw "TODO: reconstruct 0x273d990";
}
// XP2 pending 0x273da20
void GameCore::Cache::Game::Climate::EventStream::Manager::OnOneOff(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x273da20: push   rbx
    0x273da21: mov    ebx,edi
    0x273da23: mov    rax,QWORD PTR [rdx]
    0x273da26: mov    esi,0x57c6ed
    0x273da2b: mov    rdi,rdx
    0x273da2e: call   QWORD PTR [rax+0x70]
    0x273da31: mov    rdi,rax
    0x273da34: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x273da39: mov    esi,0x4513ea0a
    0x273da3e: mov    edx,0x1
    0x273da43: xor    r8d,r8d
    0x273da46: mov    edi,ebx
    0x273da48: mov    ecx,eax
    0x273da4a: pop    rbx
    0x273da4b: jmp    1efe420 <GameCore::Cache::Game::Climate::EventStream::Manager::Add(unsigned int, GameCore::Cache::Game::Climate::EventStream::Type, GameCore::Cache::Game::Climate::EventStream::Command, unsigned int, bool)@plt>
    */
    throw "TODO: reconstruct 0x273da20";
}
// XP2 pending 0x273d900
void GameCore::Cache::Game::Climate::EventStream::Manager::OnClimateCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x273d900: mov    eax,DWORD PTR [rdi+0x8]
    0x273d903: mov    esi,DWORD PTR [rdi+0xc]
    0x273d906: mov    edi,eax
    0x273d908: jmp    1f66ea0 <GameCore::Cache::Game::Climate::EventStream::Manager::Process(GameCore::Cache::Game::Climate::EventStream::Type, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x273d900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Climate::EventStream::OneOffEntry
// XP2 pending 0x273e1c0
GameCore::Cache::Game::Climate::EventStream::OneOffEntry::OneOffEntry() {
    /* XP2 assembly
    0x273e1c0: add    rdi,0x8
    0x273e1c4: jmp    1e95660 <GameCore::Game::Climate::OneOff::OneOff()@plt>
    */
    throw "TODO: reconstruct 0x273e1c0";
}
// XP2 pending 0x273e240
GameCore::Cache::Game::Climate::EventStream::OneOffEntry::~OneOffEntry() {
    /* XP2 assembly
    0x273e240: add    rdi,0x8
    0x273e244: jmp    1ed65b0 <GameCore::Game::Climate::OneOff::~OneOff()@plt>
    */
    throw "TODO: reconstruct 0x273e240";
}
// XP2 pending 0x2743d50
GameCore::Cache::Game::Climate::EventStream::OneOffEntry::OneOffEntry(GameCore::Cache::Game::Climate::EventStream::OneOffEntry &&) {
    /* XP2 assembly
    0x2743d50: mov    eax,DWORD PTR [rsi]
    0x2743d52: mov    DWORD PTR [rdi],eax
    0x2743d54: add    rdi,0x8
    0x2743d58: add    rsi,0x8
    0x2743d5c: jmp    1f5a600 <GameCore::Game::Climate::OneOff::OneOff(GameCore::Game::Climate::OneOff&&)@plt>
    */
    throw "TODO: reconstruct 0x2743d50";
}
// XP2 pending 0x2744140
GameCore::Cache::Game::Climate::EventStream::OneOffEntry::OneOffEntry(const GameCore::Cache::Game::Climate::EventStream::OneOffEntry &) {
    /* XP2 assembly
    0x2744140: mov    eax,DWORD PTR [rsi]
    0x2744142: mov    DWORD PTR [rdi],eax
    0x2744144: add    rdi,0x8
    0x2744148: add    rsi,0x8
    0x274414c: jmp    1f3b5e0 <GameCore::Game::Climate::OneOff::OneOff(GameCore::Game::Climate::OneOff const&)@plt>
    */
    throw "TODO: reconstruct 0x2744140";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry
// XP2 pending 0x273dfd0
GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry::ResourceConsumedEntry() {
    /* XP2 assembly
    0x273dfd0: add    rdi,0x4
    0x273dfd4: jmp    1ea04b0 <GameCore::Game::Climate::ResourceConsumed::ResourceConsumed()@plt>
    */
    throw "TODO: reconstruct 0x273dfd0";
}
// XP2 pending 0x2742360
GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry::ResourceConsumedEntry(GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry &&) {
    /* XP2 assembly
    0x2742360: mov    eax,DWORD PTR [rsi]
    0x2742362: mov    DWORD PTR [rdi],eax
    0x2742364: add    rdi,0x4
    0x2742368: add    rsi,0x4
    0x274236c: jmp    1ea42d0 <GameCore::Game::Climate::ResourceConsumed::ResourceConsumed(GameCore::Game::Climate::ResourceConsumed&&)@plt>
    */
    throw "TODO: reconstruct 0x2742360";
}
// XP2 pending 0x2742940
GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry::ResourceConsumedEntry(const GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry &) {
    /* XP2 assembly
    0x2742940: mov    eax,DWORD PTR [rsi]
    0x2742942: mov    DWORD PTR [rdi],eax
    0x2742944: add    rdi,0x4
    0x2742948: add    rsi,0x4
    0x274294c: jmp    1f44b50 <GameCore::Game::Climate::ResourceConsumed::ResourceConsumed(GameCore::Game::Climate::ResourceConsumed const&)@plt>
    */
    throw "TODO: reconstruct 0x2742940";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Climate::EventStream::StormEntry
// XP2 pending 0x273e040
GameCore::Cache::Game::Climate::EventStream::StormEntry::StormEntry() {
    /* XP2 assembly
    0x273e040: add    rdi,0x8
    0x273e044: jmp    1e9ce70 <GameCore::Cache::Game::Climate::StormUpdateData::StormUpdateData()@plt>
    */
    throw "TODO: reconstruct 0x273e040";
}
// XP2 pending 0x273e0c0
GameCore::Cache::Game::Climate::EventStream::StormEntry::~StormEntry() {
    /* XP2 assembly
    0x273e0c0: add    rdi,0x8
    0x273e0c4: jmp    1f2d780 <GameCore::Cache::Game::Climate::StormUpdateData::~StormUpdateData()@plt>
    */
    throw "TODO: reconstruct 0x273e0c0";
}
// XP2 pending 0x2742b50
GameCore::Cache::Game::Climate::EventStream::StormEntry::StormEntry(GameCore::Cache::Game::Climate::EventStream::StormEntry &&) {
    /* XP2 assembly
    0x2742b50: mov    eax,DWORD PTR [rsi]
    0x2742b52: mov    DWORD PTR [rdi],eax
    0x2742b54: add    rdi,0x8
    0x2742b58: add    rsi,0x8
    0x2742b5c: jmp    1e86eb0 <GameCore::Cache::Game::Climate::StormUpdateData::StormUpdateData(GameCore::Cache::Game::Climate::StormUpdateData&&)@plt>
    */
    throw "TODO: reconstruct 0x2742b50";
}
// XP2 pending 0x2742f60
GameCore::Cache::Game::Climate::EventStream::StormEntry::StormEntry(const GameCore::Cache::Game::Climate::EventStream::StormEntry &) {
    /* XP2 assembly
    0x2742f60: mov    eax,DWORD PTR [rsi]
    0x2742f62: mov    DWORD PTR [rdi],eax
    0x2742f64: add    rdi,0x8
    0x2742f68: add    rsi,0x8
    0x2742f6c: jmp    1e95310 <GameCore::Cache::Game::Climate::StormUpdateData::StormUpdateData(GameCore::Cache::Game::Climate::StormUpdateData const&)@plt>
    */
    throw "TODO: reconstruct 0x2742f60";
}
#endif // XP2 scaffold
