
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDiplomaticActionPreference
// XP2 pending 0x2431810
GameEffects::Effects::AdjustDiplomaticActionPreference::~AdjustDiplomaticActionPreference() {
    /* XP2 assembly
    0x2431810: push   rbx
    0x2431811: mov    rbx,rdi
    0x2431814: mov    rax,QWORD PTR [rip+0x16dd905]        # 3b0f120 <vtable for GameEffects::Effects::AdjustDiplomaticActionPreference+0xd2c38>
    0x243181b: add    rax,0x10
    0x243181f: mov    QWORD PTR [rbx],rax
    0x2431822: lea    rdi,[rbx+0x10]
    0x2431826: call   1f82b10 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x243182b: mov    rdi,rbx
    0x243182e: pop    rbx
    0x243182f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2431810";
}
// XP2 pending 0x2431840
GameEffects::Effects::AdjustDiplomaticActionPreference::~AdjustDiplomaticActionPreference() {
    /* XP2 assembly
    0x2431840: push   rbx
    0x2431841: mov    rbx,rdi
    0x2431844: call   1ef31f0 <GameEffects::Effects::AdjustDiplomaticActionPreference::~AdjustDiplomaticActionPreference()@plt>
    0x2431849: mov    rdi,rbx
    0x243184c: pop    rbx
    0x243184d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431840";
}
// XP2 pending 0x24808b0
GameEffects::Effects::AdjustDiplomaticActionPreference::AdjustDiplomaticActionPreference() {
    /* XP2 assembly
    0x24808b0: push   r14
    0x24808b2: push   rbx
    0x24808b3: push   rax
    0x24808b4: mov    rbx,rdi
    0x24808b7: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24808bc: mov    rax,QWORD PTR [rip+0x168e85d]        # 3b0f120 <vtable for GameEffects::Effects::AdjustDiplomaticActionPreference+0xd2c38>
    0x24808c3: add    rax,0x10
    0x24808c7: mov    QWORD PTR [rbx],rax
    0x24808ca: lea    rdi,[rbx+0x10]
    0x24808ce: call   1e146e0 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x24808d3: add    rsp,0x8
    0x24808d7: pop    rbx
    0x24808d8: pop    r14
    0x24808da: ret
    0x24808db: mov    r14,rax
    0x24808de: mov    rdi,rbx
    0x24808e1: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24808e6: mov    rdi,r14
    0x24808e9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24808b0";
}
// XP2 pending 0x2349e90
const char * GameEffects::Effects::AdjustDiplomaticActionPreference::GetTypeName() {
    /* XP2 assembly
    0x2349e90: lea    rax,[rip+0xb4d9e0]        # 2e97877 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2147>
    0x2349e97: ret
    */
    throw "TODO: reconstruct 0x2349e90";
}
// XP2 pending 0x2349ea0
void GameEffects::Effects::AdjustDiplomaticActionPreference::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2349ea0: ret
    */
    throw "TODO: reconstruct 0x2349ea0";
}
// XP2 pending 0x2349eb0
bool GameEffects::Effects::AdjustDiplomaticActionPreference::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2349eb0: push   rbp
    0x2349eb1: push   r15
    0x2349eb3: push   r14
    0x2349eb5: push   r13
    0x2349eb7: push   r12
    0x2349eb9: push   rbx
    0x2349eba: sub    rsp,0xc8
    0x2349ec1: mov    r14,rsi
    0x2349ec4: mov    r15,rdi
    0x2349ec7: lea    rdi,[rsp+0x28]
    0x2349ecc: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x2349ed1: lea    rsi,[rip+0xbe5e47]        # 2f2fd1f <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x3ff>
    0x2349ed8: lea    rdi,[rsp+0x18]
    0x2349edd: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2349ee2: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2349ee7: mov    rsi,QWORD PTR [rsp+0x18]
    0x2349eec: mov    rdx,QWORD PTR [rsp+0x20]
    0x2349ef1: lea    rdi,[rsp+0x28]
    0x2349ef6: lea    rbx,[rsp+0x48]
    0x2349efb: mov    rcx,rax
    0x2349efe: mov    r8,rbx
    0x2349f01: call   1ec9740 <unsigned int* GameEffects::ArgumentProcessor::GetDefinitionIndices<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> const&, std::__1::array<unsigned int, 32ul>&) const@plt>
    0x2349f06: mov    r12,rax
    0x2349f09: lea    r13,[r15+0x10]
    0x2349f0d: mov    rdi,r13
    0x2349f10: call   1f36220 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2349f15: mov    esi,0x20
    0x2349f1a: mov    rdi,r13
    0x2349f1d: call   1e44ee0 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2349f22: cmp    rbx,r12
    0x2349f25: je     2349f4a
    0x2349f27: lea    rbp,[rsp+0x4]
    0x2349f2c: nop    DWORD PTR [rax+0x0]
    0x2349f30: mov    eax,DWORD PTR [rbx]
    0x2349f32: mov    DWORD PTR [rsp+0x4],eax
    0x2349f36: mov    rdi,r13
    0x2349f39: mov    rsi,rbp
    0x2349f3c: call   1eb4f10 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions&&)@plt>
    0x2349f41: add    rbx,0x4
    0x2349f45: cmp    r12,rbx
    0x2349f48: jne    2349f30
    0x2349f4a: lea    rsi,[rip+0xc3150c]        # 2f7b45d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x1fd>
    0x2349f51: lea    rdi,[rsp+0x8]
    0x2349f56: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2349f5b: mov    rsi,QWORD PTR [rsp+0x8]
    0x2349f60: mov    rdx,QWORD PTR [rsp+0x10]
    0x2349f65: lea    rdi,[rsp+0x28]
    0x2349f6a: xor    ecx,ecx
    0x2349f6c: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x2349f71: mov    BYTE PTR [r15+0x8],al
    0x2349f75: mov    rdi,QWORD PTR [r14+0x18]
    0x2349f79: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2349f7e: mov    rcx,QWORD PTR [rax]
    0x2349f81: mov    rdi,rax
    0x2349f84: call   QWORD PTR [rcx]
    0x2349f86: mov    QWORD PTR [r15+0x28],rax
    0x2349f8a: lea    rdi,[rsp+0x28]
    0x2349f8f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2349f94: mov    al,0x1
    0x2349f96: add    rsp,0xc8
    0x2349f9d: pop    rbx
    0x2349f9e: pop    r12
    0x2349fa0: pop    r13
    0x2349fa2: pop    r14
    0x2349fa4: pop    r15
    0x2349fa6: pop    rbp
    0x2349fa7: ret
    0x2349fa8: jmp    2349faa
    0x2349faa: mov    rbx,rax
    0x2349fad: lea    rdi,[rsp+0x28]
    0x2349fb2: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2349fb7: mov    rdi,rbx
    0x2349fba: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2349eb0";
}
// XP2 pending 0x2349fc0
bool GameEffects::Effects::AdjustDiplomaticActionPreference::Apply(GameEffects::PlayerReference player) {
    /* XP2 assembly
    0x2349fc0: push   rbp
    0x2349fc1: push   r15
    0x2349fc3: push   r14
    0x2349fc5: push   r13
    0x2349fc7: push   r12
    0x2349fc9: push   rbx
    0x2349fca: push   rax
    0x2349fcb: mov    r14,rsi
    0x2349fce: mov    r15,rdi
    0x2349fd1: lea    r12,[r15+0x10]
    0x2349fd5: mov    rdi,r12
    0x2349fd8: call   1fa6020 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2349fdd: mov    rbx,rax
    0x2349fe0: mov    rdi,r12
    0x2349fe3: call   1fb7b80 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2349fe8: mov    r12,rax
    0x2349feb: cmp    rbx,r12
    0x2349fee: je     234a038
    0x2349ff0: cmp    DWORD PTR [rbx],0xffffffff
    0x2349ff3: je     234a02f
    0x2349ff5: movzx  ebp,BYTE PTR [r15+0x8]
    0x2349ffa: mov    rdi,QWORD PTR [r15+0x28]
    0x2349ffe: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x234a003: mov    r13,rax
    0x234a006: mov    rdi,r14
    0x234a009: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x234a00e: mov    edx,DWORD PTR [rbx]
    0x234a010: cmp    bpl,0x0
    0x234a014: je     234a020
    0x234a016: mov    ecx,0x1
    0x234a01b: jmp    234a025
    0x234a01d: nop    DWORD PTR [rax]
    0x234a020: mov    ecx,0xffffffff
    0x234a025: mov    rdi,r13
    0x234a028: mov    esi,eax
    0x234a02a: call   1fa7df0 <GameCore::AI::Diplomatic::SetPartnerActionPreference(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions, GameCore::AI::DiplomaticPreference)@plt>
    0x234a02f: add    rbx,0x4
    0x234a033: cmp    r12,rbx
    0x234a036: jne    2349ff0
    0x234a038: mov    al,0x1
    0x234a03a: add    rsp,0x8
    0x234a03e: pop    rbx
    0x234a03f: pop    r12
    0x234a041: pop    r13
    0x234a043: pop    r14
    0x234a045: pop    r15
    0x234a047: pop    rbp
    0x234a048: ret
    */
    throw "TODO: reconstruct 0x2349fc0";
}
// XP2 pending 0x234a050
bool GameEffects::Effects::AdjustDiplomaticActionPreference::Remove(GameEffects::PlayerReference player) {
    /* XP2 assembly
    0x234a050: push   r15
    0x234a052: push   r14
    0x234a054: push   r13
    0x234a056: push   r12
    0x234a058: push   rbx
    0x234a059: mov    r14,rsi
    0x234a05c: mov    r15,rdi
    0x234a05f: lea    r12,[r15+0x10]
    0x234a063: mov    rdi,r12
    0x234a066: call   1fa6020 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x234a06b: mov    rbx,rax
    0x234a06e: mov    rdi,r12
    0x234a071: call   1fb7b80 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x234a076: mov    r12,rax
    0x234a079: cmp    rbx,r12
    0x234a07c: je     234a0b0
    0x234a07e: xchg   ax,ax
    0x234a080: cmp    DWORD PTR [rbx],0xffffffff
    0x234a083: je     234a0a7
    0x234a085: mov    rdi,QWORD PTR [r15+0x28]
    0x234a089: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x234a08e: mov    r13,rax
    0x234a091: mov    rdi,r14
    0x234a094: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x234a099: mov    edx,DWORD PTR [rbx]
    0x234a09b: xor    ecx,ecx
    0x234a09d: mov    rdi,r13
    0x234a0a0: mov    esi,eax
    0x234a0a2: call   1fa7df0 <GameCore::AI::Diplomatic::SetPartnerActionPreference(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions, GameCore::AI::DiplomaticPreference)@plt>
    0x234a0a7: add    rbx,0x4
    0x234a0ab: cmp    r12,rbx
    0x234a0ae: jne    234a080
    0x234a0b0: mov    al,0x1
    0x234a0b2: pop    rbx
    0x234a0b3: pop    r12
    0x234a0b5: pop    r13
    0x234a0b7: pop    r14
    0x234a0b9: pop    r15
    0x234a0bb: ret
    */
    throw "TODO: reconstruct 0x234a050";
}
#endif // XP2 scaffold
