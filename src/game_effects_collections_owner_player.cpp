
#if 0 // XP2 scaffold
// GameEffects::Collections::OwnerPlayer
// XP2 pending 0x2430d70
GameEffects::Collections::OwnerPlayer::~OwnerPlayer() {
    /* XP2 assembly
    0x2430d70: push   rbx
    0x2430d71: mov    rbx,rdi
    0x2430d74: mov    rax,QWORD PTR [rip+0x16e2cbd]        # 3b13a38 <vtable for GameEffects::Collections::OwnerPlayer+0xda4e0>
    0x2430d7b: add    rax,0x10
    0x2430d7f: mov    QWORD PTR [rbx],rax
    0x2430d82: lea    rdi,[rbx+0x58]
    0x2430d86: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2430d8b: mov    rdi,rbx
    0x2430d8e: pop    rbx
    0x2430d8f: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    */
    throw "TODO: reconstruct 0x2430d70";
}
// XP2 pending 0x2430da0
GameEffects::Collections::OwnerPlayer::~OwnerPlayer() {
    /* XP2 assembly
    0x2430da0: push   rbx
    0x2430da1: mov    rbx,rdi
    0x2430da4: call   1e537d0 <GameEffects::Collections::OwnerPlayer::~OwnerPlayer()@plt>
    0x2430da9: mov    rdi,rbx
    0x2430dac: pop    rbx
    0x2430dad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430da0";
}
// XP2 pending 0x2460e90
GameEffects::Collections::OwnerPlayer::OwnerPlayer() {
    /* XP2 assembly
    0x2460e90: push   rbx
    0x2460e91: mov    rbx,rdi
    0x2460e94: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x2460e99: mov    rax,QWORD PTR [rip+0x16b2b98]        # 3b13a38 <vtable for GameEffects::Collections::OwnerPlayer+0xda4e0>
    0x2460ea0: add    rax,0x10
    0x2460ea4: mov    QWORD PTR [rbx],rax
    0x2460ea7: xorps  xmm0,xmm0
    0x2460eaa: movups XMMWORD PTR [rbx+0x58],xmm0
    0x2460eae: pop    rbx
    0x2460eaf: ret
    */
    throw "TODO: reconstruct 0x2460e90";
}
// XP2 pending 0x2340d20
const char * GameEffects::Collections::OwnerPlayer::GetTypeName() {
    /* XP2 assembly
    0x2340d20: lea    rax,[rip+0xb56103]        # 2e96e2a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x16fa>
    0x2340d27: ret
    */
    throw "TODO: reconstruct 0x2340d20";
}
// XP2 pending 0x2340d30
void GameEffects::Collections::OwnerPlayer::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2340d30: push   rbx
    0x2340d31: mov    rbx,rdi
    0x2340d34: lea    rsi,[rip+0xb56107]        # 2e96e42 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1712>
    0x2340d3b: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x2340d40: mov    rdi,rbx
    0x2340d43: pop    rbx
    0x2340d44: jmp    1e67030 <GameEffects::TypeInfo& GameEffects::TypeInfo::ContextInterface<GameEffects::IPlayerInterface>()@plt>
    */
    throw "TODO: reconstruct 0x2340d30";
}
// XP2 pending 0x2340d50
bool GameEffects::Collections::OwnerPlayer::GetItems(GameEffects::ModifierObjectReferenceList & items) {
    /* XP2 assembly
    0x2340d50: push   r14
    0x2340d52: push   rbx
    0x2340d53: push   rax
    0x2340d54: mov    r14,rsi
    0x2340d57: mov    rbx,rdi
    0x2340d5a: cmp    QWORD PTR [rbx+0x58],0x0
    0x2340d5f: je     2340d8f
    0x2340d61: add    rbx,0x58
    0x2340d65: mov    esi,0x1
    0x2340d6a: mov    rdi,r14
    0x2340d6d: call   1e334c0 <std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::reserve(unsigned long)@plt>
    0x2340d72: mov    rsi,QWORD PTR [r14+0x8]
    0x2340d76: cmp    rsi,QWORD PTR [r14+0x10]
    0x2340d7a: je     2340d93
    0x2340d7c: lea    rdi,[r14+0x10]
    0x2340d80: mov    rdx,rbx
    0x2340d83: call   1f11430 <void GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> >::construct<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IModifierObject> const&>(std::__1::shared_ptr<GameEffects::IModifierObject>*, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x2340d88: add    QWORD PTR [r14+0x8],0x10
    0x2340d8d: jmp    2340d9e
    0x2340d8f: xor    eax,eax
    0x2340d91: jmp    2340da0
    0x2340d93: mov    rdi,r14
    0x2340d96: mov    rsi,rbx
    0x2340d99: call   1fb3d00 <void std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::__push_back_slow_path<std::__1::shared_ptr<GameEffects::IModifierObject> const&>(std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x2340d9e: mov    al,0x1
    0x2340da0: add    rsp,0x8
    0x2340da4: pop    rbx
    0x2340da5: pop    r14
    0x2340da7: ret
    */
    throw "TODO: reconstruct 0x2340d50";
}
// XP2 pending 0x2340db0
bool GameEffects::Collections::OwnerPlayer::OnInitialize(const GameEffects::CollectionParameters & parameters) {
    /* XP2 assembly
    0x2340db0: push   r14
    0x2340db2: push   rbx
    0x2340db3: sub    rsp,0x28
    0x2340db7: mov    rbx,rdi
    0x2340dba: call   1e47820 <GameEffects::Collections::SimpleCollection::GetOwner() const@plt>
    0x2340dbf: mov    rdi,QWORD PTR [rax]
    0x2340dc2: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2340dc7: test   rax,rax
    0x2340dca: je     2340e29
    0x2340dcc: mov    rcx,QWORD PTR [rax]
    0x2340dcf: mov    rdi,rax
    0x2340dd2: call   QWORD PTR [rcx+0x8]
    0x2340dd5: mov    r14,rsp
    0x2340dd8: mov    rdi,r14
    0x2340ddb: mov    rsi,rax
    0x2340dde: call   1f24290 <GameEffects::MakeObject(GameCore::Player::Instance const*)@plt>
    0x2340de3: mov    rax,QWORD PTR [rsp]
    0x2340de7: mov    rcx,QWORD PTR [rsp+0x8]
    0x2340dec: xorps  xmm0,xmm0
    0x2340def: movaps XMMWORD PTR [rsp],xmm0
    0x2340df3: mov    rdx,QWORD PTR [rbx+0x58]
    0x2340df7: mov    QWORD PTR [rsp+0x18],rdx
    0x2340dfc: mov    QWORD PTR [rbx+0x58],rax
    0x2340e00: mov    rax,QWORD PTR [rbx+0x60]
    0x2340e04: mov    QWORD PTR [rsp+0x20],rax
    0x2340e09: mov    QWORD PTR [rbx+0x60],rcx
    0x2340e0d: lea    rdi,[rsp+0x18]
    0x2340e12: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2340e17: mov    rdi,r14
    0x2340e1a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2340e1f: cmp    QWORD PTR [rbx+0x58],0x0
    0x2340e24: setne  al
    0x2340e27: jmp    2340e2b
    0x2340e29: xor    eax,eax
    0x2340e2b: add    rsp,0x28
    0x2340e2f: pop    rbx
    0x2340e30: pop    r14
    0x2340e32: ret
    */
    throw "TODO: reconstruct 0x2340db0";
}
#endif // XP2 scaffold
