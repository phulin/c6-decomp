
#if 0 // XP2 scaffold
// GameCore::Definition::Resource_SeaStrategic
// XP2 pending 0x226ccd0
GameCore::Definition::Resource_SeaStrategic::Resource_SeaStrategic() {
    /* XP2 assembly
    0x226ccd0: push   rbx
    0x226ccd1: mov    rbx,rdi
    0x226ccd4: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226ccd9: mov    rax,QWORD PTR [rip+0x18b4970]        # 3b21650 <vtable for GameCore::Definition::Resource_SeaStrategic+0xfa3a8>
    0x226cce0: add    rax,0x10
    0x226cce4: mov    QWORD PTR [rbx],rax
    0x226cce7: lea    rdi,[rbx+0x20]
    0x226cceb: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x226ccf0: lea    rdi,[rbx+0x28]
    0x226ccf4: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x226ccf9: lea    rdi,[rbx+0x30]
    0x226ccfd: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x226cd02: lea    rdi,[rbx+0x38]
    0x226cd06: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x226cd0b: add    rbx,0x40
    0x226cd0f: mov    rdi,rbx
    0x226cd12: pop    rbx
    0x226cd13: jmp    1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    */
    throw "TODO: reconstruct 0x226ccd0";
}
// XP2 pending 0x227fec0
GameCore::Definition::Resource_SeaStrategic::~Resource_SeaStrategic() {
    /* XP2 assembly
    0x227fec0: push   rbx
    0x227fec1: mov    rbx,rdi
    0x227fec4: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x227fec9: mov    rdi,rbx
    0x227fecc: pop    rbx
    0x227fecd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227fec0";
}
// XP2 pending 0x226cd20
void GameCore::Definition::Resource_SeaStrategic::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x226cd20: mov    DWORD PTR [rdi+0x10],esi
    0x226cd23: ret
    */
    throw "TODO: reconstruct 0x226cd20";
}
// XP2 pending 0x22fedf0
void GameCore::Definition::Resource_SeaStrategic::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22fedf0: mov    DWORD PTR [rdi+0x14],esi
    0x22fedf3: ret
    */
    throw "TODO: reconstruct 0x22fedf0";
}
// XP2 pending 0x226cd30
void GameCore::Definition::Resource_SeaStrategic::SetDuel(int32 duel) {
    /* XP2 assembly
    0x226cd30: mov    DWORD PTR [rdi+0x18],esi
    0x226cd33: ret
    */
    throw "TODO: reconstruct 0x226cd30";
}
// XP2 pending 0x226cd40
void GameCore::Definition::Resource_SeaStrategic::SetHuge(const GameCore::Optional<int> & huge) {
    /* XP2 assembly
    0x226cd40: add    rdi,0x20
    0x226cd44: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x226cd40";
}
// XP2 pending 0x226cd50
void GameCore::Definition::Resource_SeaStrategic::SetLarge(const GameCore::Optional<int> & large) {
    /* XP2 assembly
    0x226cd50: add    rdi,0x28
    0x226cd54: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x226cd50";
}
// XP2 pending 0x226cd60
void GameCore::Definition::Resource_SeaStrategic::SetMapArgument(int32 mapArgument) {
    /* XP2 assembly
    0x226cd60: mov    DWORD PTR [rdi+0x1c],esi
    0x226cd63: ret
    */
    throw "TODO: reconstruct 0x226cd60";
}
// XP2 pending 0x226cd70
void GameCore::Definition::Resource_SeaStrategic::SetSmall(const GameCore::Optional<int> & small_) {
    /* XP2 assembly
    0x226cd70: add    rdi,0x30
    0x226cd74: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x226cd70";
}
// XP2 pending 0x226cd80
void GameCore::Definition::Resource_SeaStrategic::SetStandard(const GameCore::Optional<int> & standard) {
    /* XP2 assembly
    0x226cd80: add    rdi,0x38
    0x226cd84: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x226cd80";
}
// XP2 pending 0x226cd90
void GameCore::Definition::Resource_SeaStrategic::SetTiny(const GameCore::Optional<int> & tiny) {
    /* XP2 assembly
    0x226cd90: add    rdi,0x40
    0x226cd94: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x226cd90";
}
// XP2 pending 0x231df20
void GameCore::Definition::Resource_SeaStrategic::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231df20: ret
    */
    throw "TODO: reconstruct 0x231df20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_SeaStrategicCollectionBuilder
// XP2 pending 0x2216250
GameCore::Definition::Resource_SeaStrategic * GameCore::Definition::Resource_SeaStrategicCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2216250: push   r15
    0x2216252: push   r14
    0x2216254: push   rbx
    0x2216255: sub    rsp,0x10
    0x2216259: mov    rbx,rdi
    0x221625c: mov    edi,0x48
    0x2216261: call   1e72570 <operator new(unsigned long)@plt>
    0x2216266: mov    r14,rax
    0x2216269: xorps  xmm0,xmm0
    0x221626c: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2216271: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2216276: movaps XMMWORD PTR [r14+0x10],xmm0
    0x221627b: movaps XMMWORD PTR [r14],xmm0
    0x221627f: mov    QWORD PTR [r14+0x40],0x0
    0x2216287: mov    rdi,r14
    0x221628a: call   1ec1e70 <GameCore::Definition::Resource_SeaStrategic::Resource_SeaStrategic()@plt>
    0x221628f: mov    rax,QWORD PTR [rbx]
    0x2216292: xor    esi,esi
    0x2216294: mov    rdi,rbx
    0x2216297: call   QWORD PTR [rax+0xf8]
    0x221629d: mov    rdi,r14
    0x22162a0: mov    esi,eax
    0x22162a2: call   1e8a280 <GameCore::Definition::Resource_SeaStrategic::SetDatabaseRowId(int)@plt>
    0x22162a7: mov    rax,QWORD PTR [rbx]
    0x22162aa: mov    esi,0x1
    0x22162af: mov    rdi,rbx
    0x22162b2: call   QWORD PTR [rax+0xf8]
    0x22162b8: mov    rdi,r14
    0x22162bb: mov    esi,eax
    0x22162bd: call   1f83450 <GameCore::Definition::Resource_SeaStrategic::SetDuel(int)@plt>
    0x22162c2: mov    rax,QWORD PTR [rbx]
    0x22162c5: mov    esi,0x2
    0x22162ca: mov    rdi,rbx
    0x22162cd: call   QWORD PTR [rax+0xd0]
    0x22162d3: cmp    eax,0x5
    0x22162d6: jne    22162f2
    0x22162d8: mov    QWORD PTR [rsp],0x0
    0x22162e0: lea    r15,[rsp+0x8]
    0x22162e5: mov    rsi,rsp
    0x22162e8: mov    rdi,r15
    0x22162eb: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x22162f0: jmp    2216316
    0x22162f2: mov    rax,QWORD PTR [rbx]
    0x22162f5: mov    esi,0x2
    0x22162fa: mov    rdi,rbx
    0x22162fd: call   QWORD PTR [rax+0xf8]
    0x2216303: mov    DWORD PTR [rsp],eax
    0x2216306: lea    r15,[rsp+0x8]
    0x221630b: mov    rsi,rsp
    0x221630e: mov    rdi,r15
    0x2216311: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x2216316: mov    rdi,r14
    0x2216319: mov    rsi,r15
    0x221631c: call   1f29c00 <GameCore::Definition::Resource_SeaStrategic::SetHuge(GameCore::Optional<int> const&)@plt>
    0x2216321: mov    rax,QWORD PTR [rbx]
    0x2216324: mov    esi,0x3
    0x2216329: mov    rdi,rbx
    0x221632c: call   QWORD PTR [rax+0xd0]
    0x2216332: cmp    eax,0x5
    0x2216335: jne    2216351
    0x2216337: mov    QWORD PTR [rsp],0x0
    0x221633f: lea    r15,[rsp+0x8]
    0x2216344: mov    rsi,rsp
    0x2216347: mov    rdi,r15
    0x221634a: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x221634f: jmp    2216375
    0x2216351: mov    rax,QWORD PTR [rbx]
    0x2216354: mov    esi,0x3
    0x2216359: mov    rdi,rbx
    0x221635c: call   QWORD PTR [rax+0xf8]
    0x2216362: mov    DWORD PTR [rsp],eax
    0x2216365: lea    r15,[rsp+0x8]
    0x221636a: mov    rsi,rsp
    0x221636d: mov    rdi,r15
    0x2216370: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x2216375: mov    rdi,r14
    0x2216378: mov    rsi,r15
    0x221637b: call   1e7a3a0 <GameCore::Definition::Resource_SeaStrategic::SetLarge(GameCore::Optional<int> const&)@plt>
    0x2216380: mov    rax,QWORD PTR [rbx]
    0x2216383: mov    esi,0x4
    0x2216388: mov    rdi,rbx
    0x221638b: call   QWORD PTR [rax+0xf8]
    0x2216391: mov    rdi,r14
    0x2216394: mov    esi,eax
    0x2216396: call   1f16710 <GameCore::Definition::Resource_SeaStrategic::SetMapArgument(int)@plt>
    0x221639b: mov    rax,QWORD PTR [rbx]
    0x221639e: mov    esi,0x5
    0x22163a3: mov    rdi,rbx
    0x22163a6: call   QWORD PTR [rax+0xd0]
    0x22163ac: cmp    eax,0x5
    0x22163af: jne    22163cb
    0x22163b1: mov    QWORD PTR [rsp],0x0
    0x22163b9: lea    r15,[rsp+0x8]
    0x22163be: mov    rsi,rsp
    0x22163c1: mov    rdi,r15
    0x22163c4: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x22163c9: jmp    22163ef
    0x22163cb: mov    rax,QWORD PTR [rbx]
    0x22163ce: mov    esi,0x5
    0x22163d3: mov    rdi,rbx
    0x22163d6: call   QWORD PTR [rax+0xf8]
    0x22163dc: mov    DWORD PTR [rsp],eax
    0x22163df: lea    r15,[rsp+0x8]
    0x22163e4: mov    rsi,rsp
    0x22163e7: mov    rdi,r15
    0x22163ea: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x22163ef: mov    rdi,r14
    0x22163f2: mov    rsi,r15
    0x22163f5: call   1fb0750 <GameCore::Definition::Resource_SeaStrategic::SetSmall(GameCore::Optional<int> const&)@plt>
    0x22163fa: mov    rax,QWORD PTR [rbx]
    0x22163fd: mov    esi,0x6
    0x2216402: mov    rdi,rbx
    0x2216405: call   QWORD PTR [rax+0xd0]
    0x221640b: cmp    eax,0x5
    0x221640e: jne    221642a
    0x2216410: mov    QWORD PTR [rsp],0x0
    0x2216418: lea    r15,[rsp+0x8]
    0x221641d: mov    rsi,rsp
    0x2216420: mov    rdi,r15
    0x2216423: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x2216428: jmp    221644e
    0x221642a: mov    rax,QWORD PTR [rbx]
    0x221642d: mov    esi,0x6
    0x2216432: mov    rdi,rbx
    0x2216435: call   QWORD PTR [rax+0xf8]
    0x221643b: mov    DWORD PTR [rsp],eax
    0x221643e: lea    r15,[rsp+0x8]
    0x2216443: mov    rsi,rsp
    0x2216446: mov    rdi,r15
    0x2216449: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x221644e: mov    rdi,r14
    0x2216451: mov    rsi,r15
    0x2216454: call   1e3df70 <GameCore::Definition::Resource_SeaStrategic::SetStandard(GameCore::Optional<int> const&)@plt>
    0x2216459: mov    rax,QWORD PTR [rbx]
    0x221645c: mov    esi,0x7
    0x2216461: mov    rdi,rbx
    0x2216464: call   QWORD PTR [rax+0xd0]
    0x221646a: cmp    eax,0x5
    0x221646d: jne    2216489
    0x221646f: mov    QWORD PTR [rsp],0x0
    0x2216477: lea    rbx,[rsp+0x8]
    0x221647c: mov    rsi,rsp
    0x221647f: mov    rdi,rbx
    0x2216482: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x2216487: jmp    22164ad
    0x2216489: mov    rax,QWORD PTR [rbx]
    0x221648c: mov    esi,0x7
    0x2216491: mov    rdi,rbx
    0x2216494: call   QWORD PTR [rax+0xf8]
    0x221649a: mov    DWORD PTR [rsp],eax
    0x221649d: lea    rbx,[rsp+0x8]
    0x22164a2: mov    rsi,rsp
    0x22164a5: mov    rdi,rbx
    0x22164a8: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x22164ad: mov    rdi,r14
    0x22164b0: mov    rsi,rbx
    0x22164b3: call   1f53f20 <GameCore::Definition::Resource_SeaStrategic::SetTiny(GameCore::Optional<int> const&)@plt>
    0x22164b8: mov    rax,r14
    0x22164bb: add    rsp,0x10
    0x22164bf: pop    rbx
    0x22164c0: pop    r14
    0x22164c2: pop    r15
    0x22164c4: ret
    0x22164c5: mov    rbx,rax
    0x22164c8: mov    rdi,r14
    0x22164cb: call   1e79f60 <operator delete(void*)@plt>
    0x22164d0: mov    rdi,rbx
    0x22164d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2216250";
}
// XP2 pending 0x22164e0
const char * GameCore::Definition::Resource_SeaStrategicCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22164e0: lea    rax,[rip+0xc2a83f]        # 2e40d26 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb106>
    0x22164e7: ret
    */
    throw "TODO: reconstruct 0x22164e0";
}
// XP2 pending 0x22164f0
const char * GameCore::Definition::Resource_SeaStrategicCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22164f0: lea    rax,[rip+0xc2a85b]        # 2e40d52 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb132>
    0x22164f7: ret
    */
    throw "TODO: reconstruct 0x22164f0";
}
#endif // XP2 scaffold
