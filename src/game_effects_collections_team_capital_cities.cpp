
#if 0 // XP2 scaffold
// GameEffects::Collections::TeamCapitalCities
// XP2 pending 0x2465b10
GameEffects::Collections::TeamCapitalCities::TeamCapitalCities() {
    /* XP2 assembly
    0x2465b10: push   r15
    0x2465b12: push   r14
    0x2465b14: push   rbx
    0x2465b15: mov    rbx,rdi
    0x2465b18: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x2465b1d: mov    rax,QWORD PTR [rip+0x16a3fdc]        # 3b09b00 <vtable for GameEffects::Collections::TeamCapitalCities+0xe0398>
    0x2465b24: add    rax,0x10
    0x2465b28: mov    QWORD PTR [rbx],rax
    0x2465b2b: lea    r14,[rbx+0x58]
    0x2465b2f: mov    rdi,r14
    0x2465b32: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2465b37: lea    rdi,[rbx+0x68]
    0x2465b3b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2465b40: pop    rbx
    0x2465b41: pop    r14
    0x2465b43: pop    r15
    0x2465b45: ret
    0x2465b46: mov    r15,rax
    0x2465b49: mov    rdi,r14
    0x2465b4c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2465b51: jmp    2465b56
    0x2465b53: mov    r15,rax
    0x2465b56: mov    rdi,rbx
    0x2465b59: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2465b5e: mov    rdi,r15
    0x2465b61: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2465b10";
}
// XP2 pending 0x23425a0
GameEffects::Collections::TeamCapitalCities::~TeamCapitalCities() {
    /* XP2 assembly
    0x23425a0: push   r15
    0x23425a2: push   r14
    0x23425a4: push   rbx
    0x23425a5: mov    r15,rdi
    0x23425a8: mov    rax,QWORD PTR [rip+0x17c7551]        # 3b09b00 <vtable for GameEffects::Collections::TeamCapitalCities+0xe0398>
    0x23425af: add    rax,0x10
    0x23425b3: mov    QWORD PTR [r15],rax
    0x23425b6: lea    r14,[r15+0x58]
    0x23425ba: mov    rdi,r14
    0x23425bd: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23425c2: lea    rbx,[r15+0x68]
    0x23425c6: mov    rdi,rbx
    0x23425c9: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23425ce: mov    rdi,rbx
    0x23425d1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23425d6: mov    rdi,r14
    0x23425d9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23425de: mov    rdi,r15
    0x23425e1: pop    rbx
    0x23425e2: pop    r14
    0x23425e4: pop    r15
    0x23425e6: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x23425eb: mov    rbx,rax
    0x23425ee: lea    rdi,[r15+0x68]
    0x23425f2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23425f7: mov    rdi,r14
    0x23425fa: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23425ff: mov    rdi,r15
    0x2342602: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2342607: mov    rdi,rbx
    0x234260a: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23425a0";
}
// XP2 pending 0x2342610
GameEffects::Collections::TeamCapitalCities::~TeamCapitalCities() {
    /* XP2 assembly
    0x2342610: push   rbx
    0x2342611: mov    rbx,rdi
    0x2342614: call   1ebc410 <GameEffects::Collections::TeamCapitalCities::~TeamCapitalCities()@plt>
    0x2342619: mov    rdi,rbx
    0x234261c: pop    rbx
    0x234261d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2342610";
}
// XP2 pending 0x2342630
const char * GameEffects::Collections::TeamCapitalCities::GetTypeName() {
    /* XP2 assembly
    0x2342630: lea    rax,[rip+0xb54955]        # 2e96f8c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x185c>
    0x2342637: ret
    */
    throw "TODO: reconstruct 0x2342630";
}
// XP2 pending 0x2342640
void GameEffects::Collections::TeamCapitalCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2342640: ret
    */
    throw "TODO: reconstruct 0x2342640";
}
// XP2 pending 0x2342650
bool GameEffects::Collections::TeamCapitalCities::GetItems(GameEffects::ModifierObjectReferenceList & items) {
    /* XP2 assembly
    0x2342650: push   rbp
    0x2342651: push   r15
    0x2342653: push   r14
    0x2342655: push   r13
    0x2342657: push   r12
    0x2342659: push   rbx
    0x234265a: sub    rsp,0x38
    0x234265e: mov    QWORD PTR [rsp],rsi
    0x2342662: mov    rbp,rdi
    0x2342665: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x234266a: mov    rdi,rax
    0x234266d: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x2342672: mov    rbx,rax
    0x2342675: mov    rdi,rbp
    0x2342678: call   1e47820 <GameEffects::Collections::SimpleCollection::GetOwner() const@plt>
    0x234267d: mov    rdi,QWORD PTR [rax]
    0x2342680: call   1eeba10 <GameEffects::ITeamInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ITeamInterface>()@plt>
    0x2342685: test   rax,rax
    0x2342688: je     23427fe
    0x234268e: mov    rcx,QWORD PTR [rax]
    0x2342691: mov    rdi,rax
    0x2342694: call   QWORD PTR [rcx]
    0x2342696: mov    r15d,eax
    0x2342699: mov    rdi,rbx
    0x234269c: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x23426a1: mov    esi,eax
    0x23426a3: mov    rdi,QWORD PTR [rsp]
    0x23426a7: call   1e334c0 <std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::reserve(unsigned long)@plt>
    0x23426ac: mov    rdi,rbx
    0x23426af: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23426b4: mov    rbp,rax
    0x23426b7: mov    rdi,rbx
    0x23426ba: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23426bf: mov    r12,rax
    0x23426c2: cmp    rbp,r12
    0x23426c5: je     23427fe
    0x23426cb: mov    rax,QWORD PTR [rsp]
    0x23426cf: lea    rax,[rax+0x10]
    0x23426d3: mov    QWORD PTR [rsp+0x18],rax
    0x23426d8: lea    r13,[rsp+0x30]
    0x23426dd: lea    r14,[rsp+0x20]
    0x23426e2: mov    DWORD PTR [rsp+0xc],r15d
    0x23426e7: mov    QWORD PTR [rsp+0x10],r12
    0x23426ec: nop    DWORD PTR [rax+0x0]
    0x23426f0: mov    rbx,QWORD PTR [rbp+0x0]
    0x23426f4: mov    rdi,rbx
    0x23426f7: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x23426fc: test   al,al
    0x23426fe: je     23427f1
    0x2342704: mov    rdi,rbx
    0x2342707: call   1eb03c0 <GameCore::Player::Instance::GetTeam() const@plt>
    0x234270c: cmp    eax,r15d
    0x234270f: jne    23427f1
    0x2342715: mov    rdi,rbx
    0x2342718: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x234271d: mov    r12,rax
    0x2342720: mov    rdi,r12
    0x2342723: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x2342728: mov    QWORD PTR [rsp+0x30],rax
    0x234272d: mov    rdi,r12
    0x2342730: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x2342735: mov    QWORD PTR [rsp+0x20],rax
    0x234273a: mov    rdi,r13
    0x234273d: mov    rsi,r14
    0x2342740: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2342745: test   al,al
    0x2342747: mov    rbx,QWORD PTR [rsp]
    0x234274b: je     23427e7
    0x2342751: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2342760: mov    rdi,r13
    0x2342763: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2342768: mov    r15,rax
    0x234276b: mov    rdi,r15
    0x234276e: call   1ef4ec0 <GameCore::City::Instance::IsCapital() const@plt>
    0x2342773: test   al,al
    0x2342775: je     23427bf
    0x2342777: mov    rdi,r15
    0x234277a: call   1f5df80 <GameCore::City::CInstance::IsDelayedDeath() const@plt>
    0x234277f: test   al,al
    0x2342781: jne    23427bf
    0x2342783: mov    rdi,r14
    0x2342786: mov    rsi,r15
    0x2342789: call   1e19f20 <GameEffects::MakeObject(GameCore::City::Instance const*)@plt>
    0x234278e: mov    rsi,QWORD PTR [rbx+0x8]
    0x2342792: cmp    rsi,QWORD PTR [rbx+0x10]
    0x2342796: jae    23427ac
    0x2342798: mov    rdi,QWORD PTR [rsp+0x18]
    0x234279d: mov    rdx,r14
    0x23427a0: call   1e618d0 <void GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> >::construct<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IModifierObject> >(std::__1::shared_ptr<GameEffects::IModifierObject>*, std::__1::shared_ptr<GameEffects::IModifierObject>&&)@plt>
    0x23427a5: add    QWORD PTR [rbx+0x8],0x10
    0x23427aa: jmp    23427b7
    0x23427ac: mov    rdi,rbx
    0x23427af: mov    rsi,r14
    0x23427b2: call   1edeb50 <void std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::__emplace_back_slow_path<std::__1::shared_ptr<GameEffects::IModifierObject> >(std::__1::shared_ptr<GameEffects::IModifierObject>&&)@plt>
    0x23427b7: mov    rdi,r14
    0x23427ba: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23427bf: mov    rdi,r13
    0x23427c2: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x23427c7: mov    rdi,r12
    0x23427ca: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x23427cf: mov    QWORD PTR [rsp+0x20],rax
    0x23427d4: mov    rdi,r13
    0x23427d7: mov    rsi,r14
    0x23427da: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x23427df: test   al,al
    0x23427e1: jne    2342760
    0x23427e7: mov    r15d,DWORD PTR [rsp+0xc]
    0x23427ec: mov    r12,QWORD PTR [rsp+0x10]
    0x23427f1: add    rbp,0x8
    0x23427f5: cmp    rbp,r12
    0x23427f8: jne    23426f0
    0x23427fe: mov    al,0x1
    0x2342800: add    rsp,0x38
    0x2342804: pop    rbx
    0x2342805: pop    r12
    0x2342807: pop    r13
    0x2342809: pop    r14
    0x234280b: pop    r15
    0x234280d: pop    rbp
    0x234280e: ret
    0x234280f: mov    rbx,rax
    0x2342812: lea    rdi,[rsp+0x20]
    0x2342817: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x234281c: mov    rdi,rbx
    0x234281f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2342650";
}
// XP2 pending 0x2342830
bool GameEffects::Collections::TeamCapitalCities::OnInitialize(const GameEffects::CollectionParameters & parameters) {
    /* XP2 assembly
    0x2342830: push   r15
    0x2342832: push   r14
    0x2342834: push   r12
    0x2342836: push   rbx
    0x2342837: sub    rsp,0x78
    0x234283b: mov    rbx,rdi
    0x234283e: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x2342843: mov    r14,rax
    0x2342846: lea    r15,[r14+0x408]
    0x234284d: lea    r12,[rsp+0x40]
    0x2342852: mov    rdi,r12
    0x2342855: mov    rsi,rbx
    0x2342858: call   2342930 <std::__1::function<void (GameCore::City::Instance const*)>::function<GameEffects::Collections::TeamCapitalCities::OnInitialize(GameEffects::CollectionParameters const&)::$_58, void>(GameEffects::Collections::TeamCapitalCities::OnInitialize(GameEffects::CollectionParameters const&)::$_58)>
    0x234285d: mov    rdi,rsp
    0x2342860: mov    rsi,r15
    0x2342863: mov    rdx,r12
    0x2342866: call   1e8b960 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance const*)>)@plt>
    0x234286b: lea    rdi,[rbx+0x58]
    0x234286f: mov    rsi,rsp
    0x2342872: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2342877: mov    rdi,rsp
    0x234287a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x234287f: lea    rdi,[rsp+0x40]
    0x2342884: call   1ec1060 <std::__1::function<void (GameCore::City::Instance const*)>::~function()@plt>
    0x2342889: add    r14,0x900
    0x2342890: lea    r15,[rsp+0x10]
    0x2342895: mov    rdi,r15
    0x2342898: mov    rsi,rbx
    0x234289b: call   2342950 <std::__1::function<void (GameCore::Player::Instance*)>::function<GameEffects::Collections::TeamCapitalCities::OnInitialize(GameEffects::CollectionParameters const&)::$_59, void>(GameEffects::Collections::TeamCapitalCities::OnInitialize(GameEffects::CollectionParameters const&)::$_59)>
    0x23428a0: mov    rdi,rsp
    0x23428a3: mov    rsi,r14
    0x23428a6: mov    rdx,r15
    0x23428a9: call   1f5dc00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*)>)@plt>
    0x23428ae: add    rbx,0x68
    0x23428b2: mov    rsi,rsp
    0x23428b5: mov    rdi,rbx
    0x23428b8: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x23428bd: mov    rdi,rsp
    0x23428c0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23428c5: lea    rdi,[rsp+0x10]
    0x23428ca: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x23428cf: mov    al,0x1
    0x23428d1: add    rsp,0x78
    0x23428d5: pop    rbx
    0x23428d6: pop    r12
    0x23428d8: pop    r14
    0x23428da: pop    r15
    0x23428dc: ret
    0x23428dd: mov    rbx,rax
    0x23428e0: mov    rdi,rsp
    0x23428e3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23428e8: jmp    23428ed
    0x23428ea: mov    rbx,rax
    0x23428ed: lea    rdi,[rsp+0x10]
    0x23428f2: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x23428f7: mov    rdi,rbx
    0x23428fa: call   1f76d40 <_Unwind_Resume@plt>
    0x23428ff: mov    rbx,rax
    0x2342902: mov    rdi,rsp
    0x2342905: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x234290a: jmp    234290f
    0x234290c: mov    rbx,rax
    0x234290f: lea    rdi,[rsp+0x40]
    0x2342914: call   1ec1060 <std::__1::function<void (GameCore::City::Instance const*)>::~function()@plt>
    0x2342919: mov    rdi,rbx
    0x234291c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2342830";
}
// XP2 pending 0x2342970
void GameEffects::Collections::TeamCapitalCities::OnPlayerCapitalCityChanged() {
    /* XP2 assembly
    0x2342970: jmp    1e54a40 <GameEffects::Collections::SimpleCollection::Invalidate()@plt>
    */
    throw "TODO: reconstruct 0x2342970";
}
// XP2 pending 0x2342980
void GameEffects::Collections::TeamCapitalCities::OnPlayerRemovedFromGame() {
    /* XP2 assembly
    0x2342980: jmp    1e54a40 <GameEffects::Collections::SimpleCollection::Invalidate()@plt>
    */
    throw "TODO: reconstruct 0x2342980";
}
#endif // XP2 scaffold
