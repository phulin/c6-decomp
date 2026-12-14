
#if 0 // XP2 scaffold
// GameCore::Exports::GameGreatPeople
// XP2 pending 0x2c88320
GameCore::Exports::GameGreatPeople::GameGreatPeople(GameCore::Game::GreatPeople * pkGameGreatPeople) {
    /* XP2 assembly
    0x2c88320: push   r14
    0x2c88322: push   rbx
    0x2c88323: push   rax
    0x2c88324: mov    r14,rsi
    0x2c88327: mov    rbx,rdi
    0x2c8832a: call   1f1acc0 <GameCore::Interfaces::IGameGreatPeople1::IGameGreatPeople1()@plt>
    0x2c8832f: mov    rax,QWORD PTR [rip+0xe8035a]        # 3b08690 <vtable for GameCore::Exports::GameGreatPeople+0x1ae50>
    0x2c88336: add    rax,0x10
    0x2c8833a: mov    QWORD PTR [rbx],rax
    0x2c8833d: mov    QWORD PTR [rbx+0x8],r14
    0x2c88341: mov    DWORD PTR [rbx+0x10],0x1
    0x2c88348: add    rsp,0x8
    0x2c8834c: pop    rbx
    0x2c8834d: pop    r14
    0x2c8834f: ret
    */
    throw "TODO: reconstruct 0x2c88320";
}
// XP2 pending 0x2c88350
GameCore::Exports::GameGreatPeople::~GameGreatPeople() {
    /* XP2 assembly
    0x2c88350: ret
    */
    throw "TODO: reconstruct 0x2c88350";
}
// XP2 pending 0x2c88360
void * GameCore::Exports::GameGreatPeople::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c88360: push   r15
    0x2c88362: push   r14
    0x2c88364: push   rbx
    0x2c88365: mov    r15,rdx
    0x2c88368: mov    rbx,rsi
    0x2c8836b: mov    r14,rdi
    0x2c8836e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c88373: mov    rcx,rdx
    0x2c88376: mov    rdi,rbx
    0x2c88379: mov    rsi,r15
    0x2c8837c: mov    rdx,rax
    0x2c8837f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c88384: test   al,al
    0x2c88386: jne    2c883a2
    0x2c88388: call   1e422c0 <GameCore::Interfaces::IGameGreatPeople1::GetInterfaceId()@plt>
    0x2c8838d: mov    rcx,rdx
    0x2c88390: mov    rdi,rbx
    0x2c88393: mov    rsi,r15
    0x2c88396: mov    rdx,rax
    0x2c88399: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8839e: test   al,al
    0x2c883a0: je     2c883ac
    0x2c883a2: mov    rdi,r14
    0x2c883a5: call   1f8dc90 <GameCore::Exports::GameGreatPeople::IncrementReference()@plt>
    0x2c883aa: jmp    2c883af
    0x2c883ac: xor    r14d,r14d
    0x2c883af: mov    rax,r14
    0x2c883b2: pop    rbx
    0x2c883b3: pop    r14
    0x2c883b5: pop    r15
    0x2c883b7: ret
    */
    throw "TODO: reconstruct 0x2c88360";
}
// XP2 pending 0x2c883d0
int GameCore::Exports::GameGreatPeople::GetRecruitCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) {
    /* XP2 assembly
    0x2c883d0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c883d4: jmp    1fb9108 <GameCore::Game::GreatPeople::GetRecruitCost(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c883d0";
}
// XP2 pending 0x2c883e0
bool GameCore::Exports::GameGreatPeople::CanRecruitPerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) {
    /* XP2 assembly
    0x2c883e0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c883e4: jmp    1fb8a70 <GameCore::Game::GreatPeople::CanRecruitPerson(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c883e0";
}
// XP2 pending 0x2c883f0
int GameCore::Exports::GameGreatPeople::GetRejectCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) {
    /* XP2 assembly
    0x2c883f0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c883f4: jmp    1fb91d8 <GameCore::Game::GreatPeople::GetRejectCost(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c883f0";
}
// XP2 pending 0x2c88400
bool GameCore::Exports::GameGreatPeople::CanRejectPerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) {
    /* XP2 assembly
    0x2c88400: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c88404: jmp    1fb9240 <GameCore::Game::GreatPeople::CanRejectPerson(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c88400";
}
// XP2 pending 0x2c88410
int GameCore::Exports::GameGreatPeople::GetPatronizeCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, GameCore::YieldTypes eYield) {
    /* XP2 assembly
    0x2c88410: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c88414: jmp    1fb8ac0 <GameCore::Game::GreatPeople::GetPatronizeCost(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c88410";
}
// XP2 pending 0x2c88420
bool GameCore::Exports::GameGreatPeople::CanPatronizePerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, GameCore::YieldTypes eYield) {
    /* XP2 assembly
    0x2c88420: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c88424: jmp    1fb96a8 <GameCore::Game::GreatPeople::CanPatronizePerson(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c88420";
}
// XP2 pending 0x2c88430
uint GameCore::Exports::GameGreatPeople::GetTimelineSize() {
    /* XP2 assembly
    0x2c88430: xor    eax,eax
    0x2c88432: ret
    */
    throw "TODO: reconstruct 0x2c88430";
}
// XP2 pending 0x2c88440
void GameCore::Exports::GameGreatPeople::GetTimeline(GameCore::GameGreatPeople::Reflection::TimelineEntry1 * pkBuffer, uint uiBufferSize) {
    /* XP2 assembly
    0x2c88440: ret
    */
    throw "TODO: reconstruct 0x2c88440";
}
// XP2 pending 0x2c883c0
void GameCore::Exports::GameGreatPeople::Destroy() {
    /* XP2 assembly
    0x2c883c0: jmp    1e4d460 <GameCore::Exports::GameGreatPeople::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c883c0";
}
// XP2 pending 0x2c88490
unsigned int GameCore::Exports::GameGreatPeople::IncrementReference() {
    /* XP2 assembly
    0x2c88490: mov    eax,DWORD PTR [rdi+0x10]
    0x2c88493: add    eax,0x1
    0x2c88496: mov    DWORD PTR [rdi+0x10],eax
    0x2c88499: ret
    */
    throw "TODO: reconstruct 0x2c88490";
}
// XP2 pending 0x2c884a0
unsigned int GameCore::Exports::GameGreatPeople::DecrementReference() {
    /* XP2 assembly
    0x2c884a0: mov    eax,DWORD PTR [rdi+0x10]
    0x2c884a3: cmp    eax,0x1
    0x2c884a6: jne    2c884b5
    0x2c884a8: push   rax
    0x2c884a9: call   1ead5e0 <GameCore::Exports::GameGreatPeople::operator delete(void*)@plt>
    0x2c884ae: xor    eax,eax
    0x2c884b0: add    rsp,0x8
    0x2c884b4: ret
    0x2c884b5: add    eax,0xffffffff
    0x2c884b8: mov    DWORD PTR [rdi+0x10],eax
    0x2c884bb: ret
    */
    throw "TODO: reconstruct 0x2c884a0";
}
// XP2 pending 0x2c88300
void GameCore::Exports::GameGreatPeople::operator delete(void * p) {
    /* XP2 assembly
    0x2c88300: push   rax
    0x2c88301: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c88306: pop    rax
    0x2c88307: ret
    0x2c88308: mov    rdi,rax
    0x2c8830b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c88300";
}
// XP2 pending 0x2c88310
void * GameCore::Exports::GameGreatPeople::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c88310: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c88310";
}
#endif // XP2 scaffold
