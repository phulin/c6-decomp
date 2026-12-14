
#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasCounterspy
// XP2 pending 0x2375970
GameEffects::Requirements::CityHasCounterspy::~CityHasCounterspy() {
    /* XP2 assembly
    0x2375970: push   r15
    0x2375972: push   r14
    0x2375974: push   rbx
    0x2375975: mov    r15,rdi
    0x2375978: mov    rax,QWORD PTR [rip+0x1797001]        # 3b0c980 <vtable for GameEffects::Requirements::CityHasCounterspy+0xe21f0>
    0x237597f: add    rax,0x10
    0x2375983: mov    QWORD PTR [r15],rax
    0x2375986: lea    r14,[r15+0x88]
    0x237598d: mov    rdi,r14
    0x2375990: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2375995: lea    rbx,[r15+0x98]
    0x237599c: mov    rdi,rbx
    0x237599f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23759a4: mov    rdi,rbx
    0x23759a7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23759ac: mov    rdi,r14
    0x23759af: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23759b4: mov    rdi,r15
    0x23759b7: pop    rbx
    0x23759b8: pop    r14
    0x23759ba: pop    r15
    0x23759bc: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23759c1: mov    rbx,rax
    0x23759c4: lea    rdi,[r15+0x98]
    0x23759cb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23759d0: mov    rdi,r14
    0x23759d3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23759d8: mov    rdi,r15
    0x23759db: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23759e0: mov    rdi,rbx
    0x23759e3: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2375970";
}
// XP2 pending 0x23759f0
GameEffects::Requirements::CityHasCounterspy::~CityHasCounterspy() {
    /* XP2 assembly
    0x23759f0: push   rbx
    0x23759f1: mov    rbx,rdi
    0x23759f4: call   1ea03c0 <GameEffects::Requirements::CityHasCounterspy::~CityHasCounterspy()@plt>
    0x23759f9: mov    rdi,rbx
    0x23759fc: pop    rbx
    0x23759fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23759f0";
}
// XP2 pending 0x2375820
void GameEffects::Requirements::CityHasCounterspy::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2375820: ret
    */
    throw "TODO: reconstruct 0x2375820";
}
// XP2 pending 0x2375830
bool GameEffects::Requirements::CityHasCounterspy::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2375830: push   r15
    0x2375832: push   r14
    0x2375834: push   rbx
    0x2375835: sub    rsp,0x70
    0x2375839: mov    rbx,rdi
    0x237583c: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x2375841: lea    r14,[rax+0x1470]
    0x2375848: lea    r15,[rsp+0x40]
    0x237584d: mov    rdi,r15
    0x2375850: mov    rsi,rbx
    0x2375853: call   2375930 <std::__1::function<void (GameCore::Unit::Instance*)>::function<GameEffects::Requirements::CityHasCounterspy::OnInitialize(GameEffects::RequirementParameters const&)::$_89, void>(GameEffects::Requirements::CityHasCounterspy::OnInitialize(GameEffects::RequirementParameters const&)::$_89)>
    0x2375858: mov    rdi,rsp
    0x237585b: mov    rsi,r14
    0x237585e: mov    rdx,r15
    0x2375861: call   1ea2e20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*)>)@plt>
    0x2375866: lea    rdi,[rbx+0x88]
    0x237586d: mov    rsi,rsp
    0x2375870: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2375875: mov    rdi,rsp
    0x2375878: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237587d: lea    rdi,[rsp+0x40]
    0x2375882: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x2375887: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x237588c: lea    r14,[rax+0x16e0]
    0x2375893: lea    r15,[rsp+0x10]
    0x2375898: mov    rdi,r15
    0x237589b: mov    rsi,rbx
    0x237589e: call   2375950 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&)>::function<GameEffects::Requirements::CityHasCounterspy::OnInitialize(GameEffects::RequirementParameters const&)::$_90, void>(GameEffects::Requirements::CityHasCounterspy::OnInitialize(GameEffects::RequirementParameters const&)::$_90)>
    0x23758a3: mov    rdi,rsp
    0x23758a6: mov    rsi,r14
    0x23758a9: mov    rdx,r15
    0x23758ac: call   1e0ae90 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&)>)@plt>
    0x23758b1: add    rbx,0x98
    0x23758b8: mov    rsi,rsp
    0x23758bb: mov    rdi,rbx
    0x23758be: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x23758c3: mov    rdi,rsp
    0x23758c6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23758cb: lea    rdi,[rsp+0x10]
    0x23758d0: call   1eb4890 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&)>::~function()@plt>
    0x23758d5: mov    al,0x1
    0x23758d7: add    rsp,0x70
    0x23758db: pop    rbx
    0x23758dc: pop    r14
    0x23758de: pop    r15
    0x23758e0: ret
    0x23758e1: mov    rbx,rax
    0x23758e4: mov    rdi,rsp
    0x23758e7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23758ec: jmp    23758f1
    0x23758ee: mov    rbx,rax
    0x23758f1: lea    rdi,[rsp+0x10]
    0x23758f6: call   1eb4890 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&)>::~function()@plt>
    0x23758fb: mov    rdi,rbx
    0x23758fe: call   1f76d40 <_Unwind_Resume@plt>
    0x2375903: mov    rbx,rax
    0x2375906: mov    rdi,rsp
    0x2375909: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237590e: jmp    2375913
    0x2375910: mov    rbx,rax
    0x2375913: lea    rdi,[rsp+0x40]
    0x2375918: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x237591d: mov    rdi,rbx
    0x2375920: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2375830";
}
// XP2 pending 0x2375a10
GameEffects::RequirementState GameEffects::Requirements::CityHasCounterspy::Test() {
    /* XP2 assembly
    0x2375a10: push   rbp
    0x2375a11: push   r15
    0x2375a13: push   r14
    0x2375a15: push   r13
    0x2375a17: push   r12
    0x2375a19: push   rbx
    0x2375a1a: sub    rsp,0x28
    0x2375a1e: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2375a23: mov    rbp,rax
    0x2375a26: mov    rdi,QWORD PTR [rbp+0x0]
    0x2375a2a: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2375a2f: mov    rbx,rax
    0x2375a32: mov    rdi,QWORD PTR [rbp+0x0]
    0x2375a36: call   1e63040 <GameEffects::ICityInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ICityInterface>()@plt>
    0x2375a3b: mov    rbp,rax
    0x2375a3e: mov    r13d,0x1
    0x2375a44: test   rbx,rbx
    0x2375a47: je     2375b7b
    0x2375a4d: test   rbp,rbp
    0x2375a50: je     2375b7b
    0x2375a56: mov    rax,QWORD PTR [rbx]
    0x2375a59: mov    rdi,rbx
    0x2375a5c: call   QWORD PTR [rax+0x8]
    0x2375a5f: mov    rbx,rax
    0x2375a62: mov    rax,QWORD PTR [rbp+0x0]
    0x2375a66: mov    rdi,rbp
    0x2375a69: call   QWORD PTR [rax+0x8]
    0x2375a6c: mov    r14,rax
    0x2375a6f: test   rbx,rbx
    0x2375a72: je     2375b7b
    0x2375a78: test   r14,r14
    0x2375a7b: je     2375b7b
    0x2375a81: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2375a86: test   rax,rax
    0x2375a89: je     2375b7b
    0x2375a8f: mov    rdi,rbx
    0x2375a92: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2375a97: mov    rbx,rax
    0x2375a9a: mov    rdi,rbx
    0x2375a9d: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x2375aa2: mov    QWORD PTR [rsp+0x10],rax
    0x2375aa7: mov    rdi,rbx
    0x2375aaa: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x2375aaf: mov    QWORD PTR [rsp+0x8],rax
    0x2375ab4: lea    rdi,[rsp+0x10]
    0x2375ab9: lea    rsi,[rsp+0x8]
    0x2375abe: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2375ac3: test   al,al
    0x2375ac5: je     2375b7b
    0x2375acb: lea    rbx,[rsp+0x10]
    0x2375ad0: lea    r12,[rsp+0x8]
    0x2375ad5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2375ae0: mov    rdi,rbx
    0x2375ae3: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2375ae8: mov    r15,rax
    0x2375aeb: mov    rdi,r15
    0x2375aee: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x2375af3: mov    rdi,rax
    0x2375af6: call   1eb1900 <GameCore::Definition::Unit::IsSpy() const@plt>
    0x2375afb: test   al,al
    0x2375afd: je     2375b60
    0x2375aff: mov    rdi,r15
    0x2375b02: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2375b07: test   al,al
    0x2375b09: jne    2375b60
    0x2375b0b: mov    rdi,r15
    0x2375b0e: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2375b13: test   rax,rax
    0x2375b16: je     2375b60
    0x2375b18: mov    rdi,r15
    0x2375b1b: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2375b20: mov    rcx,QWORD PTR [rax]
    0x2375b23: mov    rdi,rax
    0x2375b26: call   QWORD PTR [rcx+0x38]
    0x2375b29: lea    r15,[rsp+0x20]
    0x2375b2e: mov    rdi,r15
    0x2375b31: mov    rsi,rax
    0x2375b34: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2375b39: lea    rbp,[rsp+0x18]
    0x2375b3e: mov    rdi,rbp
    0x2375b41: mov    rsi,r14
    0x2375b44: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2375b49: mov    rdi,r15
    0x2375b4c: mov    rsi,rbp
    0x2375b4f: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x2375b54: test   al,al
    0x2375b56: jne    2375b8d
    0x2375b58: nop    DWORD PTR [rax+rax*1+0x0]
    0x2375b60: mov    rdi,rbx
    0x2375b63: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2375b68: mov    rdi,rbx
    0x2375b6b: mov    rsi,r12
    0x2375b6e: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2375b73: test   al,al
    0x2375b75: jne    2375ae0
    0x2375b7b: mov    eax,r13d
    0x2375b7e: add    rsp,0x28
    0x2375b82: pop    rbx
    0x2375b83: pop    r12
    0x2375b85: pop    r13
    0x2375b87: pop    r14
    0x2375b89: pop    r15
    0x2375b8b: pop    rbp
    0x2375b8c: ret
    0x2375b8d: xor    r13d,r13d
    0x2375b90: jmp    2375b7b
    */
    throw "TODO: reconstruct 0x2375a10";
}
// XP2 pending 0x2375ba0
void GameEffects::Requirements::CityHasCounterspy::OnUnitDestroyed(const GameCore::Unit::Instance * pkUnit) {
    /* XP2 assembly
    0x2375ba0: push   rbp
    0x2375ba1: push   r15
    0x2375ba3: push   r14
    0x2375ba5: push   rbx
    0x2375ba6: push   rax
    0x2375ba7: mov    rbx,rsi
    0x2375baa: mov    r14,rdi
    0x2375bad: test   rbx,rbx
    0x2375bb0: je     2375c21
    0x2375bb2: mov    rdi,r14
    0x2375bb5: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2375bba: mov    rdi,QWORD PTR [rax]
    0x2375bbd: call   1e63040 <GameEffects::ICityInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ICityInterface>()@plt>
    0x2375bc2: test   rax,rax
    0x2375bc5: je     2375c21
    0x2375bc7: mov    rcx,QWORD PTR [rax]
    0x2375bca: mov    rdi,rax
    0x2375bcd: call   QWORD PTR [rcx+0x8]
    0x2375bd0: mov    r15,rax
    0x2375bd3: test   r15,r15
    0x2375bd6: je     2375c21
    0x2375bd8: mov    rdi,rbx
    0x2375bdb: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2375be0: mov    ebp,eax
    0x2375be2: mov    rdi,r15
    0x2375be5: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2375bea: cmp    ebp,eax
    0x2375bec: jne    2375c21
    0x2375bee: mov    rdi,rbx
    0x2375bf1: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x2375bf6: test   rax,rax
    0x2375bf9: je     2375c21
    0x2375bfb: mov    rdi,rbx
    0x2375bfe: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x2375c03: mov    rdi,rax
    0x2375c06: call   1eb1900 <GameCore::Definition::Unit::IsSpy() const@plt>
    0x2375c0b: test   al,al
    0x2375c0d: je     2375c21
    0x2375c0f: mov    rdi,r14
    0x2375c12: add    rsp,0x8
    0x2375c16: pop    rbx
    0x2375c17: pop    r14
    0x2375c19: pop    r15
    0x2375c1b: pop    rbp
    0x2375c1c: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    0x2375c21: add    rsp,0x8
    0x2375c25: pop    rbx
    0x2375c26: pop    r14
    0x2375c28: pop    r15
    0x2375c2a: pop    rbp
    0x2375c2b: ret
    */
    throw "TODO: reconstruct 0x2375ba0";
}
// XP2 pending 0x2375c30
void GameEffects::Requirements::CityHasCounterspy::OnUnitMoved(const GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord & kFrom, const GameCore::PlotCoord & kTo) {
    /* XP2 assembly
    0x2375c30: push   rbp
    0x2375c31: push   r15
    0x2375c33: push   r14
    0x2375c35: push   r13
    0x2375c37: push   r12
    0x2375c39: push   rbx
    0x2375c3a: sub    rsp,0x38
    0x2375c3e: mov    r15,rcx
    0x2375c41: mov    r13,rdx
    0x2375c44: mov    rbx,rsi
    0x2375c47: mov    r12,rdi
    0x2375c4a: test   rbx,rbx
    0x2375c4d: je     2375e0c
    0x2375c53: mov    rdi,r12
    0x2375c56: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2375c5b: mov    rdi,QWORD PTR [rax]
    0x2375c5e: call   1e63040 <GameEffects::ICityInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ICityInterface>()@plt>
    0x2375c63: test   rax,rax
    0x2375c66: je     2375e0c
    0x2375c6c: mov    rcx,QWORD PTR [rax]
    0x2375c6f: mov    rdi,rax
    0x2375c72: call   QWORD PTR [rcx+0x8]
    0x2375c75: mov    r14,rax
    0x2375c78: test   r14,r14
    0x2375c7b: je     2375e0c
    0x2375c81: mov    rdi,rbx
    0x2375c84: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2375c89: mov    ebp,eax
    0x2375c8b: mov    rdi,r14
    0x2375c8e: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2375c93: cmp    ebp,eax
    0x2375c95: jne    2375e0c
    0x2375c9b: mov    rdi,rbx
    0x2375c9e: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x2375ca3: test   rax,rax
    0x2375ca6: je     2375e0c
    0x2375cac: mov    rdi,rbx
    0x2375caf: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x2375cb4: mov    rdi,rax
    0x2375cb7: call   1eb1900 <GameCore::Definition::Unit::IsSpy() const@plt>
    0x2375cbc: test   al,al
    0x2375cbe: je     2375e0c
    0x2375cc4: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2375cc9: test   rax,rax
    0x2375ccc: je     2375e0c
    0x2375cd2: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2375cd7: mov    rcx,QWORD PTR [rax]
    0x2375cda: mov    rdi,rax
    0x2375cdd: mov    rsi,r13
    0x2375ce0: call   QWORD PTR [rcx+0x78]
    0x2375ce3: mov    r13,rax
    0x2375ce6: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2375ceb: mov    rcx,QWORD PTR [rax]
    0x2375cee: mov    rdi,rax
    0x2375cf1: mov    rsi,r15
    0x2375cf4: call   QWORD PTR [rcx+0x78]
    0x2375cf7: mov    r15,rax
    0x2375cfa: test   r13,r13
    0x2375cfd: je     2375d75
    0x2375cff: test   r15,r15
    0x2375d02: je     2375d75
    0x2375d04: lea    rbx,[rsp+0x30]
    0x2375d09: mov    rdi,rbx
    0x2375d0c: mov    rsi,r14
    0x2375d0f: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2375d14: mov    rax,QWORD PTR [r13+0x0]
    0x2375d18: mov    rdi,r13
    0x2375d1b: call   QWORD PTR [rax+0x38]
    0x2375d1e: lea    rbp,[rsp+0x18]
    0x2375d23: mov    rdi,rbp
    0x2375d26: mov    rsi,rax
    0x2375d29: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2375d2e: mov    rdi,rbx
    0x2375d31: mov    rsi,rbp
    0x2375d34: call   1fa6cc0 <GameCore::Player::ComponentID::operator!=(GameCore::Player::ComponentID const&) const@plt>
    0x2375d39: test   al,al
    0x2375d3b: je     2375d8b
    0x2375d3d: lea    rbx,[rsp+0x28]
    0x2375d42: mov    rdi,rbx
    0x2375d45: mov    rsi,r14
    0x2375d48: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2375d4d: mov    rax,QWORD PTR [r15]
    0x2375d50: mov    rdi,r15
    0x2375d53: call   QWORD PTR [rax+0x38]
    0x2375d56: lea    rbp,[rsp+0x10]
    0x2375d5b: mov    rdi,rbp
    0x2375d5e: mov    rsi,rax
    0x2375d61: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2375d66: mov    rdi,rbx
    0x2375d69: mov    rsi,rbp
    0x2375d6c: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x2375d71: mov    ebx,eax
    0x2375d73: jmp    2375d8d
    0x2375d75: mov    rdi,r12
    0x2375d78: add    rsp,0x38
    0x2375d7c: pop    rbx
    0x2375d7d: pop    r12
    0x2375d7f: pop    r13
    0x2375d81: pop    r14
    0x2375d83: pop    r15
    0x2375d85: pop    rbp
    0x2375d86: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    0x2375d8b: xor    ebx,ebx
    0x2375d8d: lea    rdi,[rsp+0x8]
    0x2375d92: mov    rsi,r14
    0x2375d95: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2375d9a: mov    rax,QWORD PTR [r13+0x0]
    0x2375d9e: mov    rdi,r13
    0x2375da1: call   QWORD PTR [rax+0x38]
    0x2375da4: lea    rbp,[rsp+0x18]
    0x2375da9: mov    rdi,rbp
    0x2375dac: mov    rsi,rax
    0x2375daf: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2375db4: lea    rdi,[rsp+0x8]
    0x2375db9: mov    rsi,rbp
    0x2375dbc: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x2375dc1: test   al,al
    0x2375dc3: je     2375dfb
    0x2375dc5: lea    r13,[rsp+0x20]
    0x2375dca: mov    rdi,r13
    0x2375dcd: mov    rsi,r14
    0x2375dd0: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2375dd5: mov    rax,QWORD PTR [r15]
    0x2375dd8: mov    rdi,r15
    0x2375ddb: call   QWORD PTR [rax+0x38]
    0x2375dde: lea    rbp,[rsp+0x10]
    0x2375de3: mov    rdi,rbp
    0x2375de6: mov    rsi,rax
    0x2375de9: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2375dee: mov    rdi,r13
    0x2375df1: mov    rsi,rbp
    0x2375df4: call   1fa6cc0 <GameCore::Player::ComponentID::operator!=(GameCore::Player::ComponentID const&) const@plt>
    0x2375df9: jmp    2375dfd
    0x2375dfb: xor    eax,eax
    0x2375dfd: or     bl,al
    0x2375dff: cmp    bl,0x1
    0x2375e02: jne    2375e0c
    0x2375e04: mov    rdi,r12
    0x2375e07: call   1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    0x2375e0c: add    rsp,0x38
    0x2375e10: pop    rbx
    0x2375e11: pop    r12
    0x2375e13: pop    r13
    0x2375e15: pop    r14
    0x2375e17: pop    r15
    0x2375e19: pop    rbp
    0x2375e1a: ret
    */
    throw "TODO: reconstruct 0x2375c30";
}
#endif // XP2 scaffold
