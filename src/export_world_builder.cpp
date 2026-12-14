
#if 0 // XP2 scaffold
// GameCore::Exports::WorldBuilder
// XP2 pending 0x2c94580
GameCore::Exports::WorldBuilder::WorldBuilder(GameCore::WorldBuilder::Manager * pkManager) {
    /* XP2 assembly
    0x2c94580: push   r14
    0x2c94582: push   rbx
    0x2c94583: push   rax
    0x2c94584: mov    r14,rsi
    0x2c94587: mov    rbx,rdi
    0x2c9458a: call   1e218a0 <GameCore::Interfaces::IWorldBuilder1::IWorldBuilder1()@plt>
    0x2c9458f: mov    rax,QWORD PTR [rip+0xe7be22]        # 3b103b8 <vtable for GameCore::Exports::WorldBuilder+0x1f5d8>
    0x2c94596: add    rax,0x10
    0x2c9459a: mov    QWORD PTR [rbx],rax
    0x2c9459d: mov    QWORD PTR [rbx+0x8],r14
    0x2c945a1: mov    DWORD PTR [rbx+0x10],0x1
    0x2c945a8: test   r14,r14
    0x2c945ab: je     2c945cc
    0x2c945ad: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2c945b2: test   rax,rax
    0x2c945b5: je     2c945cc
    0x2c945b7: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2c945bc: mov    rcx,QWORD PTR [rax]
    0x2c945bf: mov    rdi,rax
    0x2c945c2: add    rsp,0x8
    0x2c945c6: pop    rbx
    0x2c945c7: pop    r14
    0x2c945c9: jmp    QWORD PTR [rcx+0x40]
    0x2c945cc: add    rsp,0x8
    0x2c945d0: pop    rbx
    0x2c945d1: pop    r14
    0x2c945d3: ret
    */
    throw "TODO: reconstruct 0x2c94580";
}
// XP2 pending 0x2c945e0
GameCore::Exports::WorldBuilder::~WorldBuilder() {
    /* XP2 assembly
    0x2c945e0: push   rax
    0x2c945e1: mov    rax,QWORD PTR [rip+0xe7bdd0]        # 3b103b8 <vtable for GameCore::Exports::WorldBuilder+0x1f5d8>
    0x2c945e8: add    rax,0x10
    0x2c945ec: mov    QWORD PTR [rdi],rax
    0x2c945ef: cmp    QWORD PTR [rdi+0x8],0x0
    0x2c945f4: je     2c9460e
    0x2c945f6: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2c945fb: test   rax,rax
    0x2c945fe: je     2c9460e
    0x2c94600: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2c94605: mov    rcx,QWORD PTR [rax]
    0x2c94608: mov    rdi,rax
    0x2c9460b: call   QWORD PTR [rcx+0x38]
    0x2c9460e: pop    rax
    0x2c9460f: ret
    0x2c94610: mov    rdi,rax
    0x2c94613: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c945e0";
}
// XP2 pending 0x2c94620
void * GameCore::Exports::WorldBuilder::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c94620: push   r15
    0x2c94622: push   r14
    0x2c94624: push   rbx
    0x2c94625: mov    r15,rdx
    0x2c94628: mov    rbx,rsi
    0x2c9462b: mov    r14,rdi
    0x2c9462e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c94633: mov    rcx,rdx
    0x2c94636: mov    rdi,rbx
    0x2c94639: mov    rsi,r15
    0x2c9463c: mov    rdx,rax
    0x2c9463f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c94644: test   al,al
    0x2c94646: jne    2c94662
    0x2c94648: call   1e1daa0 <GameCore::Interfaces::IWorldBuilder1::GetInterfaceId()@plt>
    0x2c9464d: mov    rcx,rdx
    0x2c94650: mov    rdi,rbx
    0x2c94653: mov    rsi,r15
    0x2c94656: mov    rdx,rax
    0x2c94659: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c9465e: test   al,al
    0x2c94660: je     2c9466c
    0x2c94662: mov    rdi,r14
    0x2c94665: call   1e6e0e0 <GameCore::Exports::WorldBuilder::IncrementReference()@plt>
    0x2c9466a: jmp    2c9466f
    0x2c9466c: xor    r14d,r14d
    0x2c9466f: mov    rax,r14
    0x2c94672: pop    rbx
    0x2c94673: pop    r14
    0x2c94675: pop    r15
    0x2c94677: ret
    */
    throw "TODO: reconstruct 0x2c94620";
}
// XP2 pending 0x2c94690
bool GameCore::Exports::WorldBuilder::IsActive() const {
    /* XP2 assembly
    0x2c94690: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c94694: jmp    1fb9328 <GameCore::WorldBuilder::Manager::IsActive() const@plt>
    */
    throw "TODO: reconstruct 0x2c94690";
}
// XP2 pending 0x2c946a0
bool GameCore::Exports::WorldBuilder::IsUnserializing() const {
    /* XP2 assembly
    0x2c946a0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c946a4: jmp    1e29e70 <GameCore::WorldBuilder::Manager::IsUnserializing() const@plt>
    */
    throw "TODO: reconstruct 0x2c946a0";
}
// XP2 pending 0x2c946b0
bool GameCore::Exports::WorldBuilder::IsGenerating() const {
    /* XP2 assembly
    0x2c946b0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c946b4: jmp    1ea25e0 <GameCore::WorldBuilder::Manager::IsGenerating() const@plt>
    */
    throw "TODO: reconstruct 0x2c946b0";
}
// XP2 pending 0x2c946c0
Database::IDatabaseConnection1 * GameCore::Exports::WorldBuilder::CreateSerializationDatabase(const Types::IOPath * pszPath) {
    /* XP2 assembly
    0x2c946c0: push   rax
    0x2c946c1: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c946c5: lea    rdx,[rsp+0x4]
    0x2c946ca: call   1f6be60 <GameCore::WorldBuilder::Manager::CreateSerializationDatabase(wchar_t const*, GameCore::WorldBuilder::SerializationDatabase::ErrorCode*)@plt>
    0x2c946cf: pop    rcx
    0x2c946d0: ret
    */
    throw "TODO: reconstruct 0x2c946c0";
}
// XP2 pending 0x2c946e0
Database::IDatabaseConnection1 * GameCore::Exports::WorldBuilder::OpenSerializationDatabase(const Types::IOPath * pszPath) {
    /* XP2 assembly
    0x2c946e0: push   rax
    0x2c946e1: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c946e5: lea    rdx,[rsp+0x4]
    0x2c946ea: call   1f94c80 <GameCore::WorldBuilder::Manager::OpenSerializationDatabase(wchar_t const*, GameCore::WorldBuilder::SerializationDatabase::ErrorCode*)@plt>
    0x2c946ef: pop    rcx
    0x2c946f0: ret
    */
    throw "TODO: reconstruct 0x2c946e0";
}
// XP2 pending 0x2c94700
bool GameCore::Exports::WorldBuilder::ReadFromSerializationDatabase() {
    /* XP2 assembly
    0x2c94700: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c94704: jmp    1f043b0 <GameCore::WorldBuilder::Manager::ReadFromSerializationDatabase()@plt>
    */
    throw "TODO: reconstruct 0x2c94700";
}
// XP2 pending 0x2c94710
bool GameCore::Exports::WorldBuilder::WriteToSerializationDatabase() {
    /* XP2 assembly
    0x2c94710: push   rbx
    0x2c94711: mov    rbx,rdi
    0x2c94714: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c94718: call   1ee2880 <GameCore::WorldBuilder::Manager::PreSave()@plt>
    0x2c9471d: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c94721: pop    rbx
    0x2c94722: jmp    1f894d0 <GameCore::WorldBuilder::Manager::WriteToSerializationDatabase()@plt>
    */
    throw "TODO: reconstruct 0x2c94710";
}
// XP2 pending 0x2c94730
void GameCore::Exports::WorldBuilder::CloseSerializationDatabase() {
    /* XP2 assembly
    0x2c94730: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c94734: jmp    1f9b410 <GameCore::WorldBuilder::Manager::CloseSerializationDatabase()@plt>
    */
    throw "TODO: reconstruct 0x2c94730";
}
// XP2 pending 0x2c94680
void GameCore::Exports::WorldBuilder::Destroy() {
    /* XP2 assembly
    0x2c94680: jmp    1f19c70 <GameCore::Exports::WorldBuilder::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c94680";
}
// XP2 pending 0x2c94780
unsigned int GameCore::Exports::WorldBuilder::IncrementReference() {
    /* XP2 assembly
    0x2c94780: mov    eax,DWORD PTR [rdi+0x10]
    0x2c94783: add    eax,0x1
    0x2c94786: mov    DWORD PTR [rdi+0x10],eax
    0x2c94789: ret
    */
    throw "TODO: reconstruct 0x2c94780";
}
// XP2 pending 0x2c94790
unsigned int GameCore::Exports::WorldBuilder::DecrementReference() {
    /* XP2 assembly
    0x2c94790: push   rbx
    0x2c94791: mov    rbx,rdi
    0x2c94794: mov    eax,DWORD PTR [rbx+0x10]
    0x2c94797: cmp    eax,0x1
    0x2c9479a: jne    2c947b0
    0x2c9479c: mov    rdi,rbx
    0x2c9479f: call   1e14af0 <GameCore::Exports::WorldBuilder::~WorldBuilder()@plt>
    0x2c947a4: mov    rdi,rbx
    0x2c947a7: call   1e2c1f0 <GameCore::Exports::WorldBuilder::operator delete(void*)@plt>
    0x2c947ac: xor    eax,eax
    0x2c947ae: pop    rbx
    0x2c947af: ret
    0x2c947b0: add    eax,0xffffffff
    0x2c947b3: mov    DWORD PTR [rbx+0x10],eax
    0x2c947b6: pop    rbx
    0x2c947b7: ret
    */
    throw "TODO: reconstruct 0x2c94790";
}
// XP2 pending 0x2c94560
void GameCore::Exports::WorldBuilder::operator delete(void * p) {
    /* XP2 assembly
    0x2c94560: push   rax
    0x2c94561: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c94566: pop    rax
    0x2c94567: ret
    0x2c94568: mov    rdi,rax
    0x2c9456b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c94560";
}
// XP2 pending 0x2c94570
void * GameCore::Exports::WorldBuilder::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c94570: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c94570";
}
#endif // XP2 scaffold
