
#if 0 // XP2 scaffold
// GameCore::Player::WMDs
// XP2 pending 0x2bc6050
GameCore::Player::WMDs::WMDs(GameCore::Player::Instance * pkParent) {
    /* XP2 assembly
    0x2bc6050: push   r15
    0x2bc6052: push   r14
    0x2bc6054: push   rbx
    0x2bc6055: sub    rsp,0x20
    0x2bc6059: mov    r14,rsi
    0x2bc605c: mov    rbx,rdi
    0x2bc605f: lea    rsi,[rip+0x27d9c6]        # 2e43a2c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xde0c>
    0x2bc6066: mov    rdi,rsp
    0x2bc6069: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2bc606e: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x2bc6073: mov    rdx,rsp
    0x2bc6076: mov    rdi,rbx
    0x2bc6079: mov    rsi,rbx
    0x2bc607c: mov    rcx,rax
    0x2bc607f: call   1fab560 <FAutoArchiveClassContainer<GameCore::Player::WMDs>::FAutoArchiveClassContainer(GameCore::Player::WMDs&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x2bc6084: mov    rdi,rsp
    0x2bc6087: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2bc608c: mov    QWORD PTR [rbx+0x98],r14
    0x2bc6093: lea    rsi,[rip+0x3a4f7e]        # 2f6b018 <Serialization::CurrentVersion+0x4>
    0x2bc609a: mov    rdi,rsp
    0x2bc609d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2bc60a2: lea    r14,[rbx+0xa0]
    0x2bc60a9: mov    rsi,rsp
    0x2bc60ac: mov    rdi,r14
    0x2bc60af: mov    rdx,rbx
    0x2bc60b2: call   1f28e00 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::WMDs>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2bc60b7: mov    rdi,rsp
    0x2bc60ba: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2bc60bf: lea    rsi,[rip+0x3a4f5b]        # 2f6b021 <Serialization::CurrentVersion+0xd>
    0x2bc60c6: mov    rdi,rsp
    0x2bc60c9: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2bc60ce: lea    rdi,[rbx+0xc8]
    0x2bc60d5: mov    rsi,rsp
    0x2bc60d8: mov    rdx,rbx
    0x2bc60db: call   1f74520 <FAutoVariable<unsigned int, GameCore::Player::WMDs>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2bc60e0: mov    rdi,rsp
    0x2bc60e3: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2bc60e8: add    rsp,0x20
    0x2bc60ec: pop    rbx
    0x2bc60ed: pop    r14
    0x2bc60ef: pop    r15
    0x2bc60f1: ret
    0x2bc60f2: mov    r15,rax
    0x2bc60f5: mov    rdi,rsp
    0x2bc60f8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2bc60fd: jmp    2bc6102
    0x2bc60ff: mov    r15,rax
    0x2bc6102: mov    rdi,r14
    0x2bc6105: call   1e70e70 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::WMDs>::~FAutoVariable()@plt>
    0x2bc610a: jmp    2bc611c
    0x2bc610c: mov    r15,rax
    0x2bc610f: mov    rdi,rsp
    0x2bc6112: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2bc6117: jmp    2bc611c
    0x2bc6119: mov    r15,rax
    0x2bc611c: mov    rdi,rbx
    0x2bc611f: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2bc6124: mov    rdi,r15
    0x2bc6127: call   1f76d40 <_Unwind_Resume@plt>
    0x2bc612c: mov    r15,rax
    0x2bc612f: mov    rdi,rsp
    0x2bc6132: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2bc6137: mov    rdi,r15
    0x2bc613a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2bc6050";
}
// XP2 pending 0x2bc6140
GameCore::Player::WMDs::~WMDs() {
    /* XP2 assembly
    0x2bc6140: push   rbx
    0x2bc6141: mov    rbx,rdi
    0x2bc6144: lea    rdi,[rbx+0xc8]
    0x2bc614b: call   1e7bf50 <FAutoVariable<unsigned int, GameCore::Player::WMDs>::~FAutoVariable()@plt>
    0x2bc6150: lea    rdi,[rbx+0xa0]
    0x2bc6157: call   1e70e70 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::WMDs>::~FAutoVariable()@plt>
    0x2bc615c: mov    rdi,rbx
    0x2bc615f: pop    rbx
    0x2bc6160: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    throw "TODO: reconstruct 0x2bc6140";
}
// XP2 pending 0x2bc6170
void GameCore::Player::WMDs::Initialize(GameCore::Player::Instance * pkPlayer) {
    /* XP2 assembly
    0x2bc6170: push   r14
    0x2bc6172: push   rbx
    0x2bc6173: push   rax
    0x2bc6174: mov    rbx,rsi
    0x2bc6177: mov    r14,rdi
    0x2bc617a: mov    QWORD PTR [r14+0x98],rbx
    0x2bc6181: mov    rdi,rbx
    0x2bc6184: call   1f76070 <GameCore::Player::Instance::IsParticipant() const@plt>
    0x2bc6189: test   al,al
    0x2bc618b: je     2bc61b9
    0x2bc618d: mov    rdi,rbx
    0x2bc6190: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2bc6195: mov    rbx,rsp
    0x2bc6198: xor    edx,edx
    0x2bc619a: mov    ecx,0x29
    0x2bc619f: mov    rdi,rbx
    0x2bc61a2: mov    esi,eax
    0x2bc61a4: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x2bc61a9: mov    rdi,rbx
    0x2bc61ac: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x2bc61b1: mov    rdi,r14
    0x2bc61b4: mov    rsi,rax
    0x2bc61b7: jmp    2bc61c1
    0x2bc61b9: mov    esi,0xffffffff
    0x2bc61be: mov    rdi,r14
    0x2bc61c1: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x2bc61c6: mov    rdi,r14
    0x2bc61c9: call   1f256b0 <GameCore::Player::WMDs::Reset()@plt>
    0x2bc61ce: add    rsp,0x8
    0x2bc61d2: pop    rbx
    0x2bc61d3: pop    r14
    0x2bc61d5: ret
    */
    throw "TODO: reconstruct 0x2bc6170";
}
// XP2 pending 0x2bc6260
void GameCore::Player::WMDs::Uninitialize() {
    /* XP2 assembly
    0x2bc6260: mov    esi,0xffffffff
    0x2bc6265: jmp    1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2bc6260";
}
// XP2 pending 0x2bc61e0
void GameCore::Player::WMDs::Reset() {
    /* XP2 assembly
    0x2bc61e0: push   r14
    0x2bc61e2: push   rbx
    0x2bc61e3: push   rax
    0x2bc61e4: mov    rbx,rdi
    0x2bc61e7: lea    r14,[rbx+0xa0]
    0x2bc61ee: mov    rdi,r14
    0x2bc61f1: call   1f3ec30 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::WMDs>::edit()@plt>
    0x2bc61f6: mov    rdi,rax
    0x2bc61f9: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2bc61fe: mov    rdi,r14
    0x2bc6201: call   1f3ec30 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::WMDs>::edit()@plt>
    0x2bc6206: mov    r14,rax
    0x2bc6209: call   1f62f10 <GameCore::Definitions::GetWMDDefinitions()@plt>
    0x2bc620e: mov    rdi,rax
    0x2bc6211: call   1e4cc00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::GetCount() const@plt>
    0x2bc6216: mov    DWORD PTR [rsp+0x4],0x0
    0x2bc621e: lea    rdx,[rsp+0x4]
    0x2bc6223: mov    rdi,r14
    0x2bc6226: mov    esi,eax
    0x2bc6228: call   1f88220 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned int, int const&)@plt>
    0x2bc622d: lea    rdi,[rbx+0xb0]
    0x2bc6234: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2bc6239: mov    DWORD PTR [rsp],eax
    0x2bc623c: add    rbx,0xc8
    0x2bc6243: mov    rsi,rsp
    0x2bc6246: mov    rdi,rbx
    0x2bc6249: call   1f1d960 <FAutoVariable<unsigned int, GameCore::Player::WMDs>::operator=(unsigned int&&)@plt>
    0x2bc624e: add    rsp,0x8
    0x2bc6252: pop    rbx
    0x2bc6253: pop    r14
    0x2bc6255: ret
    */
    throw "TODO: reconstruct 0x2bc61e0";
}
// XP2 pending 0x2bc6270
void GameCore::Player::WMDs::ChangeWeaponCount(GameCore::WMDTypes eWMD, int iDelta) {
    /* XP2 assembly
    0x2bc6270: push   rbp
    0x2bc6271: push   r14
    0x2bc6273: push   rbx
    0x2bc6274: sub    rsp,0x10
    0x2bc6278: mov    ebp,edx
    0x2bc627a: mov    r14,rdi
    0x2bc627d: mov    edi,esi
    0x2bc627f: call   1f15330 <GameCore::Types::GetIndex(GameCore::WMDTypes)@plt>
    0x2bc6284: mov    ebx,eax
    0x2bc6286: cmp    ebx,0xffffffff
    0x2bc6289: je     2bc62f1
    0x2bc628b: lea    rdi,[r14+0xa0]
    0x2bc6292: call   1f3ec30 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::WMDs>::edit()@plt>
    0x2bc6297: movsxd rsi,ebx
    0x2bc629a: mov    rdi,rax
    0x2bc629d: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2bc62a2: add    DWORD PTR [rax],ebp
    0x2bc62a4: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2bc62a9: mov    rdi,rax
    0x2bc62ac: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2bc62b1: lea    rdi,[rax+0xf30]
    0x2bc62b8: mov    rsi,QWORD PTR [r14+0x98]
    0x2bc62bf: mov    edx,ebx
    0x2bc62c1: mov    ecx,ebp
    0x2bc62c3: call   1e557b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance const*, int, int)@plt>
    0x2bc62c8: lea    rdi,[rsp+0x8]
    0x2bc62cd: mov    esi,0x23f12549
    0x2bc62d2: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2bc62d7: mov    rdi,QWORD PTR [r14+0x98]
    0x2bc62de: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2bc62e3: mov    rdi,QWORD PTR [rsp+0x8]
    0x2bc62e8: mov    esi,eax
    0x2bc62ea: mov    edx,ebx
    0x2bc62ec: call   1e8db60 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, int, int)@plt>
    0x2bc62f1: add    rsp,0x10
    0x2bc62f5: pop    rbx
    0x2bc62f6: pop    r14
    0x2bc62f8: pop    rbp
    0x2bc62f9: ret
    */
    throw "TODO: reconstruct 0x2bc6270";
}
// XP2 pending 0x2bc6300
int GameCore::Player::WMDs::GetWeaponCount(GameCore::WMDTypes eWMD) const {
    /* XP2 assembly
    0x2bc6300: push   rbx
    0x2bc6301: mov    rbx,rdi
    0x2bc6304: mov    edi,esi
    0x2bc6306: call   1f15330 <GameCore::Types::GetIndex(GameCore::WMDTypes)@plt>
    0x2bc630b: cmp    eax,0xffffffff
    0x2bc630e: je     2bc6326
    0x2bc6310: add    rbx,0xb0
    0x2bc6317: movsxd rsi,eax
    0x2bc631a: mov    rdi,rbx
    0x2bc631d: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2bc6322: mov    eax,DWORD PTR [rax]
    0x2bc6324: pop    rbx
    0x2bc6325: ret
    0x2bc6326: mov    eax,0xffffffff
    0x2bc632b: pop    rbx
    0x2bc632c: ret
    */
    throw "TODO: reconstruct 0x2bc6300";
}
// XP2 pending 0x2bc6330
void GameCore::Player::WMDs::SetWeaponCount(GameCore::WMDTypes eWMD, int iValue) {
    /* XP2 assembly
    0x2bc6330: push   rbp
    0x2bc6331: push   r14
    0x2bc6333: push   rbx
    0x2bc6334: sub    rsp,0x10
    0x2bc6338: mov    ebp,edx
    0x2bc633a: mov    ebx,esi
    0x2bc633c: mov    r14,rdi
    0x2bc633f: cmp    ebx,0xffffffff
    0x2bc6342: je     2bc6386
    0x2bc6344: lea    rdi,[r14+0xa0]
    0x2bc634b: call   1f3ec30 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::WMDs>::edit()@plt>
    0x2bc6350: movsxd rsi,ebx
    0x2bc6353: mov    rdi,rax
    0x2bc6356: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2bc635b: mov    DWORD PTR [rax],ebp
    0x2bc635d: lea    rdi,[rsp+0x8]
    0x2bc6362: mov    esi,0x23f12549
    0x2bc6367: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2bc636c: mov    rdi,QWORD PTR [r14+0x98]
    0x2bc6373: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2bc6378: mov    rdi,QWORD PTR [rsp+0x8]
    0x2bc637d: mov    esi,eax
    0x2bc637f: mov    edx,ebx
    0x2bc6381: call   1e8db60 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, int, int)@plt>
    0x2bc6386: add    rsp,0x10
    0x2bc638a: pop    rbx
    0x2bc638b: pop    r14
    0x2bc638d: pop    rbp
    0x2bc638e: ret
    */
    throw "TODO: reconstruct 0x2bc6330";
}
// XP2 pending 0x2bc6390
bool GameCore::Player::WMDs::CanDeployWMD(GameCore::WMDTypes eWMD) const {
    /* XP2 assembly
    0x2bc6390: push   rbx
    0x2bc6391: mov    rbx,rdi
    0x2bc6394: mov    edi,esi
    0x2bc6396: call   1f15330 <GameCore::Types::GetIndex(GameCore::WMDTypes)@plt>
    0x2bc639b: cmp    eax,0xffffffff
    0x2bc639e: je     2bc63b2
    0x2bc63a0: mov    rdi,rbx
    0x2bc63a3: mov    esi,eax
    0x2bc63a5: call   1f226d0 <GameCore::Player::WMDs::GetWeaponCount(GameCore::WMDTypes) const@plt>
    0x2bc63aa: mov    ecx,eax
    0x2bc63ac: mov    al,0x1
    0x2bc63ae: test   ecx,ecx
    0x2bc63b0: jg     2bc63b4
    0x2bc63b2: xor    eax,eax
    0x2bc63b4: pop    rbx
    0x2bc63b5: ret
    */
    throw "TODO: reconstruct 0x2bc6390";
}
// XP2 pending 0x2bc63c0
int GameCore::Player::WMDs::GetAllWMDCounts() const {
    /* XP2 assembly
    0x2bc63c0: push   rbp
    0x2bc63c1: push   r15
    0x2bc63c3: push   r14
    0x2bc63c5: push   rbx
    0x2bc63c6: push   rax
    0x2bc63c7: mov    r14,rdi
    0x2bc63ca: call   1f62f10 <GameCore::Definitions::GetWMDDefinitions()@plt>
    0x2bc63cf: mov    rbp,rax
    0x2bc63d2: mov    rdi,rbp
    0x2bc63d5: call   1eed9c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::begin() const@plt>
    0x2bc63da: mov    rbx,rax
    0x2bc63dd: mov    rdi,rbp
    0x2bc63e0: call   1ec8430 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::end() const@plt>
    0x2bc63e5: mov    r15,rax
    0x2bc63e8: xor    ebp,ebp
    0x2bc63ea: cmp    rbx,r15
    0x2bc63ed: je     2bc640d
    0x2bc63ef: nop
    0x2bc63f0: mov    rdi,QWORD PTR [rbx]
    0x2bc63f3: call   1e16ef0 <GameCore::Definition::WMD::GetCollectionIndex() const@plt>
    0x2bc63f8: mov    rdi,r14
    0x2bc63fb: mov    esi,eax
    0x2bc63fd: call   1f226d0 <GameCore::Player::WMDs::GetWeaponCount(GameCore::WMDTypes) const@plt>
    0x2bc6402: add    ebp,eax
    0x2bc6404: add    rbx,0x8
    0x2bc6408: cmp    r15,rbx
    0x2bc640b: jne    2bc63f0
    0x2bc640d: mov    eax,ebp
    0x2bc640f: add    rsp,0x8
    0x2bc6413: pop    rbx
    0x2bc6414: pop    r14
    0x2bc6416: pop    r15
    0x2bc6418: pop    rbp
    0x2bc6419: ret
    */
    throw "TODO: reconstruct 0x2bc63c0";
}
// XP2 pending 0x2bc6420
void GameCore::Player::WMDs::GetWMDCounts(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x2bc6420: push   rbp
    0x2bc6421: push   r15
    0x2bc6423: push   r14
    0x2bc6425: push   r12
    0x2bc6427: push   rbx
    0x2bc6428: mov    r14d,edx
    0x2bc642b: mov    rbx,rsi
    0x2bc642e: mov    r15,rdi
    0x2bc6431: test   rbx,rbx
    0x2bc6434: je     2bc6472
    0x2bc6436: test   r14d,r14d
    0x2bc6439: je     2bc6472
    0x2bc643b: lea    r12,[r15+0xb0]
    0x2bc6442: xor    ebp,ebp
    0x2bc6444: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2bc6450: mov    rdi,r12
    0x2bc6453: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2bc6458: cmp    ebp,eax
    0x2bc645a: jae    2bc6472
    0x2bc645c: mov    rdi,r15
    0x2bc645f: mov    esi,ebp
    0x2bc6461: call   1f226d0 <GameCore::Player::WMDs::GetWeaponCount(GameCore::WMDTypes) const@plt>
    0x2bc6466: mov    DWORD PTR [rbx+rbp*4],eax
    0x2bc6469: add    rbp,0x1
    0x2bc646d: cmp    ebp,r14d
    0x2bc6470: jb     2bc6450
    0x2bc6472: pop    rbx
    0x2bc6473: pop    r12
    0x2bc6475: pop    r14
    0x2bc6477: pop    r15
    0x2bc6479: pop    rbp
    0x2bc647a: ret
    */
    throw "TODO: reconstruct 0x2bc6420";
}
// XP2 pending 0x27f6370
int GameCore::Player::WMDs::GetWMDListSize() const {
    /* XP2 assembly
    0x27f6370: add    rdi,0xb0
    0x27f6377: jmp    1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x27f6370";
}
// XP2 pending 0x242b860
Types::Vector<int, Types::LinearAlloc::Default<1, 0> > GameCore::Player::WMDs::GetWMDs() const {
    /* XP2 assembly
    0x242b860: push   rbx
    0x242b861: mov    rbx,rdi
    0x242b864: add    rsi,0xb0
    0x242b86b: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x242b870: mov    rax,rbx
    0x242b873: pop    rbx
    0x242b874: ret
    */
    throw "TODO: reconstruct 0x242b860";
}
#endif // XP2 scaffold
