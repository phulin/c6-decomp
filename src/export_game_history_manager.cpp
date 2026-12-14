
#if 0 // XP2 scaffold
// GameCore::Exports::GameHistoryManager
// XP2 pending 0x2c884e0
GameCore::Exports::GameHistoryManager::GameHistoryManager(const GameCore::Game::History::Manager & gameHistoryManager) {
    /* XP2 assembly
    0x2c884e0: push   r14
    0x2c884e2: push   rbx
    0x2c884e3: push   rax
    0x2c884e4: mov    r14,rsi
    0x2c884e7: mov    rbx,rdi
    0x2c884ea: call   1e4b950 <GameCore::Interfaces::IGameHistoryManager1::IGameHistoryManager1()@plt>
    0x2c884ef: mov    rax,QWORD PTR [rip+0xe84c5a]        # 3b0d150 <vtable for GameCore::Exports::GameHistoryManager+0x1f810>
    0x2c884f6: add    rax,0x10
    0x2c884fa: mov    QWORD PTR [rbx],rax
    0x2c884fd: mov    QWORD PTR [rbx+0x8],r14
    0x2c88501: mov    DWORD PTR [rbx+0x10],0x1
    0x2c88508: add    rsp,0x8
    0x2c8850c: pop    rbx
    0x2c8850d: pop    r14
    0x2c8850f: ret
    */
    throw "TODO: reconstruct 0x2c884e0";
}
// XP2 pending 0x2c88510
GameCore::Exports::GameHistoryManager::~GameHistoryManager() {
    /* XP2 assembly
    0x2c88510: ret
    */
    throw "TODO: reconstruct 0x2c88510";
}
// XP2 pending 0x2c88520
void * GameCore::Exports::GameHistoryManager::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c88520: push   r15
    0x2c88522: push   r14
    0x2c88524: push   rbx
    0x2c88525: mov    r15,rdx
    0x2c88528: mov    rbx,rsi
    0x2c8852b: mov    r14,rdi
    0x2c8852e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c88533: mov    rcx,rdx
    0x2c88536: mov    rdi,rbx
    0x2c88539: mov    rsi,r15
    0x2c8853c: mov    rdx,rax
    0x2c8853f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c88544: test   al,al
    0x2c88546: jne    2c88562
    0x2c88548: call   1e7eb50 <GameCore::Interfaces::IGameHistoryManager1::GetInterfaceId()@plt>
    0x2c8854d: mov    rcx,rdx
    0x2c88550: mov    rdi,rbx
    0x2c88553: mov    rsi,r15
    0x2c88556: mov    rdx,rax
    0x2c88559: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8855e: test   al,al
    0x2c88560: je     2c8856c
    0x2c88562: mov    rdi,r14
    0x2c88565: call   1e2f1d0 <GameCore::Exports::GameHistoryManager::IncrementReference()@plt>
    0x2c8856a: jmp    2c8856f
    0x2c8856c: xor    r14d,r14d
    0x2c8856f: mov    rax,r14
    0x2c88572: pop    rbx
    0x2c88573: pop    r14
    0x2c88575: pop    r15
    0x2c88577: ret
    */
    throw "TODO: reconstruct 0x2c88520";
}
// XP2 pending 0x2c88590
int GameCore::Exports::GameHistoryManager::GetMajorMomentCountByPlayer(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2c88590: push   rbp
    0x2c88591: push   r15
    0x2c88593: push   r14
    0x2c88595: push   rbx
    0x2c88596: push   rax
    0x2c88597: mov    r14d,esi
    0x2c8859a: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c8859e: call   1e76740 <GameCore::Game::History::Manager::GetMomentList() const@plt>
    0x2c885a3: mov    rbp,rax
    0x2c885a6: mov    rdi,rbp
    0x2c885a9: call   1f4f1b0 <eastl::vector<GameCore::Game::History::Moment, eastl::allocator>::begin() const@plt>
    0x2c885ae: mov    rbx,rax
    0x2c885b1: mov    rdi,rbp
    0x2c885b4: call   1e05c70 <eastl::vector<GameCore::Game::History::Moment, eastl::allocator>::end() const@plt>
    0x2c885b9: mov    rbp,rax
    0x2c885bc: xor    r15d,r15d
    0x2c885bf: cmp    rbx,rbp
    0x2c885c2: je     2c885f4
    0x2c885c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2c885d0: mov    rdi,rbx
    0x2c885d3: call   1f3e640 <GameCore::Game::History::Moment::GetActingPlayerID() const@plt>
    0x2c885d8: cmp    eax,r14d
    0x2c885db: jne    2c885eb
    0x2c885dd: mov    rsi,rbx
    0x2c885e0: call   1f5c5e0 <GameCore::Exports::GameHistoryManager::IsMajor(GameCore::Game::History::Moment const&) const@plt>
    0x2c885e5: movzx  eax,al
    0x2c885e8: add    r15d,eax
    0x2c885eb: add    rbx,0x60
    0x2c885ef: cmp    rbp,rbx
    0x2c885f2: jne    2c885d0
    0x2c885f4: mov    eax,r15d
    0x2c885f7: add    rsp,0x8
    0x2c885fb: pop    rbx
    0x2c885fc: pop    r14
    0x2c885fe: pop    r15
    0x2c88600: pop    rbp
    0x2c88601: ret
    */
    throw "TODO: reconstruct 0x2c88590";
}
// XP2 pending 0x2c88650
int GameCore::Exports::GameHistoryManager::GetMinorMomentCountByPlayer(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2c88650: push   rbp
    0x2c88651: push   r15
    0x2c88653: push   r14
    0x2c88655: push   rbx
    0x2c88656: push   rax
    0x2c88657: mov    r14d,esi
    0x2c8865a: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c8865e: call   1e76740 <GameCore::Game::History::Manager::GetMomentList() const@plt>
    0x2c88663: mov    rbp,rax
    0x2c88666: mov    rdi,rbp
    0x2c88669: call   1f4f1b0 <eastl::vector<GameCore::Game::History::Moment, eastl::allocator>::begin() const@plt>
    0x2c8866e: mov    rbx,rax
    0x2c88671: mov    rdi,rbp
    0x2c88674: call   1e05c70 <eastl::vector<GameCore::Game::History::Moment, eastl::allocator>::end() const@plt>
    0x2c88679: mov    rbp,rax
    0x2c8867c: xor    r15d,r15d
    0x2c8867f: cmp    rbx,rbp
    0x2c88682: je     2c886b6
    0x2c88684: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2c88690: mov    rdi,rbx
    0x2c88693: call   1f3e640 <GameCore::Game::History::Moment::GetActingPlayerID() const@plt>
    0x2c88698: cmp    eax,r14d
    0x2c8869b: jne    2c886ad
    0x2c8869d: mov    rsi,rbx
    0x2c886a0: call   1f5c5e0 <GameCore::Exports::GameHistoryManager::IsMajor(GameCore::Game::History::Moment const&) const@plt>
    0x2c886a5: xor    al,0x1
    0x2c886a7: movzx  eax,al
    0x2c886aa: add    r15d,eax
    0x2c886ad: add    rbx,0x60
    0x2c886b1: cmp    rbp,rbx
    0x2c886b4: jne    2c88690
    0x2c886b6: mov    eax,r15d
    0x2c886b9: add    rsp,0x8
    0x2c886bd: pop    rbx
    0x2c886be: pop    r14
    0x2c886c0: pop    r15
    0x2c886c2: pop    rbp
    0x2c886c3: ret
    */
    throw "TODO: reconstruct 0x2c88650";
}
// XP2 pending 0x2c88610
bool GameCore::Exports::GameHistoryManager::IsMajor(const GameCore::Game::History::Moment & moment) const {
    /* XP2 assembly
    0x2c88610: push   r14
    0x2c88612: push   rbx
    0x2c88613: push   rax
    0x2c88614: mov    rbx,rsi
    0x2c88617: call   1f25ae0 <GameCore::Definitions::GetMomentDefinitions()@plt>
    0x2c8861c: mov    r14,rax
    0x2c8861f: mov    rdi,rbx
    0x2c88622: call   1e7ad80 <GameCore::Game::History::Moment::GetType() const@plt>
    0x2c88627: mov    rdi,r14
    0x2c8862a: mov    esi,eax
    0x2c8862c: call   1e54e20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::Find(unsigned int) const@plt>
    0x2c88631: test   rax,rax
    0x2c88634: je     2c88646
    0x2c88636: mov    rdi,rax
    0x2c88639: call   1e85590 <GameCore::Definition::Moment::GetInterestLevel() const@plt>
    0x2c8863e: cmp    eax,0x1
    0x2c88641: setg   al
    0x2c88644: jmp    2c88648
    0x2c88646: xor    eax,eax
    0x2c88648: add    rsp,0x8
    0x2c8864c: pop    rbx
    0x2c8864d: pop    r14
    0x2c8864f: ret
    */
    throw "TODO: reconstruct 0x2c88610";
}
// XP2 pending 0x2c88580
void GameCore::Exports::GameHistoryManager::Destroy() {
    /* XP2 assembly
    0x2c88580: jmp    1e15a50 <GameCore::Exports::GameHistoryManager::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c88580";
}
// XP2 pending 0x2c886f0
unsigned int GameCore::Exports::GameHistoryManager::IncrementReference() {
    /* XP2 assembly
    0x2c886f0: mov    eax,DWORD PTR [rdi+0x10]
    0x2c886f3: add    eax,0x1
    0x2c886f6: mov    DWORD PTR [rdi+0x10],eax
    0x2c886f9: ret
    */
    throw "TODO: reconstruct 0x2c886f0";
}
// XP2 pending 0x2c88700
unsigned int GameCore::Exports::GameHistoryManager::DecrementReference() {
    /* XP2 assembly
    0x2c88700: mov    eax,DWORD PTR [rdi+0x10]
    0x2c88703: cmp    eax,0x1
    0x2c88706: jne    2c88715
    0x2c88708: push   rax
    0x2c88709: call   1e4c250 <GameCore::Exports::GameHistoryManager::operator delete(void*)@plt>
    0x2c8870e: xor    eax,eax
    0x2c88710: add    rsp,0x8
    0x2c88714: ret
    0x2c88715: add    eax,0xffffffff
    0x2c88718: mov    DWORD PTR [rdi+0x10],eax
    0x2c8871b: ret
    */
    throw "TODO: reconstruct 0x2c88700";
}
// XP2 pending 0x2c884c0
void GameCore::Exports::GameHistoryManager::operator delete(void * p) {
    /* XP2 assembly
    0x2c884c0: push   rax
    0x2c884c1: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c884c6: pop    rax
    0x2c884c7: ret
    0x2c884c8: mov    rdi,rax
    0x2c884cb: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c884c0";
}
// XP2 pending 0x2c884d0
void * GameCore::Exports::GameHistoryManager::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c884d0: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c884d0";
}
#endif // XP2 scaffold
