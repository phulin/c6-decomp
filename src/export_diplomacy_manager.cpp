
#if 0 // XP2 scaffold
// GameCore::Exports::DiplomacyManager
// XP2 pending 0x2c85560
GameCore::Exports::DiplomacyManager::DiplomacyManager() {
    /* XP2 assembly
    0x2c85560: push   rbx
    0x2c85561: mov    rbx,rdi
    0x2c85564: call   1e78440 <GameCore::Interfaces::IDiplomacyManager1::IDiplomacyManager1()@plt>
    0x2c85569: mov    rax,QWORD PTR [rip+0xe843b0]        # 3b09920 <vtable for GameCore::Exports::DiplomacyManager+0x1cd30>
    0x2c85570: add    rax,0x10
    0x2c85574: mov    QWORD PTR [rbx],rax
    0x2c85577: mov    DWORD PTR [rbx+0x8],0x1
    0x2c8557e: pop    rbx
    0x2c8557f: ret
    */
    throw "TODO: reconstruct 0x2c85560";
}
// XP2 pending 0x2c85580
GameCore::Exports::DiplomacyManager::~DiplomacyManager() {
    /* XP2 assembly
    0x2c85580: ret
    */
    throw "TODO: reconstruct 0x2c85580";
}
// XP2 pending 0x2c85590
void * GameCore::Exports::DiplomacyManager::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c85590: push   r15
    0x2c85592: push   r14
    0x2c85594: push   rbx
    0x2c85595: mov    r15,rdx
    0x2c85598: mov    rbx,rsi
    0x2c8559b: mov    r14,rdi
    0x2c8559e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c855a3: mov    rcx,rdx
    0x2c855a6: mov    rdi,rbx
    0x2c855a9: mov    rsi,r15
    0x2c855ac: mov    rdx,rax
    0x2c855af: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c855b4: test   al,al
    0x2c855b6: jne    2c855d2
    0x2c855b8: call   1f13640 <GameCore::Interfaces::IDiplomacyManager1::GetInterfaceId()@plt>
    0x2c855bd: mov    rcx,rdx
    0x2c855c0: mov    rdi,rbx
    0x2c855c3: mov    rsi,r15
    0x2c855c6: mov    rdx,rax
    0x2c855c9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c855ce: test   al,al
    0x2c855d0: je     2c855dc
    0x2c855d2: mov    rdi,r14
    0x2c855d5: call   1ed23d0 <GameCore::Exports::DiplomacyManager::IncrementReference()@plt>
    0x2c855da: jmp    2c855df
    0x2c855dc: xor    r14d,r14d
    0x2c855df: mov    rax,r14
    0x2c855e2: pop    rbx
    0x2c855e3: pop    r14
    0x2c855e5: pop    r15
    0x2c855e7: ret
    */
    throw "TODO: reconstruct 0x2c85590";
}
// XP2 pending 0x2c85600
const char * GameCore::Exports::DiplomacyManager::GetKeyName(uint uiKey) {
    /* XP2 assembly
    0x2c85600: mov    edi,esi
    0x2c85602: jmp    1f0d8a0 <GameCore::Diplomacy::Manager::GetKeyName(unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x2c85600";
}
// XP2 pending 0x2c85610
bool GameCore::Exports::DiplomacyManager::FindTextKey(char * pszOutputBuffer, uint uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::MoodTypes::Type eMood, GameCore::PlayerTypes toPlayer) {
    /* XP2 assembly
    0x2c85610: mov    eax,DWORD PTR [rsp+0x8]
    0x2c85614: mov    rdi,rsi
    0x2c85617: mov    esi,edx
    0x2c85619: mov    rdx,rcx
    0x2c8561c: mov    ecx,r8d
    0x2c8561f: mov    r8d,r9d
    0x2c85622: mov    r9d,eax
    0x2c85625: jmp    1ee8e60 <GameCore::Diplomacy::Manager::FindTextKey(char*, unsigned int, char const*, GameCore::PlayerTypes, GameCore::Diplomacy::MoodTypes::Type, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x2c85610";
}
// XP2 pending 0x2c85630
bool GameCore::Exports::DiplomacyManager::FindReasonTextKey(char * pszOutputBuffer, uint uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason) {
    /* XP2 assembly
    0x2c85630: mov    eax,DWORD PTR [rsp+0x8]
    0x2c85634: mov    rdi,rsi
    0x2c85637: mov    esi,edx
    0x2c85639: mov    rdx,rcx
    0x2c8563c: mov    ecx,r8d
    0x2c8563f: mov    r8d,r9d
    0x2c85642: mov    r9d,eax
    0x2c85645: jmp    1f06970 <GameCore::Diplomacy::Manager::FindReasonTextKey(char*, unsigned int, char const*, GameCore::PlayerTypes, GameCore::Diplomacy::AI::AiReasonTypes::Type, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x2c85630";
}
// XP2 pending 0x2c856a0
bool GameCore::Exports::DiplomacyManager::HasPendingSessionStatements(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection) {
    /* XP2 assembly
    0x2c856a0: mov    edi,esi
    0x2c856a2: mov    esi,edx
    0x2c856a4: jmp    1fb2630 <GameCore::Diplomacy::Manager::HasPendingSessionStatements(GameCore::PlayerTypes, GameCore::Diplomacy::DiplomacyDirection)@plt>
    */
    throw "TODO: reconstruct 0x2c856a0";
}
// XP2 pending 0x2c856b0
bool GameCore::Exports::DiplomacyManager::HasOpenSession(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOtherPlayer) {
    /* XP2 assembly
    0x2c856b0: mov    edi,esi
    0x2c856b2: mov    esi,edx
    0x2c856b4: jmp    1eb2920 <GameCore::Diplomacy::Manager::HasOpenSession(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x2c856b0";
}
// XP2 pending 0x2c856c0
bool GameCore::Exports::DiplomacyManager::HasPendingAction(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection) {
    /* XP2 assembly
    0x2c856c0: mov    edi,esi
    0x2c856c2: mov    esi,edx
    0x2c856c4: jmp    1f1dea0 <GameCore::Diplomacy::Manager::HasPendingAction(GameCore::PlayerTypes, GameCore::Diplomacy::DiplomacyDirection)@plt>
    */
    throw "TODO: reconstruct 0x2c856c0";
}
// XP2 pending 0x2c856d0
bool GameCore::Exports::DiplomacyManager::HasPendingDeal(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection) {
    /* XP2 assembly
    0x2c856d0: mov    edi,esi
    0x2c856d2: mov    esi,edx
    0x2c856d4: jmp    1f64230 <GameCore::Diplomacy::Manager::HasPendingDeal(GameCore::PlayerTypes, GameCore::Diplomacy::DiplomacyDirection)@plt>
    */
    throw "TODO: reconstruct 0x2c856d0";
}
// XP2 pending 0x2c85650
bool GameCore::Exports::DiplomacyManager::AddStatement(GameCore::Diplomacy::SessionID sessionID, GameCore::PlayerTypes eFromPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const Data::TypedVariantVectorMap * pkValues) {
    /* XP2 assembly
    0x2c85650: mov    edi,esi
    0x2c85652: mov    esi,edx
    0x2c85654: mov    edx,ecx
    0x2c85656: mov    rcx,r8
    0x2c85659: jmp    1f8a070 <GameCore::Diplomacy::Manager::AddStatement(unsigned int, GameCore::PlayerTypes, GameCore::Diplomacy::Statement::Types::Type, Data::TypedVariantVectorMap const*)@plt>
    */
    throw "TODO: reconstruct 0x2c85650";
}
// XP2 pending 0x2c85660
bool GameCore::Exports::DiplomacyManager::AddResponse(GameCore::Diplomacy::SessionID sessionID, GameCore::PlayerTypes eFromPlayer, uint uiResponseKey, const Data::TypedVariantVectorMap * pkValues) {
    /* XP2 assembly
    0x2c85660: mov    edi,esi
    0x2c85662: mov    esi,edx
    0x2c85664: mov    edx,ecx
    0x2c85666: mov    rcx,r8
    0x2c85669: jmp    1e1d310 <GameCore::Diplomacy::Manager::AddResponse(unsigned int, GameCore::PlayerTypes, unsigned int, Data::TypedVariantVectorMap const*)@plt>
    */
    throw "TODO: reconstruct 0x2c85660";
}
// XP2 pending 0x2c85670
bool GameCore::Exports::DiplomacyManager::AddCommand(GameCore::Diplomacy::SessionID sessionID, GameCore::Diplomacy::Session::CommandTypes::Type eCommand, GameCore::PlayerTypes eFromPlayer, const Data::TypedVariantVectorMap * pkValues) {
    /* XP2 assembly
    0x2c85670: mov    edi,esi
    0x2c85672: mov    esi,edx
    0x2c85674: mov    edx,ecx
    0x2c85676: mov    rcx,r8
    0x2c85679: jmp    1ef0d00 <GameCore::Diplomacy::Manager::AddCommand(unsigned int, GameCore::Diplomacy::Session::CommandTypes::Type, GameCore::PlayerTypes, Data::TypedVariantVectorMap const*)@plt>
    */
    throw "TODO: reconstruct 0x2c85670";
}
// XP2 pending 0x2c85680
bool GameCore::Exports::DiplomacyManager::RequestSession(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const Data::TypedVariantVectorMap * pkValues) {
    /* XP2 assembly
    0x2c85680: mov    edi,esi
    0x2c85682: mov    esi,edx
    0x2c85684: mov    edx,ecx
    0x2c85686: mov    rcx,r8
    0x2c85689: jmp    1f5d780 <GameCore::Diplomacy::Manager::RequestSession(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Statement::Types::Type, Data::TypedVariantVectorMap const*)@plt>
    */
    throw "TODO: reconstruct 0x2c85680";
}
// XP2 pending 0x2c85690
bool GameCore::Exports::DiplomacyManager::SendAction(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Action::Types::Type eType, const Data::TypedVariantMap * pkValues) {
    /* XP2 assembly
    0x2c85690: mov    edi,esi
    0x2c85692: mov    esi,edx
    0x2c85694: mov    edx,ecx
    0x2c85696: mov    rcx,r8
    0x2c85699: jmp    1e05f10 <GameCore::Diplomacy::Manager::SendAction(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Action::Types::Type, Data::TypedVariantMap const*)@plt>
    */
    throw "TODO: reconstruct 0x2c85690";
}
// XP2 pending 0x2c855f0
void GameCore::Exports::DiplomacyManager::Destroy() {
    /* XP2 assembly
    0x2c855f0: jmp    1fa1e30 <GameCore::Exports::DiplomacyManager::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c855f0";
}
// XP2 pending 0x2c85720
unsigned int GameCore::Exports::DiplomacyManager::IncrementReference() {
    /* XP2 assembly
    0x2c85720: mov    eax,DWORD PTR [rdi+0x8]
    0x2c85723: add    eax,0x1
    0x2c85726: mov    DWORD PTR [rdi+0x8],eax
    0x2c85729: ret
    */
    throw "TODO: reconstruct 0x2c85720";
}
// XP2 pending 0x2c85730
unsigned int GameCore::Exports::DiplomacyManager::DecrementReference() {
    /* XP2 assembly
    0x2c85730: mov    eax,DWORD PTR [rdi+0x8]
    0x2c85733: cmp    eax,0x1
    0x2c85736: jne    2c85745
    0x2c85738: push   rax
    0x2c85739: call   1f1f5c0 <GameCore::Exports::DiplomacyManager::operator delete(void*)@plt>
    0x2c8573e: xor    eax,eax
    0x2c85740: add    rsp,0x8
    0x2c85744: ret
    0x2c85745: add    eax,0xffffffff
    0x2c85748: mov    DWORD PTR [rdi+0x8],eax
    0x2c8574b: ret
    */
    throw "TODO: reconstruct 0x2c85730";
}
// XP2 pending 0x2c85540
void GameCore::Exports::DiplomacyManager::operator delete(void * p) {
    /* XP2 assembly
    0x2c85540: push   rax
    0x2c85541: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c85546: pop    rax
    0x2c85547: ret
    0x2c85548: mov    rdi,rax
    0x2c8554b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c85540";
}
// XP2 pending 0x2c85550
void * GameCore::Exports::DiplomacyManager::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c85550: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c85550";
}
#endif // XP2 scaffold
