
#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationLevel
// XP2 pending 0x222a540
GameCore::Definition::CivilizationLevel::CivilizationLevel() {
    /* XP2 assembly
    0x222a540: push   r14
    0x222a542: push   rbx
    0x222a543: push   rax
    0x222a544: mov    rbx,rdi
    0x222a547: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222a54c: mov    rax,QWORD PTR [rip+0x18e548d]        # 3b0f9e0 <vtable for GameCore::Definition::CivilizationLevel+0xeb878>
    0x222a553: add    rax,0x10
    0x222a557: mov    QWORD PTR [rbx],rax
    0x222a55a: lea    rdi,[rbx+0x20]
    0x222a55e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222a563: add    rbx,0x30
    0x222a567: mov    rdi,rbx
    0x222a56a: add    rsp,0x8
    0x222a56e: pop    rbx
    0x222a56f: pop    r14
    0x222a571: jmp    1ee6ae0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStartState>::DefinitionReferenceCollection()@plt>
    0x222a576: mov    r14,rax
    0x222a579: mov    rdi,rbx
    0x222a57c: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222a581: mov    rdi,r14
    0x222a584: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222a540";
}
// XP2 pending 0x227a070
GameCore::Definition::CivilizationLevel::~CivilizationLevel() {
    /* XP2 assembly
    0x227a070: push   rbx
    0x227a071: mov    rbx,rdi
    0x227a074: mov    rax,QWORD PTR [rip+0x1895965]        # 3b0f9e0 <vtable for GameCore::Definition::CivilizationLevel+0xeb878>
    0x227a07b: add    rax,0x10
    0x227a07f: mov    QWORD PTR [rbx],rax
    0x227a082: lea    rdi,[rbx+0x30]
    0x227a086: call   1e2b8b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStartState>::~DefinitionReferenceCollection()@plt>
    0x227a08b: lea    rdi,[rbx+0x20]
    0x227a08f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a094: mov    rdi,rbx
    0x227a097: pop    rbx
    0x227a098: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227a070";
}
// XP2 pending 0x227a0a0
GameCore::Definition::CivilizationLevel::~CivilizationLevel() {
    /* XP2 assembly
    0x227a0a0: push   rbx
    0x227a0a1: mov    rbx,rdi
    0x227a0a4: call   1e9c410 <GameCore::Definition::CivilizationLevel::~CivilizationLevel()@plt>
    0x227a0a9: mov    rdi,rbx
    0x227a0ac: pop    rbx
    0x227a0ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227a0a0";
}
// XP2 pending 0x228afe0
int32 GameCore::Definition::CivilizationLevel::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228afe0: mov    eax,DWORD PTR [rdi+0x10]
    0x228afe3: ret
    */
    throw "TODO: reconstruct 0x228afe0";
}
// XP2 pending 0x222a590
void GameCore::Definition::CivilizationLevel::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x222a590: mov    DWORD PTR [rdi+0x10],esi
    0x222a593: ret
    */
    throw "TODO: reconstruct 0x222a590";
}
// XP2 pending 0x295ba50
uint32 GameCore::Definition::CivilizationLevel::GetCollectionIndex() const {
    /* XP2 assembly
    0x295ba50: mov    eax,DWORD PTR [rdi+0x14]
    0x295ba53: ret
    */
    throw "TODO: reconstruct 0x295ba50";
}
// XP2 pending 0x22b8320
void GameCore::Definition::CivilizationLevel::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22b8320: mov    DWORD PTR [rdi+0x14],esi
    0x22b8323: ret
    */
    throw "TODO: reconstruct 0x22b8320";
}
// XP2 pending 0x231b400
const char * GameCore::Definition::CivilizationLevel::GetTypeName() const {
    /* XP2 assembly
    0x231b400: add    rdi,0x20
    0x231b404: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231b400";
}
// XP2 pending 0x222a5a0
void GameCore::Definition::CivilizationLevel::SetIsCanAnnexTilesWithCulture(bool canAnnexTilesWithCulture) {
    /* XP2 assembly
    0x222a5a0: movzx  eax,WORD PTR [rdi+0x28]
    0x222a5a4: and    eax,0xfffe
    0x222a5a9: or     eax,esi
    0x222a5ab: mov    WORD PTR [rdi+0x28],ax
    0x222a5af: ret
    */
    throw "TODO: reconstruct 0x222a5a0";
}
// XP2 pending 0x222a5b0
void GameCore::Definition::CivilizationLevel::SetIsCanAnnexTilesWithGold(bool canAnnexTilesWithGold) {
    /* XP2 assembly
    0x222a5b0: movzx  eax,WORD PTR [rdi+0x28]
    0x222a5b4: and    eax,0xfffd
    0x222a5b9: lea    eax,[rax+rsi*2]
    0x222a5bc: mov    WORD PTR [rdi+0x28],ax
    0x222a5c0: ret
    */
    throw "TODO: reconstruct 0x222a5b0";
}
// XP2 pending 0x222a5d0
void GameCore::Definition::CivilizationLevel::SetIsCanAnnexTilesWithReceivedInfluence(bool canAnnexTilesWithReceivedInfluence) {
    /* XP2 assembly
    0x222a5d0: movzx  eax,WORD PTR [rdi+0x28]
    0x222a5d4: and    eax,0xfffb
    0x222a5d9: lea    eax,[rax+rsi*4]
    0x222a5dc: mov    WORD PTR [rdi+0x28],ax
    0x222a5e0: ret
    */
    throw "TODO: reconstruct 0x222a5d0";
}
// XP2 pending 0x1fe2310
bool GameCore::Definition::CivilizationLevel::IsCanBuildWonders() const {
    /* XP2 assembly
    0x1fe2310: mov    al,BYTE PTR [rdi+0x28]
    0x1fe2313: and    al,0x8
    0x1fe2315: shr    al,0x3
    0x1fe2318: ret
    */
    throw "TODO: reconstruct 0x1fe2310";
}
// XP2 pending 0x222a5f0
void GameCore::Definition::CivilizationLevel::SetIsCanBuildWonders(bool canBuildWonders) {
    /* XP2 assembly
    0x222a5f0: movzx  eax,WORD PTR [rdi+0x28]
    0x222a5f4: and    eax,0xfff7
    0x222a5f9: lea    eax,[rax+rsi*8]
    0x222a5fc: mov    WORD PTR [rdi+0x28],ax
    0x222a600: ret
    */
    throw "TODO: reconstruct 0x222a5f0";
}
// XP2 pending 0x222a610
void GameCore::Definition::CivilizationLevel::SetIsCanEarnGreatPeople(bool canEarnGreatPeople) {
    /* XP2 assembly
    0x222a610: movzx  eax,WORD PTR [rdi+0x28]
    0x222a614: shl    esi,0x4
    0x222a617: and    eax,0xffef
    0x222a61c: or     eax,esi
    0x222a61e: mov    WORD PTR [rdi+0x28],ax
    0x222a622: ret
    */
    throw "TODO: reconstruct 0x222a610";
}
// XP2 pending 0x222a630
void GameCore::Definition::CivilizationLevel::SetIsCanFoundCities(bool canFoundCities) {
    /* XP2 assembly
    0x222a630: movzx  eax,WORD PTR [rdi+0x28]
    0x222a634: shl    esi,0x5
    0x222a637: and    eax,0xffdf
    0x222a63c: or     eax,esi
    0x222a63e: mov    WORD PTR [rdi+0x28],ax
    0x222a642: ret
    */
    throw "TODO: reconstruct 0x222a630";
}
// XP2 pending 0x222a650
void GameCore::Definition::CivilizationLevel::SetIsCanGiveInfluence(bool canGiveInfluence) {
    /* XP2 assembly
    0x222a650: movzx  eax,WORD PTR [rdi+0x28]
    0x222a654: shl    esi,0x6
    0x222a657: and    eax,0xffbf
    0x222a65c: or     eax,esi
    0x222a65e: mov    WORD PTR [rdi+0x28],ax
    0x222a662: ret
    */
    throw "TODO: reconstruct 0x222a650";
}
// XP2 pending 0x222a670
void GameCore::Definition::CivilizationLevel::SetIsCanReceiveInfluence(bool canReceiveInfluence) {
    /* XP2 assembly
    0x222a670: movzx  eax,WORD PTR [rdi+0x28]
    0x222a674: shl    esi,0x7
    0x222a677: and    eax,0xff7f
    0x222a67c: or     eax,esi
    0x222a67e: mov    WORD PTR [rdi+0x28],ax
    0x222a682: ret
    */
    throw "TODO: reconstruct 0x222a670";
}
// XP2 pending 0x2097220
uint32 GameCore::Definition::CivilizationLevel::GetCivilizationLevelTypeHash() const {
    /* XP2 assembly
    0x2097220: mov    eax,DWORD PTR [rdi+0x18]
    0x2097223: ret
    */
    throw "TODO: reconstruct 0x2097220";
}
// XP2 pending 0x21eff10
void GameCore::Definition::CivilizationLevel::SetCivilizationLevelType(const char * civilizationLevelType) {
    /* XP2 assembly
    0x21eff10: push   r14
    0x21eff12: push   rbx
    0x21eff13: push   rax
    0x21eff14: mov    rbx,rsi
    0x21eff17: mov    r14,rdi
    0x21eff1a: lea    rdi,[r14+0x20]
    0x21eff1e: test   rbx,rbx
    0x21eff21: je     21eff35
    0x21eff23: mov    rsi,rbx
    0x21eff26: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eff2b: mov    rdi,rbx
    0x21eff2e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21eff33: jmp    21eff3c
    0x21eff35: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21eff3a: xor    eax,eax
    0x21eff3c: mov    DWORD PTR [r14+0x18],eax
    0x21eff40: add    rsp,0x8
    0x21eff44: pop    rbx
    0x21eff45: pop    r14
    0x21eff47: ret
    */
    throw "TODO: reconstruct 0x21eff10";
}
// XP2 pending 0x222a690
void GameCore::Definition::CivilizationLevel::SetIsIgnoresUnitStrategicResourceRequirements(bool ignoresUnitStrategicResourceRequirements) {
    /* XP2 assembly
    0x222a690: movzx  eax,WORD PTR [rdi+0x28]
    0x222a694: shl    esi,0x8
    0x222a697: and    eax,0xfeff
    0x222a69c: or     eax,esi
    0x222a69e: mov    WORD PTR [rdi+0x28],ax
    0x222a6a2: ret
    */
    throw "TODO: reconstruct 0x222a690";
}
// XP2 pending 0x222a6b0
void GameCore::Definition::CivilizationLevel::SetStartingTilesForCity(int32 startingTilesForCity) {
    /* XP2 assembly
    0x222a6b0: mov    DWORD PTR [rdi+0x1c],esi
    0x222a6b3: ret
    */
    throw "TODO: reconstruct 0x222a6b0";
}
// XP2 pending 0x2096e30
const GameCore::Definition::DiplomaticStartStateReferenceCollection & GameCore::Definition::CivilizationLevel::GetDiplomaticStartCollection() const {
    /* XP2 assembly
    0x2096e30: lea    rax,[rdi+0x30]
    0x2096e34: ret
    */
    throw "TODO: reconstruct 0x2096e30";
}
// XP2 pending 0x228b2c0
void GameCore::Definition::CivilizationLevel::SetDiplomaticStartCollection(GameCore::Definition::DiplomaticStartStateReferenceCollection && diplomaticStartCollection) {
    /* XP2 assembly
    0x228b2c0: add    rdi,0x30
    0x228b2c4: jmp    1f7d190 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStartState>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStartState>&&)@plt>
    */
    throw "TODO: reconstruct 0x228b2c0";
}
// XP2 pending 0x231b3d0
void GameCore::Definition::CivilizationLevel::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b3d0: push   r14
    0x231b3d2: push   rbx
    0x231b3d3: push   rax
    0x231b3d4: mov    r14,rsi
    0x231b3d7: mov    rbx,rdi
    0x231b3da: call   1ec7b80 <GameCore::Definition::CivilizationLevel::GetTypeName() const@plt>
    0x231b3df: mov    rdi,rbx
    0x231b3e2: mov    rsi,r14
    0x231b3e5: mov    rdx,rax
    0x231b3e8: add    rsp,0x8
    0x231b3ec: pop    rbx
    0x231b3ed: pop    r14
    0x231b3ef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231b3d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationLevelCollectionBuilder
