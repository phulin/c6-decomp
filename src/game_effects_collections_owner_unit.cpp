
#if 0 // XP2 scaffold
// GameEffects::Collections::OwnerUnit
// XP2 pending 0x2430dc0
GameEffects::Collections::OwnerUnit::~OwnerUnit() {
    /* XP2 assembly
    0x2430dc0: push   rbx
    0x2430dc1: mov    rbx,rdi
    0x2430dc4: mov    rax,QWORD PTR [rip+0x16e2d3d]        # 3b13b08 <vtable for GameEffects::Collections::OwnerUnit+0xda500>
    0x2430dcb: add    rax,0x10
    0x2430dcf: mov    QWORD PTR [rbx],rax
    0x2430dd2: lea    rdi,[rbx+0x58]
    0x2430dd6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2430ddb: mov    rdi,rbx
    0x2430dde: pop    rbx
    0x2430ddf: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    */
    throw "TODO: reconstruct 0x2430dc0";
}
// XP2 pending 0x2430df0
GameEffects::Collections::OwnerUnit::~OwnerUnit() {
    /* XP2 assembly
    0x2430df0: push   rbx
    0x2430df1: mov    rbx,rdi
    0x2430df4: call   1f052f0 <GameEffects::Collections::OwnerUnit::~OwnerUnit()@plt>
    0x2430df9: mov    rdi,rbx
    0x2430dfc: pop    rbx
    0x2430dfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430df0";
}
// XP2 pending 0x2461720
GameEffects::Collections::OwnerUnit::OwnerUnit() {
    /* XP2 assembly
    0x2461720: push   rbx
    0x2461721: mov    rbx,rdi
    0x2461724: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x2461729: mov    rax,QWORD PTR [rip+0x16b23d8]        # 3b13b08 <vtable for GameEffects::Collections::OwnerUnit+0xda500>
    0x2461730: add    rax,0x10
    0x2461734: mov    QWORD PTR [rbx],rax
    0x2461737: xorps  xmm0,xmm0
    0x246173a: movups XMMWORD PTR [rbx+0x58],xmm0
    0x246173e: pop    rbx
    0x246173f: ret
    */
    throw "TODO: reconstruct 0x2461720";
}
// XP2 pending 0x2340e40
const char * GameEffects::Collections::OwnerUnit::GetTypeName() {
    /* XP2 assembly
    0x2340e40: lea    rax,[rip+0xb5607a]        # 2e96ec1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1791>
    0x2340e47: ret
    */
    throw "TODO: reconstruct 0x2340e40";
}
// XP2 pending 0x2340e50
void GameEffects::Collections::OwnerUnit::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2340e50: push   rbx
    0x2340e51: mov    rbx,rdi
    0x2340e54: lea    rsi,[rip+0xb5607c]        # 2e96ed7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x17a7>
    0x2340e5b: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x2340e60: mov    rdi,rbx
    0x2340e63: pop    rbx
    0x2340e64: jmp    1f2bda0 <GameEffects::TypeInfo& GameEffects::TypeInfo::ContextInterface<GameEffects::IUnitInterface>()@plt>
    */
    throw "TODO: reconstruct 0x2340e50";
}
// XP2 pending 0x2340e70
bool GameEffects::Collections::OwnerUnit::GetItems(GameEffects::ModifierObjectReferenceList & items) {
    /* XP2 assembly
    0x2340e70: push   r14
    0x2340e72: push   rbx
    0x2340e73: push   rax
    0x2340e74: mov    r14,rsi
    0x2340e77: mov    rbx,rdi
    0x2340e7a: cmp    QWORD PTR [rbx+0x58],0x0
    0x2340e7f: je     2340eaf
    0x2340e81: add    rbx,0x58
    0x2340e85: mov    esi,0x1
    0x2340e8a: mov    rdi,r14
    0x2340e8d: call   1e334c0 <std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::reserve(unsigned long)@plt>
    0x2340e92: mov    rsi,QWORD PTR [r14+0x8]
    0x2340e96: cmp    rsi,QWORD PTR [r14+0x10]
    0x2340e9a: je     2340eb3
    0x2340e9c: lea    rdi,[r14+0x10]
    0x2340ea0: mov    rdx,rbx
    0x2340ea3: call   1f11430 <void GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> >::construct<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IModifierObject> const&>(std::__1::shared_ptr<GameEffects::IModifierObject>*, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x2340ea8: add    QWORD PTR [r14+0x8],0x10
    0x2340ead: jmp    2340ebe
    0x2340eaf: xor    eax,eax
    0x2340eb1: jmp    2340ec0
    0x2340eb3: mov    rdi,r14
    0x2340eb6: mov    rsi,rbx
    0x2340eb9: call   1fb3d00 <void std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::__push_back_slow_path<std::__1::shared_ptr<GameEffects::IModifierObject> const&>(std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x2340ebe: mov    al,0x1
    0x2340ec0: add    rsp,0x8
    0x2340ec4: pop    rbx
    0x2340ec5: pop    r14
    0x2340ec7: ret
    */
    throw "TODO: reconstruct 0x2340e70";
}
// XP2 pending 0x2340ed0
bool GameEffects::Collections::OwnerUnit::OnInitialize(const GameEffects::CollectionParameters & parameters) {
    /* XP2 assembly
    0x2340ed0: push   r14
    0x2340ed2: push   rbx
    0x2340ed3: sub    rsp,0x28
    0x2340ed7: mov    rbx,rdi
    0x2340eda: call   1e47820 <GameEffects::Collections::SimpleCollection::GetOwner() const@plt>
    0x2340edf: mov    rdi,QWORD PTR [rax]
    0x2340ee2: call   1e5e290 <GameEffects::IUnitInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IUnitInterface>()@plt>
    0x2340ee7: test   rax,rax
    0x2340eea: je     2340f49
    0x2340eec: mov    rcx,QWORD PTR [rax]
    0x2340eef: mov    rdi,rax
    0x2340ef2: call   QWORD PTR [rcx+0x8]
    0x2340ef5: mov    r14,rsp
    0x2340ef8: mov    rdi,r14
    0x2340efb: mov    rsi,rax
    0x2340efe: call   1f90cb0 <GameEffects::MakeObject(GameCore::Unit::Instance const*)@plt>
    0x2340f03: mov    rax,QWORD PTR [rsp]
    0x2340f07: mov    rcx,QWORD PTR [rsp+0x8]
    0x2340f0c: xorps  xmm0,xmm0
    0x2340f0f: movaps XMMWORD PTR [rsp],xmm0
    0x2340f13: mov    rdx,QWORD PTR [rbx+0x58]
    0x2340f17: mov    QWORD PTR [rsp+0x18],rdx
    0x2340f1c: mov    QWORD PTR [rbx+0x58],rax
    0x2340f20: mov    rax,QWORD PTR [rbx+0x60]
    0x2340f24: mov    QWORD PTR [rsp+0x20],rax
    0x2340f29: mov    QWORD PTR [rbx+0x60],rcx
    0x2340f2d: lea    rdi,[rsp+0x18]
    0x2340f32: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2340f37: mov    rdi,r14
    0x2340f3a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2340f3f: cmp    QWORD PTR [rbx+0x58],0x0
    0x2340f44: setne  al
    0x2340f47: jmp    2340f4b
    0x2340f49: xor    eax,eax
    0x2340f4b: add    rsp,0x28
    0x2340f4f: pop    rbx
    0x2340f50: pop    r14
    0x2340f52: ret
    */
    throw "TODO: reconstruct 0x2340ed0";
}
#endif // XP2 scaffold
