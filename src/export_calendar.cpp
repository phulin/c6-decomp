
#if 0 // XP2 scaffold
// GameCore::Exports::Calendar
// XP2 pending 0x2c78780
GameCore::Exports::Calendar::Calendar() {
    /* XP2 assembly
    0x2c78780: push   rbx
    0x2c78781: mov    rbx,rdi
    0x2c78784: call   1eb0860 <GameCore::Interfaces::ICalendar1::ICalendar1()@plt>
    0x2c78789: mov    rax,QWORD PTR [rip+0xe92428]        # 3b0abb8 <vtable for GameCore::Exports::Calendar+0x20038>
    0x2c78790: add    rax,0x10
    0x2c78794: mov    QWORD PTR [rbx],rax
    0x2c78797: mov    DWORD PTR [rbx+0x8],0x1
    0x2c7879e: pop    rbx
    0x2c7879f: ret
    */
    throw "TODO: reconstruct 0x2c78780";
}
// XP2 pending 0x2c787a0
GameCore::Exports::Calendar::~Calendar() {
    /* XP2 assembly
    0x2c787a0: ret
    */
    throw "TODO: reconstruct 0x2c787a0";
}
// XP2 pending 0x2c787b0
void * GameCore::Exports::Calendar::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c787b0: push   r15
    0x2c787b2: push   r14
    0x2c787b4: push   rbx
    0x2c787b5: mov    r15,rdx
    0x2c787b8: mov    rbx,rsi
    0x2c787bb: mov    r14,rdi
    0x2c787be: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c787c3: mov    rcx,rdx
    0x2c787c6: mov    rdi,rbx
    0x2c787c9: mov    rsi,r15
    0x2c787cc: mov    rdx,rax
    0x2c787cf: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c787d4: test   al,al
    0x2c787d6: jne    2c787f2
    0x2c787d8: call   1e21530 <GameCore::Interfaces::ICalendar1::GetInterfaceId()@plt>
    0x2c787dd: mov    rcx,rdx
    0x2c787e0: mov    rdi,rbx
    0x2c787e3: mov    rsi,r15
    0x2c787e6: mov    rdx,rax
    0x2c787e9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c787ee: test   al,al
    0x2c787f0: je     2c787fc
    0x2c787f2: mov    rdi,r14
    0x2c787f5: call   1ea4400 <GameCore::Exports::Calendar::IncrementReference()@plt>
    0x2c787fa: jmp    2c787ff
    0x2c787fc: xor    r14d,r14d
    0x2c787ff: mov    rax,r14
    0x2c78802: pop    rbx
    0x2c78803: pop    r14
    0x2c78805: pop    r15
    0x2c78807: ret
    */
    throw "TODO: reconstruct 0x2c787b0";
}
// XP2 pending 0x2c78820
void GameCore::Exports::Calendar::MakeYearStr(Localization::String & szString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave) {
    /* XP2 assembly
    0x2c78820: movzx  eax,BYTE PTR [rsp+0x8]
    0x2c78825: mov    rdi,rsi
    0x2c78828: mov    esi,edx
    0x2c7882a: mov    edx,ecx
    0x2c7882c: mov    ecx,r8d
    0x2c7882f: mov    r8d,r9d
    0x2c78832: mov    r9d,eax
    0x2c78835: jmp    1e705b0 <GameCore::Game::Calendar::MakeYearStr(Localization::String&, int, GameCore::CalendarTypes, GameCore::GameSpeedTypes, GameCore::EraTypes, bool)@plt>
    */
    throw "TODO: reconstruct 0x2c78820";
}
// XP2 pending 0x2c78840
void GameCore::Exports::Calendar::MakeDateStr(Localization::String & szString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave) {
    /* XP2 assembly
    0x2c78840: movzx  eax,BYTE PTR [rsp+0x8]
    0x2c78845: mov    rdi,rsi
    0x2c78848: mov    esi,edx
    0x2c7884a: mov    edx,ecx
    0x2c7884c: mov    ecx,r8d
    0x2c7884f: mov    r8d,r9d
    0x2c78852: mov    r9d,eax
    0x2c78855: jmp    1f53fa0 <GameCore::Game::Calendar::MakeDateStr(Localization::String&, int, GameCore::CalendarTypes, GameCore::GameSpeedTypes, GameCore::EraTypes, bool)@plt>
    */
    throw "TODO: reconstruct 0x2c78840";
}
// XP2 pending 0x2c78860
int GameCore::Exports::Calendar::GetTurnYearForGame(int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra) {
    /* XP2 assembly
    0x2c78860: mov    edi,esi
    0x2c78862: mov    esi,edx
    0x2c78864: mov    edx,ecx
    0x2c78866: mov    ecx,r8d
    0x2c78869: jmp    1efeda0 <GameCore::Game::Calendar::GetTurnYearForGame(int, GameCore::CalendarTypes, GameCore::GameSpeedTypes, GameCore::EraTypes)@plt>
    */
    throw "TODO: reconstruct 0x2c78860";
}
// XP2 pending 0x2c78870
int GameCore::Exports::Calendar::GetTurnMonthForGame(int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra) {
    /* XP2 assembly
    0x2c78870: mov    edi,esi
    0x2c78872: mov    esi,edx
    0x2c78874: mov    edx,ecx
    0x2c78876: mov    ecx,r8d
    0x2c78879: jmp    1f66850 <GameCore::Game::Calendar::GetTurnMonthForGame(int, GameCore::CalendarTypes, GameCore::GameSpeedTypes, GameCore::EraTypes)@plt>
    */
    throw "TODO: reconstruct 0x2c78870";
}
// XP2 pending 0x2c78880
uint GameCore::Exports::Calendar::GetEraOrder(uint * pkDest, uint uiDestSize) const {
    /* XP2 assembly
    0x2c78880: push   rbp
    0x2c78881: push   r15
    0x2c78883: push   r14
    0x2c78885: push   r13
    0x2c78887: push   r12
    0x2c78889: push   rbx
    0x2c7888a: sub    rsp,0x28
    0x2c7888e: mov    r15d,edx
    0x2c78891: mov    r14,rsi
    0x2c78894: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x2c78899: mov    rbx,rax
    0x2c7889c: mov    rdi,rbx
    0x2c7889f: call   1eeab40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::size() const@plt>
    0x2c788a4: test   eax,eax
    0x2c788a6: je     2c78922
    0x2c788a8: lea    rbp,[rsp+0x8]
    0x2c788ad: mov    rdi,rbp
    0x2c788b0: call   1e95f30 <eastl::vector<GameCore::Definition::Era const*, eastl::allocator>::vector()@plt>
    0x2c788b5: mov    rdi,rbx
    0x2c788b8: call   1eeab40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::size() const@plt>
    0x2c788bd: mov    rdi,rbp
    0x2c788c0: mov    esi,eax
    0x2c788c2: call   1eef4f0 <eastl::vector<GameCore::Definition::Era const*, eastl::allocator>::resize(unsigned int)@plt>
    0x2c788c7: mov    rdi,rbx
    0x2c788ca: call   1eb91c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::begin() const@plt>
    0x2c788cf: mov    r12,rax
    0x2c788d2: mov    rdi,rbx
    0x2c788d5: call   1e848a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::end() const@plt>
    0x2c788da: mov    rbp,rax
    0x2c788dd: cmp    r12,rbp
    0x2c788e0: je     2c78926
    0x2c788e2: mov    DWORD PTR [rsp+0x4],r15d
    0x2c788e7: sub    rbp,r12
    0x2c788ea: xor    ebx,ebx
    0x2c788ec: lea    r13,[rsp+0x8]
    0x2c788f1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2c78900: mov    r15,QWORD PTR [r12+rbx*8]
    0x2c78904: mov    rdi,r13
    0x2c78907: mov    esi,ebx
    0x2c78909: call   1f68180 <eastl::vector<GameCore::Definition::Era const*, eastl::allocator>::operator[](unsigned int)@plt>
    0x2c7890e: mov    QWORD PTR [rax],r15
    0x2c78911: add    rbx,0x1
    0x2c78915: add    rbp,0xfffffffffffffff8
    0x2c78919: jne    2c78900
    0x2c7891b: mov    r15d,DWORD PTR [rsp+0x4]
    0x2c78920: jmp    2c78928
    0x2c78922: xor    ebx,ebx
    0x2c78924: jmp    2c78998
    0x2c78926: xor    ebx,ebx
    0x2c78928: lea    r12,[rsp+0x8]
    0x2c7892d: mov    rdi,r12
    0x2c78930: call   1e5f1b0 <eastl::vector<GameCore::Definition::Era const*, eastl::allocator>::begin()@plt>
    0x2c78935: mov    rbp,rax
    0x2c78938: mov    rdi,r12
    0x2c7893b: call   1f3b7a0 <eastl::vector<GameCore::Definition::Era const*, eastl::allocator>::end()@plt>
    0x2c78940: mov    rdi,rbp
    0x2c78943: mov    rsi,rax
    0x2c78946: call   2c789c0 <void ASL::StdLib::Sort::sort<GameCore::Definition::Era const**, GameCore::Exports::Calendar::GetEraOrder(unsigned int*, unsigned int) const::$_0>(GameCore::Definition::Era const**, GameCore::Definition::Era const**, GameCore::Exports::Calendar::GetEraOrder(unsigned int*, unsigned int) const::$_0)>
    0x2c7894b: test   r15d,r15d
    0x2c7894e: je     2c7898e
    0x2c78950: mov    r12d,r15d
    0x2c78953: xor    ebp,ebp
    0x2c78955: lea    r15,[rsp+0x8]
    0x2c7895a: nop    WORD PTR [rax+rax*1+0x0]
    0x2c78960: mov    rdi,r15
    0x2c78963: call   1e8b5f0 <eastl::vector<GameCore::Definition::Era const*, eastl::allocator>::size() const@plt>
    0x2c78968: mov    eax,eax
    0x2c7896a: cmp    rbp,rax
    0x2c7896d: jae    2c7898e
    0x2c7896f: mov    rdi,r15
    0x2c78972: mov    esi,ebp
    0x2c78974: call   1f68180 <eastl::vector<GameCore::Definition::Era const*, eastl::allocator>::operator[](unsigned int)@plt>
    0x2c78979: mov    rdi,QWORD PTR [rax]
    0x2c7897c: call   1f4a180 <GameCore::Definition::Era::GetEraTypeHash() const@plt>
    0x2c78981: mov    DWORD PTR [r14+rbp*4],eax
    0x2c78985: add    rbp,0x1
    0x2c78989: cmp    rbp,r12
    0x2c7898c: jb     2c78960
    0x2c7898e: lea    rdi,[rsp+0x8]
    0x2c78993: call   1f812f0 <eastl::vector<GameCore::Definition::Era const*, eastl::allocator>::~vector()@plt>
    0x2c78998: mov    eax,ebx
    0x2c7899a: add    rsp,0x28
    0x2c7899e: pop    rbx
    0x2c7899f: pop    r12
    0x2c789a1: pop    r13
    0x2c789a3: pop    r14
    0x2c789a5: pop    r15
    0x2c789a7: pop    rbp
    0x2c789a8: ret
    0x2c789a9: mov    rbx,rax
    0x2c789ac: lea    rdi,[rsp+0x8]
    0x2c789b1: call   1f812f0 <eastl::vector<GameCore::Definition::Era const*, eastl::allocator>::~vector()@plt>
    0x2c789b6: mov    rdi,rbx
    0x2c789b9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c78880";
}
// XP2 pending 0x2c78810
void GameCore::Exports::Calendar::Destroy() {
    /* XP2 assembly
    0x2c78810: jmp    1f8f180 <GameCore::Exports::Calendar::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c78810";
}
// XP2 pending 0x2c79260
unsigned int GameCore::Exports::Calendar::IncrementReference() {
    /* XP2 assembly
    0x2c79260: mov    eax,DWORD PTR [rdi+0x8]
    0x2c79263: add    eax,0x1
    0x2c79266: mov    DWORD PTR [rdi+0x8],eax
    0x2c79269: ret
    */
    throw "TODO: reconstruct 0x2c79260";
}
// XP2 pending 0x2c79270
unsigned int GameCore::Exports::Calendar::DecrementReference() {
    /* XP2 assembly
    0x2c79270: mov    eax,DWORD PTR [rdi+0x8]
    0x2c79273: cmp    eax,0x1
    0x2c79276: jne    2c79285
    0x2c79278: push   rax
    0x2c79279: call   1e20bb0 <GameCore::Exports::Calendar::operator delete(void*)@plt>
    0x2c7927e: xor    eax,eax
    0x2c79280: add    rsp,0x8
    0x2c79284: ret
    0x2c79285: add    eax,0xffffffff
    0x2c79288: mov    DWORD PTR [rdi+0x8],eax
    0x2c7928b: ret
    */
    throw "TODO: reconstruct 0x2c79270";
}
// XP2 pending 0x2c78760
void GameCore::Exports::Calendar::operator delete(void * p) {
    /* XP2 assembly
    0x2c78760: push   rax
    0x2c78761: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c78766: pop    rax
    0x2c78767: ret
    0x2c78768: mov    rdi,rax
    0x2c7876b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c78760";
}
// XP2 pending 0x2c78770
void * GameCore::Exports::Calendar::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c78770: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c78770";
}
#endif // XP2 scaffold