// XP2 pending 0x21eff50
GameCore::Definition::CivilizationLevel * GameCore::Definition::CivilizationLevelCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21eff50: push   r14
    0x21eff52: push   rbx
    0x21eff53: push   rax
    0x21eff54: mov    rbx,rdi
    0x21eff57: mov    edi,0x48
    0x21eff5c: call   1e72570 <operator new(unsigned long)@plt>
    0x21eff61: mov    r14,rax
    0x21eff64: xorps  xmm0,xmm0
    0x21eff67: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21eff6c: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21eff71: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21eff76: movaps XMMWORD PTR [r14],xmm0
    0x21eff7a: mov    QWORD PTR [r14+0x40],0x0
    0x21eff82: mov    rdi,r14
    0x21eff85: call   1ee5ed0 <GameCore::Definition::CivilizationLevel::CivilizationLevel()@plt>
    0x21eff8a: mov    rax,QWORD PTR [rbx]
    0x21eff8d: xor    esi,esi
    0x21eff8f: mov    rdi,rbx
    0x21eff92: call   QWORD PTR [rax+0xf8]
    0x21eff98: mov    rdi,r14
    0x21eff9b: mov    esi,eax
    0x21eff9d: call   1e39420 <GameCore::Definition::CivilizationLevel::SetDatabaseRowId(int)@plt>
    0x21effa2: mov    rax,QWORD PTR [rbx]
    0x21effa5: mov    esi,0x1
    0x21effaa: mov    rdi,rbx
    0x21effad: call   QWORD PTR [rax+0xf0]
    0x21effb3: movzx  esi,al
    0x21effb6: mov    rdi,r14
    0x21effb9: call   1f40cb0 <GameCore::Definition::CivilizationLevel::SetIsCanAnnexTilesWithCulture(bool)@plt>
    0x21effbe: mov    rax,QWORD PTR [rbx]
    0x21effc1: mov    esi,0x2
    0x21effc6: mov    rdi,rbx
    0x21effc9: call   QWORD PTR [rax+0xf0]
    0x21effcf: movzx  esi,al
    0x21effd2: mov    rdi,r14
    0x21effd5: call   1fad100 <GameCore::Definition::CivilizationLevel::SetIsCanAnnexTilesWithGold(bool)@plt>
    0x21effda: mov    rax,QWORD PTR [rbx]
    0x21effdd: mov    esi,0x3
    0x21effe2: mov    rdi,rbx
    0x21effe5: call   QWORD PTR [rax+0xf0]
    0x21effeb: movzx  esi,al
    0x21effee: mov    rdi,r14
    0x21efff1: call   1ed19e0 <GameCore::Definition::CivilizationLevel::SetIsCanAnnexTilesWithReceivedInfluence(bool)@plt>
    0x21efff6: mov    rax,QWORD PTR [rbx]
    0x21efff9: mov    esi,0x4
    0x21efffe: mov    rdi,rbx
    0x21f0001: call   QWORD PTR [rax+0xf0]
    0x21f0007: movzx  esi,al
    0x21f000a: mov    rdi,r14
    0x21f000d: call   1ee0220 <GameCore::Definition::CivilizationLevel::SetIsCanBuildWonders(bool)@plt>
    0x21f0012: mov    rax,QWORD PTR [rbx]
    0x21f0015: mov    esi,0x5
    0x21f001a: mov    rdi,rbx
    0x21f001d: call   QWORD PTR [rax+0xf0]
    0x21f0023: movzx  esi,al
    0x21f0026: mov    rdi,r14
    0x21f0029: call   1e53c50 <GameCore::Definition::CivilizationLevel::SetIsCanEarnGreatPeople(bool)@plt>
    0x21f002e: mov    rax,QWORD PTR [rbx]
    0x21f0031: mov    esi,0x6
    0x21f0036: mov    rdi,rbx
    0x21f0039: call   QWORD PTR [rax+0xf0]
    0x21f003f: movzx  esi,al
    0x21f0042: mov    rdi,r14
    0x21f0045: call   1f6b520 <GameCore::Definition::CivilizationLevel::SetIsCanFoundCities(bool)@plt>
    0x21f004a: mov    rax,QWORD PTR [rbx]
    0x21f004d: mov    esi,0x7
    0x21f0052: mov    rdi,rbx
    0x21f0055: call   QWORD PTR [rax+0xf0]
    0x21f005b: movzx  esi,al
    0x21f005e: mov    rdi,r14
    0x21f0061: call   1e48600 <GameCore::Definition::CivilizationLevel::SetIsCanGiveInfluence(bool)@plt>
    0x21f0066: mov    rax,QWORD PTR [rbx]
    0x21f0069: mov    esi,0x8
    0x21f006e: mov    rdi,rbx
    0x21f0071: call   QWORD PTR [rax+0xf0]
    0x21f0077: movzx  esi,al
    0x21f007a: mov    rdi,r14
    0x21f007d: call   1e71390 <GameCore::Definition::CivilizationLevel::SetIsCanReceiveInfluence(bool)@plt>
    0x21f0082: mov    rax,QWORD PTR [rbx]
    0x21f0085: mov    esi,0x9
    0x21f008a: mov    rdi,rbx
    0x21f008d: call   QWORD PTR [rax+0xe8]
    0x21f0093: mov    rdi,r14
    0x21f0096: mov    rsi,rax
    0x21f0099: call   1e7eb10 <GameCore::Definition::CivilizationLevel::SetCivilizationLevelType(char const*)@plt>
    0x21f009e: mov    rax,QWORD PTR [rbx]
    0x21f00a1: mov    esi,0xa
    0x21f00a6: mov    rdi,rbx
    0x21f00a9: call   QWORD PTR [rax+0xf0]
    0x21f00af: movzx  esi,al
    0x21f00b2: mov    rdi,r14
    0x21f00b5: call   1f685c0 <GameCore::Definition::CivilizationLevel::SetIsIgnoresUnitStrategicResourceRequirements(bool)@plt>
    0x21f00ba: mov    rax,QWORD PTR [rbx]
    0x21f00bd: mov    esi,0xb
    0x21f00c2: mov    rdi,rbx
    0x21f00c5: call   QWORD PTR [rax+0xf8]
    0x21f00cb: mov    rdi,r14
    0x21f00ce: mov    esi,eax
    0x21f00d0: call   1e8d0c0 <GameCore::Definition::CivilizationLevel::SetStartingTilesForCity(int)@plt>
    0x21f00d5: mov    rax,r14
    0x21f00d8: add    rsp,0x8
    0x21f00dc: pop    rbx
    0x21f00dd: pop    r14
    0x21f00df: ret
    0x21f00e0: mov    rbx,rax
    0x21f00e3: mov    rdi,r14
    0x21f00e6: call   1e79f60 <operator delete(void*)@plt>
    0x21f00eb: mov    rdi,rbx
    0x21f00ee: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21eff50";
}
// XP2 pending 0x21f0100
const char * GameCore::Definition::CivilizationLevelCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f0100: lea    rax,[rip+0xc48168]        # 2e3826f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x264f>
    0x21f0107: ret
    */
    throw "TODO: reconstruct 0x21f0100";
}
// XP2 pending 0x21f0110
const char * GameCore::Definition::CivilizationLevelCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f0110: lea    rax,[rip+0xc48180]        # 2e38297 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2677>
    0x21f0117: ret
    */
    throw "TODO: reconstruct 0x21f0110";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationLevelDiplomaticStartCollectionPropertyBuilder
// XP2 pending 0x228afb0
const char * GameCore::Definition::CivilizationLevelDiplomaticStartCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228afb0: lea    rax,[rip+0xbbd6c0]        # 2e48677 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x12a57>
    0x228afb7: ret
    */
    throw "TODO: reconstruct 0x228afb0";
}
// XP2 pending 0x228b070
void GameCore::Definition::CivilizationLevelDiplomaticStartCollectionPropertyBuilder::AssignProperty(GameCore::Definition::CivilizationLevel * civilizationLevel, GameCore::Definition::DiplomaticStartStateReferenceCollection && diplomaticStartCollection) {
    /* XP2 assembly
    0x228b070: jmp    1ea0930 <GameCore::Definition::CivilizationLevel::SetDiplomaticStartCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStartState>&&)@plt>
    */
    throw "TODO: reconstruct 0x228b070";
}
#endif // XP2 scaffold
