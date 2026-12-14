
#if 0 // XP2 scaffold
// GameEffects::Collections::AllTeams
// XP2 pending 0x245a630
GameEffects::Collections::AllTeams::AllTeams() {
    /* XP2 assembly
    0x245a630: push   r15
    0x245a632: push   r14
    0x245a634: push   r12
    0x245a636: push   rbx
    0x245a637: push   rax
    0x245a638: mov    rbx,rdi
    0x245a63b: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x245a640: mov    rax,QWORD PTR [rip+0x16b4801]        # 3b0ee48 <vtable for GameEffects::Collections::AllTeams+0xe5f50>
    0x245a647: add    rax,0x10
    0x245a64b: mov    QWORD PTR [rbx],rax
    0x245a64e: lea    r14,[rbx+0x58]
    0x245a652: mov    rdi,r14
    0x245a655: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x245a65a: lea    r12,[rbx+0x68]
    0x245a65e: mov    rdi,r12
    0x245a661: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x245a666: lea    rdi,[rbx+0x78]
    0x245a66a: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x245a66f: add    rsp,0x8
    0x245a673: pop    rbx
    0x245a674: pop    r12
    0x245a676: pop    r14
    0x245a678: pop    r15
    0x245a67a: ret
    0x245a67b: mov    r15,rax
    0x245a67e: mov    rdi,r12
    0x245a681: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x245a686: jmp    245a68b
    0x245a688: mov    r15,rax
    0x245a68b: mov    rdi,r14
    0x245a68e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x245a693: jmp    245a698
    0x245a695: mov    r15,rax
    0x245a698: mov    rdi,rbx
    0x245a69b: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x245a6a0: mov    rdi,r15
    0x245a6a3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x245a630";
}
// XP2 pending 0x233ed60
GameEffects::Collections::AllTeams::~AllTeams() {
    /* XP2 assembly
    0x233ed60: push   r15
    0x233ed62: push   r14
    0x233ed64: push   r12
    0x233ed66: push   rbx
    0x233ed67: push   rax
    0x233ed68: mov    r12,rdi
    0x233ed6b: mov    rax,QWORD PTR [rip+0x17d00d6]        # 3b0ee48 <vtable for GameEffects::Collections::AllTeams+0xe5f50>
    0x233ed72: add    rax,0x10
    0x233ed76: mov    QWORD PTR [r12],rax
    0x233ed7a: lea    r14,[r12+0x68]
    0x233ed7f: mov    rdi,r14
    0x233ed82: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x233ed87: lea    r15,[r12+0x58]
    0x233ed8c: mov    rdi,r15
    0x233ed8f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x233ed94: lea    rbx,[r12+0x78]
    0x233ed99: mov    rdi,rbx
    0x233ed9c: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x233eda1: mov    rdi,rbx
    0x233eda4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233eda9: mov    rdi,r14
    0x233edac: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233edb1: mov    rdi,r15
    0x233edb4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233edb9: mov    rdi,r12
    0x233edbc: add    rsp,0x8
    0x233edc0: pop    rbx
    0x233edc1: pop    r12
    0x233edc3: pop    r14
    0x233edc5: pop    r15
    0x233edc7: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x233edcc: mov    rbx,rax
    0x233edcf: lea    rdi,[r12+0x78]
    0x233edd4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233edd9: mov    rdi,r14
    0x233eddc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233ede1: lea    rdi,[r12+0x58]
    0x233ede6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233edeb: mov    rdi,r12
    0x233edee: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x233edf3: mov    rdi,rbx
    0x233edf6: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x233ed60";
}
// XP2 pending 0x233ee00
GameEffects::Collections::AllTeams::~AllTeams() {
    /* XP2 assembly
    0x233ee00: push   rbx
    0x233ee01: mov    rbx,rdi
    0x233ee04: call   1e12860 <GameEffects::Collections::AllTeams::~AllTeams()@plt>
    0x233ee09: mov    rdi,rbx
    0x233ee0c: pop    rbx
    0x233ee0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x233ee00";
}
// XP2 pending 0x233ee20
const char * GameEffects::Collections::AllTeams::GetTypeName() {
    /* XP2 assembly
    0x233ee20: lea    rax,[rip+0xb57e1b]        # 2e96c42 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1512>
    0x233ee27: ret
    */
    throw "TODO: reconstruct 0x233ee20";
}
// XP2 pending 0x233ee30
void GameEffects::Collections::AllTeams::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x233ee30: ret
    */
    throw "TODO: reconstruct 0x233ee30";
}
// XP2 pending 0x233ee40
bool GameEffects::Collections::AllTeams::GetItems(GameEffects::ModifierObjectReferenceList & items) {
    /* XP2 assembly
    0x233ee40: push   rbp
    0x233ee41: push   r15
    0x233ee43: push   r14
    0x233ee45: push   r13
    0x233ee47: push   r12
    0x233ee49: push   rbx
    0x233ee4a: sub    rsp,0x18
    0x233ee4e: mov    r14,rsi
    0x233ee51: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x233ee56: mov    rdi,rax
    0x233ee59: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x233ee5e: mov    rbp,rax
    0x233ee61: mov    rdi,rbp
    0x233ee64: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x233ee69: mov    esi,eax
    0x233ee6b: mov    rdi,r14
    0x233ee6e: call   1e334c0 <std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::reserve(unsigned long)@plt>
    0x233ee73: mov    rdi,rbp
    0x233ee76: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x233ee7b: mov    rbx,rax
    0x233ee7e: mov    rdi,rbp
    0x233ee81: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x233ee86: mov    r15,rax
    0x233ee89: cmp    rbx,r15
    0x233ee8c: je     233eefc
    0x233ee8e: lea    r12,[r14+0x10]
    0x233ee92: lea    r13,[rsp+0x8]
    0x233ee97: nop    WORD PTR [rax+rax*1+0x0]
    0x233eea0: mov    rbp,QWORD PTR [rbx]
    0x233eea3: mov    rdi,rbp
    0x233eea6: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x233eeab: test   al,al
    0x233eead: je     233eef3
    0x233eeaf: mov    rdi,rbp
    0x233eeb2: call   1eb03c0 <GameCore::Player::Instance::GetTeam() const@plt>
    0x233eeb7: mov    rdi,r13
    0x233eeba: mov    esi,eax
    0x233eebc: call   1ea9cc0 <GameEffects::MakeObject(GameCore::TeamTypes)@plt>
    0x233eec1: mov    rsi,QWORD PTR [r14+0x8]
    0x233eec5: cmp    rsi,QWORD PTR [r14+0x10]
    0x233eec9: jae    233eee0
    0x233eecb: mov    rdi,r12
    0x233eece: mov    rdx,r13
    0x233eed1: call   1e618d0 <void GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> >::construct<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IModifierObject> >(std::__1::shared_ptr<GameEffects::IModifierObject>*, std::__1::shared_ptr<GameEffects::IModifierObject>&&)@plt>
    0x233eed6: add    QWORD PTR [r14+0x8],0x10
    0x233eedb: jmp    233eeeb
    0x233eedd: nop    DWORD PTR [rax]
    0x233eee0: mov    rdi,r14
    0x233eee3: mov    rsi,r13
    0x233eee6: call   1edeb50 <void std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::__emplace_back_slow_path<std::__1::shared_ptr<GameEffects::IModifierObject> >(std::__1::shared_ptr<GameEffects::IModifierObject>&&)@plt>
    0x233eeeb: mov    rdi,r13
    0x233eeee: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233eef3: add    rbx,0x8
    0x233eef7: cmp    r15,rbx
    0x233eefa: jne    233eea0
    0x233eefc: mov    rdi,QWORD PTR [r14]
    0x233eeff: mov    rsi,QWORD PTR [r14+0x8]
    0x233ef03: call   1e25730 <std::__1::__wrap_iter<std::__1::shared_ptr<GameEffects::IModifierObject>*> std::__1::unique<std::__1::__wrap_iter<std::__1::shared_ptr<GameEffects::IModifierObject>*>, std::__1::__equal_to<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IModifierObject> > >(std::__1::__wrap_iter<std::__1::shared_ptr<GameEffects::IModifierObject>*>, std::__1::__wrap_iter<std::__1::shared_ptr<GameEffects::IModifierObject>*>, std::__1::__equal_to<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IModifierObject> >)@plt>
    0x233ef08: mov    rdx,QWORD PTR [r14+0x8]
    0x233ef0c: mov    rdi,r14
    0x233ef0f: mov    rsi,rax
    0x233ef12: call   1f8ac60 <std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::erase(std::__1::__wrap_iter<std::__1::shared_ptr<GameEffects::IModifierObject> const*>, std::__1::__wrap_iter<std::__1::shared_ptr<GameEffects::IModifierObject> const*>)@plt>
    0x233ef17: mov    al,0x1
    0x233ef19: add    rsp,0x18
    0x233ef1d: pop    rbx
    0x233ef1e: pop    r12
    0x233ef20: pop    r13
    0x233ef22: pop    r14
    0x233ef24: pop    r15
    0x233ef26: pop    rbp
    0x233ef27: ret
    0x233ef28: mov    rbx,rax
    0x233ef2b: lea    rdi,[rsp+0x8]
    0x233ef30: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233ef35: mov    rdi,rbx
    0x233ef38: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x233ee40";
}
// XP2 pending 0x233ef60
bool GameEffects::Collections::AllTeams::OnInitialize(const GameEffects::CollectionParameters & parameters) {
    /* XP2 assembly
    0x233ef60: push   r15
    0x233ef62: push   r14
    0x233ef64: push   r12
    0x233ef66: push   rbx
    0x233ef67: sub    rsp,0xa8
    0x233ef6e: mov    rbx,rdi
    0x233ef71: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x233ef76: mov    r14,rax
    0x233ef79: lea    r15,[r14+0x900]
    0x233ef80: lea    r12,[rsp+0x70]
    0x233ef85: mov    rdi,r12
    0x233ef88: mov    rsi,rbx
    0x233ef8b: call   233f0c0 <std::__1::function<void (GameCore::Player::Instance*)>::function<GameEffects::Collections::AllTeams::OnInitialize(GameEffects::CollectionParameters const&)::$_34, void>(GameEffects::Collections::AllTeams::OnInitialize(GameEffects::CollectionParameters const&)::$_34)>
    0x233ef90: mov    rdi,rsp
    0x233ef93: mov    rsi,r15
    0x233ef96: mov    rdx,r12
    0x233ef99: call   1f5dc00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*)>)@plt>
    0x233ef9e: lea    rdi,[rbx+0x68]
    0x233efa2: mov    rsi,rsp
    0x233efa5: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x233efaa: mov    rdi,rsp
    0x233efad: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233efb2: lea    rdi,[rsp+0x70]
    0x233efb7: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x233efbc: lea    r15,[r14+0x8e8]
    0x233efc3: lea    r12,[rsp+0x40]
    0x233efc8: mov    rdi,r12
    0x233efcb: mov    rsi,rbx
    0x233efce: call   233f0c0 <std::__1::function<void (GameCore::Player::Instance*)>::function<GameEffects::Collections::AllTeams::OnInitialize(GameEffects::CollectionParameters const&)::$_34, void>(GameEffects::Collections::AllTeams::OnInitialize(GameEffects::CollectionParameters const&)::$_34)>
    0x233efd3: mov    rdi,rsp
    0x233efd6: mov    rsi,r15
    0x233efd9: mov    rdx,r12
    0x233efdc: call   1f5dc00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*)>)@plt>
    0x233efe1: lea    rdi,[rbx+0x58]
    0x233efe5: mov    rsi,rsp
    0x233efe8: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x233efed: mov    rdi,rsp
    0x233eff0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233eff5: lea    rdi,[rsp+0x40]
    0x233effa: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x233efff: add    r14,0x918
    0x233f006: lea    r15,[rsp+0x10]
    0x233f00b: mov    rdi,r15
    0x233f00e: mov    rsi,rbx
    0x233f011: call   233f0e0 <std::__1::function<void (GameCore::Player::Instance const*)>::function<GameEffects::Collections::AllTeams::OnInitialize(GameEffects::CollectionParameters const&)::$_34, void>(GameEffects::Collections::AllTeams::OnInitialize(GameEffects::CollectionParameters const&)::$_34)>
    0x233f016: mov    rdi,rsp
    0x233f019: mov    rsi,r14
    0x233f01c: mov    rdx,r15
    0x233f01f: call   1f20f30 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance const*)>)@plt>
    0x233f024: add    rbx,0x78
    0x233f028: mov    rsi,rsp
    0x233f02b: mov    rdi,rbx
    0x233f02e: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x233f033: mov    rdi,rsp
    0x233f036: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233f03b: lea    rdi,[rsp+0x10]
    0x233f040: call   1e43e30 <std::__1::function<void (GameCore::Player::Instance const*)>::~function()@plt>
    0x233f045: mov    al,0x1
    0x233f047: add    rsp,0xa8
    0x233f04e: pop    rbx
    0x233f04f: pop    r12
    0x233f051: pop    r14
    0x233f053: pop    r15
    0x233f055: ret
    0x233f056: mov    rbx,rax
    0x233f059: mov    rdi,rsp
    0x233f05c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233f061: jmp    233f066
    0x233f063: mov    rbx,rax
    0x233f066: lea    rdi,[rsp+0x10]
    0x233f06b: call   1e43e30 <std::__1::function<void (GameCore::Player::Instance const*)>::~function()@plt>
    0x233f070: mov    rdi,rbx
    0x233f073: call   1f76d40 <_Unwind_Resume@plt>
    0x233f078: mov    rbx,rax
    0x233f07b: mov    rdi,rsp
    0x233f07e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233f083: jmp    233f088
    0x233f085: mov    rbx,rax
    0x233f088: lea    rdi,[rsp+0x40]
    0x233f08d: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x233f092: mov    rdi,rbx
    0x233f095: call   1f76d40 <_Unwind_Resume@plt>
    0x233f09a: mov    rbx,rax
    0x233f09d: mov    rdi,rsp
    0x233f0a0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233f0a5: jmp    233f0aa
    0x233f0a7: mov    rbx,rax
    0x233f0aa: lea    rdi,[rsp+0x70]
    0x233f0af: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x233f0b4: mov    rdi,rbx
    0x233f0b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x233ef60";
}
// XP2 pending 0x233f100
void GameEffects::Collections::AllTeams::OnPlayerRemovedFromOrAddedToGame() {
    /* XP2 assembly
    0x233f100: jmp    1e54a40 <GameEffects::Collections::SimpleCollection::Invalidate()@plt>
    */
    throw "TODO: reconstruct 0x233f100";
}
#endif // XP2 scaffold
