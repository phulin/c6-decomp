
#if 0 // XP2 scaffold
// GameEffects::Effects::GrantStrengthPerAdjacentUnitType
// XP2 pending 0x24ef4c0
GameEffects::Effects::GrantStrengthPerAdjacentUnitType::GrantStrengthPerAdjacentUnitType() {
    /* XP2 assembly
    0x24ef4c0: push   rbx
    0x24ef4c1: mov    rbx,rdi
    0x24ef4c4: call   1efb440 <GameEffects::IModifierEffect::IModifierEffect()@plt>
    0x24ef4c9: mov    rax,QWORD PTR [rip+0x161af90]        # 3b0a460 <vtable for GameEffects::Effects::GrantStrengthPerAdjacentUnitType+0xc10b8>
    0x24ef4d0: add    rax,0x10
    0x24ef4d4: mov    QWORD PTR [rbx],rax
    0x24ef4d7: xorps  xmm0,xmm0
    0x24ef4da: movups XMMWORD PTR [rbx+0x20],xmm0
    0x24ef4de: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24ef4e2: mov    QWORD PTR [rbx+0x30],0x0
    0x24ef4ea: pop    rbx
    0x24ef4eb: ret
    */
    throw "TODO: reconstruct 0x24ef4c0";
}
// XP2 pending 0x24348b0
GameEffects::Effects::GrantStrengthPerAdjacentUnitType::~GrantStrengthPerAdjacentUnitType() {
    /* XP2 assembly
    0x24348b0: push   rbx
    0x24348b1: mov    rbx,rdi
    0x24348b4: mov    rax,QWORD PTR [rip+0x16d5ba5]        # 3b0a460 <vtable for GameEffects::Effects::GrantStrengthPerAdjacentUnitType+0xc10b8>
    0x24348bb: add    rax,0x10
    0x24348bf: mov    QWORD PTR [rbx],rax
    0x24348c2: lea    rdi,[rbx+0x28]
    0x24348c6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x24348cb: add    rbx,0x10
    0x24348cf: mov    rdi,rbx
    0x24348d2: pop    rbx
    0x24348d3: jmp    1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    */
    throw "TODO: reconstruct 0x24348b0";
}
// XP2 pending 0x24348e0
GameEffects::Effects::GrantStrengthPerAdjacentUnitType::~GrantStrengthPerAdjacentUnitType() {
    /* XP2 assembly
    0x24348e0: push   rbx
    0x24348e1: mov    rbx,rdi
    0x24348e4: call   1e8dd10 <GameEffects::Effects::GrantStrengthPerAdjacentUnitType::~GrantStrengthPerAdjacentUnitType()@plt>
    0x24348e9: mov    rdi,rbx
    0x24348ec: pop    rbx
    0x24348ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24348e0";
}
// XP2 pending 0x236d290
const char * GameEffects::Effects::GrantStrengthPerAdjacentUnitType::GetTypeName() {
    /* XP2 assembly
    0x236d290: lea    rax,[rip+0xb2df90]        # 2e9b227 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5af7>
    0x236d297: ret
    */
    throw "TODO: reconstruct 0x236d290";
}
// XP2 pending 0x236d2a0
void GameEffects::Effects::GrantStrengthPerAdjacentUnitType::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236d2a0: ret
    */
    throw "TODO: reconstruct 0x236d2a0";
}
// XP2 pending 0x236d2b0
bool GameEffects::Effects::GrantStrengthPerAdjacentUnitType::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x236d2b0: push   r14
    0x236d2b2: push   rbx
    0x236d2b3: sub    rsp,0x58
    0x236d2b7: mov    rbx,rsi
    0x236d2ba: mov    r14,rdi
    0x236d2bd: mov    rax,QWORD PTR [rbx+0x18]
    0x236d2c1: mov    QWORD PTR [rsp+0x18],rax
    0x236d2c6: mov    rcx,QWORD PTR [rbx+0x20]
    0x236d2ca: mov    QWORD PTR [rsp+0x20],rcx
    0x236d2cf: test   rcx,rcx
    0x236d2d2: je     236d2dd
    0x236d2d4: lock add QWORD PTR [rcx+0x8],0x1
    0x236d2dd: mov    rcx,QWORD PTR [r14+0x28]
    0x236d2e1: mov    QWORD PTR [rsp+0x18],rcx
    0x236d2e6: mov    QWORD PTR [r14+0x28],rax
    0x236d2ea: mov    rax,QWORD PTR [rsp+0x20]
    0x236d2ef: mov    rcx,QWORD PTR [r14+0x30]
    0x236d2f3: mov    QWORD PTR [rsp+0x20],rcx
    0x236d2f8: mov    QWORD PTR [r14+0x30],rax
    0x236d2fc: lea    rdi,[rsp+0x18]
    0x236d301: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x236d306: lea    rdi,[rsp+0x18]
    0x236d30b: mov    rsi,rbx
    0x236d30e: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x236d313: mov    rax,QWORD PTR [rbx]
    0x236d316: mov    QWORD PTR [r14+0x8],rax
    0x236d31a: mov    rdi,QWORD PTR [rbx+0x8]
    0x236d31e: mov    rax,QWORD PTR [rdi]
    0x236d321: call   QWORD PTR [rax+0x10]
    0x236d324: lea    rdi,[r14+0x10]
    0x236d328: mov    rsi,rax
    0x236d32b: call   1f368f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::operator=(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x236d330: lea    rsi,[rip+0xb2b87f]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x236d337: lea    rdi,[rsp+0x48]
    0x236d33c: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x236d341: lea    rdi,[rsp+0x8]
    0x236d346: xor    esi,esi
    0x236d348: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x236d34d: mov    rdx,QWORD PTR [rsp+0x48]
    0x236d352: mov    rcx,QWORD PTR [rsp+0x50]
    0x236d357: lea    rdi,[rsp+0x10]
    0x236d35c: lea    rsi,[rsp+0x18]
    0x236d361: lea    r8,[rsp+0x8]
    0x236d366: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x236d36b: lea    rdi,[rsp+0x10]
    0x236d370: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x236d375: mov    DWORD PTR [r14+0x38],eax
    0x236d379: lea    rsi,[rip+0xb9c6fa]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x236d380: lea    rdi,[rsp+0x38]
    0x236d385: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x236d38a: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x236d38f: mov    rsi,QWORD PTR [rsp+0x38]
    0x236d394: mov    rdx,QWORD PTR [rsp+0x40]
    0x236d399: lea    rdi,[rsp+0x18]
    0x236d39e: mov    r8d,0xffffffff
    0x236d3a4: mov    rcx,rax
    0x236d3a7: call   1eb2a90 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, unsigned int) const@plt>
    0x236d3ac: mov    DWORD PTR [r14+0x40],eax
    0x236d3b0: lea    rdi,[rsp+0x18]
    0x236d3b5: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x236d3ba: mov    al,0x1
    0x236d3bc: add    rsp,0x58
    0x236d3c0: pop    rbx
    0x236d3c1: pop    r14
    0x236d3c3: ret
    0x236d3c4: jmp    236d3c8
    0x236d3c6: jmp    236d3c8
    0x236d3c8: mov    rbx,rax
    0x236d3cb: lea    rdi,[rsp+0x18]
    0x236d3d0: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x236d3d5: mov    rdi,rbx
    0x236d3d8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x236d2b0";
}
// XP2 pending 0x236d3e0
void GameEffects::Effects::GrantStrengthPerAdjacentUnitType::AttachModifier(int modifierId) {
    /* XP2 assembly
    0x236d3e0: ret
    */
    throw "TODO: reconstruct 0x236d3e0";
}
// XP2 pending 0x236d3f0
void GameEffects::Effects::GrantStrengthPerAdjacentUnitType::DetachModifier(int modifierId) {
    /* XP2 assembly
    0x236d3f0: ret
    */
    throw "TODO: reconstruct 0x236d3f0";
}
// XP2 pending 0x236d400
void GameEffects::Effects::GrantStrengthPerAdjacentUnitType::BeforeUpdate(int modifierId) {
    /* XP2 assembly
    0x236d400: ret
    */
    throw "TODO: reconstruct 0x236d400";
}
// XP2 pending 0x236d410
void GameEffects::Effects::GrantStrengthPerAdjacentUnitType::AfterUpdate(int modifierId) {
    /* XP2 assembly
    0x236d410: ret
    */
    throw "TODO: reconstruct 0x236d410";
}
// XP2 pending 0x236d420
bool GameEffects::Effects::GrantStrengthPerAdjacentUnitType::Apply(const GameEffects::ModifierObjectReference & object, int modifierId) {
    /* XP2 assembly
    0x236d420: push   rbp
    0x236d421: push   r15
    0x236d423: push   r14
    0x236d425: push   r13
    0x236d427: push   r12
    0x236d429: push   rbx
    0x236d42a: sub    rsp,0x48
    0x236d42e: mov    rbp,rsi
    0x236d431: mov    QWORD PTR [rsp+0x8],rdi
    0x236d436: mov    rdi,QWORD PTR [rdi+0x28]
    0x236d43a: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x236d43f: mov    rbx,rax
    0x236d442: mov    rdi,QWORD PTR [rbp+0x0]
    0x236d446: call   1e833a0 <GameEffects::IProposedCombatInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IProposedCombatInterface>()@plt>
    0x236d44b: mov    rbp,rax
    0x236d44e: xor    eax,eax
    0x236d450: test   rbx,rbx
    0x236d453: je     236d647
    0x236d459: test   rbp,rbp
    0x236d45c: je     236d647
    0x236d462: mov    rax,QWORD PTR [rbx]
    0x236d465: mov    rdi,rbx
    0x236d468: call   QWORD PTR [rax+0x8]
    0x236d46b: mov    rbx,rax
    0x236d46e: mov    rax,QWORD PTR [rbp+0x0]
    0x236d472: mov    rdi,rbp
    0x236d475: call   QWORD PTR [rax]
    0x236d477: mov    rbp,rax
    0x236d47a: lea    r14,[rsp+0x18]
    0x236d47f: mov    rdi,r14
    0x236d482: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x236d487: mov    rdi,rbx
    0x236d48a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x236d48f: mov    rdi,rbp
    0x236d492: mov    esi,eax
    0x236d494: call   1ebef70 <GameEffects::ProposedCombat::PlayerIsAttacking(GameCore::PlayerTypes) const@plt>
    0x236d499: lea    rcx,[rbp+0x10]
    0x236d49d: test   al,al
    0x236d49f: cmovne rcx,rbp
    0x236d4a3: mov    rdi,QWORD PTR [rcx]
    0x236d4a6: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x236d4ab: mov    rax,QWORD PTR [rax]
    0x236d4ae: mov    QWORD PTR [rsp+0x18],rax
    0x236d4b3: mov    rdi,r14
    0x236d4b6: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x236d4bb: test   al,al
    0x236d4bd: je     236d645
    0x236d4c3: mov    QWORD PTR [rsp+0x20],rbp
    0x236d4c8: mov    QWORD PTR [rsp+0x10],rbx
    0x236d4cd: xor    r12d,r12d
    0x236d4d0: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x236d4d5: mov    QWORD PTR [rsp+0x28],rax
    0x236d4da: xor    ebx,ebx
    0x236d4dc: nop    DWORD PTR [rax+0x0]
    0x236d4e0: mov    rdi,QWORD PTR [rsp+0x28]
    0x236d4e5: lea    rsi,[rsp+0x18]
    0x236d4ea: mov    edx,ebx
    0x236d4ec: call   1e57500 <GameCore::Map::IInstance::GetAdjacentPlot(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x236d4f1: mov    QWORD PTR [rsp+0x38],rax
    0x236d4f6: test   rax,rax
    0x236d4f9: mov    DWORD PTR [rsp+0x4],ebx
    0x236d4fd: je     236d60a
    0x236d503: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x236d508: mov    rcx,QWORD PTR [rax]
    0x236d50b: mov    rdi,rax
    0x236d50e: call   QWORD PTR [rcx+0xc0]
    0x236d514: mov    rbp,rax
    0x236d517: mov    rdi,rbp
    0x236d51a: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x236d51f: test   eax,eax
    0x236d521: jle    236d60a
    0x236d527: xor    r15d,r15d
    0x236d52a: mov    QWORD PTR [rsp+0x30],rbp
    0x236d52f: nop
    0x236d530: lea    rbx,[rsp+0x40]
    0x236d535: mov    rdi,rbx
    0x236d538: mov    rsi,QWORD PTR [rsp+0x38]
    0x236d53d: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x236d542: mov    rdi,rbp
    0x236d545: mov    rsi,rbx
    0x236d548: mov    edx,r15d
    0x236d54b: call   1f934b0 <GameCore::Map::UnitContainer::GetUnitsByIndex(GameCore::PlotCoord const&, int) const@plt>
    0x236d550: mov    rbp,rax
    0x236d553: mov    rdi,rbp
    0x236d556: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x236d55b: mov    r13,rax
    0x236d55e: jmp    236d564
    0x236d560: add    r13,0x8
    0x236d564: mov    rdi,rbp
    0x236d567: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x236d56c: cmp    r13,rax
    0x236d56f: je     236d5f0
    0x236d571: mov    rdi,r13
    0x236d574: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x236d579: test   al,al
    0x236d57b: je     236d560
    0x236d57d: mov    rdi,r13
    0x236d580: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x236d585: mov    edi,eax
    0x236d587: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x236d58c: mov    rdi,rax
    0x236d58f: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x236d594: mov    rbx,rax
    0x236d597: mov    rdi,r13
    0x236d59a: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x236d59f: mov    rdi,rbx
    0x236d5a2: mov    esi,eax
    0x236d5a4: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x236d5a9: mov    r14,rax
    0x236d5ac: test   r14,r14
    0x236d5af: je     236d560
    0x236d5b1: mov    rdi,r14
    0x236d5b4: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x236d5b9: mov    ebx,eax
    0x236d5bb: mov    rdi,QWORD PTR [rsp+0x10]
    0x236d5c0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x236d5c5: cmp    ebx,eax
    0x236d5c7: jne    236d560
    0x236d5c9: mov    rdi,r14
    0x236d5cc: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x236d5d1: xor    ecx,ecx
    0x236d5d3: mov    rdx,QWORD PTR [rsp+0x8]
    0x236d5d8: cmp    eax,DWORD PTR [rdx+0x40]
    0x236d5db: sete   cl
    0x236d5de: add    r12d,ecx
    0x236d5e1: jmp    236d560
    0x236d5e6: cs nop WORD PTR [rax+rax*1+0x0]
    0x236d5f0: add    r15d,0x1
    0x236d5f4: mov    rbp,QWORD PTR [rsp+0x30]
    0x236d5f9: mov    rdi,rbp
    0x236d5fc: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x236d601: cmp    r15d,eax
    0x236d604: jl     236d530
    0x236d60a: mov    ebx,DWORD PTR [rsp+0x4]
    0x236d60e: add    ebx,0x1
    0x236d611: cmp    ebx,0x6
    0x236d614: jne    236d4e0
    0x236d61a: mov    rbx,QWORD PTR [rsp+0x8]
    0x236d61f: imul   r12d,DWORD PTR [rbx+0x38]
    0x236d624: mov    DWORD PTR [rbx+0x3c],r12d
    0x236d628: mov    rdi,QWORD PTR [rsp+0x10]
    0x236d62d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x236d632: mov    edx,DWORD PTR [rbx+0x3c]
    0x236d635: mov    rdi,QWORD PTR [rsp+0x20]
    0x236d63a: mov    esi,eax
    0x236d63c: call   1ee7c40 <GameEffects::ProposedCombat::AdjustPlayerStrengthModifier(GameCore::PlayerTypes, int)@plt>
    0x236d641: mov    al,0x1
    0x236d643: jmp    236d647
    0x236d645: xor    eax,eax
    0x236d647: add    rsp,0x48
    0x236d64b: pop    rbx
    0x236d64c: pop    r12
    0x236d64e: pop    r13
    0x236d650: pop    r14
    0x236d652: pop    r15
    0x236d654: pop    rbp
    0x236d655: ret
    */
    throw "TODO: reconstruct 0x236d420";
}
// XP2 pending 0x236d6a0
bool GameEffects::Effects::GrantStrengthPerAdjacentUnitType::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) {
    /* XP2 assembly
    0x236d6a0: mov    al,0x1
    0x236d6a2: ret
    */
    throw "TODO: reconstruct 0x236d6a0";
}
// XP2 pending 0x24348a0
bool GameEffects::Effects::GrantStrengthPerAdjacentUnitType::SupportsRemove() const {
    /* XP2 assembly
    0x24348a0: mov    al,0x1
    0x24348a2: ret
    */
    throw "TODO: reconstruct 0x24348a0";
}
// XP2 pending 0x236d6b0
void GameEffects::Effects::GrantStrengthPerAdjacentUnitType::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x236d6b0: push   rbx
    0x236d6b1: mov    rbx,rsi
    0x236d6b4: mov    esi,DWORD PTR [rdi+0x3c]
    0x236d6b7: mov    rdi,rbx
    0x236d6ba: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x236d6bf: mov    rdi,rbx
    0x236d6c2: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x236d6c7: lea    rdx,[rip+0xb2db86]        # 2e9b254 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5b24>
    0x236d6ce: mov    rdi,rbx
    0x236d6d1: mov    esi,eax
    0x236d6d3: pop    rbx
    0x236d6d4: jmp    1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x236d6b0";
}
// XP2 pending 0x236d6e0
bool GameEffects::Effects::GrantStrengthPerAdjacentUnitType::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    /* XP2 assembly
    0x236d6e0: xor    eax,eax
    0x236d6e2: ret
    */
    throw "TODO: reconstruct 0x236d6e0";
}
// XP2 pending 0x236d6f0
bool GameEffects::Effects::GrantStrengthPerAdjacentUnitType::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const {
    /* XP2 assembly
    0x236d6f0: xor    eax,eax
    0x236d6f2: ret
    */
    throw "TODO: reconstruct 0x236d6f0";
}
#endif // XP2 scaffold
