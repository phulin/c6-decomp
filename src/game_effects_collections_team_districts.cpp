
#if 0 // XP2 scaffold
// GameEffects::Collections::TeamDistricts
// XP2 pending 0x2570d90
GameEffects::Collections::TeamDistricts::TeamDistricts() {
    /* XP2 assembly
    0x2570d90: push   r15
    0x2570d92: push   r14
    0x2570d94: push   rbx
    0x2570d95: mov    rbx,rdi
    0x2570d98: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x2570d9d: mov    rax,QWORD PTR [rip+0x15a711c]        # 3b17ec0 <vtable for GameEffects::Collections::TeamDistricts+0xe68a0>
    0x2570da4: add    rax,0x10
    0x2570da8: mov    QWORD PTR [rbx],rax
    0x2570dab: lea    r14,[rbx+0x58]
    0x2570daf: mov    rdi,r14
    0x2570db2: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2570db7: lea    rdi,[rbx+0x68]
    0x2570dbb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2570dc0: pop    rbx
    0x2570dc1: pop    r14
    0x2570dc3: pop    r15
    0x2570dc5: ret
    0x2570dc6: mov    r15,rax
    0x2570dc9: mov    rdi,r14
    0x2570dcc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2570dd1: jmp    2570dd6
    0x2570dd3: mov    r15,rax
    0x2570dd6: mov    rdi,rbx
    0x2570dd9: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2570dde: mov    rdi,r15
    0x2570de1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2570d90";
}
// XP2 pending 0x23a0230
GameEffects::Collections::TeamDistricts::~TeamDistricts() {
    /* XP2 assembly
    0x23a0230: push   r15
    0x23a0232: push   r14
    0x23a0234: push   rbx
    0x23a0235: mov    r15,rdi
    0x23a0238: mov    rax,QWORD PTR [rip+0x1777c81]        # 3b17ec0 <vtable for GameEffects::Collections::TeamDistricts+0xe68a0>
    0x23a023f: add    rax,0x10
    0x23a0243: mov    QWORD PTR [r15],rax
    0x23a0246: lea    r14,[r15+0x58]
    0x23a024a: mov    rdi,r14
    0x23a024d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23a0252: lea    rbx,[r15+0x68]
    0x23a0256: mov    rdi,rbx
    0x23a0259: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23a025e: mov    rdi,rbx
    0x23a0261: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23a0266: mov    rdi,r14
    0x23a0269: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23a026e: mov    rdi,r15
    0x23a0271: pop    rbx
    0x23a0272: pop    r14
    0x23a0274: pop    r15
    0x23a0276: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x23a027b: mov    rbx,rax
    0x23a027e: lea    rdi,[r15+0x68]
    0x23a0282: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23a0287: mov    rdi,r14
    0x23a028a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23a028f: mov    rdi,r15
    0x23a0292: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x23a0297: mov    rdi,rbx
    0x23a029a: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23a0230";
}
// XP2 pending 0x23a02a0
GameEffects::Collections::TeamDistricts::~TeamDistricts() {
    /* XP2 assembly
    0x23a02a0: push   rbx
    0x23a02a1: mov    rbx,rdi
    0x23a02a4: call   1f72ed0 <GameEffects::Collections::TeamDistricts::~TeamDistricts()@plt>
    0x23a02a9: mov    rdi,rbx
    0x23a02ac: pop    rbx
    0x23a02ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23a02a0";
}
// XP2 pending 0x23a02c0
const char * GameEffects::Collections::TeamDistricts::GetTypeName() {
    /* XP2 assembly
    0x23a02c0: lea    rax,[rip+0xafd7bb]        # 2e9da82 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8352>
    0x23a02c7: ret
    */
    throw "TODO: reconstruct 0x23a02c0";
}
// XP2 pending 0x23a02d0
void GameEffects::Collections::TeamDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a02d0: ret
    */
    throw "TODO: reconstruct 0x23a02d0";
}
// XP2 pending 0x23a02e0
bool GameEffects::Collections::TeamDistricts::GetItems(GameEffects::ModifierObjectReferenceList & items) {
    /* XP2 assembly
    0x23a02e0: push   rbp
    0x23a02e1: push   r15
    0x23a02e3: push   r14
    0x23a02e5: push   r13
    0x23a02e7: push   r12
    0x23a02e9: push   rbx
    0x23a02ea: sub    rsp,0x38
    0x23a02ee: mov    r13,rsi
    0x23a02f1: mov    rbx,rdi
    0x23a02f4: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x23a02f9: mov    rdi,rax
    0x23a02fc: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x23a0301: mov    r14,rax
    0x23a0304: mov    rdi,rbx
    0x23a0307: call   1e47820 <GameEffects::Collections::SimpleCollection::GetOwner() const@plt>
    0x23a030c: mov    rdi,QWORD PTR [rax]
    0x23a030f: call   1eeba10 <GameEffects::ITeamInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ITeamInterface>()@plt>
    0x23a0314: test   rax,rax
    0x23a0317: je     23a04c2
    0x23a031d: mov    rcx,QWORD PTR [rax]
    0x23a0320: mov    rdi,rax
    0x23a0323: call   QWORD PTR [rcx]
    0x23a0325: mov    DWORD PTR [rsp+0xc],eax
    0x23a0329: mov    rdi,r14
    0x23a032c: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23a0331: mov    rbp,rax
    0x23a0334: mov    rdi,r14
    0x23a0337: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23a033c: mov    r12,rax
    0x23a033f: xor    r15d,r15d
    0x23a0342: cmp    rbp,r12
    0x23a0345: je     23a038c
    0x23a0347: nop    WORD PTR [rax+rax*1+0x0]
    0x23a0350: mov    rbx,QWORD PTR [rbp+0x0]
    0x23a0354: mov    rdi,rbx
    0x23a0357: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x23a035c: test   al,al
    0x23a035e: je     23a0383
    0x23a0360: mov    rdi,rbx
    0x23a0363: call   1eb03c0 <GameCore::Player::Instance::GetTeam() const@plt>
    0x23a0368: cmp    eax,DWORD PTR [rsp+0xc]
    0x23a036c: jne    23a0383
    0x23a036e: mov    rdi,rbx
    0x23a0371: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x23a0376: mov    rdi,rax
    0x23a0379: call   1e14ab0 <GameCore::Player::Districts::GetCount() const@plt>
    0x23a037e: mov    eax,eax
    0x23a0380: add    r15,rax
    0x23a0383: add    rbp,0x8
    0x23a0387: cmp    r12,rbp
    0x23a038a: jne    23a0350
    0x23a038c: mov    rdi,r13
    0x23a038f: mov    rsi,r15
    0x23a0392: call   1e334c0 <std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::reserve(unsigned long)@plt>
    0x23a0397: mov    rdi,r14
    0x23a039a: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23a039f: mov    rbp,rax
    0x23a03a2: mov    rdi,r14
    0x23a03a5: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23a03aa: mov    r14,rax
    0x23a03ad: cmp    rbp,r14
    0x23a03b0: je     23a04c2
    0x23a03b6: lea    rax,[r13+0x10]
    0x23a03ba: mov    QWORD PTR [rsp+0x18],rax
    0x23a03bf: lea    r15,[rsp+0x30]
    0x23a03c4: lea    r12,[rsp+0x20]
    0x23a03c9: mov    QWORD PTR [rsp+0x10],r14
    0x23a03ce: xchg   ax,ax
    0x23a03d0: mov    rbx,QWORD PTR [rbp+0x0]
    0x23a03d4: mov    rdi,rbx
    0x23a03d7: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x23a03dc: test   al,al
    0x23a03de: je     23a04b5
    0x23a03e4: mov    rdi,rbx
    0x23a03e7: call   1eb03c0 <GameCore::Player::Instance::GetTeam() const@plt>
    0x23a03ec: cmp    eax,DWORD PTR [rsp+0xc]
    0x23a03f0: jne    23a04b5
    0x23a03f6: mov    rdi,rbx
    0x23a03f9: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x23a03fe: mov    rdi,rbx
    0x23a0401: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x23a0406: mov    r14,rax
    0x23a0409: mov    rdi,r14
    0x23a040c: call   1e6ffc0 <GameCore::Player::Districts::Begin() const@plt>
    0x23a0411: mov    QWORD PTR [rsp+0x30],rax
    0x23a0416: jmp    23a0428
    0x23a0418: nop    DWORD PTR [rax+rax*1+0x0]
    0x23a0420: mov    rdi,r15
    0x23a0423: call   1ee88e0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x23a0428: mov    rdi,r14
    0x23a042b: call   1e65640 <GameCore::Player::Districts::End() const@plt>
    0x23a0430: mov    QWORD PTR [rsp+0x20],rax
    0x23a0435: mov    rdi,r15
    0x23a0438: mov    rsi,r12
    0x23a043b: call   1f19e70 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x23a0440: test   al,al
    0x23a0442: je     23a04b0
    0x23a0444: mov    rdi,r15
    0x23a0447: call   1e339d0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x23a044c: mov    rbx,rax
    0x23a044f: mov    rdi,rbx
    0x23a0452: call   1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x23a0457: test   al,al
    0x23a0459: je     23a0420
    0x23a045b: mov    rdi,rbx
    0x23a045e: call   1e78370 <GameCore::District::Instance::IsMarkedForDelete() const@plt>
    0x23a0463: test   al,al
    0x23a0465: jne    23a0420
    0x23a0467: mov    rdi,r12
    0x23a046a: mov    rsi,rbx
    0x23a046d: call   1f1b480 <GameEffects::MakeObject(GameCore::District::Instance const*)@plt>
    0x23a0472: mov    rsi,QWORD PTR [r13+0x8]
    0x23a0476: cmp    rsi,QWORD PTR [r13+0x10]
    0x23a047a: jae    23a0490
    0x23a047c: mov    rdi,QWORD PTR [rsp+0x18]
    0x23a0481: mov    rdx,r12
    0x23a0484: call   1e618d0 <void GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> >::construct<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IModifierObject> >(std::__1::shared_ptr<GameEffects::IModifierObject>*, std::__1::shared_ptr<GameEffects::IModifierObject>&&)@plt>
    0x23a0489: add    QWORD PTR [r13+0x8],0x10
    0x23a048e: jmp    23a049b
    0x23a0490: mov    rdi,r13
    0x23a0493: mov    rsi,r12
    0x23a0496: call   1ebc810 <void std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::__push_back_slow_path<std::__1::shared_ptr<GameEffects::IModifierObject> >(std::__1::shared_ptr<GameEffects::IModifierObject>&&)@plt>
    0x23a049b: mov    rdi,r12
    0x23a049e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23a04a3: jmp    23a0420
    0x23a04a8: nop    DWORD PTR [rax+rax*1+0x0]
    0x23a04b0: mov    r14,QWORD PTR [rsp+0x10]
    0x23a04b5: add    rbp,0x8
    0x23a04b9: cmp    rbp,r14
    0x23a04bc: jne    23a03d0
    0x23a04c2: mov    al,0x1
    0x23a04c4: add    rsp,0x38
    0x23a04c8: pop    rbx
    0x23a04c9: pop    r12
    0x23a04cb: pop    r13
    0x23a04cd: pop    r14
    0x23a04cf: pop    r15
    0x23a04d1: pop    rbp
    0x23a04d2: ret
    0x23a04d3: mov    rbx,rax
    0x23a04d6: lea    rdi,[rsp+0x20]
    0x23a04db: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23a04e0: mov    rdi,rbx
    0x23a04e3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23a02e0";
}
// XP2 pending 0x23a04f0
bool GameEffects::Collections::TeamDistricts::OnInitialize(const GameEffects::CollectionParameters & parameters) {
    /* XP2 assembly
    0x23a04f0: push   r15
    0x23a04f2: push   r14
    0x23a04f4: push   r12
    0x23a04f6: push   rbx
    0x23a04f7: sub    rsp,0x78
    0x23a04fb: mov    rbx,rdi
    0x23a04fe: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x23a0503: mov    r14,rax
    0x23a0506: lea    r15,[r14+0x528]
    0x23a050d: lea    r12,[rsp+0x40]
    0x23a0512: mov    rdi,r12
    0x23a0515: mov    rsi,rbx
    0x23a0518: call   23a05f0 <std::__1::function<void (GameCore::District::Instance*, bool)>::function<GameEffects::Collections::TeamDistricts::OnInitialize(GameEffects::CollectionParameters const&)::$_382, void>(GameEffects::Collections::TeamDistricts::OnInitialize(GameEffects::CollectionParameters const&)::$_382)>
    0x23a051d: mov    rdi,rsp
    0x23a0520: mov    rsi,r15
    0x23a0523: mov    rdx,r12
    0x23a0526: call   1ecd9d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::District::Instance*, bool)>)@plt>
    0x23a052b: lea    rdi,[rbx+0x58]
    0x23a052f: mov    rsi,rsp
    0x23a0532: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x23a0537: mov    rdi,rsp
    0x23a053a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23a053f: lea    rdi,[rsp+0x40]
    0x23a0544: call   1f19840 <std::__1::function<void (GameCore::District::Instance*, bool)>::~function()@plt>
    0x23a0549: add    r14,0x570
    0x23a0550: lea    r15,[rsp+0x10]
    0x23a0555: mov    rdi,r15
    0x23a0558: mov    rsi,rbx
    0x23a055b: call   23a0610 <std::__1::function<void (GameCore::District::Instance*)>::function<GameEffects::Collections::TeamDistricts::OnInitialize(GameEffects::CollectionParameters const&)::$_383, void>(GameEffects::Collections::TeamDistricts::OnInitialize(GameEffects::CollectionParameters const&)::$_383)>
    0x23a0560: mov    rdi,rsp
    0x23a0563: mov    rsi,r14
    0x23a0566: mov    rdx,r15
    0x23a0569: call   1e87170 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::District::Instance*)>)@plt>
    0x23a056e: add    rbx,0x68
    0x23a0572: mov    rsi,rsp
    0x23a0575: mov    rdi,rbx
    0x23a0578: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x23a057d: mov    rdi,rsp
    0x23a0580: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23a0585: lea    rdi,[rsp+0x10]
    0x23a058a: call   1e49020 <std::__1::function<void (GameCore::District::Instance*)>::~function()@plt>
    0x23a058f: mov    al,0x1
    0x23a0591: add    rsp,0x78
    0x23a0595: pop    rbx
    0x23a0596: pop    r12
    0x23a0598: pop    r14
    0x23a059a: pop    r15
    0x23a059c: ret
    0x23a059d: mov    rbx,rax
    0x23a05a0: mov    rdi,rsp
    0x23a05a3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23a05a8: jmp    23a05ad
    0x23a05aa: mov    rbx,rax
    0x23a05ad: lea    rdi,[rsp+0x10]
    0x23a05b2: call   1e49020 <std::__1::function<void (GameCore::District::Instance*)>::~function()@plt>
    0x23a05b7: mov    rdi,rbx
    0x23a05ba: call   1f76d40 <_Unwind_Resume@plt>
    0x23a05bf: mov    rbx,rax
    0x23a05c2: mov    rdi,rsp
    0x23a05c5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23a05ca: jmp    23a05cf
    0x23a05cc: mov    rbx,rax
    0x23a05cf: lea    rdi,[rsp+0x40]
    0x23a05d4: call   1f19840 <std::__1::function<void (GameCore::District::Instance*, bool)>::~function()@plt>
    0x23a05d9: mov    rdi,rbx
    0x23a05dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23a04f0";
}
// XP2 pending 0x23a0630
void GameEffects::Collections::TeamDistricts::OnDistrictConstructedOrDestroyed() {
    /* XP2 assembly
    0x23a0630: jmp    1e54a40 <GameEffects::Collections::SimpleCollection::Invalidate()@plt>
    */
    throw "TODO: reconstruct 0x23a0630";
}
#endif // XP2 scaffold
