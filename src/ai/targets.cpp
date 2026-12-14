
#if 0 // XP2 scaffold
// GameCore::AI::AiTarget
// XP2 pending 0x20e2ed0
GameCore::AI::AiTarget::AiTarget(const GameCore::AI::AiTarget &) {
    /* XP2 assembly
    0x20e2ed0: push   r14
    0x20e2ed2: push   rbx
    0x20e2ed3: push   rax
    0x20e2ed4: mov    rbx,rsi
    0x20e2ed7: mov    r14,rdi
    0x20e2eda: mov    eax,DWORD PTR [rbx]
    0x20e2edc: mov    DWORD PTR [r14],eax
    0x20e2edf: lea    rdi,[r14+0x4]
    0x20e2ee3: lea    rsi,[rbx+0x4]
    0x20e2ee7: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20e2eec: lea    rdi,[r14+0x10]
    0x20e2ef0: lea    rsi,[rbx+0x10]
    0x20e2ef4: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x20e2ef9: mov    al,BYTE PTR [rbx+0x22]
    0x20e2efc: mov    BYTE PTR [r14+0x22],al
    0x20e2f00: movzx  eax,WORD PTR [rbx+0x20]
    0x20e2f04: mov    WORD PTR [r14+0x20],ax
    0x20e2f09: mov    rax,QWORD PTR [rbx+0x18]
    0x20e2f0d: mov    QWORD PTR [r14+0x18],rax
    0x20e2f11: add    rsp,0x8
    0x20e2f15: pop    rbx
    0x20e2f16: pop    r14
    0x20e2f18: ret
    */
    throw "TODO: reconstruct 0x20e2ed0";
}
// XP2 pending 0x20e30d0
GameCore::AI::AiTarget::AiTarget(GameCore::AI::AiTarget &&) {
    /* XP2 assembly
    0x20e30d0: push   r14
    0x20e30d2: push   rbx
    0x20e30d3: push   rax
    0x20e30d4: mov    rbx,rsi
    0x20e30d7: mov    r14,rdi
    0x20e30da: mov    eax,DWORD PTR [rbx]
    0x20e30dc: mov    DWORD PTR [r14],eax
    0x20e30df: lea    rdi,[r14+0x4]
    0x20e30e3: lea    rsi,[rbx+0x4]
    0x20e30e7: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20e30ec: lea    rdi,[r14+0x10]
    0x20e30f0: lea    rsi,[rbx+0x10]
    0x20e30f4: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x20e30f9: mov    al,BYTE PTR [rbx+0x22]
    0x20e30fc: mov    BYTE PTR [r14+0x22],al
    0x20e3100: movzx  eax,WORD PTR [rbx+0x20]
    0x20e3104: mov    WORD PTR [r14+0x20],ax
    0x20e3109: mov    rax,QWORD PTR [rbx+0x18]
    0x20e310d: mov    QWORD PTR [r14+0x18],rax
    0x20e3111: add    rsp,0x8
    0x20e3115: pop    rbx
    0x20e3116: pop    r14
    0x20e3118: ret
    */
    throw "TODO: reconstruct 0x20e30d0";
}
// XP2 pending 0x21a86f0
GameCore::AI::AiTarget::AiTarget() {
    /* XP2 assembly
    0x21a86f0: push   rbx
    0x21a86f1: mov    rbx,rdi
    0x21a86f4: mov    DWORD PTR [rbx],0xffffffff
    0x21a86fa: lea    rdi,[rbx+0x4]
    0x21a86fe: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x21a8703: lea    rdi,[rbx+0x10]
    0x21a8707: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x21a870c: mov    WORD PTR [rbx+0x20],0x0
    0x21a8712: mov    QWORD PTR [rbx+0x18],0x0
    0x21a871a: mov    BYTE PTR [rbx+0x22],0x1
    0x21a871e: pop    rbx
    0x21a871f: ret
    */
    throw "TODO: reconstruct 0x21a86f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::ExplorationInfo
// XP2 pending 0x21ac7e0
GameCore::AI::ExplorationInfo::ExplorationInfo(uint cells) {
    /* XP2 assembly
    0x21ac7e0: mov    DWORD PTR [rdi],esi
    0x21ac7e2: mov    QWORD PTR [rdi+0x4],0x0
    0x21ac7ea: ret
    */
    throw "TODO: reconstruct 0x21ac7e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TargetList
// XP2 pending 0x21a8c80
GameCore::AI::TargetList::TargetList() {
    /* XP2 assembly
    0x21a8c80: mov    rax,QWORD PTR [rip+0x1971b19]        # 3b1a7a0 <vtable for GameCore::AI::TargetList+0xf9510>
    0x21a8c87: add    rax,0x10
    0x21a8c8b: mov    QWORD PTR [rdi],rax
    0x21a8c8e: add    rdi,0x8
    0x21a8c92: jmp    1edc4f0 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    throw "TODO: reconstruct 0x21a8c80";
}
// XP2 pending 0x21a8ce0
GameCore::AI::TargetList::TargetList(GameCore::AI::TargetList && rhs) {
    /* XP2 assembly
    0x21a8ce0: push   r15
    0x21a8ce2: push   r14
    0x21a8ce4: push   rbx
    0x21a8ce5: mov    r15,rsi
    0x21a8ce8: mov    rbx,rdi
    0x21a8ceb: mov    rax,QWORD PTR [rip+0x1971aae]        # 3b1a7a0 <vtable for GameCore::AI::TargetList+0xf9510>
    0x21a8cf2: add    rax,0x10
    0x21a8cf6: mov    QWORD PTR [rbx],rax
    0x21a8cf9: lea    r14,[rbx+0x8]
    0x21a8cfd: mov    rdi,r14
    0x21a8d00: call   1edc4f0 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21a8d05: mov    rdi,rbx
    0x21a8d08: mov    rsi,r15
    0x21a8d0b: call   1f2bb00 <GameCore::AI::TargetList::operator=(GameCore::AI::TargetList&&)@plt>
    0x21a8d10: pop    rbx
    0x21a8d11: pop    r14
    0x21a8d13: pop    r15
    0x21a8d15: ret
    0x21a8d16: mov    rbx,rax
    0x21a8d19: mov    rdi,r14
    0x21a8d1c: call   1ec7130 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21a8d21: mov    rdi,rbx
    0x21a8d24: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21a8ce0";
}
// XP2 pending 0x21a8d30
GameCore::AI::TargetList & GameCore::AI::TargetList::operator=(GameCore::AI::TargetList && rhs) {
    /* XP2 assembly
    0x21a8d30: push   rbx
    0x21a8d31: mov    rbx,rdi
    0x21a8d34: add    rsi,0x8
    0x21a8d38: lea    rdi,[rbx+0x8]
    0x21a8d3c: call   1f066d0 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x21a8d41: mov    rax,rbx
    0x21a8d44: pop    rbx
    0x21a8d45: ret
    */
    throw "TODO: reconstruct 0x21a8d30";
}
// XP2 pending 0x21ad8c0
GameCore::AI::TargetList & GameCore::AI::TargetList::operator=(const GameCore::AI::TargetList & rhs) {
    /* XP2 assembly
    0x21ad8c0: push   rbx
    0x21ad8c1: mov    rbx,rdi
    0x21ad8c4: lea    rdi,[rbx+0x8]
    0x21ad8c8: add    rsi,0x8
    0x21ad8cc: call   1e5b2f0 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21ad8d1: mov    rax,rbx
    0x21ad8d4: pop    rbx
    0x21ad8d5: ret
    */
    throw "TODO: reconstruct 0x21ad8c0";
}
// XP2 pending 0x21a8ca0
GameCore::AI::TargetList::~TargetList() {
    /* XP2 assembly
    0x21a8ca0: mov    rax,QWORD PTR [rip+0x1971af9]        # 3b1a7a0 <vtable for GameCore::AI::TargetList+0xf9510>
    0x21a8ca7: add    rax,0x10
    0x21a8cab: mov    QWORD PTR [rdi],rax
    0x21a8cae: add    rdi,0x8
    0x21a8cb2: jmp    1ec7130 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x21a8ca0";
}
// XP2 pending 0x21a8cc0
GameCore::AI::TargetList::~TargetList() {
    /* XP2 assembly
    0x21a8cc0: push   rbx
    0x21a8cc1: mov    rbx,rdi
    0x21a8cc4: call   1f5eaa0 <GameCore::AI::TargetList::~TargetList()@plt>
    0x21a8cc9: mov    rdi,rbx
    0x21a8ccc: pop    rbx
    0x21a8ccd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x21a8cc0";
}
// XP2 pending 0x21acb30
GameCore::AI::TargetList::iterator GameCore::AI::TargetList::begin() {
    /* XP2 assembly
    0x21acb30: add    rdi,0x8
    0x21acb34: jmp    1ed6a60 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    */
    throw "TODO: reconstruct 0x21acb30";
}
// XP2 pending 0x20e2eb0
GameCore::AI::TargetList::const_iterator GameCore::AI::TargetList::begin() const {
    /* XP2 assembly
    0x20e2eb0: add    rdi,0x8
    0x20e2eb4: jmp    1fa5600 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    */
    throw "TODO: reconstruct 0x20e2eb0";
}
// XP2 pending 0x21acb40
GameCore::AI::TargetList::iterator GameCore::AI::TargetList::end() {
    /* XP2 assembly
    0x21acb40: add    rdi,0x8
    0x21acb44: jmp    1e0f700 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    */
    throw "TODO: reconstruct 0x21acb40";
}
// XP2 pending 0x20e2ec0
GameCore::AI::TargetList::const_iterator GameCore::AI::TargetList::end() const {
    /* XP2 assembly
    0x20e2ec0: add    rdi,0x8
    0x20e2ec4: jmp    1e3b1e0 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    */
    throw "TODO: reconstruct 0x20e2ec0";
}
// XP2 pending 0x20def50
unsigned int GameCore::AI::TargetList::size() const {
    /* XP2 assembly
    0x20def50: add    rdi,0x8
    0x20def54: jmp    1e74d70 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x20def50";
}
// XP2 pending 0x21ac5f0
void GameCore::AI::TargetList::reserve(uint elements) {
    /* XP2 assembly
    0x21ac5f0: add    rdi,0x8
    0x21ac5f4: mov    esi,esi
    0x21ac5f6: jmp    1f931c0 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x21ac5f0";
}
// XP2 pending 0x21ac690
void GameCore::AI::TargetList::clear() {
    /* XP2 assembly
    0x21ac690: add    rdi,0x8
    0x21ac694: jmp    1f92260 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    */
    throw "TODO: reconstruct 0x21ac690";
}
// XP2 pending 0x21ac990
void GameCore::AI::TargetList::push_back(GameCore::AI::AiTarget & target) {
    /* XP2 assembly
    0x21ac990: add    rdi,0x8
    0x21ac994: jmp    1fb1ab0 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::AiTarget const&)@plt>
    */
    throw "TODO: reconstruct 0x21ac990";
}
// XP2 pending 0x26f4a90
const GameCore::AI::AiTarget & GameCore::AI::TargetList::operator[](unsigned int i) const {
    /* XP2 assembly
    0x26f4a90: add    rdi,0x8
    0x26f4a94: mov    esi,esi
    0x26f4a96: jmp    1ea0130 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    */
    throw "TODO: reconstruct 0x26f4a90";
}
// XP2 pending 0x21a8680
AutoVariableString GameCore::AI::TargetList::toString() const {
    /* XP2 assembly
    0x21a8680: push   r14
    0x21a8682: push   rbx
    0x21a8683: push   rax
    0x21a8684: mov    r14,rsi
    0x21a8687: mov    rbx,rdi
    0x21a868a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x21a868f: mov    esi,0x40
    0x21a8694: mov    rdi,rbx
    0x21a8697: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x21a869c: add    r14,0x8
    0x21a86a0: mov    rdi,r14
    0x21a86a3: call   1e74d70 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21a86a8: mov    ecx,eax
    0x21a86aa: lea    rsi,[rip+0xc887e7]        # 2e30e98 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical*, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0xf8>
    0x21a86b1: xor    eax,eax
    0x21a86b3: mov    rdi,rbx
    0x21a86b6: mov    edx,ecx
    0x21a86b8: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x21a86bd: mov    rdi,rbx
    0x21a86c0: mov    rsi,r14
    0x21a86c3: call   1ea7430 <AutoVariableString& operator<< <GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21a86c8: mov    rax,rbx
    0x21a86cb: add    rsp,0x8
    0x21a86cf: pop    rbx
    0x21a86d0: pop    r14
    0x21a86d2: ret
    0x21a86d3: mov    r14,rax
    0x21a86d6: mov    rdi,rbx
    0x21a86d9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21a86de: mov    rdi,r14
    0x21a86e1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21a8680";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Targets
// XP2 pending 0x21a8720
GameCore::AI::Targets::Targets() {
    /* XP2 assembly
    0x21a8720: push   rbp
    0x21a8721: push   r15
    0x21a8723: push   r14
    0x21a8725: push   r13
    0x21a8727: push   r12
    0x21a8729: push   rbx
    0x21a872a: sub    rsp,0xb8
    0x21a8731: mov    rbx,rdi
    0x21a8734: lea    rsi,[rip+0xc886f8]        # 2e30e33 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical*, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x93>
    0x21a873b: lea    rdi,[rsp+0x18]
    0x21a8740: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21a8745: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x21a874a: lea    rdx,[rsp+0x18]
    0x21a874f: mov    rdi,rbx
    0x21a8752: mov    rsi,rbx
    0x21a8755: mov    rcx,rax
    0x21a8758: call   1f74cc0 <FAutoArchiveClassContainer<GameCore::AI::Targets>::FAutoArchiveClassContainer(GameCore::AI::Targets&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x21a875d: lea    rdi,[rsp+0x18]
    0x21a8762: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21a8767: mov    BYTE PTR [rbx+0x98],0x0
    0x21a876e: lea    rbp,[rbx+0xb8]
    0x21a8775: xorps  xmm0,xmm0
    0x21a8778: movups XMMWORD PTR [rbx+0xa0],xmm0
    0x21a877f: mov    QWORD PTR [rbx+0xb0],0x0
    0x21a878a: mov    rdi,rbp
    0x21a878d: call   1ece740 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void>::IndexList()@plt>
    0x21a8792: lea    rsi,[rip+0xc886a6]        # 2e30e3f <typeinfo name for GameCore::Message::Slot<GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical*, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x9f>
    0x21a8799: lea    rdi,[rsp+0x18]
    0x21a879e: mov    QWORD PTR [rsp+0xb0],rbp
    0x21a87a6: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21a87ab: lea    r15,[rbx+0xd8]
    0x21a87b2: mov    DWORD PTR [rsp+0x14],0x0
    0x21a87ba: lea    rsi,[rsp+0x18]
    0x21a87bf: lea    rcx,[rsp+0x14]
    0x21a87c4: xor    r8d,r8d
    0x21a87c7: mov    rdi,r15
    0x21a87ca: mov    rdx,rbx
    0x21a87cd: call   1e403b0 <FAutoVariable<int, GameCore::AI::Targets>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x21a87d2: lea    rdi,[rsp+0x18]
    0x21a87d7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21a87dc: lea    rsi,[rip+0xc8866a]        # 2e30e4d <typeinfo name for GameCore::Message::Slot<GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical*, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0xad>
    0x21a87e3: lea    rdi,[rsp+0x18]
    0x21a87e8: mov    QWORD PTR [rsp+0xa8],r15
    0x21a87f0: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21a87f5: lea    r12,[rbx+0xf0]
    0x21a87fc: mov    BYTE PTR [rsp+0x14],0x0
    0x21a8801: lea    rsi,[rsp+0x18]
    0x21a8806: lea    rcx,[rsp+0x14]
    0x21a880b: xor    r8d,r8d
    0x21a880e: mov    rdi,r12
    0x21a8811: mov    rdx,rbx
    0x21a8814: call   1fb3ca0 <FAutoVariable<bool, GameCore::AI::Targets>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x21a8819: lea    rdi,[rsp+0x18]
    0x21a881e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21a8823: lea    rsi,[rip+0xc54092]        # 2dfc8bc <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xec>
    0x21a882a: lea    rdi,[rsp+0x18]
    0x21a882f: mov    QWORD PTR [rsp+0xa0],r12
    0x21a8837: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21a883c: lea    r14,[rbx+0x108]
    0x21a8843: mov    DWORD PTR [rsp+0x14],0x4
    0x21a884b: lea    rsi,[rsp+0x18]
    0x21a8850: lea    rcx,[rsp+0x14]
    0x21a8855: xor    r8d,r8d
    0x21a8858: mov    rdi,r14
    0x21a885b: mov    rdx,rbx
    0x21a885e: call   1ede7b0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Targets>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::AI::Control::ControlPriority&&, bool)@plt>
    0x21a8863: lea    rdi,[rsp+0x18]
    0x21a8868: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21a886d: lea    r13,[rbx+0x120]
    0x21a8874: mov    rdi,r13
    0x21a8877: mov    QWORD PTR [rsp+0x98],r14
    0x21a887f: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21a8884: lea    rdi,[rbx+0x130]
    0x21a888b: mov    QWORD PTR [rsp+0x88],rdi
    0x21a8893: mov    QWORD PTR [rsp+0x90],r13
    0x21a889b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21a88a0: lea    rdi,[rbx+0x140]
    0x21a88a7: mov    QWORD PTR [rsp+0x80],rdi
    0x21a88af: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21a88b4: lea    rdi,[rbx+0x150]
    0x21a88bb: mov    QWORD PTR [rsp+0x78],rdi
    0x21a88c0: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21a88c5: lea    rdi,[rbx+0x160]
    0x21a88cc: mov    QWORD PTR [rsp+0x70],rdi
    0x21a88d1: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21a88d6: lea    rdi,[rbx+0x170]
    0x21a88dd: mov    QWORD PTR [rsp+0x68],rdi
    0x21a88e2: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21a88e7: lea    rdi,[rbx+0x180]
    0x21a88ee: mov    QWORD PTR [rsp+0x60],rdi
    0x21a88f3: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21a88f8: lea    rdi,[rbx+0x190]
    0x21a88ff: mov    QWORD PTR [rsp+0x58],rdi
    0x21a8904: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21a8909: lea    rdi,[rbx+0x1a0]
    0x21a8910: mov    QWORD PTR [rsp+0x50],rdi
    0x21a8915: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21a891a: lea    rdi,[rbx+0x1b0]
    0x21a8921: mov    QWORD PTR [rsp+0x48],rdi
    0x21a8926: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21a892b: lea    rbp,[rbx+0x1c0]
    0x21a8932: mov    rdi,rbp
    0x21a8935: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21a893a: mov    QWORD PTR [rsp+0x40],rbp
    0x21a893f: lea    rbp,[rbx+0x1d0]
    0x21a8946: mov    rdi,rbp
    0x21a8949: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21a894e: mov    QWORD PTR [rsp+0x38],rbp
    0x21a8953: lea    r15,[rbx+0x1e0]
    0x21a895a: lea    rsi,[rip+0xc884fc]        # 2e30e5d <typeinfo name for GameCore::Message::Slot<GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical*, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0xbd>
    0x21a8961: lea    rbp,[rsp+0x18]
    0x21a8966: mov    rdi,rbp
    0x21a8969: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x21a896e: mov    rdi,r15
    0x21a8971: mov    rsi,rbp
    0x21a8974: call   1e43b20 <eastl::map<unsigned int, GameCore::AI::ExplorationInfo, eastl::less<unsigned int>, eastl::allocator>::map(eastl::allocator const&)@plt>
    0x21a8979: lea    r12,[rbx+0x210]
    0x21a8980: lea    rsi,[rip+0xc884d6]        # 2e30e5d <typeinfo name for GameCore::Message::Slot<GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical*, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0xbd>
    0x21a8987: lea    rbp,[rsp+0x18]
    0x21a898c: mov    rdi,rbp
    0x21a898f: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x21a8994: mov    rdi,r12
    0x21a8997: mov    rsi,rbp
    0x21a899a: call   1e43b20 <eastl::map<unsigned int, GameCore::AI::ExplorationInfo, eastl::less<unsigned int>, eastl::allocator>::map(eastl::allocator const&)@plt>
    0x21a899f: lea    rsi,[rip+0xc884c1]        # 2e30e67 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical*, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0xc7>
    0x21a89a6: lea    rdi,[rsp+0x18]
    0x21a89ab: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21a89b0: lea    r13,[rbx+0x240]
    0x21a89b7: lea    rsi,[rsp+0x18]
    0x21a89bc: mov    rdi,r13
    0x21a89bf: mov    rdx,rbx
    0x21a89c2: call   1ee10a0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x21a89c7: lea    rdi,[rsp+0x18]
    0x21a89cc: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21a89d1: lea    rsi,[rip+0xc88499]        # 2e30e71 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical*, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0xd1>
    0x21a89d8: lea    rdi,[rsp+0x18]
    0x21a89dd: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21a89e2: lea    rbp,[rbx+0x270]
    0x21a89e9: lea    rsi,[rsp+0x18]
    0x21a89ee: mov    rdi,rbp
    0x21a89f1: mov    rdx,rbx
    0x21a89f4: call   1e05ff0 <FAutoVariable<GameCore::AI::CivKnowledge, GameCore::AI::Targets>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x21a89f9: lea    rdi,[rsp+0x18]
    0x21a89fe: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21a8a03: lea    rsi,[rip+0xc88477]        # 2e30e81 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical*, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0xe1>
    0x21a8a0a: lea    rdi,[rsp+0x18]
    0x21a8a0f: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21a8a14: lea    rdi,[rbx+0x9a0]
    0x21a8a1b: lea    rsi,[rsp+0x18]
    0x21a8a20: mov    rdx,rbx
    0x21a8a23: call   1e7a940 <FAutoVariable<Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Targets>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x21a8a28: lea    rdi,[rsp+0x18]
    0x21a8a2d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21a8a32: add    rsp,0xb8
    0x21a8a39: pop    rbx
    0x21a8a3a: pop    r12
    0x21a8a3c: pop    r13
    0x21a8a3e: pop    r14
    0x21a8a40: pop    r15
    0x21a8a42: pop    rbp
    0x21a8a43: ret
    0x21a8a44: mov    QWORD PTR [rsp+0x8],rax
    0x21a8a49: lea    rdi,[rsp+0x18]
    0x21a8a4e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21a8a53: jmp    21a8a5a
    0x21a8a55: mov    QWORD PTR [rsp+0x8],rax
    0x21a8a5a: mov    rdi,rbp
    0x21a8a5d: call   1f6f700 <FAutoVariable<GameCore::AI::CivKnowledge, GameCore::AI::Targets>::~FAutoVariable()@plt>
    0x21a8a62: jmp    21a8a7a
    0x21a8a64: mov    QWORD PTR [rsp+0x8],rax
    0x21a8a69: lea    rdi,[rsp+0x18]
    0x21a8a6e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21a8a73: jmp    21a8a7a
    0x21a8a75: mov    QWORD PTR [rsp+0x8],rax
    0x21a8a7a: mov    rdi,r13
    0x21a8a7d: call   1efab20 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::~FAutoVariable()@plt>
    0x21a8a82: jmp    21a8a9a
    0x21a8a84: mov    QWORD PTR [rsp+0x8],rax
    0x21a8a89: lea    rdi,[rsp+0x18]
    0x21a8a8e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21a8a93: jmp    21a8a9a
    0x21a8a95: mov    QWORD PTR [rsp+0x8],rax
    0x21a8a9a: mov    rdi,r12
    0x21a8a9d: call   1eb7920 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> >, true, true>::~rbtree()@plt>
    0x21a8aa2: mov    rdi,r15
    0x21a8aa5: call   1eb7920 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> >, true, true>::~rbtree()@plt>
    0x21a8aaa: mov    rdi,QWORD PTR [rsp+0x38]
    0x21a8aaf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8ab4: mov    rdi,QWORD PTR [rsp+0x40]
    0x21a8ab9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8abe: mov    rdi,QWORD PTR [rsp+0x48]
    0x21a8ac3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8ac8: mov    rdi,QWORD PTR [rsp+0x50]
    0x21a8acd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8ad2: mov    rdi,QWORD PTR [rsp+0x58]
    0x21a8ad7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8adc: mov    rdi,QWORD PTR [rsp+0x60]
    0x21a8ae1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8ae6: mov    rdi,QWORD PTR [rsp+0x68]
    0x21a8aeb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8af0: mov    rdi,QWORD PTR [rsp+0x70]
    0x21a8af5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8afa: mov    rdi,QWORD PTR [rsp+0x78]
    0x21a8aff: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8b04: mov    rdi,QWORD PTR [rsp+0x80]
    0x21a8b0c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8b11: mov    rdi,QWORD PTR [rsp+0x88]
    0x21a8b19: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8b1e: mov    rdi,QWORD PTR [rsp+0x90]
    0x21a8b26: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8b2b: mov    rdi,QWORD PTR [rsp+0x98]
    0x21a8b33: call   1e83030 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Targets>::~FAutoVariable()@plt>
    0x21a8b38: mov    rdi,QWORD PTR [rsp+0xa0]
    0x21a8b40: call   1f62740 <FAutoVariable<bool, GameCore::AI::Targets>::~FAutoVariable()@plt>
    0x21a8b45: mov    rdi,QWORD PTR [rsp+0xa8]
    0x21a8b4d: call   1e86be0 <FAutoVariable<int, GameCore::AI::Targets>::~FAutoVariable()@plt>
    0x21a8b52: mov    rdi,QWORD PTR [rsp+0xb0]
    0x21a8b5a: call   1f89200 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void>::~IndexList()@plt>
    0x21a8b5f: mov    rdi,rbx
    0x21a8b62: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x21a8b67: mov    rdi,QWORD PTR [rsp+0x8]
    0x21a8b6c: call   1f76d40 <_Unwind_Resume@plt>
    0x21a8b71: mov    QWORD PTR [rsp+0x8],rax
    0x21a8b76: jmp    21a8aa2
    0x21a8b7b: mov    QWORD PTR [rsp+0x8],rax
    0x21a8b80: jmp    21a8aaa
    0x21a8b85: mov    QWORD PTR [rsp+0x8],rax
    0x21a8b8a: jmp    21a8ab4
    0x21a8b8f: mov    QWORD PTR [rsp+0x8],rax
    0x21a8b94: jmp    21a8abe
    0x21a8b99: mov    QWORD PTR [rsp+0x8],rax
    0x21a8b9e: jmp    21a8ac8
    0x21a8ba3: mov    QWORD PTR [rsp+0x8],rax
    0x21a8ba8: jmp    21a8ad2
    0x21a8bad: mov    QWORD PTR [rsp+0x8],rax
    0x21a8bb2: jmp    21a8adc
    0x21a8bb7: mov    QWORD PTR [rsp+0x8],rax
    0x21a8bbc: jmp    21a8ae6
    0x21a8bc1: mov    QWORD PTR [rsp+0x8],rax
    0x21a8bc6: jmp    21a8af0
    0x21a8bcb: mov    QWORD PTR [rsp+0x8],rax
    0x21a8bd0: jmp    21a8afa
    0x21a8bd5: mov    QWORD PTR [rsp+0x8],rax
    0x21a8bda: jmp    21a8b04
    0x21a8bdf: mov    QWORD PTR [rsp+0x8],rax
    0x21a8be4: jmp    21a8b11
    0x21a8be9: mov    QWORD PTR [rsp+0x8],rax
    0x21a8bee: jmp    21a8b1e
    0x21a8bf3: mov    QWORD PTR [rsp+0x8],rax
    0x21a8bf8: jmp    21a8b2b
    0x21a8bfd: mov    QWORD PTR [rsp+0x8],rax
    0x21a8c02: lea    rdi,[rsp+0x18]
    0x21a8c07: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21a8c0c: jmp    21a8b38
    0x21a8c11: mov    QWORD PTR [rsp+0x8],rax
    0x21a8c16: jmp    21a8b38
    0x21a8c1b: mov    QWORD PTR [rsp+0x8],rax
    0x21a8c20: lea    rdi,[rsp+0x18]
    0x21a8c25: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21a8c2a: jmp    21a8b45
    0x21a8c2f: mov    QWORD PTR [rsp+0x8],rax
    0x21a8c34: jmp    21a8b45
    0x21a8c39: mov    QWORD PTR [rsp+0x8],rax
    0x21a8c3e: lea    rdi,[rsp+0x18]
    0x21a8c43: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21a8c48: jmp    21a8b52
    0x21a8c4d: mov    QWORD PTR [rsp+0x8],rax
    0x21a8c52: jmp    21a8b52
    0x21a8c57: mov    QWORD PTR [rsp+0x8],rax
    0x21a8c5c: jmp    21a8b5f
    0x21a8c61: mov    QWORD PTR [rsp+0x8],rax
    0x21a8c66: lea    rdi,[rsp+0x18]
    0x21a8c6b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21a8c70: mov    rdi,QWORD PTR [rsp+0x8]
    0x21a8c75: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21a8720";
}
// XP2 pending 0x21a8d50
GameCore::AI::Targets::~Targets() {
    /* XP2 assembly
    0x21a8d50: push   rbx
    0x21a8d51: mov    rbx,rdi
    0x21a8d54: lea    rdi,[rbx+0x9a0]
    0x21a8d5b: call   1ee3490 <FAutoVariable<Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Targets>::~FAutoVariable()@plt>
    0x21a8d60: lea    rdi,[rbx+0x270]
    0x21a8d67: call   1f6f700 <FAutoVariable<GameCore::AI::CivKnowledge, GameCore::AI::Targets>::~FAutoVariable()@plt>
    0x21a8d6c: lea    rdi,[rbx+0x240]
    0x21a8d73: call   1efab20 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::~FAutoVariable()@plt>
    0x21a8d78: lea    rdi,[rbx+0x210]
    0x21a8d7f: call   1eb7920 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> >, true, true>::~rbtree()@plt>
    0x21a8d84: lea    rdi,[rbx+0x1e0]
    0x21a8d8b: call   1eb7920 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> >, true, true>::~rbtree()@plt>
    0x21a8d90: lea    rdi,[rbx+0x1d0]
    0x21a8d97: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8d9c: lea    rdi,[rbx+0x1c0]
    0x21a8da3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8da8: lea    rdi,[rbx+0x1b0]
    0x21a8daf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8db4: lea    rdi,[rbx+0x1a0]
    0x21a8dbb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8dc0: lea    rdi,[rbx+0x190]
    0x21a8dc7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8dcc: lea    rdi,[rbx+0x180]
    0x21a8dd3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8dd8: lea    rdi,[rbx+0x170]
    0x21a8ddf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8de4: lea    rdi,[rbx+0x160]
    0x21a8deb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8df0: lea    rdi,[rbx+0x150]
    0x21a8df7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8dfc: lea    rdi,[rbx+0x140]
    0x21a8e03: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8e08: lea    rdi,[rbx+0x130]
    0x21a8e0f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8e14: lea    rdi,[rbx+0x120]
    0x21a8e1b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8e20: lea    rdi,[rbx+0x108]
    0x21a8e27: call   1e83030 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Targets>::~FAutoVariable()@plt>
    0x21a8e2c: lea    rdi,[rbx+0xf0]
    0x21a8e33: call   1f62740 <FAutoVariable<bool, GameCore::AI::Targets>::~FAutoVariable()@plt>
    0x21a8e38: lea    rdi,[rbx+0xd8]
    0x21a8e3f: call   1e86be0 <FAutoVariable<int, GameCore::AI::Targets>::~FAutoVariable()@plt>
    0x21a8e44: lea    rdi,[rbx+0xb8]
    0x21a8e4b: call   1f89200 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void>::~IndexList()@plt>
    0x21a8e50: mov    rdi,rbx
    0x21a8e53: pop    rbx
    0x21a8e54: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    throw "TODO: reconstruct 0x21a8d50";
}
// XP2 pending 0x21a8e60
bool GameCore::AI::Targets::Initialize(GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x21a8e60: push   r15
    0x21a8e62: push   r14
    0x21a8e64: push   rbx
    0x21a8e65: sub    rsp,0x10
    0x21a8e69: mov    r14,rsi
    0x21a8e6c: mov    rbx,rdi
    0x21a8e6f: cmp    BYTE PTR [rbx+0x98],0x0
    0x21a8e76: jne    21a8f6f
    0x21a8e7c: mov    QWORD PTR [rbx+0xa0],r14
    0x21a8e83: mov    BYTE PTR [rsp+0x7],0x0
    0x21a8e88: lea    rdi,[rbx+0xf0]
    0x21a8e8f: lea    rsi,[rsp+0x7]
    0x21a8e94: call   1eb9da0 <FAutoVariable<bool, GameCore::AI::Targets>::operator=(bool&&)@plt>
    0x21a8e99: lea    rdi,[rbx+0x240]
    0x21a8ea0: call   1e7ffc0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::edit()@plt>
    0x21a8ea5: mov    esi,0x19
    0x21a8eaa: mov    rdi,rax
    0x21a8ead: call   1f49fe0 <GameCore::AI::TargetList::reserve(unsigned int)@plt>
    0x21a8eb2: mov    rdi,rbx
    0x21a8eb5: call   1f10380 <GameCore::AI::Targets::InitArchive()@plt>
    0x21a8eba: mov    rdi,r14
    0x21a8ebd: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x21a8ec2: test   al,al
    0x21a8ec4: je     21a8ecf
    0x21a8ec6: mov    rax,QWORD PTR [rip+0x196b643]        # 3b14510 <GameCore::AI::Targets::PrioritizeUnitsNearCamps()+0x196c910>
    0x21a8ecd: jmp    21a8ed6
    0x21a8ecf: mov    rax,QWORD PTR [rip+0x196e162]        # 3b17038 <GameCore::AI::Targets::PrioritizeUnitsNearMyCities()+0x196f2b8>
    0x21a8ed6: mov    QWORD PTR [rbx+0xa8],rax
    0x21a8edd: mov    QWORD PTR [rbx+0xb0],0x0
    0x21a8ee8: lea    rdi,[rbx+0xb8]
    0x21a8eef: mov    BYTE PTR [rsp+0x6],0x1
    0x21a8ef4: lea    rsi,[rsp+0x6]
    0x21a8ef9: call   1e5c7f0 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void>::Reset(bool const&)@plt>
    0x21a8efe: mov    DWORD PTR [rsp+0xc],0x0
    0x21a8f06: lea    r15,[rbx+0xd8]
    0x21a8f0d: lea    rsi,[rsp+0xc]
    0x21a8f12: mov    rdi,r15
    0x21a8f15: call   1e46c90 <FAutoVariable<int, GameCore::AI::Targets>::operator=(int&&)@plt>
    0x21a8f1a: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21a8f21: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x21a8f26: test   al,al
    0x21a8f28: je     21a8f49
    0x21a8f2a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21a8f2f: test   rax,rax
    0x21a8f32: je     21a8f49
    0x21a8f34: mov    DWORD PTR [rsp+0x8],0x1
    0x21a8f3c: lea    rsi,[rsp+0x8]
    0x21a8f41: mov    rdi,r15
    0x21a8f44: call   1e46c90 <FAutoVariable<int, GameCore::AI::Targets>::operator=(int&&)@plt>
    0x21a8f49: lea    rdi,[rbx+0x270]
    0x21a8f50: call   1f30930 <FAutoVariable<GameCore::AI::CivKnowledge, GameCore::AI::Targets>::edit()@plt>
    0x21a8f55: mov    rdi,rax
    0x21a8f58: mov    rsi,r14
    0x21a8f5b: call   1f43a60 <GameCore::AI::CivKnowledge::Initialize(GameCore::Player::Instance*)@plt>
    0x21a8f60: mov    rdi,rbx
    0x21a8f63: call   1ef9f90 <GameCore::AI::Targets::InitializeSignals()@plt>
    0x21a8f68: mov    BYTE PTR [rbx+0x98],0x1
    0x21a8f6f: mov    al,0x1
    0x21a8f71: add    rsp,0x10
    0x21a8f75: pop    rbx
    0x21a8f76: pop    r14
    0x21a8f78: pop    r15
    0x21a8f7a: ret
    */
    throw "TODO: reconstruct 0x21a8e60";
}
// XP2 pending 0x21a8f80
bool GameCore::AI::Targets::IsInitialized() const {
    /* XP2 assembly
    0x21a8f80: mov    al,BYTE PTR [rdi+0x98]
    0x21a8f86: ret
    */
    throw "TODO: reconstruct 0x21a8f80";
}
// XP2 pending 0x21a8f90
void GameCore::AI::Targets::Uninitialize() {
    /* XP2 assembly
    0x21a8f90: push   r14
    0x21a8f92: push   rbx
    0x21a8f93: push   rax
    0x21a8f94: mov    rbx,rdi
    0x21a8f97: cmp    BYTE PTR [rbx+0x98],0x0
    0x21a8f9e: je     21a9143
    0x21a8fa4: mov    BYTE PTR [rbx+0x98],0x0
    0x21a8fab: mov    esi,0xffffffff
    0x21a8fb0: mov    rdi,rbx
    0x21a8fb3: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x21a8fb8: lea    rdi,[rbx+0x9a0]
    0x21a8fbf: call   1fb67e0 <FAutoVariable<Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Targets>::edit()@plt>
    0x21a8fc4: mov    rdi,rax
    0x21a8fc7: call   1ea42a0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21a8fcc: lea    rdi,[rbx+0x240]
    0x21a8fd3: call   1e7ffc0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::edit()@plt>
    0x21a8fd8: mov    rdi,rax
    0x21a8fdb: call   1e1a290 <GameCore::AI::TargetList::clear()@plt>
    0x21a8fe0: lea    rdi,[rbx+0x270]
    0x21a8fe7: call   1f30930 <FAutoVariable<GameCore::AI::CivKnowledge, GameCore::AI::Targets>::edit()@plt>
    0x21a8fec: mov    rdi,rax
    0x21a8fef: call   1fa4a00 <GameCore::AI::CivKnowledge::Uninitialize()@plt>
    0x21a8ff4: mov    BYTE PTR [rsp+0x7],0x0
    0x21a8ff9: lea    rdi,[rbx+0xf0]
    0x21a9000: lea    rsi,[rsp+0x7]
    0x21a9005: call   1eb9da0 <FAutoVariable<bool, GameCore::AI::Targets>::operator=(bool&&)@plt>
    0x21a900a: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21a9011: test   rdi,rdi
    0x21a9014: je     21a9143
    0x21a901a: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21a901f: lea    rdi,[rax+0x1f8]
    0x21a9026: lea    rsi,[rbx+0x120]
    0x21a902d: call   1e2fe60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21a9032: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21a9039: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21a903e: lea    rdi,[rax+0x228]
    0x21a9045: lea    rsi,[rbx+0x130]
    0x21a904c: call   1f10db0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21a9051: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21a9058: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21a905d: lea    rdi,[rax+0x2b8]
    0x21a9064: lea    rsi,[rbx+0x180]
    0x21a906b: call   1f55500 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21a9070: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21a9077: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21a907c: lea    rdi,[rax+0xc0]
    0x21a9083: lea    rsi,[rbx+0x1a0]
    0x21a908a: call   1ea4a70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21a908f: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21a9096: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21a909b: lea    rdi,[rax+0x78]
    0x21a909f: lea    rsi,[rbx+0x1b0]
    0x21a90a6: call   1ecb390 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21a90ab: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21a90b0: mov    rdi,rax
    0x21a90b3: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x21a90b8: mov    r14,rax
    0x21a90bb: lea    rdi,[r14+0x10c8]
    0x21a90c2: lea    rsi,[rbx+0x140]
    0x21a90c9: call   1e8e530 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21a90ce: lea    rdi,[r14+0x2e8]
    0x21a90d5: lea    rsi,[rbx+0x150]
    0x21a90dc: call   1ea2e40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21a90e1: lea    rdi,[r14+0x4c8]
    0x21a90e8: lea    rsi,[rbx+0x190]
    0x21a90ef: call   1f5db00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Combat::Results const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21a90f4: lea    rdi,[r14+0x900]
    0x21a90fb: lea    rsi,[rbx+0x160]
    0x21a9102: call   1f0cb50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21a9107: lea    rdi,[r14+0xc78]
    0x21a910e: lea    rsi,[rbx+0x170]
    0x21a9115: call   1e034c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21a911a: lea    rdi,[r14+0xcc0]
    0x21a9121: lea    rsi,[rbx+0x1c0]
    0x21a9128: call   1f96ce0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21a912d: lea    rdi,[r14+0x930]
    0x21a9134: add    rbx,0x1d0
    0x21a913b: mov    rsi,rbx
    0x21a913e: call   1eb5dd0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21a9143: add    rsp,0x8
    0x21a9147: pop    rbx
    0x21a9148: pop    r14
    0x21a914a: ret
    */
    throw "TODO: reconstruct 0x21a8f90";
}
// XP2 pending 0x21a9150
void GameCore::AI::Targets::InitializePostLoad() {
    /* XP2 assembly
    0x21a9150: ret
    */
    throw "TODO: reconstruct 0x21a9150";
}
// XP2 pending 0x213c9c0
int GameCore::AI::Targets::GetReleaseTurn() const {
    /* XP2 assembly
    0x213c9c0: mov    eax,DWORD PTR [rdi+0xe8]
    0x213c9c6: ret
    */
    throw "TODO: reconstruct 0x213c9c0";
}
// XP2 pending 0x21ab6f0
GameCore::AI::CivKnowledge & GameCore::AI::Targets::EditKnowledgeBase() {
    /* XP2 assembly
    0x21ab6f0: push   rax
    0x21ab6f1: add    rdi,0x270
    0x21ab6f8: call   1f30930 <FAutoVariable<GameCore::AI::CivKnowledge, GameCore::AI::Targets>::edit()@plt>
    0x21ab6fd: pop    rcx
    0x21ab6fe: ret
    */
    throw "TODO: reconstruct 0x21ab6f0";
}
// XP2 pending 0x21aa8a0
const GameCore::AI::CivKnowledge & GameCore::AI::Targets::GetKnowledgeBase() const {
    /* XP2 assembly
    0x21aa8a0: lea    rax,[rdi+0x280]
    0x21aa8a7: ret
    */
    throw "TODO: reconstruct 0x21aa8a0";
}
// XP2 pending 0x21ab700
float GameCore::AI::Targets::GetRegionPercentRevealed(GameCore::IDType regionId) const {
    /* XP2 assembly
    0x21ab700: push   rbx
    0x21ab701: sub    rsp,0x20
    0x21ab705: mov    rbx,rdi
    0x21ab708: mov    DWORD PTR [rsp+0xc],esi
    0x21ab70c: add    rbx,0x1e0
    0x21ab713: lea    rsi,[rsp+0xc]
    0x21ab718: mov    rdi,rbx
    0x21ab71b: call   1e6bb10 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> >, true, true>::find(unsigned int const&) const@plt>
    0x21ab720: mov    QWORD PTR [rsp+0x10],rax
    0x21ab725: mov    rdi,rbx
    0x21ab728: call   1eceda0 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> >, true, true>::end() const@plt>
    0x21ab72d: mov    QWORD PTR [rsp+0x18],rax
    0x21ab732: lea    rdi,[rsp+0x10]
    0x21ab737: lea    rsi,[rsp+0x18]
    0x21ab73c: call   1f30810 <bool eastl::operator!=<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const&>(eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const&> const&, eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const&> const&)@plt>
    0x21ab741: xorps  xmm0,xmm0
    0x21ab744: test   al,al
    0x21ab746: je     21ab786
    0x21ab748: lea    rbx,[rsp+0x10]
    0x21ab74d: mov    rdi,rbx
    0x21ab750: call   1fb7800 <eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const&>::operator->() const@plt>
    0x21ab755: mov    eax,DWORD PTR [rax+0x8]
    0x21ab758: xorps  xmm0,xmm0
    0x21ab75b: cvtsi2ss xmm0,rax
    0x21ab760: movss  DWORD PTR [rsp+0x8],xmm0
    0x21ab766: mov    rdi,rbx
    0x21ab769: call   1fb7800 <eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const&>::operator->() const@plt>
    0x21ab76e: mov    eax,DWORD PTR [rax+0x4]
    0x21ab771: xorps  xmm0,xmm0
    0x21ab774: cvtsi2ss xmm0,rax
    0x21ab779: movss  xmm1,DWORD PTR [rsp+0x8]
    0x21ab77f: divss  xmm1,xmm0
    0x21ab783: movaps xmm0,xmm1
    0x21ab786: add    rsp,0x20
    0x21ab78a: pop    rbx
    0x21ab78b: ret
    */
    throw "TODO: reconstruct 0x21ab700";
}
// XP2 pending 0x21ab790
float GameCore::AI::Targets::GetAreaPercentRevealed(GameCore::IDType areaId) const {
    /* XP2 assembly
    0x21ab790: push   rbx
    0x21ab791: sub    rsp,0x20
    0x21ab795: mov    rbx,rdi
    0x21ab798: mov    DWORD PTR [rsp+0xc],esi
    0x21ab79c: add    rbx,0x210
    0x21ab7a3: lea    rsi,[rsp+0xc]
    0x21ab7a8: mov    rdi,rbx
    0x21ab7ab: call   1e6bb10 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> >, true, true>::find(unsigned int const&) const@plt>
    0x21ab7b0: mov    QWORD PTR [rsp+0x10],rax
    0x21ab7b5: mov    rdi,rbx
    0x21ab7b8: call   1eceda0 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> >, true, true>::end() const@plt>
    0x21ab7bd: mov    QWORD PTR [rsp+0x18],rax
    0x21ab7c2: lea    rdi,[rsp+0x10]
    0x21ab7c7: lea    rsi,[rsp+0x18]
    0x21ab7cc: call   1f30810 <bool eastl::operator!=<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const&>(eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const&> const&, eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const&> const&)@plt>
    0x21ab7d1: xorps  xmm0,xmm0
    0x21ab7d4: test   al,al
    0x21ab7d6: je     21ab816
    0x21ab7d8: lea    rbx,[rsp+0x10]
    0x21ab7dd: mov    rdi,rbx
    0x21ab7e0: call   1fb7800 <eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const&>::operator->() const@plt>
    0x21ab7e5: mov    eax,DWORD PTR [rax+0x8]
    0x21ab7e8: xorps  xmm0,xmm0
    0x21ab7eb: cvtsi2ss xmm0,rax
    0x21ab7f0: movss  DWORD PTR [rsp+0x8],xmm0
    0x21ab7f6: mov    rdi,rbx
    0x21ab7f9: call   1fb7800 <eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const&>::operator->() const@plt>
    0x21ab7fe: mov    eax,DWORD PTR [rax+0x4]
    0x21ab801: xorps  xmm0,xmm0
    0x21ab804: cvtsi2ss xmm0,rax
    0x21ab809: movss  xmm1,DWORD PTR [rsp+0x8]
    0x21ab80f: divss  xmm1,xmm0
    0x21ab813: movaps xmm0,xmm1
    0x21ab816: add    rsp,0x20
    0x21ab81a: pop    rbx
    0x21ab81b: ret
    */
    throw "TODO: reconstruct 0x21ab790";
}
// XP2 pending 0x21ab820
int GameCore::AI::Targets::NumNotVisibleTiles() const {
    /* XP2 assembly
    0x21ab820: push   r15
    0x21ab822: push   r14
    0x21ab824: push   rbx
    0x21ab825: sub    rsp,0x10
    0x21ab829: mov    rbx,rdi
    0x21ab82c: add    rbx,0x210
    0x21ab833: mov    rdi,rbx
    0x21ab836: call   1f4a1b0 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> >, true, true>::begin() const@plt>
    0x21ab83b: mov    QWORD PTR [rsp+0x8],rax
    0x21ab840: mov    rdi,rbx
    0x21ab843: call   1eceda0 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> >, true, true>::end() const@plt>
    0x21ab848: mov    QWORD PTR [rsp],rax
    0x21ab84c: lea    rdi,[rsp+0x8]
    0x21ab851: mov    rsi,rsp
    0x21ab854: call   1f30810 <bool eastl::operator!=<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const&>(eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const&> const&, eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const&> const&)@plt>
    0x21ab859: xor    ebx,ebx
    0x21ab85b: test   al,al
    0x21ab85d: je     21ab895
    0x21ab85f: xor    ebx,ebx
    0x21ab861: lea    r14,[rsp+0x8]
    0x21ab866: mov    r15,rsp
    0x21ab869: nop    DWORD PTR [rax+0x0]
    0x21ab870: mov    rdi,r14
    0x21ab873: call   1e9bd90 <eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const&>::operator*() const@plt>
    0x21ab878: add    ebx,DWORD PTR [rax+0x4]
    0x21ab87b: sub    ebx,DWORD PTR [rax+0xc]
    0x21ab87e: mov    rdi,r14
    0x21ab881: call   1ed09e0 <eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const&>::operator++()@plt>
    0x21ab886: mov    rdi,r14
    0x21ab889: mov    rsi,r15
    0x21ab88c: call   1f30810 <bool eastl::operator!=<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const&>(eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const&> const&, eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const&> const&)@plt>
    0x21ab891: test   al,al
    0x21ab893: jne    21ab870
    0x21ab895: mov    eax,ebx
    0x21ab897: add    rsp,0x10
    0x21ab89b: pop    rbx
    0x21ab89c: pop    r14
    0x21ab89e: pop    r15
    0x21ab8a0: ret
    */
    throw "TODO: reconstruct 0x21ab820";
}
// XP2 pending 0x21ab8b0
int GameCore::AI::Targets::NumUnrevealedTiles() const {
    /* XP2 assembly
    0x21ab8b0: push   r15
    0x21ab8b2: push   r14
    0x21ab8b4: push   rbx
    0x21ab8b5: sub    rsp,0x10
    0x21ab8b9: mov    rbx,rdi
    0x21ab8bc: add    rbx,0x210
    0x21ab8c3: mov    rdi,rbx
    0x21ab8c6: call   1f4a1b0 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> >, true, true>::begin() const@plt>
    0x21ab8cb: mov    QWORD PTR [rsp+0x8],rax
    0x21ab8d0: mov    rdi,rbx
    0x21ab8d3: call   1eceda0 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> >, true, true>::end() const@plt>
    0x21ab8d8: mov    QWORD PTR [rsp],rax
    0x21ab8dc: lea    rdi,[rsp+0x8]
    0x21ab8e1: mov    rsi,rsp
    0x21ab8e4: call   1f30810 <bool eastl::operator!=<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const&>(eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const&> const&, eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const&> const&)@plt>
    0x21ab8e9: xor    ebx,ebx
    0x21ab8eb: test   al,al
    0x21ab8ed: je     21ab925
    0x21ab8ef: xor    ebx,ebx
    0x21ab8f1: lea    r14,[rsp+0x8]
    0x21ab8f6: mov    r15,rsp
    0x21ab8f9: nop    DWORD PTR [rax+0x0]
    0x21ab900: mov    rdi,r14
    0x21ab903: call   1e9bd90 <eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const&>::operator*() const@plt>
    0x21ab908: add    ebx,DWORD PTR [rax+0x4]
    0x21ab90b: sub    ebx,DWORD PTR [rax+0x8]
    0x21ab90e: mov    rdi,r14
    0x21ab911: call   1ed09e0 <eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const&>::operator++()@plt>
    0x21ab916: mov    rdi,r14
    0x21ab919: mov    rsi,r15
    0x21ab91c: call   1f30810 <bool eastl::operator!=<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const&>(eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const&> const&, eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> const&> const&)@plt>
    0x21ab921: test   al,al
    0x21ab923: jne    21ab900
    0x21ab925: mov    eax,ebx
    0x21ab927: add    rsp,0x10
    0x21ab92b: pop    rbx
    0x21ab92c: pop    r14
    0x21ab92e: pop    r15
    0x21ab930: ret
    */
    throw "TODO: reconstruct 0x21ab8b0";
}
// XP2 pending 0x21a9160
void GameCore::AI::Targets::CollectTargets() {
    /* XP2 assembly
    0x21a9160: push   rbp
    0x21a9161: push   r15
    0x21a9163: push   r14
    0x21a9165: push   r13
    0x21a9167: push   r12
    0x21a9169: push   rbx
    0x21a916a: sub    rsp,0x128
    0x21a9171: mov    r15,rdi
    0x21a9174: lea    rdi,[r15+0x240]
    0x21a917b: mov    QWORD PTR [rsp+0x8],rdi
    0x21a9180: call   1e7ffc0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::edit()@plt>
    0x21a9185: mov    rdi,rax
    0x21a9188: call   1e1a290 <GameCore::AI::TargetList::clear()@plt>
    0x21a918d: lea    rdi,[rsp+0xe0]
    0x21a9195: call   1e80050 <std::MSVC2012::unordered_set<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> >::unordered_set()@plt>
    0x21a919a: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x21a919f: mov    r14,rax
    0x21a91a2: mov    rax,QWORD PTR [r14]
    0x21a91a5: mov    rdi,r14
    0x21a91a8: call   QWORD PTR [rax+0xc0]
    0x21a91ae: mov    r12,rax
    0x21a91b1: mov    rdi,QWORD PTR [r15+0xa0]
    0x21a91b8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21a91bd: mov    edi,eax
    0x21a91bf: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x21a91c4: mov    QWORD PTR [rsp+0xa8],rax
    0x21a91cc: mov    rdi,r14
    0x21a91cf: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x21a91d4: mov    r13d,eax
    0x21a91d7: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21a91dc: mov    rdi,rax
    0x21a91df: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21a91e4: mov    DWORD PTR [rsp+0xb8],eax
    0x21a91eb: mov    eax,DWORD PTR [r15+0xe8]
    0x21a91f2: mov    DWORD PTR [rsp+0xb4],eax
    0x21a91f9: lea    rbx,[r15+0x1e0]
    0x21a9200: mov    rdi,rbx
    0x21a9203: call   1e74510 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> >, true, true>::size() const@plt>
    0x21a9208: test   eax,eax
    0x21a920a: mov    QWORD PTR [rsp+0x70],r15
    0x21a920f: mov    QWORD PTR [rsp+0x88],rbx
    0x21a9217: je     21a92fc
    0x21a921d: lea    rdi,[rsp+0x18]
    0x21a9222: mov    rsi,rbx
    0x21a9225: call   1eb9740 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> >, true, true>::begin()@plt>
    0x21a922a: lea    rdi,[rsp+0x58]
    0x21a922f: mov    rsi,rbx
    0x21a9232: call   1e9eca0 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> >, true, true>::end()@plt>
    0x21a9237: lea    rdi,[rsp+0x18]
    0x21a923c: lea    rsi,[rsp+0x58]
    0x21a9241: call   1fa8c30 <bool eastl::operator!=<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>&>(eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>&> const&, eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>&> const&)@plt>
    0x21a9246: test   al,al
    0x21a9248: je     21a9287
    0x21a924a: lea    rbx,[rsp+0x18]
    0x21a924f: lea    rbp,[rsp+0x58]
    0x21a9254: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21a9260: mov    rdi,rbx
    0x21a9263: call   1e320d0 <eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>&>::operator*() const@plt>
    0x21a9268: mov    QWORD PTR [rax+0x8],0x0
    0x21a9270: mov    rdi,rbx
    0x21a9273: call   1f06f40 <eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>&>::operator++()@plt>
    0x21a9278: mov    rdi,rbx
    0x21a927b: mov    rsi,rbp
    0x21a927e: call   1fa8c30 <bool eastl::operator!=<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>&>(eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>&> const&, eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>&> const&)@plt>
    0x21a9283: test   al,al
    0x21a9285: jne    21a9260
    0x21a9287: lea    rbx,[r15+0x210]
    0x21a928e: lea    rdi,[rsp+0x18]
    0x21a9293: mov    rsi,rbx
    0x21a9296: call   1eb9740 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> >, true, true>::begin()@plt>
    0x21a929b: lea    rdi,[rsp+0x58]
    0x21a92a0: mov    rsi,rbx
    0x21a92a3: call   1e9eca0 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo> >, true, true>::end()@plt>
    0x21a92a8: lea    rdi,[rsp+0x18]
    0x21a92ad: lea    rsi,[rsp+0x58]
    0x21a92b2: call   1fa8c30 <bool eastl::operator!=<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>&>(eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>&> const&, eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>&> const&)@plt>
    0x21a92b7: test   al,al
    0x21a92b9: je     21a947e
    0x21a92bf: lea    rbx,[rsp+0x18]
    0x21a92c4: lea    rbp,[rsp+0x58]
    0x21a92c9: nop    DWORD PTR [rax+0x0]
    0x21a92d0: mov    rdi,rbx
    0x21a92d3: call   1e320d0 <eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>&>::operator*() const@plt>
    0x21a92d8: mov    QWORD PTR [rax+0x8],0x0
    0x21a92e0: mov    rdi,rbx
    0x21a92e3: call   1f06f40 <eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>&>::operator++()@plt>
    0x21a92e8: mov    rdi,rbx
    0x21a92eb: mov    rsi,rbp
    0x21a92ee: call   1fa8c30 <bool eastl::operator!=<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>&>(eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>&> const&, eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>*, eastl::pair<unsigned int const, GameCore::AI::ExplorationInfo>&> const&)@plt>
    0x21a92f3: test   al,al
    0x21a92f5: jne    21a92d0
    0x21a92f7: jmp    21a947e
    0x21a92fc: mov    rax,QWORD PTR [r14]
    0x21a92ff: mov    rdi,r14
    0x21a9302: call   QWORD PTR [rax+0x110]
    0x21a9308: mov    rbx,rax
    0x21a930b: mov    rdi,rbx
    0x21a930e: call   1f9b720 <GameCore::Map::Region::Container::begin() const@plt>
    0x21a9313: mov    DWORD PTR [rsp+0x84],r13d
    0x21a931b: mov    QWORD PTR [rsp+0xa0],r12
    0x21a9323: mov    QWORD PTR [rsp+0x58],rax
    0x21a9328: mov    rdi,rbx
    0x21a932b: call   1e261a0 <GameCore::Map::Region::Container::end() const@plt>
    0x21a9330: mov    QWORD PTR [rsp+0x50],rax
    0x21a9335: lea    rdi,[rsp+0x58]
    0x21a933a: lea    rsi,[rsp+0x50]
    0x21a933f: call   1f19730 <RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21a9344: test   al,al
    0x21a9346: je     21a93c2
    0x21a9348: lea    rbx,[rsp+0x58]
    0x21a934d: lea    r15,[rsp+0x18]
    0x21a9352: lea    r13,[rsp+0xbc]
    0x21a935a: lea    r12,[rsp+0x50]
    0x21a935f: nop
    0x21a9360: mov    rdi,rbx
    0x21a9363: call   1e5d6c0 <RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21a9368: mov    rbp,rax
    0x21a936b: mov    rdi,rbp
    0x21a936e: call   1f6a2d0 <GameCore::Map::Region::Instance::GetPlotCount() const@plt>
    0x21a9373: mov    rdi,r15
    0x21a9376: mov    esi,eax
    0x21a9378: call   1e53cc0 <GameCore::AI::ExplorationInfo::ExplorationInfo(unsigned int)@plt>
    0x21a937d: mov    rdi,rbp
    0x21a9380: call   1f82030 <GameCore::Map::Region::Instance::GetID() const@plt>
    0x21a9385: mov    DWORD PTR [rsp+0xbc],eax
    0x21a938c: mov    rdi,QWORD PTR [rsp+0x88]
    0x21a9394: mov    rsi,r13
    0x21a9397: call   1fa0b90 <eastl::map<unsigned int, GameCore::AI::ExplorationInfo, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x21a939c: mov    ecx,DWORD PTR [rsp+0x20]
    0x21a93a0: mov    DWORD PTR [rax+0x8],ecx
    0x21a93a3: mov    rcx,QWORD PTR [rsp+0x18]
    0x21a93a8: mov    QWORD PTR [rax],rcx
    0x21a93ab: mov    rdi,rbx
    0x21a93ae: call   1f54990 <RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21a93b3: mov    rdi,rbx
    0x21a93b6: mov    rsi,r12
    0x21a93b9: call   1f19730 <RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21a93be: test   al,al
    0x21a93c0: jne    21a9360
    0x21a93c2: mov    DWORD PTR [rsp+0x58],0x0
    0x21a93ca: mov    rax,QWORD PTR [r14]
    0x21a93cd: mov    rdi,r14
    0x21a93d0: call   QWORD PTR [rax+0xe0]
    0x21a93d6: lea    rsi,[rsp+0x58]
    0x21a93db: xor    edx,edx
    0x21a93dd: mov    rdi,rax
    0x21a93e0: call   1e885f0 <GameCore::Map::Area::Container::First(int*, bool) const@plt>
    0x21a93e5: mov    rbp,rax
    0x21a93e8: test   rbp,rbp
    0x21a93eb: je     21a9469
    0x21a93ed: mov    rax,QWORD PTR [rsp+0x70]
    0x21a93f2: lea    rbx,[rax+0x210]
    0x21a93f9: lea    r15,[rsp+0x18]
    0x21a93fe: lea    r13,[rsp+0x50]
    0x21a9403: lea    r12,[rsp+0x58]
    0x21a9408: nop    DWORD PTR [rax+rax*1+0x0]
    0x21a9410: mov    rdi,rbp
    0x21a9413: call   1f62040 <GameCore::Map::Area::Instance::GetPlotCount() const@plt>
    0x21a9418: mov    rdi,r15
    0x21a941b: mov    esi,eax
    0x21a941d: call   1e53cc0 <GameCore::AI::ExplorationInfo::ExplorationInfo(unsigned int)@plt>
    0x21a9422: mov    rdi,rbp
    0x21a9425: call   1f7c790 <GameCore::Map::Area::Instance::GetID() const@plt>
    0x21a942a: mov    DWORD PTR [rsp+0x50],eax
    0x21a942e: mov    rdi,rbx
    0x21a9431: mov    rsi,r13
    0x21a9434: call   1fa0b90 <eastl::map<unsigned int, GameCore::AI::ExplorationInfo, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x21a9439: mov    ecx,DWORD PTR [rsp+0x20]
    0x21a943d: mov    DWORD PTR [rax+0x8],ecx
    0x21a9440: mov    rcx,QWORD PTR [rsp+0x18]
    0x21a9445: mov    QWORD PTR [rax],rcx
    0x21a9448: mov    rax,QWORD PTR [r14]
    0x21a944b: mov    rdi,r14
    0x21a944e: call   QWORD PTR [rax+0xe0]
    0x21a9454: xor    edx,edx
    0x21a9456: mov    rdi,rax
    0x21a9459: mov    rsi,r12
    0x21a945c: call   1e1b590 <GameCore::Map::Area::Container::Next(int*, bool) const@plt>
    0x21a9461: mov    rbp,rax
    0x21a9464: test   rbp,rbp
    0x21a9467: jne    21a9410
    0x21a9469: mov    r15,QWORD PTR [rsp+0x70]
    0x21a946e: mov    r12,QWORD PTR [rsp+0xa0]
    0x21a9476: mov    r13d,DWORD PTR [rsp+0x84]
    0x21a947e: mov    rdi,r14
    0x21a9481: call   1e61bd0 <GameCore::Map::Instance::GetImprovementBuilder() const@plt>
    0x21a9486: mov    rdi,rax
    0x21a9489: call   1e0c1c0 <GameCore::Map::Improvement::Builder::GetBarbarianCampImprovement() const@plt>
    0x21a948e: mov    ebx,eax
    0x21a9490: lea    rdi,[rsp+0x18]
    0x21a9495: call   1ed3510 <GameCore::AI::AiTarget::AiTarget()@plt>
    0x21a949a: mov    rdi,QWORD PTR [r15+0xa0]
    0x21a94a1: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21a94a6: mov    DWORD PTR [rsp+0x4c],eax
    0x21a94aa: mov    rdi,QWORD PTR [r15+0xa0]
    0x21a94b1: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21a94b6: mov    QWORD PTR [rsp+0x78],rax
    0x21a94bb: xor    esi,esi
    0x21a94bd: mov    rdi,r12
    0x21a94c0: call   1e27500 <GameCore::Map::UnitContainer::FindLayer(unsigned int) const@plt>
    0x21a94c5: mov    QWORD PTR [rsp+0xd0],rax
    0x21a94cd: mov    esi,0x3
    0x21a94d2: mov    rdi,r12
    0x21a94d5: call   1e27500 <GameCore::Map::UnitContainer::FindLayer(unsigned int) const@plt>
    0x21a94da: mov    QWORD PTR [rsp+0xc8],rax
    0x21a94e2: mov    DWORD PTR [rsp+0x94],ebx
    0x21a94e9: mov    esi,0x1
    0x21a94ee: mov    QWORD PTR [rsp+0xa0],r12
    0x21a94f6: mov    rdi,r12
    0x21a94f9: call   1e27500 <GameCore::Map::UnitContainer::FindLayer(unsigned int) const@plt>
    0x21a94fe: mov    QWORD PTR [rsp+0xd8],rax
    0x21a9506: test   r13d,r13d
    0x21a9509: jle    21aa5d1
    0x21a950f: lea    rax,[r15+0x210]
    0x21a9516: mov    QWORD PTR [rsp+0xc0],rax
    0x21a951e: lea    rax,[r15+0xb8]
    0x21a9525: mov    QWORD PTR [rsp+0x40],rax
    0x21a952a: xor    ebx,ebx
    0x21a952c: mov    DWORD PTR [rsp+0x84],r13d
    0x21a9534: mov    rdi,QWORD PTR [rsp+0xa8]
    0x21a953c: mov    esi,ebx
    0x21a953e: call   1e6db60 <GameCore::Map::Player::Visibility::Instance::IsVisible(unsigned int) const@plt>
    0x21a9543: test   al,al
    0x21a9545: mov    QWORD PTR [rsp+0x98],rbx
    0x21a954d: je     21a9760
    0x21a9553: mov    rax,QWORD PTR [r14]
    0x21a9556: mov    rdi,r14
    0x21a9559: mov    esi,ebx
    0x21a955b: call   QWORD PTR [rax+0x58]
    0x21a955e: mov    r13,rax
    0x21a9561: mov    rdi,r13
    0x21a9564: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x21a9569: test   rax,rax
    0x21a956c: mov    rbx,QWORD PTR [rsp+0x88]
    0x21a9574: lea    rbp,[rsp+0x58]
    0x21a9579: je     21a95aa
    0x21a957b: mov    rdi,rax
    0x21a957e: call   1f82030 <GameCore::Map::Region::Instance::GetID() const@plt>
    0x21a9583: mov    DWORD PTR [rsp+0x58],eax
    0x21a9587: mov    rdi,rbx
    0x21a958a: mov    rsi,rbp
    0x21a958d: call   1fa0b90 <eastl::map<unsigned int, GameCore::AI::ExplorationInfo, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x21a9592: add    DWORD PTR [rax+0x4],0x1
    0x21a9596: add    DWORD PTR [rax+0x8],0x1
    0x21a959a: lea    rdi,[rsp+0xe0]
    0x21a95a2: mov    rsi,rbp
    0x21a95a5: call   1ea2160 <std::MSVC2012::unordered_set<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> >::insert(unsigned int const&)@plt>
    0x21a95aa: mov    rdi,r13
    0x21a95ad: call   1f3a0b0 <GameCore::Map::Plot::Instance::GetArea() const@plt>
    0x21a95b2: test   rax,rax
    0x21a95b5: je     21a95db
    0x21a95b7: mov    rdi,rax
    0x21a95ba: call   1f7c790 <GameCore::Map::Area::Instance::GetID() const@plt>
    0x21a95bf: mov    DWORD PTR [rsp+0x58],eax
    0x21a95c3: mov    rdi,QWORD PTR [rsp+0xc0]
    0x21a95cb: mov    rsi,rbp
    0x21a95ce: call   1fa0b90 <eastl::map<unsigned int, GameCore::AI::ExplorationInfo, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x21a95d3: add    DWORD PTR [rax+0x4],0x1
    0x21a95d7: add    DWORD PTR [rax+0x8],0x1
    0x21a95db: mov    eax,DWORD PTR [rsp+0xb4]
    0x21a95e2: cmp    DWORD PTR [rsp+0xb8],eax
    0x21a95e9: jge    21a9610
    0x21a95eb: mov    rdi,r13
    0x21a95ee: call   1fb97b0 <GameCore::Map::Plot::Instance::IsOwned() const@plt>
    0x21a95f3: test   al,al
    0x21a95f5: je     21a9610
    0x21a95f7: mov    rdi,r13
    0x21a95fa: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x21a95ff: cmp    eax,DWORD PTR [rsp+0x4c]
    0x21a9603: jne    21aa5b0
    0x21a9609: nop    DWORD PTR [rax+0x0]
    0x21a9610: lea    rdi,[rsp+0x58]
    0x21a9615: mov    rsi,r13
    0x21a9618: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x21a961d: mov    rax,QWORD PTR [rsp+0x58]
    0x21a9622: mov    QWORD PTR [rsp+0x1c],rax
    0x21a9627: mov    rdi,r13
    0x21a962a: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x21a962f: mov    r12d,eax
    0x21a9632: mov    rax,QWORD PTR [r13+0x0]
    0x21a9636: mov    rdi,r13
    0x21a9639: call   QWORD PTR [rax+0x38]
    0x21a963c: mov    rdi,rax
    0x21a963f: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x21a9644: cmp    eax,0xffffffff
    0x21a9647: je     21a9c83
    0x21a964d: mov    rax,QWORD PTR [r13+0x0]
    0x21a9651: mov    rdi,r13
    0x21a9654: call   QWORD PTR [rax+0x38]
    0x21a9657: lea    rbx,[rsp+0x50]
    0x21a965c: mov    rdi,rbx
    0x21a965f: mov    rsi,rax
    0x21a9662: call   1e09c10 <GameCore::Map::Plot::CityAttributes::GetDistrict() const@plt>
    0x21a9667: mov    rdi,rbx
    0x21a966a: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x21a966f: mov    r15d,eax
    0x21a9672: mov    rax,QWORD PTR [r13+0x0]
    0x21a9676: mov    rdi,r13
    0x21a9679: call   QWORD PTR [rax+0x38]
    0x21a967c: mov    rdi,rbx
    0x21a967f: mov    rsi,rax
    0x21a9682: call   1e09c10 <GameCore::Map::Plot::CityAttributes::GetDistrict() const@plt>
    0x21a9687: lea    rdi,[rsp+0x28]
    0x21a968c: mov    rsi,rbx
    0x21a968f: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x21a9694: mov    rbp,QWORD PTR [rsp+0x70]
    0x21a9699: mov    rdi,QWORD PTR [rbp+0xa0]
    0x21a96a0: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x21a96a5: mov    rdi,rax
    0x21a96a8: mov    rsi,QWORD PTR [rsp+0x98]
    0x21a96b0: call   1e13e10 <GameCore::AI::InfluenceMap::GetInfluence(int) const@plt>
    0x21a96b5: mov    DWORD PTR [rsp+0xb0],r12d
    0x21a96bd: mov    DWORD PTR [rsp+0x34],eax
    0x21a96c1: mov    WORD PTR [rsp+0x38],0x100
    0x21a96c8: mov    rax,QWORD PTR [r13+0x0]
    0x21a96cc: mov    rdi,r13
    0x21a96cf: call   QWORD PTR [rax+0x38]
    0x21a96d2: mov    rdi,rbx
    0x21a96d5: mov    rsi,rax
    0x21a96d8: call   1e09c10 <GameCore::Map::Plot::CityAttributes::GetDistrict() const@plt>
    0x21a96dd: mov    rdi,rbx
    0x21a96e0: call   1eb3f60 <GameCore::City::CManager::GetDistrict(GameCore::Player::ComponentID const&)@plt>
    0x21a96e5: mov    r12,rax
    0x21a96e8: mov    rdi,r12
    0x21a96eb: call   1f6bb70 <GameCore::District::Instance::IsDefensible() const@plt>
    0x21a96f0: mov    BYTE PTR [rsp+0x17],al
    0x21a96f4: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x21a96f9: mov    rbx,rax
    0x21a96fc: mov    rdi,r12
    0x21a96ff: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x21a9704: mov    rdi,rbx
    0x21a9707: mov    esi,eax
    0x21a9709: call   1e67c10 <GameCore::Rules::Economic::Instance::IsSpecialtyDistrict(GameCore::DistrictTypes)@plt>
    0x21a970e: mov    ebx,eax
    0x21a9710: cmp    r15d,DWORD PTR [rsp+0x4c]
    0x21a9715: jne    21a98fc
    0x21a971b: mov    rax,QWORD PTR [rip+0x1963166]        # 3b0c888 <GameCore::AI::TARGET_MY_CITY-0xf4010>
    0x21a9722: mov    esi,DWORD PTR [rax]
    0x21a9724: mov    rdi,QWORD PTR [rsp+0x40]
    0x21a9729: call   1fa5980 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void>::operator[](int)@plt>
    0x21a972e: cmp    BYTE PTR [rax],0x0
    0x21a9731: je     21a9c70
    0x21a9737: mov    rax,QWORD PTR [rip+0x196314a]        # 3b0c888 <GameCore::AI::TARGET_MY_CITY-0xf4010>
    0x21a973e: mov    eax,DWORD PTR [rax]
    0x21a9740: mov    DWORD PTR [rsp+0x18],eax
    0x21a9744: mov    rdi,QWORD PTR [rsp+0x8]
    0x21a9749: call   1e7ffc0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::edit()@plt>
    0x21a974e: mov    rdi,rax
    0x21a9751: lea    rsi,[rsp+0x18]
    0x21a9756: call   1fb7ba0 <GameCore::AI::TargetList::push_back(GameCore::AI::AiTarget&)@plt>
    0x21a975b: jmp    21a9c70
    0x21a9760: mov    rdi,QWORD PTR [rsp+0xa8]
    0x21a9768: mov    esi,ebx
    0x21a976a: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x21a976f: test   al,al
    0x21a9771: je     21aa5b0
    0x21a9777: mov    rax,QWORD PTR [r14]
    0x21a977a: mov    rdi,r14
    0x21a977d: mov    rsi,QWORD PTR [rsp+0x98]
    0x21a9785: call   QWORD PTR [rax+0x58]
    0x21a9788: mov    rbp,rax
    0x21a978b: mov    rdi,rbp
    0x21a978e: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x21a9793: test   rax,rax
    0x21a9796: je     21a97e1
    0x21a9798: mov    rdi,rax
    0x21a979b: call   1f82030 <GameCore::Map::Region::Instance::GetID() const@plt>
    0x21a97a0: mov    DWORD PTR [rsp+0x58],eax
    0x21a97a4: mov    rdi,QWORD PTR [rsp+0x88]
    0x21a97ac: lea    rbx,[rsp+0x58]
    0x21a97b1: mov    rsi,rbx
    0x21a97b4: call   1fa0b90 <eastl::map<unsigned int, GameCore::AI::ExplorationInfo, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x21a97b9: add    DWORD PTR [rax+0x4],0x1
    0x21a97bd: mov    rdi,QWORD PTR [rsp+0xc0]
    0x21a97c5: mov    rsi,rbx
    0x21a97c8: call   1fa0b90 <eastl::map<unsigned int, GameCore::AI::ExplorationInfo, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x21a97cd: add    DWORD PTR [rax+0x4],0x1
    0x21a97d1: lea    rdi,[rsp+0xe0]
    0x21a97d9: mov    rsi,rbx
    0x21a97dc: call   1ea2160 <std::MSVC2012::unordered_set<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> >::insert(unsigned int const&)@plt>
    0x21a97e1: mov    rdi,rbp
    0x21a97e4: call   1e56420 <GameCore::Map::Plot::Instance::IsGoodyHut() const@plt>
    0x21a97e9: test   al,al
    0x21a97eb: je     21a987a
    0x21a97f1: mov    rax,QWORD PTR [rip+0x1963ee0]        # 3b0d6d8 <GameCore::AI::TARGET_GOODY_HUT-0xf31f8>
    0x21a97f8: mov    esi,DWORD PTR [rax]
    0x21a97fa: mov    rdi,QWORD PTR [rsp+0x40]
    0x21a97ff: call   1fa5980 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void>::operator[](int)@plt>
    0x21a9804: cmp    BYTE PTR [rax],0x0
    0x21a9807: je     21aa5b0
    0x21a980d: lea    rbx,[rsp+0x58]
    0x21a9812: mov    rdi,rbx
    0x21a9815: mov    rsi,rbp
    0x21a9818: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x21a981d: mov    rax,QWORD PTR [rsp+0x58]
    0x21a9822: mov    QWORD PTR [rsp+0x1c],rax
    0x21a9827: mov    rax,QWORD PTR [rip+0x1963eaa]        # 3b0d6d8 <GameCore::AI::TARGET_GOODY_HUT-0xf31f8>
    0x21a982e: mov    eax,DWORD PTR [rax]
    0x21a9830: mov    DWORD PTR [rsp+0x18],eax
    0x21a9834: mov    rdi,rbx
    0x21a9837: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x21a983c: lea    rdi,[rsp+0x28]
    0x21a9841: mov    rsi,rbx
    0x21a9844: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x21a9849: lea    rax,[rsp+0x34]
    0x21a984e: mov    BYTE PTR [rax+0x6],0x0
    0x21a9852: mov    WORD PTR [rax+0x4],0x0
    0x21a9858: mov    DWORD PTR [rax],0x0
    0x21a985e: mov    rdi,QWORD PTR [rsp+0x8]
    0x21a9863: call   1e7ffc0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::edit()@plt>
    0x21a9868: mov    rdi,rax
    0x21a986b: lea    rsi,[rsp+0x18]
    0x21a9870: call   1fb7ba0 <GameCore::AI::TargetList::push_back(GameCore::AI::AiTarget&)@plt>
    0x21a9875: jmp    21aa5b0
    0x21a987a: mov    rdi,rbp
    0x21a987d: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x21a9882: cmp    eax,DWORD PTR [rsp+0x94]
    0x21a9889: jne    21a99cf
    0x21a988f: lea    rbx,[rsp+0x58]
    0x21a9894: mov    rdi,rbx
    0x21a9897: mov    rsi,rbp
    0x21a989a: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x21a989f: mov    rax,QWORD PTR [rsp+0x58]
    0x21a98a4: mov    QWORD PTR [rsp+0x1c],rax
    0x21a98a9: mov    rax,QWORD PTR [rip+0x1960788]        # 3b0a038 <GameCore::AI::TARGET_BARBARIAN_CAMP-0xf6870>
    0x21a98b0: mov    eax,DWORD PTR [rax]
    0x21a98b2: mov    DWORD PTR [rsp+0x18],eax
    0x21a98b6: mov    rdi,rbx
    0x21a98b9: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x21a98be: lea    rdi,[rsp+0x28]
    0x21a98c3: mov    rsi,rbx
    0x21a98c6: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x21a98cb: lea    rax,[rsp+0x34]
    0x21a98d0: mov    BYTE PTR [rax+0x6],0x0
    0x21a98d4: mov    WORD PTR [rax+0x4],0x0
    0x21a98da: mov    DWORD PTR [rax],0x0
    0x21a98e0: mov    rdi,QWORD PTR [rsp+0x8]
    0x21a98e5: call   1e7ffc0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::edit()@plt>
    0x21a98ea: mov    rdi,rax
    0x21a98ed: lea    rsi,[rsp+0x18]
    0x21a98f2: call   1fb7ba0 <GameCore::AI::TargetList::push_back(GameCore::AI::AiTarget&)@plt>
    0x21a98f7: jmp    21aa5b0
    0x21a98fc: mov    rdi,QWORD PTR [rbp+0xa0]
    0x21a9903: mov    esi,r15d
    0x21a9906: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x21a990b: test   al,al
    0x21a990d: je     21a9be5
    0x21a9913: cmp    BYTE PTR [rsp+0x17],0x0
    0x21a9918: je     21a9962
    0x21a991a: mov    rax,QWORD PTR [rip+0x196a7f7]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x21a9921: mov    esi,DWORD PTR [rax]
    0x21a9923: mov    rdi,QWORD PTR [rsp+0x40]
    0x21a9928: call   1fa5980 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void>::operator[](int)@plt>
    0x21a992d: cmp    BYTE PTR [rax],0x0
    0x21a9930: je     21a9962
    0x21a9932: mov    rax,QWORD PTR [rip+0x196a7df]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x21a9939: mov    eax,DWORD PTR [rax]
    0x21a993b: mov    DWORD PTR [rsp+0x18],eax
    0x21a993f: mov    rdi,r12
    0x21a9942: call   1f497f0 <GameCore::District::Instance::GetAttackRange() const@plt>
    0x21a9947: mov    DWORD PTR [rsp+0x30],eax
    0x21a994b: mov    rdi,QWORD PTR [rsp+0x8]
    0x21a9950: call   1e7ffc0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::edit()@plt>
    0x21a9955: mov    rdi,rax
    0x21a9958: lea    rsi,[rsp+0x18]
    0x21a995d: call   1fb7ba0 <GameCore::AI::TargetList::push_back(GameCore::AI::AiTarget&)@plt>
    0x21a9962: test   bl,bl
    0x21a9964: je     21a9c70
    0x21a996a: mov    rax,QWORD PTR [rip+0x19613f7]        # 3b0ad68 <GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT-0xf5b38>
    0x21a9971: mov    esi,DWORD PTR [rax]
    0x21a9973: mov    rdi,QWORD PTR [rsp+0x40]
    0x21a9978: call   1fa5980 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void>::operator[](int)@plt>
    0x21a997d: cmp    BYTE PTR [rax],0x0
    0x21a9980: je     21a9c70
    0x21a9986: mov    rdi,r12
    0x21a9989: call   1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x21a998e: test   al,al
    0x21a9990: je     21a9c70
    0x21a9996: mov    rdi,r12
    0x21a9999: call   1fb8d68 <GameCore::District::Instance::IsPillaged() const@plt>
    0x21a999e: test   al,al
    0x21a99a0: jne    21a9c70
    0x21a99a6: mov    rax,QWORD PTR [rip+0x19613bb]        # 3b0ad68 <GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT-0xf5b38>
    0x21a99ad: mov    eax,DWORD PTR [rax]
    0x21a99af: mov    DWORD PTR [rsp+0x18],eax
    0x21a99b3: mov    rdi,QWORD PTR [rsp+0x8]
    0x21a99b8: call   1e7ffc0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::edit()@plt>
    0x21a99bd: mov    rdi,rax
    0x21a99c0: lea    rsi,[rsp+0x18]
    0x21a99c5: call   1fb7ba0 <GameCore::AI::TargetList::push_back(GameCore::AI::AiTarget&)@plt>
    0x21a99ca: jmp    21a9c70
    0x21a99cf: mov    rdi,rbp
    0x21a99d2: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x21a99d7: cmp    eax,0xffffffff
    0x21a99da: je     21a9aa6
    0x21a99e0: mov    rdi,rbp
    0x21a99e3: call   1fb8c20 <GameCore::Map::Plot::Instance::IsImprovementPillaged() const@plt>
    0x21a99e8: test   al,al
    0x21a99ea: jne    21a9aa6
    0x21a99f0: mov    rdi,rbp
    0x21a99f3: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x21a99f8: cmp    eax,0xffffffff
    0x21a99fb: je     21a9aa6
    0x21a9a01: mov    rdi,rbp
    0x21a9a04: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x21a9a09: mov    rdi,QWORD PTR [rsp+0x78]
    0x21a9a0e: mov    esi,eax
    0x21a9a10: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x21a9a15: test   al,al
    0x21a9a17: je     21a9aa6
    0x21a9a1d: mov    rax,QWORD PTR [rip+0x195cf84]        # 3b069a8 <GameCore::AI::TARGET_ENEMY_IMPROVEMENT-0xf9f20>
    0x21a9a24: mov    esi,DWORD PTR [rax]
    0x21a9a26: mov    rdi,QWORD PTR [rsp+0x40]
    0x21a9a2b: call   1fa5980 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void>::operator[](int)@plt>
    0x21a9a30: cmp    BYTE PTR [rax],0x0
    0x21a9a33: je     21aa5b0
    0x21a9a39: lea    rbx,[rsp+0x58]
    0x21a9a3e: mov    rdi,rbx
    0x21a9a41: mov    rsi,rbp
    0x21a9a44: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x21a9a49: mov    rax,QWORD PTR [rsp+0x58]
    0x21a9a4e: mov    QWORD PTR [rsp+0x1c],rax
    0x21a9a53: mov    rax,QWORD PTR [rip+0x195cf4e]        # 3b069a8 <GameCore::AI::TARGET_ENEMY_IMPROVEMENT-0xf9f20>
    0x21a9a5a: mov    eax,DWORD PTR [rax]
    0x21a9a5c: mov    DWORD PTR [rsp+0x18],eax
    0x21a9a60: mov    rdi,rbx
    0x21a9a63: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x21a9a68: lea    rdi,[rsp+0x28]
    0x21a9a6d: mov    rsi,rbx
    0x21a9a70: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x21a9a75: lea    rax,[rsp+0x34]
    0x21a9a7a: mov    BYTE PTR [rax+0x6],0x0
    0x21a9a7e: mov    WORD PTR [rax+0x4],0x0
    0x21a9a84: mov    DWORD PTR [rax],0x0
    0x21a9a8a: mov    rdi,QWORD PTR [rsp+0x8]
    0x21a9a8f: call   1e7ffc0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::edit()@plt>
    0x21a9a94: mov    rdi,rax
    0x21a9a97: lea    rsi,[rsp+0x18]
    0x21a9a9c: call   1fb7ba0 <GameCore::AI::TargetList::push_back(GameCore::AI::AiTarget&)@plt>
    0x21a9aa1: jmp    21aa5b0
    0x21a9aa6: mov    rax,QWORD PTR [rbp+0x0]
    0x21a9aaa: mov    rdi,rbp
    0x21a9aad: call   QWORD PTR [rax+0x38]
    0x21a9ab0: mov    rdi,rax
    0x21a9ab3: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x21a9ab8: cmp    eax,0xffffffff
    0x21a9abb: je     21aa5b0
    0x21a9ac1: mov    rax,QWORD PTR [rbp+0x0]
    0x21a9ac5: mov    rdi,rbp
    0x21a9ac8: call   QWORD PTR [rax+0x38]
    0x21a9acb: lea    r15,[rsp+0x58]
    0x21a9ad0: mov    rdi,r15
    0x21a9ad3: mov    rsi,rax
    0x21a9ad6: call   1e09c10 <GameCore::Map::Plot::CityAttributes::GetDistrict() const@plt>
    0x21a9adb: mov    rdi,r15
    0x21a9ade: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x21a9ae3: mov    r13d,eax
    0x21a9ae6: mov    rdi,r15
    0x21a9ae9: mov    rsi,rbp
    0x21a9aec: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x21a9af1: mov    rbx,QWORD PTR [rsp+0x70]
    0x21a9af6: mov    rax,QWORD PTR [rsp+0x58]
    0x21a9afb: mov    QWORD PTR [rsp+0x1c],rax
    0x21a9b00: mov    rax,QWORD PTR [rbp+0x0]
    0x21a9b04: mov    rdi,rbp
    0x21a9b07: call   QWORD PTR [rax+0x38]
    0x21a9b0a: mov    rdi,r15
    0x21a9b0d: mov    rsi,rax
    0x21a9b10: call   1e09c10 <GameCore::Map::Plot::CityAttributes::GetDistrict() const@plt>
    0x21a9b15: lea    rdi,[rsp+0x28]
    0x21a9b1a: mov    rsi,r15
    0x21a9b1d: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x21a9b22: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21a9b29: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x21a9b2e: mov    rdi,rax
    0x21a9b31: mov    rsi,QWORD PTR [rsp+0x98]
    0x21a9b39: call   1e13e10 <GameCore::AI::InfluenceMap::GetInfluence(int) const@plt>
    0x21a9b3e: mov    DWORD PTR [rsp+0x34],eax
    0x21a9b42: mov    WORD PTR [rsp+0x38],0x100
    0x21a9b49: mov    BYTE PTR [rsp+0x3a],0x0
    0x21a9b4e: mov    rax,QWORD PTR [rbp+0x0]
    0x21a9b52: mov    rdi,rbp
    0x21a9b55: call   QWORD PTR [rax+0x38]
    0x21a9b58: mov    rdi,r15
    0x21a9b5b: mov    rsi,rax
    0x21a9b5e: call   1e09c10 <GameCore::Map::Plot::CityAttributes::GetDistrict() const@plt>
    0x21a9b63: mov    rdi,r15
    0x21a9b66: call   1eb3f60 <GameCore::City::CManager::GetDistrict(GameCore::Player::ComponentID const&)@plt>
    0x21a9b6b: mov    r12,rax
    0x21a9b6e: mov    rdi,r12
    0x21a9b71: call   1f6bb70 <GameCore::District::Instance::IsDefensible() const@plt>
    0x21a9b76: mov    ebx,eax
    0x21a9b78: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x21a9b7d: mov    rbp,rax
    0x21a9b80: mov    rdi,r12
    0x21a9b83: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x21a9b88: mov    rdi,rbp
    0x21a9b8b: mov    esi,eax
    0x21a9b8d: call   1e67c10 <GameCore::Rules::Economic::Instance::IsSpecialtyDistrict(GameCore::DistrictTypes)@plt>
    0x21a9b92: mov    r15d,eax
    0x21a9b95: cmp    r13d,DWORD PTR [rsp+0x4c]
    0x21a9b9a: jne    21aa192
    0x21a9ba0: mov    rax,QWORD PTR [rip+0x1962ce1]        # 3b0c888 <GameCore::AI::TARGET_MY_CITY-0xf4010>
    0x21a9ba7: mov    esi,DWORD PTR [rax]
    0x21a9ba9: mov    rdi,QWORD PTR [rsp+0x40]
    0x21a9bae: call   1fa5980 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void>::operator[](int)@plt>
    0x21a9bb3: cmp    BYTE PTR [rax],0x0
    0x21a9bb6: je     21aa5b0
    0x21a9bbc: mov    rax,QWORD PTR [rip+0x1962cc5]        # 3b0c888 <GameCore::AI::TARGET_MY_CITY-0xf4010>
    0x21a9bc3: mov    eax,DWORD PTR [rax]
    0x21a9bc5: mov    DWORD PTR [rsp+0x18],eax
    0x21a9bc9: mov    rdi,QWORD PTR [rsp+0x8]
    0x21a9bce: call   1e7ffc0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::edit()@plt>
    0x21a9bd3: mov    rdi,rax
    0x21a9bd6: lea    rsi,[rsp+0x18]
    0x21a9bdb: call   1fb7ba0 <GameCore::AI::TargetList::push_back(GameCore::AI::AiTarget&)@plt>
    0x21a9be0: jmp    21aa5b0
    0x21a9be5: mov    rdi,QWORD PTR [rsp+0x78]
    0x21a9bea: mov    esi,r15d
    0x21a9bed: call   1fb9230 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const@plt>
    0x21a9bf2: test   al,al
    0x21a9bf4: je     21a9c34
    0x21a9bf6: mov    rax,QWORD PTR [rip+0x1971f53]        # 3b1bb50 <GameCore::AI::TARGET_ALLY_SUPPORT-0xe4d84>
    0x21a9bfd: mov    esi,DWORD PTR [rax]
    0x21a9bff: mov    rdi,QWORD PTR [rsp+0x40]
    0x21a9c04: call   1fa5980 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void>::operator[](int)@plt>
    0x21a9c09: cmp    BYTE PTR [rax],0x0
    0x21a9c0c: je     21a9c34
    0x21a9c0e: mov    rax,QWORD PTR [rip+0x1971f3b]        # 3b1bb50 <GameCore::AI::TARGET_ALLY_SUPPORT-0xe4d84>
    0x21a9c15: mov    eax,DWORD PTR [rax]
    0x21a9c17: mov    DWORD PTR [rsp+0x18],eax
    0x21a9c1b: mov    rdi,QWORD PTR [rsp+0x8]
    0x21a9c20: call   1e7ffc0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::edit()@plt>
    0x21a9c25: mov    rdi,rax
    0x21a9c28: lea    rsi,[rsp+0x18]
    0x21a9c2d: call   1fb7ba0 <GameCore::AI::TargetList::push_back(GameCore::AI::AiTarget&)@plt>
    0x21a9c32: jmp    21a9c70
    0x21a9c34: mov    rax,QWORD PTR [rip+0x196237d]        # 3b0bfb8 <GameCore::AI::TARGET_NEUTRAL_CITY-0xf48ec>
    0x21a9c3b: mov    esi,DWORD PTR [rax]
    0x21a9c3d: mov    rdi,QWORD PTR [rsp+0x40]
    0x21a9c42: call   1fa5980 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void>::operator[](int)@plt>
    0x21a9c47: cmp    BYTE PTR [rax],0x0
    0x21a9c4a: je     21a9c70
    0x21a9c4c: mov    rax,QWORD PTR [rip+0x1962365]        # 3b0bfb8 <GameCore::AI::TARGET_NEUTRAL_CITY-0xf48ec>
    0x21a9c53: mov    eax,DWORD PTR [rax]
    0x21a9c55: mov    DWORD PTR [rsp+0x18],eax
    0x21a9c59: mov    rdi,QWORD PTR [rsp+0x8]
    0x21a9c5e: call   1e7ffc0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::edit()@plt>
    0x21a9c63: mov    rdi,rax
    0x21a9c66: lea    rsi,[rsp+0x18]
    0x21a9c6b: call   1fb7ba0 <GameCore::AI::TargetList::push_back(GameCore::AI::AiTarget&)@plt>
    0x21a9c70: cmp    BYTE PTR [rsp+0x17],0x0
    0x21a9c75: mov    r12d,DWORD PTR [rsp+0xb0]
    0x21a9c7d: jne    21aa5b0
    0x21a9c83: mov    esi,0xffffffff
    0x21a9c88: xor    ecx,ecx
    0x21a9c8a: mov    r8d,0x1
    0x21a9c90: lea    rdi,[rsp+0x58]
    0x21a9c95: mov    edx,DWORD PTR [rsp+0x4c]
    0x21a9c99: call   1ee2ad0 <GameCore::Combat::Manager::GetBestDefender(GameCore::PlotCoord const&, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Unit::Instance const*, unsigned int)@plt>
    0x21a9c9e: mov    rbp,rax
    0x21a9ca1: test   rbp,rbp
    0x21a9ca4: je     21a9cc2
    0x21a9ca6: mov    rdi,rbp
    0x21a9ca9: call   1f7c490 <GameCore::Unit::Instance::IsDead() const@plt>
    0x21a9cae: test   al,al
    0x21a9cb0: jne    21a9cc2
    0x21a9cb2: mov    rdi,rbp
    0x21a9cb5: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x21a9cba: test   al,al
    0x21a9cbc: je     21a9f23
    0x21a9cc2: mov    ebx,DWORD PTR [rsp+0x94]
    0x21a9cc9: cmp    ebx,0xffffffff
    0x21a9ccc: je     21a9d48
    0x21a9cce: mov    rdi,r13
    0x21a9cd1: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x21a9cd6: cmp    eax,ebx
    0x21a9cd8: jne    21a9d48
    0x21a9cda: mov    rax,QWORD PTR [rip+0x1960357]        # 3b0a038 <GameCore::AI::TARGET_BARBARIAN_CAMP-0xf6870>
    0x21a9ce1: mov    esi,DWORD PTR [rax]
    0x21a9ce3: mov    rdi,QWORD PTR [rsp+0x40]
    0x21a9ce8: call   1fa5980 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void>::operator[](int)@plt>
    0x21a9ced: cmp    BYTE PTR [rax],0x0
    0x21a9cf0: je     21aa5b0
    0x21a9cf6: mov    rax,QWORD PTR [rip+0x196033b]        # 3b0a038 <GameCore::AI::TARGET_BARBARIAN_CAMP-0xf6870>
    0x21a9cfd: mov    eax,DWORD PTR [rax]
    0x21a9cff: mov    DWORD PTR [rsp+0x18],eax
    0x21a9d03: lea    rbx,[rsp+0x50]
    0x21a9d08: mov    rdi,rbx
    0x21a9d0b: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x21a9d10: lea    rdi,[rsp+0x28]
    0x21a9d15: mov    rsi,rbx
    0x21a9d18: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x21a9d1d: mov    DWORD PTR [rsp+0x34],0x0
    0x21a9d25: mov    WORD PTR [rsp+0x38],0x0
    0x21a9d2c: mov    rdi,QWORD PTR [rsp+0x8]
    0x21a9d31: call   1e7ffc0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::edit()@plt>
    0x21a9d36: mov    rdi,rax
    0x21a9d39: lea    rsi,[rsp+0x18]
    0x21a9d3e: call   1fb7ba0 <GameCore::AI::TargetList::push_back(GameCore::AI::AiTarget&)@plt>
    0x21a9d43: jmp    21aa5b0
    0x21a9d48: mov    rdi,r13
    0x21a9d4b: call   1e56420 <GameCore::Map::Plot::Instance::IsGoodyHut() const@plt>
    0x21a9d50: test   al,al
    0x21a9d52: je     21a9dc2
    0x21a9d54: mov    rax,QWORD PTR [rip+0x196397d]        # 3b0d6d8 <GameCore::AI::TARGET_GOODY_HUT-0xf31f8>
    0x21a9d5b: mov    esi,DWORD PTR [rax]
    0x21a9d5d: mov    rdi,QWORD PTR [rsp+0x40]
    0x21a9d62: call   1fa5980 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void>::operator[](int)@plt>
    0x21a9d67: cmp    BYTE PTR [rax],0x0
    0x21a9d6a: je     21aa5b0
    0x21a9d70: mov    rax,QWORD PTR [rip+0x1963961]        # 3b0d6d8 <GameCore::AI::TARGET_GOODY_HUT-0xf31f8>
    0x21a9d77: mov    eax,DWORD PTR [rax]
    0x21a9d79: mov    DWORD PTR [rsp+0x18],eax
    0x21a9d7d: lea    rbx,[rsp+0x50]
    0x21a9d82: mov    rdi,rbx
    0x21a9d85: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x21a9d8a: lea    rdi,[rsp+0x28]
    0x21a9d8f: mov    rsi,rbx
    0x21a9d92: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x21a9d97: mov    DWORD PTR [rsp+0x34],0x0
    0x21a9d9f: mov    WORD PTR [rsp+0x38],0x0
    0x21a9da6: mov    rdi,QWORD PTR [rsp+0x8]
    0x21a9dab: call   1e7ffc0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::edit()@plt>
    0x21a9db0: mov    rdi,rax
    0x21a9db3: lea    rsi,[rsp+0x18]
    0x21a9db8: call   1fb7ba0 <GameCore::AI::TargetList::push_back(GameCore::AI::AiTarget&)@plt>
    0x21a9dbd: jmp    21aa5b0
    0x21a9dc2: mov    rbp,QWORD PTR [rsp+0xa0]
    0x21a9dca: mov    rdi,rbp
    0x21a9dcd: lea    r15,[rsp+0x58]
    0x21a9dd2: mov    rsi,r15
    0x21a9dd5: mov    rdx,QWORD PTR [rsp+0xd8]
    0x21a9ddd: call   1f67de0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, GameCore::Map::SparseComponentIDGrid const*) const@plt>
    0x21a9de2: mov    rbx,rax
    0x21a9de5: mov    rdi,rbx
    0x21a9de8: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x21a9ded: test   eax,eax
    0x21a9def: je     21a9fe5
    0x21a9df5: mov    rax,QWORD PTR [rip+0x1971e04]        # 3b1bc00 <GameCore::AI::TARGET_CIVILIAN-0xe4cb8>
    0x21a9dfc: mov    esi,DWORD PTR [rax]
    0x21a9dfe: mov    rdi,QWORD PTR [rsp+0x40]
    0x21a9e03: call   1fa5980 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void>::operator[](int)@plt>
    0x21a9e08: cmp    BYTE PTR [rax],0x0
    0x21a9e0b: je     21aa5b0
    0x21a9e11: mov    rdi,rbx
    0x21a9e14: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x21a9e19: mov    rbp,rax
    0x21a9e1c: mov    rdi,rbx
    0x21a9e1f: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x21a9e24: mov    r12,rax
    0x21a9e27: cmp    rbp,r12
    0x21a9e2a: je     21aa5b0
    0x21a9e30: mov    rdi,rbp
    0x21a9e33: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x21a9e38: mov    rbx,rax
    0x21a9e3b: test   rbx,rbx
    0x21a9e3e: je     21a9f11
    0x21a9e44: mov    rdi,rbx
    0x21a9e47: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x21a9e4c: cmp    eax,DWORD PTR [rsp+0x4c]
    0x21a9e50: je     21a9f11
    0x21a9e56: mov    rdi,rbx
    0x21a9e59: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x21a9e5e: cmp    eax,0x2
    0x21a9e61: jne    21a9f11
    0x21a9e67: mov    rdi,rbx
    0x21a9e6a: call   1f7ef30 <GameCore::Unit::Instance::GetTrade() const@plt>
    0x21a9e6f: mov    rdi,rax
    0x21a9e72: call   1e50bc0 <GameCore::Unit::Trade::IsOnActiveRoute() const@plt>
    0x21a9e77: test   al,al
    0x21a9e79: je     21a9f11
    0x21a9e7f: mov    rdi,rbx
    0x21a9e82: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x21a9e87: mov    rdi,QWORD PTR [rsp+0x78]
    0x21a9e8c: mov    esi,eax
    0x21a9e8e: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x21a9e93: test   al,al
    0x21a9e95: je     21a9f11
    0x21a9e97: mov    rdi,rbx
    0x21a9e9a: call   1f7ef30 <GameCore::Unit::Instance::GetTrade() const@plt>
    0x21a9e9f: mov    r15,rax
    0x21a9ea2: mov    rdi,r13
    0x21a9ea5: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x21a9eaa: xor    al,0x1
    0x21a9eac: movzx  esi,al
    0x21a9eaf: add    esi,esi
    0x21a9eb1: mov    rdi,r15
    0x21a9eb4: call   1f77b00 <GameCore::Unit::Trade::IsImmuneToPlunder(GameCore::DomainTypes) const@plt>
    0x21a9eb9: test   al,al
    0x21a9ebb: jne    21a9f11
    0x21a9ebd: mov    rax,QWORD PTR [rip+0x196438c]        # 3b0e250 <GameCore::AI::TARGET_TRADER-0xf2664>
    0x21a9ec4: mov    eax,DWORD PTR [rax]
    0x21a9ec6: mov    DWORD PTR [rsp+0x18],eax
    0x21a9eca: lea    r15,[rsp+0x50]
    0x21a9ecf: mov    rdi,r15
    0x21a9ed2: mov    rsi,rbx
    0x21a9ed5: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x21a9eda: lea    rdi,[rsp+0x28]
    0x21a9edf: mov    rsi,r15
    0x21a9ee2: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x21a9ee7: mov    rdi,rbx
    0x21a9eea: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x21a9eef: mov    DWORD PTR [rsp+0x34],eax
    0x21a9ef3: mov    WORD PTR [rsp+0x38],0x1
    0x21a9efa: mov    rdi,QWORD PTR [rsp+0x8]
    0x21a9eff: call   1e7ffc0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::edit()@plt>
    0x21a9f04: mov    rdi,rax
    0x21a9f07: lea    rsi,[rsp+0x18]
    0x21a9f0c: call   1fb7ba0 <GameCore::AI::TargetList::push_back(GameCore::AI::AiTarget&)@plt>
    0x21a9f11: add    rbp,0x8
    0x21a9f15: cmp    r12,rbp
    0x21a9f18: jne    21a9e30
    0x21a9f1e: jmp    21aa5b0
    0x21a9f23: mov    rdi,rbp
    0x21a9f26: call   1e764f0 <GameCore::Unit::Instance::HasHiddenVisibility() const@plt>
    0x21a9f2b: test   al,al
    0x21a9f2d: je     21a9f53
    0x21a9f2f: mov    rax,QWORD PTR [rsp+0x70]
    0x21a9f34: mov    rdi,QWORD PTR [rax+0xa0]
    0x21a9f3b: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x21a9f40: mov    rdi,rax
    0x21a9f43: mov    rsi,rbp
    0x21a9f46: call   1e6a4f0 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::Unit::Instance const*) const@plt>
    0x21a9f4b: test   al,al
    0x21a9f4d: je     21a9cc2
    0x21a9f53: mov    rdi,rbp
    0x21a9f56: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x21a9f5b: cmp    eax,0x1
    0x21a9f5e: jne    21aa111
    0x21a9f64: mov    rax,QWORD PTR [rip+0x196a665]        # 3b145d0 <GameCore::AI::TARGET_AIR_UNIT-0xec308>
    0x21a9f6b: mov    esi,DWORD PTR [rax]
    0x21a9f6d: mov    rdi,QWORD PTR [rsp+0x40]
    0x21a9f72: call   1fa5980 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void>::operator[](int)@plt>
    0x21a9f77: cmp    BYTE PTR [rax],0x0
    0x21a9f7a: je     21aa5b0
    0x21a9f80: mov    rax,QWORD PTR [rip+0x196a649]        # 3b145d0 <GameCore::AI::TARGET_AIR_UNIT-0xec308>
    0x21a9f87: mov    eax,DWORD PTR [rax]
    0x21a9f89: mov    DWORD PTR [rsp+0x18],eax
    0x21a9f8d: lea    rbx,[rsp+0x50]
    0x21a9f92: mov    rdi,rbx
    0x21a9f95: mov    rsi,rbp
    0x21a9f98: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x21a9f9d: lea    rdi,[rsp+0x28]
    0x21a9fa2: mov    rsi,rbx
    0x21a9fa5: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x21a9faa: mov    rdi,rbp
    0x21a9fad: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x21a9fb2: mov    DWORD PTR [rsp+0x34],eax
    0x21a9fb6: mov    rdi,rbp
    0x21a9fb9: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x21a9fbe: mov    DWORD PTR [rsp+0x30],eax
    0x21a9fc2: mov    WORD PTR [rsp+0x38],0x101
    0x21a9fc9: mov    rdi,QWORD PTR [rsp+0x8]
    0x21a9fce: call   1e7ffc0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::edit()@plt>
    0x21a9fd3: mov    rdi,rax
    0x21a9fd6: lea    rsi,[rsp+0x18]
    0x21a9fdb: call   1fb7ba0 <GameCore::AI::TargetList::push_back(GameCore::AI::AiTarget&)@plt>
    0x21a9fe0: jmp    21aa5b0
    0x21a9fe5: mov    rdi,rbp
    0x21a9fe8: mov    rsi,r15
    0x21a9feb: mov    rdx,QWORD PTR [rsp+0xd0]
    0x21a9ff3: call   1f67de0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, GameCore::Map::SparseComponentIDGrid const*) const@plt>
    0x21a9ff8: mov    rbx,rax
    0x21a9ffb: mov    rdi,rbx
    0x21a9ffe: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x21aa003: cmp    eax,0x1
    0x21aa006: jne    21aa024
    0x21aa008: xor    esi,esi
    0x21aa00a: mov    rdi,rbx
    0x21aa00d: call   1eabc30 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::operator[](unsigned long) const@plt>
    0x21aa012: mov    rdi,rax
    0x21aa015: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x21aa01a: cmp    eax,DWORD PTR [rsp+0x4c]
    0x21aa01e: jne    21aa261
    0x21aa024: mov    rdi,rbp
    0x21aa027: mov    rsi,r15
    0x21aa02a: mov    rdx,QWORD PTR [rsp+0xc8]
    0x21aa032: call   1f67de0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, GameCore::Map::SparseComponentIDGrid const*) const@plt>
    0x21aa037: mov    rbp,rax
    0x21aa03a: mov    rdi,rbp
    0x21aa03d: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x21aa042: cmp    eax,0x1
    0x21aa045: jne    21aa063
    0x21aa047: xor    esi,esi
    0x21aa049: mov    rdi,rbp
    0x21aa04c: call   1eabc30 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::operator[](unsigned long) const@plt>
    0x21aa051: mov    rdi,rax
    0x21aa054: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x21aa059: cmp    eax,DWORD PTR [rsp+0x4c]
    0x21aa05d: jne    21aa481
    0x21aa063: mov    rdi,r13
    0x21aa066: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x21aa06b: cmp    eax,0xffffffff
    0x21aa06e: je     21aa5b0
    0x21aa074: mov    rdi,r13
    0x21aa077: call   1fb8c20 <GameCore::Map::Plot::Instance::IsImprovementPillaged() const@plt>
    0x21aa07c: cmp    r12d,0xffffffff
    0x21aa080: je     21aa5b0
    0x21aa086: test   al,al
    0x21aa088: jne    21aa5b0
    0x21aa08e: mov    rdi,QWORD PTR [rsp+0x78]
    0x21aa093: mov    esi,r12d
    0x21aa096: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x21aa09b: test   al,al
    0x21aa09d: je     21aa5b0
    0x21aa0a3: mov    rax,QWORD PTR [rip+0x195c8fe]        # 3b069a8 <GameCore::AI::TARGET_ENEMY_IMPROVEMENT-0xf9f20>
    0x21aa0aa: mov    esi,DWORD PTR [rax]
    0x21aa0ac: mov    rdi,QWORD PTR [rsp+0x40]
    0x21aa0b1: call   1fa5980 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void>::operator[](int)@plt>
    0x21aa0b6: cmp    BYTE PTR [rax],0x0
    0x21aa0b9: je     21aa5b0
    0x21aa0bf: mov    rax,QWORD PTR [rip+0x195c8e2]        # 3b069a8 <GameCore::AI::TARGET_ENEMY_IMPROVEMENT-0xf9f20>
    0x21aa0c6: mov    eax,DWORD PTR [rax]
    0x21aa0c8: mov    DWORD PTR [rsp+0x18],eax
    0x21aa0cc: lea    rbx,[rsp+0x50]
    0x21aa0d1: mov    rdi,rbx
    0x21aa0d4: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x21aa0d9: lea    rdi,[rsp+0x28]
    0x21aa0de: mov    rsi,rbx
    0x21aa0e1: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x21aa0e6: mov    DWORD PTR [rsp+0x34],0x0
    0x21aa0ee: mov    WORD PTR [rsp+0x38],0x0
    0x21aa0f5: mov    rdi,QWORD PTR [rsp+0x8]
    0x21aa0fa: call   1e7ffc0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::edit()@plt>
    0x21aa0ff: mov    rdi,rax
    0x21aa102: lea    rsi,[rsp+0x18]
    0x21aa107: call   1fb7ba0 <GameCore::AI::TargetList::push_back(GameCore::AI::AiTarget&)@plt>
    0x21aa10c: jmp    21aa5b0
    0x21aa111: mov    rax,QWORD PTR [rip+0x1975f60]        # 3b20078 <GameCore::AI::TARGET_LOW_PRIORITY_UNIT-0xe0844>
    0x21aa118: mov    esi,DWORD PTR [rax]
    0x21aa11a: mov    rdi,QWORD PTR [rsp+0x40]
    0x21aa11f: call   1fa5980 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void>::operator[](int)@plt>
    0x21aa124: cmp    BYTE PTR [rax],0x0
    0x21aa127: je     21aa5b0
    0x21aa12d: mov    rax,QWORD PTR [rip+0x1975f44]        # 3b20078 <GameCore::AI::TARGET_LOW_PRIORITY_UNIT-0xe0844>
    0x21aa134: mov    eax,DWORD PTR [rax]
    0x21aa136: mov    DWORD PTR [rsp+0x18],eax
    0x21aa13a: lea    rbx,[rsp+0x50]
    0x21aa13f: mov    rdi,rbx
    0x21aa142: mov    rsi,rbp
    0x21aa145: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x21aa14a: lea    rdi,[rsp+0x28]
    0x21aa14f: mov    rsi,rbx
    0x21aa152: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x21aa157: mov    rdi,rbp
    0x21aa15a: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x21aa15f: mov    DWORD PTR [rsp+0x34],eax
    0x21aa163: mov    rdi,rbp
    0x21aa166: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x21aa16b: mov    DWORD PTR [rsp+0x30],eax
    0x21aa16f: mov    WORD PTR [rsp+0x38],0x101
    0x21aa176: mov    rdi,QWORD PTR [rsp+0x8]
    0x21aa17b: call   1e7ffc0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::edit()@plt>
    0x21aa180: mov    rdi,rax
    0x21aa183: lea    rsi,[rsp+0x18]
    0x21aa188: call   1fb7ba0 <GameCore::AI::TargetList::push_back(GameCore::AI::AiTarget&)@plt>
    0x21aa18d: jmp    21aa5b0
    0x21aa192: mov    rdi,QWORD PTR [rsp+0x78]
    0x21aa197: mov    esi,r13d
    0x21aa19a: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x21aa19f: test   al,al
    0x21aa1a1: je     21aa427
    0x21aa1a7: test   bl,bl
    0x21aa1a9: je     21aa1f3
    0x21aa1ab: mov    rax,QWORD PTR [rip+0x1969f66]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x21aa1b2: mov    esi,DWORD PTR [rax]
    0x21aa1b4: mov    rdi,QWORD PTR [rsp+0x40]
    0x21aa1b9: call   1fa5980 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void>::operator[](int)@plt>
    0x21aa1be: cmp    BYTE PTR [rax],0x0
    0x21aa1c1: je     21aa1f3
    0x21aa1c3: mov    rax,QWORD PTR [rip+0x1969f4e]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x21aa1ca: mov    eax,DWORD PTR [rax]
    0x21aa1cc: mov    DWORD PTR [rsp+0x18],eax
    0x21aa1d0: mov    rdi,r12
    0x21aa1d3: call   1f497f0 <GameCore::District::Instance::GetAttackRange() const@plt>
    0x21aa1d8: mov    DWORD PTR [rsp+0x30],eax
    0x21aa1dc: mov    rdi,QWORD PTR [rsp+0x8]
    0x21aa1e1: call   1e7ffc0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::edit()@plt>
    0x21aa1e6: mov    rdi,rax
    0x21aa1e9: lea    rsi,[rsp+0x18]
    0x21aa1ee: call   1fb7ba0 <GameCore::AI::TargetList::push_back(GameCore::AI::AiTarget&)@plt>
    0x21aa1f3: test   r15b,r15b
    0x21aa1f6: je     21aa5b0
    0x21aa1fc: mov    rax,QWORD PTR [rip+0x1960b65]        # 3b0ad68 <GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT-0xf5b38>
    0x21aa203: mov    esi,DWORD PTR [rax]
    0x21aa205: mov    rdi,QWORD PTR [rsp+0x40]
    0x21aa20a: call   1fa5980 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void>::operator[](int)@plt>
    0x21aa20f: cmp    BYTE PTR [rax],0x0
    0x21aa212: je     21aa5b0
    0x21aa218: mov    rdi,r12
    0x21aa21b: call   1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x21aa220: test   al,al
    0x21aa222: je     21aa5b0
    0x21aa228: mov    rdi,r12
    0x21aa22b: call   1fb8d68 <GameCore::District::Instance::IsPillaged() const@plt>
    0x21aa230: test   al,al
    0x21aa232: jne    21aa5b0
    0x21aa238: mov    rax,QWORD PTR [rip+0x1960b29]        # 3b0ad68 <GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT-0xf5b38>
    0x21aa23f: mov    eax,DWORD PTR [rax]
    0x21aa241: mov    DWORD PTR [rsp+0x18],eax
    0x21aa245: mov    rdi,QWORD PTR [rsp+0x8]
    0x21aa24a: call   1e7ffc0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::edit()@plt>
    0x21aa24f: mov    rdi,rax
    0x21aa252: lea    rsi,[rsp+0x18]
    0x21aa257: call   1fb7ba0 <GameCore::AI::TargetList::push_back(GameCore::AI::AiTarget&)@plt>
    0x21aa25c: jmp    21aa5b0
    0x21aa261: mov    rax,QWORD PTR [rip+0x1971998]        # 3b1bc00 <GameCore::AI::TARGET_CIVILIAN-0xe4cb8>
    0x21aa268: mov    esi,DWORD PTR [rax]
    0x21aa26a: mov    rdi,QWORD PTR [rsp+0x40]
    0x21aa26f: call   1fa5980 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void>::operator[](int)@plt>
    0x21aa274: cmp    BYTE PTR [rax],0x0
    0x21aa277: je     21aa5b0
    0x21aa27d: mov    rdi,rbx
    0x21aa280: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x21aa285: mov    rbp,rax
    0x21aa288: mov    rdi,rbx
    0x21aa28b: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x21aa290: mov    r15,rax
    0x21aa293: cmp    rbp,r15
    0x21aa296: je     21aa5b0
    0x21aa29c: mov    rdi,rbp
    0x21aa29f: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x21aa2a4: mov    r13,rax
    0x21aa2a7: test   r13,r13
    0x21aa2aa: je     21aa415
    0x21aa2b0: mov    rdi,r13
    0x21aa2b3: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x21aa2b8: test   al,al
    0x21aa2ba: jne    21aa415
    0x21aa2c0: mov    rdi,r13
    0x21aa2c3: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x21aa2c8: cmp    eax,DWORD PTR [rsp+0x4c]
    0x21aa2cc: je     21aa415
    0x21aa2d2: mov    rdi,r13
    0x21aa2d5: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x21aa2da: mov    rdi,rax
    0x21aa2dd: call   1eb1900 <GameCore::Definition::Unit::IsSpy() const@plt>
    0x21aa2e2: test   al,al
    0x21aa2e4: jne    21aa415
    0x21aa2ea: mov    rdi,r13
    0x21aa2ed: call   1e764f0 <GameCore::Unit::Instance::HasHiddenVisibility() const@plt>
    0x21aa2f2: test   al,al
    0x21aa2f4: je     21aa31a
    0x21aa2f6: mov    rax,QWORD PTR [rsp+0x70]
    0x21aa2fb: mov    rdi,QWORD PTR [rax+0xa0]
    0x21aa302: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x21aa307: mov    rdi,rax
    0x21aa30a: mov    rsi,r13
    0x21aa30d: call   1e6a4f0 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::Unit::Instance const*) const@plt>
    0x21aa312: test   al,al
    0x21aa314: je     21aa415
    0x21aa31a: mov    rdi,r13
    0x21aa31d: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x21aa322: cmp    eax,0x2
    0x21aa325: jne    21aa39c
    0x21aa327: mov    rdi,r13
    0x21aa32a: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x21aa32f: mov    rdi,QWORD PTR [rsp+0x78]
    0x21aa334: mov    esi,eax
    0x21aa336: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x21aa33b: mov    rcx,QWORD PTR [rip+0x195dc4e]        # 3b07f90 <GameCore::AI::TARGET_NEUTRAL_CIVILIAN-0xf891c>
    0x21aa342: test   al,al
    0x21aa344: je     21aa34d
    0x21aa346: mov    rcx,QWORD PTR [rip+0x19718b3]        # 3b1bc00 <GameCore::AI::TARGET_CIVILIAN-0xe4cb8>
    0x21aa34d: mov    eax,DWORD PTR [rcx]
    0x21aa34f: mov    DWORD PTR [rsp+0x18],eax
    0x21aa353: lea    rbx,[rsp+0x50]
    0x21aa358: mov    rdi,rbx
    0x21aa35b: mov    rsi,r13
    0x21aa35e: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x21aa363: lea    rdi,[rsp+0x28]
    0x21aa368: mov    rsi,rbx
    0x21aa36b: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x21aa370: mov    rdi,r13
    0x21aa373: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x21aa378: mov    DWORD PTR [rsp+0x34],eax
    0x21aa37c: mov    WORD PTR [rsp+0x38],0x1
    0x21aa383: mov    rdi,QWORD PTR [rsp+0x8]
    0x21aa388: call   1e7ffc0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::edit()@plt>
    0x21aa38d: mov    rdi,rax
    0x21aa390: lea    rsi,[rsp+0x18]
    0x21aa395: call   1fb7ba0 <GameCore::AI::TargetList::push_back(GameCore::AI::AiTarget&)@plt>
    0x21aa39a: jmp    21aa415
    0x21aa39c: mov    rdi,r13
    0x21aa39f: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x21aa3a4: cmp    eax,0x1
    0x21aa3a7: jne    21aa415
    0x21aa3a9: mov    rdi,r13
    0x21aa3ac: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x21aa3b1: mov    rdi,QWORD PTR [rsp+0x78]
    0x21aa3b6: mov    esi,eax
    0x21aa3b8: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x21aa3bd: test   al,al
    0x21aa3bf: je     21aa415
    0x21aa3c1: mov    rax,QWORD PTR [rip+0x1975cb0]        # 3b20078 <GameCore::AI::TARGET_LOW_PRIORITY_UNIT-0xe0844>
    0x21aa3c8: mov    eax,DWORD PTR [rax]
    0x21aa3ca: mov    DWORD PTR [rsp+0x18],eax
    0x21aa3ce: lea    rbx,[rsp+0x50]
    0x21aa3d3: mov    rdi,rbx
    0x21aa3d6: mov    rsi,r13
    0x21aa3d9: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x21aa3de: lea    rdi,[rsp+0x28]
    0x21aa3e3: mov    rsi,rbx
    0x21aa3e6: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x21aa3eb: mov    rdi,r13
    0x21aa3ee: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x21aa3f3: mov    DWORD PTR [rsp+0x34],eax
    0x21aa3f7: mov    WORD PTR [rsp+0x38],0x101
    0x21aa3fe: mov    rdi,QWORD PTR [rsp+0x8]
    0x21aa403: call   1e7ffc0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::edit()@plt>
    0x21aa408: mov    rdi,rax
    0x21aa40b: lea    rsi,[rsp+0x18]
    0x21aa410: call   1fb7ba0 <GameCore::AI::TargetList::push_back(GameCore::AI::AiTarget&)@plt>
    0x21aa415: add    rbp,0x8
    0x21aa419: cmp    r15,rbp
    0x21aa41c: jne    21aa29c
    0x21aa422: jmp    21aa5b0
    0x21aa427: mov    rdi,QWORD PTR [rsp+0x78]
    0x21aa42c: mov    esi,r13d
    0x21aa42f: call   1fb9230 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const@plt>
    0x21aa434: test   al,al
    0x21aa436: je     21aa56e
    0x21aa43c: mov    rax,QWORD PTR [rip+0x197170d]        # 3b1bb50 <GameCore::AI::TARGET_ALLY_SUPPORT-0xe4d84>
    0x21aa443: mov    esi,DWORD PTR [rax]
    0x21aa445: mov    rdi,QWORD PTR [rsp+0x40]
    0x21aa44a: call   1fa5980 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void>::operator[](int)@plt>
    0x21aa44f: cmp    BYTE PTR [rax],0x0
    0x21aa452: je     21aa56e
    0x21aa458: mov    rax,QWORD PTR [rip+0x19716f1]        # 3b1bb50 <GameCore::AI::TARGET_ALLY_SUPPORT-0xe4d84>
    0x21aa45f: mov    eax,DWORD PTR [rax]
    0x21aa461: mov    DWORD PTR [rsp+0x18],eax
    0x21aa465: mov    rdi,QWORD PTR [rsp+0x8]
    0x21aa46a: call   1e7ffc0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::edit()@plt>
    0x21aa46f: mov    rdi,rax
    0x21aa472: lea    rsi,[rsp+0x18]
    0x21aa477: call   1fb7ba0 <GameCore::AI::TargetList::push_back(GameCore::AI::AiTarget&)@plt>
    0x21aa47c: jmp    21aa5b0
    0x21aa481: mov    rax,QWORD PTR [rsp+0x70]
    0x21aa486: mov    rdi,QWORD PTR [rax+0xa0]
    0x21aa48d: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x21aa492: mov    rdi,rax
    0x21aa495: call   1fb8ea0 <GameCore::Player::Religion::GetReligionTypeCreated() const@plt>
    0x21aa49a: mov    r15d,eax
    0x21aa49d: mov    rax,QWORD PTR [rip+0x197175c]        # 3b1bc00 <GameCore::AI::TARGET_CIVILIAN-0xe4cb8>
    0x21aa4a4: mov    esi,DWORD PTR [rax]
    0x21aa4a6: mov    rdi,QWORD PTR [rsp+0x40]
    0x21aa4ab: call   1fa5980 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void>::operator[](int)@plt>
    0x21aa4b0: cmp    BYTE PTR [rax],0x0
    0x21aa4b3: je     21aa5b0
    0x21aa4b9: mov    rdi,rbp
    0x21aa4bc: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x21aa4c1: mov    rbx,rax
    0x21aa4c4: mov    rdi,rbp
    0x21aa4c7: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x21aa4cc: mov    r12,rax
    0x21aa4cf: cmp    rbx,r12
    0x21aa4d2: je     21aa5b0
    0x21aa4d8: mov    rdi,rbx
    0x21aa4db: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x21aa4e0: mov    rbp,rax
    0x21aa4e3: test   rbp,rbp
    0x21aa4e6: je     21aa55f
    0x21aa4e8: mov    rdi,rbp
    0x21aa4eb: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x21aa4f0: cmp    eax,DWORD PTR [rsp+0x4c]
    0x21aa4f4: je     21aa55f
    0x21aa4f6: mov    rdi,rbp
    0x21aa4f9: call   1f0a840 <GameCore::Unit::Instance::GetReligion() const@plt>
    0x21aa4fe: mov    rdi,rax
    0x21aa501: call   1fb8c28 <GameCore::Unit::Religion::GetReligionType() const@plt>
    0x21aa506: cmp    eax,r15d
    0x21aa509: je     21aa55f
    0x21aa50b: mov    rax,QWORD PTR [rip+0x195eaae]        # 3b08fc0 <GameCore::AI::TARGET_RELIGIOUS_UNIT-0xf78f0>
    0x21aa512: mov    eax,DWORD PTR [rax]
    0x21aa514: mov    DWORD PTR [rsp+0x18],eax
    0x21aa518: lea    r13,[rsp+0x50]
    0x21aa51d: mov    rdi,r13
    0x21aa520: mov    rsi,rbp
    0x21aa523: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x21aa528: lea    rdi,[rsp+0x28]
    0x21aa52d: mov    rsi,r13
    0x21aa530: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x21aa535: mov    rdi,rbp
    0x21aa538: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x21aa53d: mov    DWORD PTR [rsp+0x34],eax
    0x21aa541: mov    WORD PTR [rsp+0x38],0x1
    0x21aa548: mov    rdi,QWORD PTR [rsp+0x8]
    0x21aa54d: call   1e7ffc0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::edit()@plt>
    0x21aa552: mov    rdi,rax
    0x21aa555: lea    rsi,[rsp+0x18]
    0x21aa55a: call   1fb7ba0 <GameCore::AI::TargetList::push_back(GameCore::AI::AiTarget&)@plt>
    0x21aa55f: add    rbx,0x8
    0x21aa563: cmp    r12,rbx
    0x21aa566: jne    21aa4d8
    0x21aa56c: jmp    21aa5b0
    0x21aa56e: mov    rax,QWORD PTR [rip+0x1961a43]        # 3b0bfb8 <GameCore::AI::TARGET_NEUTRAL_CITY-0xf48ec>
    0x21aa575: mov    esi,DWORD PTR [rax]
    0x21aa577: mov    rdi,QWORD PTR [rsp+0x40]
    0x21aa57c: call   1fa5980 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void>::operator[](int)@plt>
    0x21aa581: cmp    BYTE PTR [rax],0x0
    0x21aa584: je     21aa5b0
    0x21aa586: mov    rax,QWORD PTR [rip+0x1961a2b]        # 3b0bfb8 <GameCore::AI::TARGET_NEUTRAL_CITY-0xf48ec>
    0x21aa58d: mov    eax,DWORD PTR [rax]
    0x21aa58f: mov    DWORD PTR [rsp+0x18],eax
    0x21aa593: mov    rdi,QWORD PTR [rsp+0x8]
    0x21aa598: call   1e7ffc0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::edit()@plt>
    0x21aa59d: mov    rdi,rax
    0x21aa5a0: lea    rsi,[rsp+0x18]
    0x21aa5a5: call   1fb7ba0 <GameCore::AI::TargetList::push_back(GameCore::AI::AiTarget&)@plt>
    0x21aa5aa: nop    WORD PTR [rax+rax*1+0x0]
    0x21aa5b0: mov    rbx,QWORD PTR [rsp+0x98]
    0x21aa5b8: add    ebx,0x1
    0x21aa5bb: mov    r13d,DWORD PTR [rsp+0x84]
    0x21aa5c3: cmp    ebx,r13d
    0x21aa5c6: mov    r15,QWORD PTR [rsp+0x70]
    0x21aa5cb: jl     21a9534
    0x21aa5d1: mov    rdi,QWORD PTR [r15+0xa0]
    0x21aa5d8: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x21aa5dd: lea    rsi,[rsp+0xe0]
    0x21aa5e5: mov    rdi,rax
    0x21aa5e8: call   1f26b60 <GameCore::AI::GrandStrategic::CreateTertiaryRegions(std::MSVC2012::unordered_set<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> > const&)@plt>
    0x21aa5ed: lea    rdi,[rsp+0x58]
    0x21aa5f2: call   1effc20 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21aa5f7: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21aa5fc: mov    rdi,rax
    0x21aa5ff: call   1e9b910 <GameCore::Player::Manager::GetAliveIDs() const@plt>
    0x21aa604: mov    rbp,rax
    0x21aa607: mov    rdi,rbp
    0x21aa60a: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21aa60f: mov    rbx,rax
    0x21aa612: mov    rdi,rbp
    0x21aa615: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21aa61a: mov    QWORD PTR [rsp+0x88],rax
    0x21aa622: cmp    rbx,rax
    0x21aa625: je     21aa767
    0x21aa62b: mov    rbp,QWORD PTR [rip+0x19715ce]        # 3b1bc00 <GameCore::AI::TARGET_CIVILIAN-0xe4cb8>
    0x21aa632: mov    r14d,DWORD PTR [rbx]
    0x21aa635: mov    rdi,QWORD PTR [r15+0xa0]
    0x21aa63c: mov    esi,r14d
    0x21aa63f: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x21aa644: test   al,al
    0x21aa646: je     21aa750
    0x21aa64c: mov    rdi,QWORD PTR [rsp+0x70]
    0x21aa651: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x21aa656: mov    ecx,0x1
    0x21aa65b: mov    r8d,0x2
    0x21aa661: mov    rdi,rax
    0x21aa664: mov    esi,r14d
    0x21aa667: lea    rdx,[rsp+0x58]
    0x21aa66c: call   1e4cb60 <GameCore::AI::CivKnowledge::GetUnseenUnits(GameCore::PlayerTypes, Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >&, int, int) const@plt>
    0x21aa671: mov    r12,rbp
    0x21aa674: lea    rbp,[rsp+0x58]
    0x21aa679: mov    rdi,rbp
    0x21aa67c: call   1ef0d10 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21aa681: mov    r15,rax
    0x21aa684: mov    rdi,rbp
    0x21aa687: mov    rbp,r12
    0x21aa68a: call   1f8c230 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21aa68f: mov    r12,rax
    0x21aa692: cmp    r15,r12
    0x21aa695: je     21aa750
    0x21aa69b: sub    r12,r15
    0x21aa69e: add    r15,0x8
    0x21aa6a2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21aa6b0: mov    rdi,QWORD PTR [rsp+0xa8]
    0x21aa6b8: mov    rsi,r15
    0x21aa6bb: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x21aa6c0: test   al,al
    0x21aa6c2: jne    21aa740
    0x21aa6c4: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21aa6c9: mov    esi,DWORD PTR [r15-0x8]
    0x21aa6cd: mov    rdi,rax
    0x21aa6d0: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x21aa6d5: mov    rdi,rax
    0x21aa6d8: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x21aa6dd: mov    rcx,rbp
    0x21aa6e0: test   eax,eax
    0x21aa6e2: jle    21aa6eb
    0x21aa6e4: mov    rcx,QWORD PTR [rip+0x197598d]        # 3b20078 <GameCore::AI::TARGET_LOW_PRIORITY_UNIT-0xe0844>
    0x21aa6eb: mov    eax,DWORD PTR [rcx]
    0x21aa6ed: mov    DWORD PTR [rsp+0x18],eax
    0x21aa6f1: mov    rax,QWORD PTR [r15]
    0x21aa6f4: mov    QWORD PTR [rsp+0x1c],rax
    0x21aa6f9: mov    edx,DWORD PTR [r15-0x4]
    0x21aa6fd: lea    r13,[rsp+0x50]
    0x21aa702: mov    rdi,r13
    0x21aa705: mov    esi,r14d
    0x21aa708: call   1fb3c20 <GameCore::Player::UnitID::UnitID(GameCore::PlayerTypes, unsigned int)@plt>
    0x21aa70d: lea    rdi,[rsp+0x28]
    0x21aa712: mov    rsi,r13
    0x21aa715: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x21aa71a: mov    DWORD PTR [rsp+0x34],0x0
    0x21aa722: mov    WORD PTR [rsp+0x38],0x0
    0x21aa729: mov    rdi,QWORD PTR [rsp+0x8]
    0x21aa72e: call   1e7ffc0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::edit()@plt>
    0x21aa733: mov    rdi,rax
    0x21aa736: lea    rsi,[rsp+0x18]
    0x21aa73b: call   1fb7ba0 <GameCore::AI::TargetList::push_back(GameCore::AI::AiTarget&)@plt>
    0x21aa740: add    r15,0x10
    0x21aa744: add    r12,0xfffffffffffffff0
    0x21aa748: jne    21aa6b0
    0x21aa74e: xchg   ax,ax
    0x21aa750: add    rbx,0x4
    0x21aa754: cmp    rbx,QWORD PTR [rsp+0x88]
    0x21aa75c: mov    r15,QWORD PTR [rsp+0x70]
    0x21aa761: jne    21aa632
    0x21aa767: lea    rdi,[rsp+0x58]
    0x21aa76c: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21aa771: mov    rdi,r15
    0x21aa774: call   1e729f0 <GameCore::AI::Targets::PrioritizeCivilianEscorts()@plt>
    0x21aa779: mov    rax,QWORD PTR [r15+0xa8]
    0x21aa780: mov    rdi,QWORD PTR [r15+0xb0]
    0x21aa787: add    rdi,r15
    0x21aa78a: test   al,0x1
    0x21aa78c: je     21aa796
    0x21aa78e: mov    rcx,QWORD PTR [rdi]
    0x21aa791: mov    rax,QWORD PTR [rcx+rax*1-0x1]
    0x21aa796: call   rax
    0x21aa798: add    r15,0x280
    0x21aa79f: mov    rdi,r15
    0x21aa7a2: call   1ebdec0 <GameCore::AI::CivKnowledge::LogCivKnowledge() const@plt>
    0x21aa7a7: lea    rdi,[rsp+0xe0]
    0x21aa7af: call   1ed97f0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Uset_traits<unsigned int, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<unsigned int>, false> >::~_Hash()@plt>
    0x21aa7b4: add    rsp,0x128
    0x21aa7bb: pop    rbx
    0x21aa7bc: pop    r12
    0x21aa7be: pop    r13
    0x21aa7c0: pop    r14
    0x21aa7c2: pop    r15
    0x21aa7c4: pop    rbp
    0x21aa7c5: ret
    0x21aa7c6: jmp    21aa868
    0x21aa7cb: jmp    21aa879
    0x21aa7d0: jmp    21aa879
    0x21aa7d5: jmp    21aa879
    0x21aa7da: jmp    21aa879
    0x21aa7df: jmp    21aa879
    0x21aa7e4: jmp    21aa879
    0x21aa7e9: jmp    21aa879
    0x21aa7ee: jmp    21aa879
    0x21aa7f3: jmp    21aa879
    0x21aa7f8: jmp    21aa879
    0x21aa7fa: jmp    21aa879
    0x21aa7fc: jmp    21aa879
    0x21aa7fe: jmp    21aa879
    0x21aa800: jmp    21aa879
    0x21aa802: jmp    21aa879
    0x21aa804: jmp    21aa879
    0x21aa806: jmp    21aa879
    0x21aa808: jmp    21aa879
    0x21aa80a: jmp    21aa879
    0x21aa80c: jmp    21aa879
    0x21aa80e: jmp    21aa879
    0x21aa810: jmp    21aa879
    0x21aa812: jmp    21aa879
    0x21aa814: jmp    21aa879
    0x21aa816: jmp    21aa879
    0x21aa818: jmp    21aa879
    0x21aa81a: jmp    21aa879
    0x21aa81c: jmp    21aa879
    0x21aa81e: jmp    21aa879
    0x21aa820: jmp    21aa879
    0x21aa822: jmp    21aa879
    0x21aa824: jmp    21aa879
    0x21aa826: jmp    21aa879
    0x21aa828: jmp    21aa879
    0x21aa82a: jmp    21aa879
    0x21aa82c: jmp    21aa879
    0x21aa82e: jmp    21aa879
    0x21aa830: jmp    21aa879
    0x21aa832: jmp    21aa879
    0x21aa834: jmp    21aa879
    0x21aa836: jmp    21aa879
    0x21aa838: jmp    21aa879
    0x21aa83a: jmp    21aa879
    0x21aa83c: jmp    21aa879
    0x21aa83e: jmp    21aa879
    0x21aa840: jmp    21aa879
    0x21aa842: jmp    21aa879
    0x21aa844: jmp    21aa879
    0x21aa846: jmp    21aa879
    0x21aa848: jmp    21aa879
    0x21aa84a: jmp    21aa879
    0x21aa84c: jmp    21aa879
    0x21aa84e: jmp    21aa879
    0x21aa850: jmp    21aa879
    0x21aa852: jmp    21aa879
    0x21aa854: jmp    21aa879
    0x21aa856: jmp    21aa879
    0x21aa858: jmp    21aa879
    0x21aa85a: jmp    21aa868
    0x21aa85c: jmp    21aa879
    0x21aa85e: jmp    21aa879
    0x21aa860: jmp    21aa879
    0x21aa862: jmp    21aa879
    0x21aa864: jmp    21aa879
    0x21aa866: jmp    21aa879
    0x21aa868: mov    rbx,rax
    0x21aa86b: lea    rdi,[rsp+0x58]
    0x21aa870: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21aa875: jmp    21aa87c
    0x21aa877: jmp    21aa879
    0x21aa879: mov    rbx,rax
    0x21aa87c: lea    rdi,[rsp+0xe0]
    0x21aa884: call   1ed97f0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Uset_traits<unsigned int, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<unsigned int>, false> >::~_Hash()@plt>
    0x21aa889: mov    rdi,rbx
    0x21aa88c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21a9160";
}
// XP2 pending 0x21aa9b0
void GameCore::AI::Targets::UpdateKnowledgeBase(GameCore::AI::Control::ControlPriority priority) {
    /* XP2 assembly
    0x21aa9b0: push   rbp
    0x21aa9b1: push   r15
    0x21aa9b3: push   r14
    0x21aa9b5: push   r13
    0x21aa9b7: push   r12
    0x21aa9b9: push   rbx
    0x21aa9ba: sub    rsp,0x78
    0x21aa9be: mov    r14,rdi
    0x21aa9c1: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21aa9c6: mov    rdi,rax
    0x21aa9c9: call   1e4f730 <GameCore::Game::Instance::GetMap()@plt>
    0x21aa9ce: mov    rbx,rax
    0x21aa9d1: mov    rdi,rbx
    0x21aa9d4: call   1e61bd0 <GameCore::Map::Instance::GetImprovementBuilder() const@plt>
    0x21aa9d9: mov    rdi,rax
    0x21aa9dc: call   1e0c1c0 <GameCore::Map::Improvement::Builder::GetBarbarianCampImprovement() const@plt>
    0x21aa9e1: mov    DWORD PTR [rsp+0x18],eax
    0x21aa9e5: mov    rdi,QWORD PTR [r14+0xa0]
    0x21aa9ec: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21aa9f1: mov    edi,eax
    0x21aa9f3: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x21aa9f8: mov    rbp,rax
    0x21aa9fb: mov    rdi,rbx
    0x21aa9fe: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x21aaa03: mov    r12d,eax
    0x21aaa06: mov    rax,QWORD PTR [rbx]
    0x21aaa09: mov    QWORD PTR [rsp+0x30],rbx
    0x21aaa0e: mov    rdi,rbx
    0x21aaa11: call   QWORD PTR [rax+0xc0]
    0x21aaa17: xor    ebx,ebx
    0x21aaa19: xor    esi,esi
    0x21aaa1b: mov    QWORD PTR [rsp+0x58],rax
    0x21aaa20: mov    rdi,rax
    0x21aaa23: call   1e27500 <GameCore::Map::UnitContainer::FindLayer(unsigned int) const@plt>
    0x21aaa28: mov    QWORD PTR [rsp+0x50],rax
    0x21aaa2d: test   r12d,r12d
    0x21aaa30: jle    21aad29
    0x21aaa36: lea    rax,[r14+0x270]
    0x21aaa3d: mov    QWORD PTR [rsp+0x10],rax
    0x21aaa42: mov    QWORD PTR [rsp+0x38],r14
    0x21aaa47: mov    QWORD PTR [rsp+0x48],rbp
    0x21aaa4c: mov    DWORD PTR [rsp+0x28],r12d
    0x21aaa51: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21aaa60: mov    rdi,rbp
    0x21aaa63: mov    esi,ebx
    0x21aaa65: call   1e6db60 <GameCore::Map::Player::Visibility::Instance::IsVisible(unsigned int) const@plt>
    0x21aaa6a: test   al,al
    0x21aaa6c: mov    DWORD PTR [rsp+0x1c],ebx
    0x21aaa70: je     21aaae0
    0x21aaa72: mov    rdi,QWORD PTR [rsp+0x30]
    0x21aaa77: mov    rax,QWORD PTR [rdi]
    0x21aaa7a: mov    esi,ebx
    0x21aaa7c: call   QWORD PTR [rax+0x58]
    0x21aaa7f: mov    r15,rax
    0x21aaa82: mov    rax,QWORD PTR [r15]
    0x21aaa85: mov    rdi,r15
    0x21aaa88: call   QWORD PTR [rax+0x38]
    0x21aaa8b: lea    rbp,[rsp+0x20]
    0x21aaa90: mov    rdi,rbp
    0x21aaa93: mov    rsi,rax
    0x21aaa96: call   1e09c10 <GameCore::Map::Plot::CityAttributes::GetDistrict() const@plt>
    0x21aaa9b: mov    rdi,rbp
    0x21aaa9e: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x21aaaa3: test   al,al
    0x21aaaa5: je     21aab60
    0x21aaaab: mov    rdi,QWORD PTR [rsp+0x10]
    0x21aaab0: call   1f30930 <FAutoVariable<GameCore::AI::CivKnowledge, GameCore::AI::Targets>::edit()@plt>
    0x21aaab5: mov    rbx,rax
    0x21aaab8: mov    rax,QWORD PTR [r15]
    0x21aaabb: mov    rdi,r15
    0x21aaabe: call   QWORD PTR [rax+0x38]
    0x21aaac1: mov    rdi,rbp
    0x21aaac4: mov    rsi,rax
    0x21aaac7: call   1e09c10 <GameCore::Map::Plot::CityAttributes::GetDistrict() const@plt>
    0x21aaacc: mov    rdi,rbx
    0x21aaacf: mov    rsi,rbp
    0x21aaad2: call   1f39b70 <GameCore::AI::CivKnowledge::UpdateCity(GameCore::Player::ComponentID const&)@plt>
    0x21aaad7: jmp    21aabae
    0x21aaadc: nop    DWORD PTR [rax+0x0]
    0x21aaae0: mov    rdi,rbp
    0x21aaae3: mov    esi,ebx
    0x21aaae5: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x21aaaea: test   al,al
    0x21aaaec: je     21aad19
    0x21aaaf2: mov    rdi,QWORD PTR [rsp+0x30]
    0x21aaaf7: mov    rax,QWORD PTR [rdi]
    0x21aaafa: mov    esi,DWORD PTR [rsp+0x1c]
    0x21aaafe: call   QWORD PTR [rax+0x58]
    0x21aab01: mov    rbx,rax
    0x21aab04: mov    rax,QWORD PTR [rbx]
    0x21aab07: mov    rdi,rbx
    0x21aab0a: call   QWORD PTR [rax+0x38]
    0x21aab0d: lea    r13,[rsp+0x20]
    0x21aab12: mov    rdi,r13
    0x21aab15: mov    rsi,rax
    0x21aab18: call   1e09c10 <GameCore::Map::Plot::CityAttributes::GetDistrict() const@plt>
    0x21aab1d: mov    rdi,r13
    0x21aab20: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x21aab25: test   al,al
    0x21aab27: je     21aacf6
    0x21aab2d: mov    rdi,QWORD PTR [rsp+0x10]
    0x21aab32: call   1f30930 <FAutoVariable<GameCore::AI::CivKnowledge, GameCore::AI::Targets>::edit()@plt>
    0x21aab37: mov    r15,rax
    0x21aab3a: mov    rax,QWORD PTR [rbx]
    0x21aab3d: mov    rdi,rbx
    0x21aab40: call   QWORD PTR [rax+0x38]
    0x21aab43: mov    rdi,r13
    0x21aab46: mov    rsi,rax
    0x21aab49: call   1e09c10 <GameCore::Map::Plot::CityAttributes::GetDistrict() const@plt>
    0x21aab4e: mov    rdi,r15
    0x21aab51: mov    rsi,r13
    0x21aab54: call   1f39b70 <GameCore::AI::CivKnowledge::UpdateCity(GameCore::Player::ComponentID const&)@plt>
    0x21aab59: jmp    21aad19
    0x21aab5e: xchg   ax,ax
    0x21aab60: mov    rax,QWORD PTR [r15]
    0x21aab63: mov    rdi,r15
    0x21aab66: call   QWORD PTR [rax+0x38]
    0x21aab69: mov    rdi,rax
    0x21aab6c: call   1eb62d0 <GameCore::Map::Plot::CityAttributes::GetWonderType() const@plt>
    0x21aab71: cmp    eax,0xffffffff
    0x21aab74: je     21aabae
    0x21aab76: mov    rdi,QWORD PTR [rsp+0x10]
    0x21aab7b: call   1f30930 <FAutoVariable<GameCore::AI::CivKnowledge, GameCore::AI::Targets>::edit()@plt>
    0x21aab80: mov    r14,rax
    0x21aab83: mov    rax,QWORD PTR [r15]
    0x21aab86: mov    rdi,r15
    0x21aab89: call   QWORD PTR [rax+0x38]
    0x21aab8c: mov    rdi,rax
    0x21aab8f: call   1eb62d0 <GameCore::Map::Plot::CityAttributes::GetWonderType() const@plt>
    0x21aab94: mov    ebx,eax
    0x21aab96: mov    rdi,rbp
    0x21aab99: mov    rsi,r15
    0x21aab9c: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x21aaba1: mov    rdi,r14
    0x21aaba4: mov    esi,ebx
    0x21aaba6: mov    rdx,rbp
    0x21aaba9: call   1edef10 <GameCore::AI::CivKnowledge::UpdateWonder(GameCore::BuildingTypes, GameCore::PlotCoord const&)@plt>
    0x21aabae: mov    rdi,rbp
    0x21aabb1: mov    QWORD PTR [rsp+0x60],r15
    0x21aabb6: mov    rsi,r15
    0x21aabb9: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x21aabbe: mov    rdi,QWORD PTR [rsp+0x58]
    0x21aabc3: mov    rsi,rbp
    0x21aabc6: mov    rdx,QWORD PTR [rsp+0x50]
    0x21aabcb: call   1f67de0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, GameCore::Map::SparseComponentIDGrid const*) const@plt>
    0x21aabd0: mov    r15,rax
    0x21aabd3: mov    rdi,r15
    0x21aabd6: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x21aabdb: test   eax,eax
    0x21aabdd: je     21aacd5
    0x21aabe3: mov    rdi,r15
    0x21aabe6: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x21aabeb: mov    rbx,rax
    0x21aabee: mov    rdi,r15
    0x21aabf1: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x21aabf6: cmp    rbx,rax
    0x21aabf9: je     21aacd5
    0x21aabff: mov    QWORD PTR [rsp+0x68],r15
    0x21aac04: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21aac10: mov    rdi,rbx
    0x21aac13: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x21aac18: mov    r12,rax
    0x21aac1b: test   r12,r12
    0x21aac1e: je     21aacc0
    0x21aac24: mov    rdi,r12
    0x21aac27: call   1e764f0 <GameCore::Unit::Instance::HasHiddenVisibility() const@plt>
    0x21aac2c: test   al,al
    0x21aac2e: je     21aac50
    0x21aac30: mov    rax,QWORD PTR [rsp+0x38]
    0x21aac35: mov    rdi,QWORD PTR [rax+0xa0]
    0x21aac3c: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x21aac41: mov    rdi,rax
    0x21aac44: mov    rsi,r12
    0x21aac47: call   1e6a4f0 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::Unit::Instance const*) const@plt>
    0x21aac4c: test   al,al
    0x21aac4e: je     21aacc0
    0x21aac50: mov    rdi,QWORD PTR [rsp+0x10]
    0x21aac55: call   1f30930 <FAutoVariable<GameCore::AI::CivKnowledge, GameCore::AI::Targets>::edit()@plt>
    0x21aac5a: mov    QWORD PTR [rsp+0x70],rax
    0x21aac5f: mov    rdi,r12
    0x21aac62: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x21aac67: mov    DWORD PTR [rsp+0x2c],eax
    0x21aac6b: mov    rdi,r12
    0x21aac6e: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x21aac73: mov    r15d,eax
    0x21aac76: mov    rdi,r12
    0x21aac79: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21aac7e: mov    r14,rax
    0x21aac81: mov    rdi,r12
    0x21aac84: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x21aac89: mov    r13d,eax
    0x21aac8c: mov    rdi,r12
    0x21aac8f: call   1f7c000 <GameCore::Unit::Instance::GetMilitaryFormation() const@plt>
    0x21aac94: mov    ebp,eax
    0x21aac96: mov    rdi,r12
    0x21aac99: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x21aac9e: mov    DWORD PTR [rsp],eax
    0x21aaca1: mov    rdi,QWORD PTR [rsp+0x70]
    0x21aaca6: mov    esi,DWORD PTR [rsp+0x2c]
    0x21aacaa: mov    edx,r15d
    0x21aacad: mov    r15,QWORD PTR [rsp+0x68]
    0x21aacb2: mov    rcx,r14
    0x21aacb5: mov    r8d,r13d
    0x21aacb8: mov    r9d,ebp
    0x21aacbb: call   1e5d9c0 <GameCore::AI::CivKnowledge::UpdateUnit(GameCore::PlayerTypes, GameCore::UnitTypes, GameCore::PlotCoord const&, unsigned int, GameCore::MilitaryFormationTypes, unsigned int)@plt>
    0x21aacc0: add    rbx,0x8
    0x21aacc4: mov    rdi,r15
    0x21aacc7: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x21aaccc: cmp    rbx,rax
    0x21aaccf: jne    21aac10
    0x21aacd5: mov    rbx,QWORD PTR [rsp+0x60]
    0x21aacda: mov    rdi,rbx
    0x21aacdd: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x21aace2: cmp    eax,0xffffffff
    0x21aace5: mov    r14,QWORD PTR [rsp+0x38]
    0x21aacea: mov    rbp,QWORD PTR [rsp+0x48]
    0x21aacef: mov    r12d,DWORD PTR [rsp+0x28]
    0x21aacf4: je     21aad19
    0x21aacf6: mov    rdi,rbx
    0x21aacf9: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x21aacfe: cmp    eax,DWORD PTR [rsp+0x18]
    0x21aad02: jne    21aad19
    0x21aad04: mov    rdi,QWORD PTR [rsp+0x10]
    0x21aad09: call   1f30930 <FAutoVariable<GameCore::AI::CivKnowledge, GameCore::AI::Targets>::edit()@plt>
    0x21aad0e: mov    rdi,rax
    0x21aad11: mov    rsi,rbx
    0x21aad14: call   1e4e750 <GameCore::AI::CivKnowledge::UpdateBarbarianCamp(GameCore::Map::Plot::Instance const&)@plt>
    0x21aad19: mov    ebx,DWORD PTR [rsp+0x1c]
    0x21aad1d: add    ebx,0x1
    0x21aad20: cmp    ebx,r12d
    0x21aad23: jne    21aaa60
    0x21aad29: mov    rdi,QWORD PTR [r14+0xa0]
    0x21aad30: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x21aad35: mov    ebx,eax
    0x21aad37: lea    r15,[r14+0x9a0]
    0x21aad3e: mov    rdi,r15
    0x21aad41: call   1fb67e0 <FAutoVariable<Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Targets>::edit()@plt>
    0x21aad46: mov    rdi,rax
    0x21aad49: call   1ea42a0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21aad4e: mov    rdi,r15
    0x21aad51: call   1fb67e0 <FAutoVariable<Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Targets>::edit()@plt>
    0x21aad56: mov    rbp,rax
    0x21aad59: test   bl,bl
    0x21aad5b: je     21aadec
    0x21aad61: add    r14,0x270
    0x21aad68: mov    rdi,r14
    0x21aad6b: call   1f30930 <FAutoVariable<GameCore::AI::CivKnowledge, GameCore::AI::Targets>::edit()@plt>
    0x21aad70: mov    rdi,rax
    0x21aad73: call   1f0de70 <GameCore::AI::CivKnowledge::GetKnownBarbCamps() const@plt>
    0x21aad78: mov    rdi,rax
    0x21aad7b: call   1e01d10 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21aad80: mov    esi,eax
    0x21aad82: mov    rdi,rbp
    0x21aad85: call   1f616d0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x21aad8a: mov    rdi,r14
    0x21aad8d: call   1f30930 <FAutoVariable<GameCore::AI::CivKnowledge, GameCore::AI::Targets>::edit()@plt>
    0x21aad92: mov    rdi,rax
    0x21aad95: call   1f0de70 <GameCore::AI::CivKnowledge::GetKnownBarbCamps() const@plt>
    0x21aad9a: mov    rbp,rax
    0x21aad9d: mov    rdi,rbp
    0x21aada0: call   1f9bba0 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21aada5: mov    rbx,rax
    0x21aada8: mov    rdi,rbp
    0x21aadab: call   1f75e40 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21aadb0: mov    r14,rax
    0x21aadb3: cmp    rbx,r14
    0x21aadb6: je     21aaea0
    0x21aadbc: nop    DWORD PTR [rax+0x0]
    0x21aadc0: mov    rdi,r15
    0x21aadc3: call   1fb67e0 <FAutoVariable<Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Targets>::edit()@plt>
    0x21aadc8: mov    rbp,rax
    0x21aadcb: mov    rdi,rbx
    0x21aadce: call   1fb33f0 <GameCore::AI::BarbarianKnowledge::GetLocation() const@plt>
    0x21aadd3: mov    rdi,rbp
    0x21aadd6: mov    rsi,rax
    0x21aadd9: call   1e8bc10 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlotCoord const&)@plt>
    0x21aadde: add    rbx,0x10
    0x21aade2: cmp    r14,rbx
    0x21aade5: jne    21aadc0
    0x21aade7: jmp    21aaea0
    0x21aadec: mov    rdi,QWORD PTR [r14+0xa0]
    0x21aadf3: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21aadf8: mov    rdi,rax
    0x21aadfb: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x21aae00: mov    esi,eax
    0x21aae02: mov    rdi,rbp
    0x21aae05: call   1f616d0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x21aae0a: mov    rdi,QWORD PTR [r14+0xa0]
    0x21aae11: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21aae16: mov    rdi,rax
    0x21aae19: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x21aae1e: mov    rbx,rax
    0x21aae21: mov    rdi,rbx
    0x21aae24: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x21aae29: mov    QWORD PTR [rsp+0x20],rax
    0x21aae2e: mov    rdi,rbx
    0x21aae31: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x21aae36: mov    QWORD PTR [rsp+0x40],rax
    0x21aae3b: lea    rdi,[rsp+0x20]
    0x21aae40: lea    rsi,[rsp+0x40]
    0x21aae45: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21aae4a: test   al,al
    0x21aae4c: je     21aaea0
    0x21aae4e: lea    r12,[rsp+0x20]
    0x21aae53: lea    r14,[rsp+0x40]
    0x21aae58: nop    DWORD PTR [rax+rax*1+0x0]
    0x21aae60: mov    rdi,r12
    0x21aae63: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21aae68: mov    rbp,rax
    0x21aae6b: mov    rdi,r15
    0x21aae6e: call   1fb67e0 <FAutoVariable<Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Targets>::edit()@plt>
    0x21aae73: mov    rbx,rax
    0x21aae76: mov    rdi,rbp
    0x21aae79: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21aae7e: mov    rdi,rbx
    0x21aae81: mov    rsi,rax
    0x21aae84: call   1e8bc10 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlotCoord const&)@plt>
    0x21aae89: mov    rdi,r12
    0x21aae8c: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21aae91: mov    rdi,r12
    0x21aae94: mov    rsi,r14
    0x21aae97: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21aae9c: test   al,al
    0x21aae9e: jne    21aae60
    0x21aaea0: add    rsp,0x78
    0x21aaea4: pop    rbx
    0x21aaea5: pop    r12
    0x21aaea7: pop    r13
    0x21aaea9: pop    r14
    0x21aaeab: pop    r15
    0x21aaead: pop    rbp
    0x21aaeae: ret
    */
    throw "TODO: reconstruct 0x21aa9b0";
}
// XP2 pending 0x21aaeb0
void GameCore::AI::Targets::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    /* XP2 assembly
    0x21aaeb0: push   rbx
    0x21aaeb1: sub    rsp,0x10
    0x21aaeb5: mov    rbx,rdi
    0x21aaeb8: mov    DWORD PTR [rsp+0xc],esi
    0x21aaebc: test   edx,edx
    0x21aaebe: je     21aaf0f
    0x21aaec0: lea    rdi,[rbx+0x108]
    0x21aaec7: lea    rsi,[rsp+0xc]
    0x21aaecc: call   1e369d0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Targets>::operator!=(GameCore::AI::Control::ControlPriority const&) const@plt>
    0x21aaed1: test   al,al
    0x21aaed3: jne    21aaf0f
    0x21aaed5: lea    rdi,[rbx+0x270]
    0x21aaedc: call   1f30930 <FAutoVariable<GameCore::AI::CivKnowledge, GameCore::AI::Targets>::edit()@plt>
    0x21aaee1: mov    rdi,rax
    0x21aaee4: call   1e958f0 <GameCore::AI::CivKnowledge::IncrementTurn()@plt>
    0x21aaee9: mov    rdi,rbx
    0x21aaeec: call   1fb9088 <GameCore::AI::Targets::UpdateKnowledgeBase(GameCore::AI::Control::ControlPriority)@plt>
    0x21aaef1: mov    BYTE PTR [rsp+0xb],0x0
    0x21aaef6: lea    rdi,[rbx+0xf0]
    0x21aaefd: lea    rsi,[rsp+0xb]
    0x21aaf02: call   1eb9da0 <FAutoVariable<bool, GameCore::AI::Targets>::operator=(bool&&)@plt>
    0x21aaf07: mov    rdi,rbx
    0x21aaf0a: call   1ec0450 <GameCore::AI::Targets::CollectTargets()@plt>
    0x21aaf0f: add    rsp,0x10
    0x21aaf13: pop    rbx
    0x21aaf14: ret
    */
    throw "TODO: reconstruct 0x21aaeb0";
}
// XP2 pending 0x21aaf20
bool GameCore::AI::Targets::DoTurn(GameCore::AI::Control::ControlPriority priority) {
    /* XP2 assembly
    0x21aaf20: push   rbx
    0x21aaf21: sub    rsp,0x10
    0x21aaf25: mov    rbx,rdi
    0x21aaf28: cmp    BYTE PTR [rbx+0x100],0x0
    0x21aaf2f: je     21aaf7a
    0x21aaf31: mov    rdi,rbx
    0x21aaf34: call   1ec0450 <GameCore::AI::Targets::CollectTargets()@plt>
    0x21aaf39: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21aaf40: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x21aaf45: mov    rdi,rax
    0x21aaf48: call   1f6b380 <GameCore::AI::Military::WarUpdateOps()@plt>
    0x21aaf4d: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21aaf54: lea    rbx,[rbx+0xf0]
    0x21aaf5b: call   1ec35a0 <GameCore::Player::Instance::EditUnitPlanning()@plt>
    0x21aaf60: mov    rdi,rax
    0x21aaf63: call   1e40b80 <GameCore::AI::Planning::Manager::OnWarDeclared()@plt>
    0x21aaf68: mov    BYTE PTR [rsp+0xf],0x0
    0x21aaf6d: lea    rsi,[rsp+0xf]
    0x21aaf72: mov    rdi,rbx
    0x21aaf75: call   1eb9da0 <FAutoVariable<bool, GameCore::AI::Targets>::operator=(bool&&)@plt>
    0x21aaf7a: mov    al,0x1
    0x21aaf7c: add    rsp,0x10
    0x21aaf80: pop    rbx
    0x21aaf81: ret
    */
    throw "TODO: reconstruct 0x21aaf20";
}
// XP2 pending 0x2171630
const Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::Targets::GetOperationStartPoints() const {
    /* XP2 assembly
    0x2171630: lea    rax,[rdi+0x9b0]
    0x2171637: ret
    */
    throw "TODO: reconstruct 0x2171630";
}
// XP2 pending 0x20def40
const GameCore::AI::TargetList & GameCore::AI::Targets::GetTargetList() const {
    /* XP2 assembly
    0x20def40: lea    rax,[rdi+0x250]
    0x20def47: ret
    */
    throw "TODO: reconstruct 0x20def40";
}
// XP2 pending 0x213cc70
GameCore::AI::Targets::const_iterator GameCore::AI::Targets::begin() const {
    /* XP2 assembly
    0x213cc70: add    rdi,0x250
    0x213cc77: jmp    1eceb80 <GameCore::AI::TargetList::begin() const@plt>
    */
    throw "TODO: reconstruct 0x213cc70";
}
// XP2 pending 0x213cc80
GameCore::AI::Targets::const_iterator GameCore::AI::Targets::end() const {
    /* XP2 assembly
    0x213cc80: add    rdi,0x250
    0x213cc87: jmp    1f24370 <GameCore::AI::TargetList::end() const@plt>
    */
    throw "TODO: reconstruct 0x213cc80";
}
// XP2 pending 0x213ce60
const char * GameCore::AI::Targets::TargetName(const GameCore::AI::AiTargetType & type) {
    /* XP2 assembly
    0x213ce60: push   rbx
    0x213ce61: mov    rbx,rdi
    0x213ce64: call   1f5b490 <GameCore::Definitions::GetTargetTypeDefinitions()@plt>
    0x213ce69: mov    esi,DWORD PTR [rbx]
    0x213ce6b: mov    rdi,rax
    0x213ce6e: call   1f6f850 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>::At(unsigned int) const@plt>
    0x213ce73: mov    rdi,rax
    0x213ce76: pop    rbx
    0x213ce77: jmp    1e1c320 <GameCore::Definition::TargetType::GetTargetType() const@plt>
    */
    throw "TODO: reconstruct 0x213ce60";
}
// XP2 pending 0x21aaf90
void GameCore::AI::Targets::CityDestroyed(GameCore::City::Instance * city) {
    /* XP2 assembly
    0x21aaf90: push   r15
    0x21aaf92: push   r14
    0x21aaf94: push   r13
    0x21aaf96: push   r12
    0x21aaf98: push   rbx
    0x21aaf99: sub    rsp,0x10
    0x21aaf9d: mov    r12,rsi
    0x21aafa0: mov    r14,rdi
    0x21aafa3: mov    rdi,QWORD PTR [r14+0xa0]
    0x21aafaa: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21aafaf: mov    edi,eax
    0x21aafb1: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x21aafb6: mov    r15,rax
    0x21aafb9: mov    rdi,r12
    0x21aafbc: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x21aafc1: mov    r13,rax
    0x21aafc4: mov    rdi,r13
    0x21aafc7: call   1eb71e0 <GameCore::City::Districts::begin() const@plt>
    0x21aafcc: mov    rbx,rax
    0x21aafcf: mov    rdi,r13
    0x21aafd2: call   1e63320 <GameCore::City::Districts::end() const@plt>
    0x21aafd7: mov    r13,rax
    0x21aafda: cmp    rbx,r13
    0x21aafdd: je     21ab046
    0x21aafdf: nop
    0x21aafe0: mov    rdi,r12
    0x21aafe3: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x21aafe8: mov    esi,DWORD PTR [rbx]
    0x21aafea: mov    rdi,rax
    0x21aafed: call   1f5a360 <GameCore::City::Districts::Find(unsigned int) const@plt>
    0x21aaff2: test   rax,rax
    0x21aaff5: je     21ab00e
    0x21aaff7: mov    rdi,rax
    0x21aaffa: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x21aafff: mov    rdi,r15
    0x21ab002: mov    rsi,rax
    0x21ab005: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x21ab00a: test   al,al
    0x21ab00c: jne    21ab019
    0x21ab00e: add    rbx,0x4
    0x21ab012: cmp    r13,rbx
    0x21ab015: jne    21aafe0
    0x21ab017: jmp    21ab046
    0x21ab019: add    r14,0x270
    0x21ab020: mov    rdi,r14
    0x21ab023: call   1f30930 <FAutoVariable<GameCore::AI::CivKnowledge, GameCore::AI::Targets>::edit()@plt>
    0x21ab028: mov    rbx,rax
    0x21ab02b: lea    r14,[rsp+0x8]
    0x21ab030: mov    rdi,r14
    0x21ab033: mov    rsi,r12
    0x21ab036: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x21ab03b: mov    rdi,rbx
    0x21ab03e: mov    rsi,r14
    0x21ab041: call   1ea8640 <GameCore::AI::CivKnowledge::DestroyCity(GameCore::Player::ComponentID const&)@plt>
    0x21ab046: add    rsp,0x10
    0x21ab04a: pop    rbx
    0x21ab04b: pop    r12
    0x21ab04d: pop    r13
    0x21ab04f: pop    r14
    0x21ab051: pop    r15
    0x21ab053: ret
    */
    throw "TODO: reconstruct 0x21aaf90";
}
// XP2 pending 0x21ab060
void GameCore::AI::Targets::UnitCaptured(GameCore::AI::AiEvent aiEvent, GameCore::AI::GameModifierAnalysis * trigger) {
    /* XP2 assembly
    0x21ab060: push   rbp
    0x21ab061: push   r15
    0x21ab063: push   r14
    0x21ab065: push   r13
    0x21ab067: push   r12
    0x21ab069: push   rbx
    0x21ab06a: sub    rsp,0x28
    0x21ab06e: mov    rbx,rdx
    0x21ab071: mov    r15,rdi
    0x21ab074: test   rbx,rbx
    0x21ab077: je     21ab18b
    0x21ab07d: mov    rax,QWORD PTR [rip+0x197669c]        # 3b21720 <GameCore::AI::AI_EVENT_UNIT_CAPTURED-0xdf068>
    0x21ab084: cmp    DWORD PTR [rax],esi
    0x21ab086: jne    21ab18b
    0x21ab08c: add    rbx,0x98
    0x21ab093: mov    rdi,rbx
    0x21ab096: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21ab09b: test   eax,eax
    0x21ab09d: je     21ab18b
    0x21ab0a3: xor    esi,esi
    0x21ab0a5: mov    rdi,rbx
    0x21ab0a8: call   1f6e600 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long)@plt>
    0x21ab0ad: mov    ebx,DWORD PTR [rax]
    0x21ab0af: mov    rdi,QWORD PTR [r15+0xa0]
    0x21ab0b6: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21ab0bb: mov    rdi,rax
    0x21ab0be: mov    esi,ebx
    0x21ab0c0: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x21ab0c5: mov    r14,rax
    0x21ab0c8: test   r14,r14
    0x21ab0cb: je     21ab18b
    0x21ab0d1: lea    r12,[rsp+0x20]
    0x21ab0d6: xor    esi,esi
    0x21ab0d8: mov    rdi,r12
    0x21ab0db: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ab0e0: mov    rdi,QWORD PTR [r15+0xa0]
    0x21ab0e7: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21ab0ec: mov    rbx,rax
    0x21ab0ef: mov    rdi,rbx
    0x21ab0f2: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x21ab0f7: mov    QWORD PTR [rsp+0x10],rax
    0x21ab0fc: mov    rdi,rbx
    0x21ab0ff: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x21ab104: mov    QWORD PTR [rsp+0x8],rax
    0x21ab109: lea    rdi,[rsp+0x10]
    0x21ab10e: lea    rsi,[rsp+0x8]
    0x21ab113: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21ab118: test   al,al
    0x21ab11a: je     21ab18b
    0x21ab11c: lea    r15,[rsp+0x10]
    0x21ab121: lea    rbx,[rsp+0x18]
    0x21ab126: lea    r13,[rsp+0x8]
    0x21ab12b: nop    DWORD PTR [rax+rax*1+0x0]
    0x21ab130: mov    rdi,r15
    0x21ab133: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21ab138: mov    rdi,rax
    0x21ab13b: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x21ab140: mov    rbp,rax
    0x21ab143: mov    rdi,r14
    0x21ab146: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x21ab14b: mov    rdi,rbx
    0x21ab14e: mov    rsi,rbp
    0x21ab151: mov    edx,eax
    0x21ab153: call   1fa7fb0 <GameCore::AI::CityBuild::PresentValueOf(GameCore::UnitTypes) const@plt>
    0x21ab158: mov    rdi,rbx
    0x21ab15b: mov    rsi,r12
    0x21ab15e: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21ab163: test   al,al
    0x21ab165: mov    rsi,rbx
    0x21ab168: cmovne rsi,r12
    0x21ab16c: mov    rdi,r12
    0x21ab16f: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21ab174: mov    rdi,r15
    0x21ab177: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21ab17c: mov    rdi,r15
    0x21ab17f: mov    rsi,r13
    0x21ab182: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21ab187: test   al,al
    0x21ab189: jne    21ab130
    0x21ab18b: add    rsp,0x28
    0x21ab18f: pop    rbx
    0x21ab190: pop    r12
    0x21ab192: pop    r13
    0x21ab194: pop    r14
    0x21ab196: pop    r15
    0x21ab198: pop    rbp
    0x21ab199: ret
    */
    throw "TODO: reconstruct 0x21ab060";
}
// XP2 pending 0x21ab1a0
void GameCore::AI::Targets::UnitKilled(const GameCore::Combat::Results & results) {
    /* XP2 assembly
    0x21ab1a0: push   rbp
    0x21ab1a1: push   r15
    0x21ab1a3: push   r14
    0x21ab1a5: push   r13
    0x21ab1a7: push   r12
    0x21ab1a9: push   rbx
    0x21ab1aa: sub    rsp,0x38
    0x21ab1ae: mov    rbp,rsi
    0x21ab1b1: mov    r13,rdi
    0x21ab1b4: xor    esi,esi
    0x21ab1b6: mov    rdi,rbp
    0x21ab1b9: call   1e6d1a0 <GameCore::Combat::Results::GetUnit(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21ab1be: mov    r12,rax
    0x21ab1c1: mov    esi,0x1
    0x21ab1c6: mov    rdi,rbp
    0x21ab1c9: call   1e6d1a0 <GameCore::Combat::Results::GetUnit(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21ab1ce: mov    r14,rax
    0x21ab1d1: mov    esi,0x2
    0x21ab1d6: mov    rdi,rbp
    0x21ab1d9: call   1e6d1a0 <GameCore::Combat::Results::GetUnit(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21ab1de: xor    esi,esi
    0x21ab1e0: mov    rdi,rbp
    0x21ab1e3: call   1f36f10 <GameCore::Combat::Results::GetDistrict(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21ab1e8: mov    rbx,rax
    0x21ab1eb: mov    esi,0x1
    0x21ab1f0: mov    rdi,rbp
    0x21ab1f3: call   1f36f10 <GameCore::Combat::Results::GetDistrict(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21ab1f8: mov    r15,rax
    0x21ab1fb: test   r12,r12
    0x21ab1fe: je     21ab20a
    0x21ab200: mov    rdi,r12
    0x21ab203: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x21ab208: jmp    21ab217
    0x21ab20a: test   rbx,rbx
    0x21ab20d: je     21ab22c
    0x21ab20f: mov    rdi,rbx
    0x21ab212: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x21ab217: mov    rbx,r15
    0x21ab21a: mov    r15d,eax
    0x21ab21d: test   r14,r14
    0x21ab220: je     21ab23a
    0x21ab222: mov    rdi,r14
    0x21ab225: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x21ab22a: jmp    21ab258
    0x21ab22c: mov    rbx,r15
    0x21ab22f: mov    r15d,0xffffffff
    0x21ab235: test   r14,r14
    0x21ab238: jne    21ab222
    0x21ab23a: test   rbx,rbx
    0x21ab23d: je     21ab434
    0x21ab243: mov    esi,0x1
    0x21ab248: mov    rdi,rbp
    0x21ab24b: call   1eab5d0 <GameCore::Combat::Results::GetCombatMember(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21ab250: mov    rdi,rax
    0x21ab253: call   1ef5700 <GameCore::Combat::Member::GetPlayer() const@plt>
    0x21ab258: mov    ebp,eax
    0x21ab25a: mov    rdi,QWORD PTR [r13+0xa0]
    0x21ab261: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21ab266: cmp    r15d,eax
    0x21ab269: jne    21ab2d2
    0x21ab26b: cmp    r15d,0xffffffff
    0x21ab26f: je     21ab4f6
    0x21ab275: cmp    ebp,0xffffffff
    0x21ab278: je     21ab4f6
    0x21ab27e: test   r12,r12
    0x21ab281: je     21ab2fa
    0x21ab283: mov    rdi,r12
    0x21ab286: call   1f7c490 <GameCore::Unit::Instance::IsDead() const@plt>
    0x21ab28b: test   al,al
    0x21ab28d: je     21ab2fa
    0x21ab28f: mov    rdi,r12
    0x21ab292: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x21ab297: mov    r14d,eax
    0x21ab29a: mov    rdi,QWORD PTR [r13+0xa0]
    0x21ab2a1: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21ab2a6: mov    ebx,eax
    0x21ab2a8: add    r13,0x270
    0x21ab2af: mov    rdi,r13
    0x21ab2b2: call   1f30930 <FAutoVariable<GameCore::AI::CivKnowledge, GameCore::AI::Targets>::edit()@plt>
    0x21ab2b7: mov    rdi,rax
    0x21ab2ba: cmp    r14d,ebx
    0x21ab2bd: jne    21ab43e
    0x21ab2c3: mov    esi,ebp
    0x21ab2c5: call   1e94d30 <GameCore::AI::CivKnowledge::EditWarKnowledge(GameCore::PlayerTypes)@plt>
    0x21ab2ca: mov    rdi,rax
    0x21ab2cd: mov    rsi,r12
    0x21ab2d0: jmp    21ab34d
    0x21ab2d2: mov    rdi,QWORD PTR [r13+0xa0]
    0x21ab2d9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21ab2de: cmp    ebp,0xffffffff
    0x21ab2e1: je     21ab4f6
    0x21ab2e7: cmp    r15d,0xffffffff
    0x21ab2eb: je     21ab4f6
    0x21ab2f1: cmp    ebp,eax
    0x21ab2f3: je     21ab27e
    0x21ab2f5: jmp    21ab4f6
    0x21ab2fa: test   r14,r14
    0x21ab2fd: je     21ab360
    0x21ab2ff: mov    rdi,r14
    0x21ab302: call   1f7c490 <GameCore::Unit::Instance::IsDead() const@plt>
    0x21ab307: test   al,al
    0x21ab309: je     21ab360
    0x21ab30b: mov    rdi,r14
    0x21ab30e: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x21ab313: mov    r12d,eax
    0x21ab316: mov    rdi,QWORD PTR [r13+0xa0]
    0x21ab31d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21ab322: mov    ebx,eax
    0x21ab324: add    r13,0x270
    0x21ab32b: mov    rdi,r13
    0x21ab32e: call   1f30930 <FAutoVariable<GameCore::AI::CivKnowledge, GameCore::AI::Targets>::edit()@plt>
    0x21ab333: mov    rdi,rax
    0x21ab336: cmp    r12d,ebx
    0x21ab339: jne    21ab44e
    0x21ab33f: mov    esi,r15d
    0x21ab342: call   1e94d30 <GameCore::AI::CivKnowledge::EditWarKnowledge(GameCore::PlayerTypes)@plt>
    0x21ab347: mov    rdi,rax
    0x21ab34a: mov    rsi,r14
    0x21ab34d: add    rsp,0x38
    0x21ab351: pop    rbx
    0x21ab352: pop    r12
    0x21ab354: pop    r13
    0x21ab356: pop    r14
    0x21ab358: pop    r15
    0x21ab35a: pop    rbp
    0x21ab35b: jmp    1e40670 <GameCore::AI::WarKnowledge::EnemyKilledMyUnit(GameCore::Unit::Instance const*)@plt>
    0x21ab360: test   rbx,rbx
    0x21ab363: je     21ab4f6
    0x21ab369: mov    rdi,rbx
    0x21ab36c: call   1f66ec0 <GameCore::District::Instance::GetCityID() const@plt>
    0x21ab371: mov    r14,rsp
    0x21ab374: mov    rdi,r14
    0x21ab377: mov    esi,ebp
    0x21ab379: mov    edx,eax
    0x21ab37b: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x21ab380: mov    QWORD PTR [rsp+0x8],rbx
    0x21ab385: lea    rbx,[r13+0x280]
    0x21ab38c: lea    r12,[rsp+0x30]
    0x21ab391: mov    rdi,r12
    0x21ab394: mov    rsi,r14
    0x21ab397: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x21ab39c: mov    rdi,rbx
    0x21ab39f: mov    rsi,r12
    0x21ab3a2: call   1f2e2e0 <GameCore::AI::CivKnowledge::GetKnownCity(GameCore::Player::CityID) const@plt>
    0x21ab3a7: mov    r14,rax
    0x21ab3aa: test   r14,r14
    0x21ab3ad: je     21ab4f6
    0x21ab3b3: mov    rdi,QWORD PTR [rsp+0x8]
    0x21ab3b8: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x21ab3bd: mov    r12d,eax
    0x21ab3c0: mov    rdi,QWORD PTR [r13+0xa0]
    0x21ab3c7: lea    r13,[r13+0x270]
    0x21ab3ce: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21ab3d3: mov    ebx,eax
    0x21ab3d5: mov    rdi,r13
    0x21ab3d8: call   1f30930 <FAutoVariable<GameCore::AI::CivKnowledge, GameCore::AI::Targets>::edit()@plt>
    0x21ab3dd: mov    rdi,rax
    0x21ab3e0: cmp    r12d,ebx
    0x21ab3e3: jne    21ab46e
    0x21ab3e9: mov    esi,r15d
    0x21ab3ec: call   1e94d30 <GameCore::AI::CivKnowledge::EditWarKnowledge(GameCore::PlayerTypes)@plt>
    0x21ab3f1: mov    r15,rax
    0x21ab3f4: mov    esi,0x5e97d629
    0x21ab3f9: mov    rbp,QWORD PTR [rsp+0x8]
    0x21ab3fe: mov    rdi,rbp
    0x21ab401: call   1fb9488 <GameCore::District::Instance::GetDamage(GameCore::DefenseTypes) const@plt>
    0x21ab406: mov    ebx,eax
    0x21ab408: mov    esi,0x5e97d629
    0x21ab40d: mov    rdi,rbp
    0x21ab410: call   1fb8d38 <GameCore::District::Instance::GetMaxDamage(GameCore::DefenseTypes) const@plt>
    0x21ab415: cmp    ebx,eax
    0x21ab417: jge    21ab4bf
    0x21ab41d: lea    rbx,[rsp+0x28]
    0x21ab422: mov    rsi,rsp
    0x21ab425: mov    rdi,rbx
    0x21ab428: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x21ab42d: mov    ecx,0x1
    0x21ab432: jmp    21ab4af
    0x21ab434: mov    ebp,0xffffffff
    0x21ab439: jmp    21ab25a
    0x21ab43e: mov    esi,r15d
    0x21ab441: call   1e94d30 <GameCore::AI::CivKnowledge::EditWarKnowledge(GameCore::PlayerTypes)@plt>
    0x21ab446: mov    rdi,rax
    0x21ab449: mov    rsi,r12
    0x21ab44c: jmp    21ab45b
    0x21ab44e: mov    esi,ebp
    0x21ab450: call   1e94d30 <GameCore::AI::CivKnowledge::EditWarKnowledge(GameCore::PlayerTypes)@plt>
    0x21ab455: mov    rdi,rax
    0x21ab458: mov    rsi,r14
    0x21ab45b: add    rsp,0x38
    0x21ab45f: pop    rbx
    0x21ab460: pop    r12
    0x21ab462: pop    r13
    0x21ab464: pop    r14
    0x21ab466: pop    r15
    0x21ab468: pop    rbp
    0x21ab469: jmp    1f996c0 <GameCore::AI::WarKnowledge::KilledEnemyUnit(GameCore::Unit::Instance const*)@plt>
    0x21ab46e: mov    esi,ebp
    0x21ab470: call   1e94d30 <GameCore::AI::CivKnowledge::EditWarKnowledge(GameCore::PlayerTypes)@plt>
    0x21ab475: mov    r15,rax
    0x21ab478: mov    esi,0x5e97d629
    0x21ab47d: mov    rbp,QWORD PTR [rsp+0x8]
    0x21ab482: mov    rdi,rbp
    0x21ab485: call   1fb9488 <GameCore::District::Instance::GetDamage(GameCore::DefenseTypes) const@plt>
    0x21ab48a: mov    ebx,eax
    0x21ab48c: mov    esi,0x5e97d629
    0x21ab491: mov    rdi,rbp
    0x21ab494: call   1fb8d38 <GameCore::District::Instance::GetMaxDamage(GameCore::DefenseTypes) const@plt>
    0x21ab499: cmp    ebx,eax
    0x21ab49b: jge    21ab4d6
    0x21ab49d: lea    rbx,[rsp+0x10]
    0x21ab4a2: mov    rsi,rsp
    0x21ab4a5: mov    rdi,rbx
    0x21ab4a8: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x21ab4ad: xor    ecx,ecx
    0x21ab4af: mov    rdi,r15
    0x21ab4b2: mov    rsi,rbx
    0x21ab4b5: mov    rdx,r14
    0x21ab4b8: call   1ef9720 <GameCore::AI::WarKnowledge::CityAttacked(GameCore::Player::CityID, GameCore::AI::CityKnowledge const&, bool)@plt>
    0x21ab4bd: jmp    21ab4f6
    0x21ab4bf: lea    rbx,[rsp+0x20]
    0x21ab4c4: mov    rsi,rsp
    0x21ab4c7: mov    rdi,rbx
    0x21ab4ca: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x21ab4cf: mov    ecx,0x1
    0x21ab4d4: jmp    21ab4e8
    0x21ab4d6: lea    rbx,[rsp+0x18]
    0x21ab4db: mov    rsi,rsp
    0x21ab4de: mov    rdi,rbx
    0x21ab4e1: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x21ab4e6: xor    ecx,ecx
    0x21ab4e8: mov    rdi,r15
    0x21ab4eb: mov    rsi,rbx
    0x21ab4ee: mov    rdx,r14
    0x21ab4f1: call   1e31750 <GameCore::AI::WarKnowledge::LoseCity(GameCore::Player::CityID, GameCore::AI::CityKnowledge const&, bool)@plt>
    0x21ab4f6: add    rsp,0x38
    0x21ab4fa: pop    rbx
    0x21ab4fb: pop    r12
    0x21ab4fd: pop    r13
    0x21ab4ff: pop    r14
    0x21ab501: pop    r15
    0x21ab503: pop    rbp
    0x21ab504: ret
    */
    throw "TODO: reconstruct 0x21ab1a0";
}
// XP2 pending 0x21ab510
void GameCore::AI::Targets::UnitCreated(GameCore::Unit::Instance * unit, GameCore::IDType cityId) {
    /* XP2 assembly
    0x21ab510: push   rbp
    0x21ab511: push   r15
    0x21ab513: push   r14
    0x21ab515: push   r13
    0x21ab517: push   r12
    0x21ab519: push   rbx
    0x21ab51a: sub    rsp,0x18
    0x21ab51e: mov    rbx,rsi
    0x21ab521: add    rdi,0x270
    0x21ab528: call   1f30930 <FAutoVariable<GameCore::AI::CivKnowledge, GameCore::AI::Targets>::edit()@plt>
    0x21ab52d: mov    QWORD PTR [rsp+0x10],rax
    0x21ab532: mov    rdi,rbx
    0x21ab535: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x21ab53a: mov    r15d,eax
    0x21ab53d: mov    rdi,rbx
    0x21ab540: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x21ab545: mov    r12d,eax
    0x21ab548: mov    rdi,rbx
    0x21ab54b: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21ab550: mov    r13,rax
    0x21ab553: mov    rdi,rbx
    0x21ab556: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x21ab55b: mov    ebp,eax
    0x21ab55d: mov    rdi,rbx
    0x21ab560: call   1f7c000 <GameCore::Unit::Instance::GetMilitaryFormation() const@plt>
    0x21ab565: mov    r14d,eax
    0x21ab568: mov    rdi,rbx
    0x21ab56b: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x21ab570: mov    DWORD PTR [rsp],eax
    0x21ab573: mov    rdi,QWORD PTR [rsp+0x10]
    0x21ab578: mov    esi,r15d
    0x21ab57b: mov    edx,r12d
    0x21ab57e: mov    rcx,r13
    0x21ab581: mov    r8d,ebp
    0x21ab584: mov    r9d,r14d
    0x21ab587: call   1e5d9c0 <GameCore::AI::CivKnowledge::UpdateUnit(GameCore::PlayerTypes, GameCore::UnitTypes, GameCore::PlotCoord const&, unsigned int, GameCore::MilitaryFormationTypes, unsigned int)@plt>
    0x21ab58c: add    rsp,0x18
    0x21ab590: pop    rbx
    0x21ab591: pop    r12
    0x21ab593: pop    r13
    0x21ab595: pop    r14
    0x21ab597: pop    r15
    0x21ab599: pop    rbp
    0x21ab59a: ret
    */
    throw "TODO: reconstruct 0x21ab510";
}
// XP2 pending 0x21ab5a0
void GameCore::AI::Targets::WarStarted(GameCore::Player::Instance * a, GameCore::Player::Instance * b, GameCore::WarTypes war, bool bIsJointWar) {
    /* XP2 assembly
    0x21ab5a0: push   rbp
    0x21ab5a1: push   r15
    0x21ab5a3: push   r14
    0x21ab5a5: push   r12
    0x21ab5a7: push   rbx
    0x21ab5a8: sub    rsp,0x10
    0x21ab5ac: mov    r14d,ecx
    0x21ab5af: mov    rbx,rdi
    0x21ab5b2: mov    rax,QWORD PTR [rbx+0xa0]
    0x21ab5b9: cmp    rax,rsi
    0x21ab5bc: je     21ab5c5
    0x21ab5be: cmp    rax,rdx
    0x21ab5c1: jne    21ab61e
    0x21ab5c3: jmp    21ab5c8
    0x21ab5c5: mov    rsi,rdx
    0x21ab5c8: mov    rdi,rsi
    0x21ab5cb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21ab5d0: mov    ebp,eax
    0x21ab5d2: cmp    ebp,0xffffffff
    0x21ab5d5: je     21ab61e
    0x21ab5d7: lea    rdi,[rbx+0x270]
    0x21ab5de: call   1f30930 <FAutoVariable<GameCore::AI::CivKnowledge, GameCore::AI::Targets>::edit()@plt>
    0x21ab5e3: mov    r15,rax
    0x21ab5e6: lea    r12,[rsp+0x8]
    0x21ab5eb: xor    esi,esi
    0x21ab5ed: mov    rdi,r12
    0x21ab5f0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ab5f5: mov    rdi,r15
    0x21ab5f8: mov    esi,ebp
    0x21ab5fa: mov    edx,r14d
    0x21ab5fd: mov    rcx,r12
    0x21ab600: call   1ed6100 <GameCore::AI::CivKnowledge::StartWar(GameCore::PlayerTypes, GameCore::WarTypes, FixedPointT<8u>)@plt>
    0x21ab605: mov    BYTE PTR [rsp+0x7],0x1
    0x21ab60a: add    rbx,0xf0
    0x21ab611: lea    rsi,[rsp+0x7]
    0x21ab616: mov    rdi,rbx
    0x21ab619: call   1eb9da0 <FAutoVariable<bool, GameCore::AI::Targets>::operator=(bool&&)@plt>
    0x21ab61e: add    rsp,0x10
    0x21ab622: pop    rbx
    0x21ab623: pop    r12
    0x21ab625: pop    r14
    0x21ab627: pop    r15
    0x21ab629: pop    rbp
    0x21ab62a: ret
    */
    throw "TODO: reconstruct 0x21ab5a0";
}
// XP2 pending 0x21ab630
void GameCore::AI::Targets::RevealedPlot(const GameCore::Unit::Instance * unit, const GameCore::Map::Plot::Instance * plot) {
    /* XP2 assembly
    0x21ab630: push   rbp
    0x21ab631: push   r14
    0x21ab633: push   rbx
    0x21ab634: sub    rsp,0x10
    0x21ab638: mov    r14,rdx
    0x21ab63b: mov    rbx,rdi
    0x21ab63e: mov    rdi,rsi
    0x21ab641: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x21ab646: mov    ebp,eax
    0x21ab648: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21ab64f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21ab654: cmp    ebp,eax
    0x21ab656: jne    21ab6a4
    0x21ab658: mov    rax,QWORD PTR [r14]
    0x21ab65b: mov    rdi,r14
    0x21ab65e: call   QWORD PTR [rax+0x38]
    0x21ab661: mov    rdi,rax
    0x21ab664: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x21ab669: cmp    eax,0xffffffff
    0x21ab66c: je     21ab6a4
    0x21ab66e: add    rbx,0x270
    0x21ab675: mov    rdi,rbx
    0x21ab678: call   1f30930 <FAutoVariable<GameCore::AI::CivKnowledge, GameCore::AI::Targets>::edit()@plt>
    0x21ab67d: mov    rbx,rax
    0x21ab680: mov    rax,QWORD PTR [r14]
    0x21ab683: mov    rdi,r14
    0x21ab686: call   QWORD PTR [rax+0x38]
    0x21ab689: lea    rbp,[rsp+0x8]
    0x21ab68e: mov    rdi,rbp
    0x21ab691: mov    rsi,rax
    0x21ab694: call   1e09c10 <GameCore::Map::Plot::CityAttributes::GetDistrict() const@plt>
    0x21ab699: mov    rdi,rbx
    0x21ab69c: mov    rsi,rbp
    0x21ab69f: call   1f39b70 <GameCore::AI::CivKnowledge::UpdateCity(GameCore::Player::ComponentID const&)@plt>
    0x21ab6a4: add    rsp,0x10
    0x21ab6a8: pop    rbx
    0x21ab6a9: pop    r14
    0x21ab6ab: pop    rbp
    0x21ab6ac: ret
    */
    throw "TODO: reconstruct 0x21ab630";
}
// XP2 pending 0x21ab6b0
void GameCore::AI::Targets::PlayerIntroduced(const GameCore::Player::Instance * pkPlayer, GameCore::PlayerIntroductionTypes eReason) {
    /* XP2 assembly
    0x21ab6b0: push   r14
    0x21ab6b2: push   rbx
    0x21ab6b3: push   rax
    0x21ab6b4: mov    rbx,rsi
    0x21ab6b7: test   rbx,rbx
    0x21ab6ba: je     21ab6e4
    0x21ab6bc: add    rdi,0x270
    0x21ab6c3: call   1f30930 <FAutoVariable<GameCore::AI::CivKnowledge, GameCore::AI::Targets>::edit()@plt>
    0x21ab6c8: mov    r14,rax
    0x21ab6cb: mov    rdi,rbx
    0x21ab6ce: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21ab6d3: mov    rdi,r14
    0x21ab6d6: mov    esi,eax
    0x21ab6d8: add    rsp,0x8
    0x21ab6dc: pop    rbx
    0x21ab6dd: pop    r14
    0x21ab6df: jmp    1faac30 <GameCore::AI::CivKnowledge::IntroducePlayer(GameCore::PlayerTypes)@plt>
    0x21ab6e4: add    rsp,0x8
    0x21ab6e8: pop    rbx
    0x21ab6e9: pop    r14
    0x21ab6eb: ret
    */
    throw "TODO: reconstruct 0x21ab6b0";
}
// XP2 pending 0x21aa8b0
void GameCore::AI::Targets::PrioritizeCivilianEscorts() {
    /* XP2 assembly
    0x21aa8b0: push   rbp
    0x21aa8b1: push   r15
    0x21aa8b3: push   r14
    0x21aa8b5: push   r13
    0x21aa8b7: push   r12
    0x21aa8b9: push   rbx
    0x21aa8ba: push   rax
    0x21aa8bb: mov    rbx,rdi
    0x21aa8be: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21aa8c3: mov    rdi,rax
    0x21aa8c6: call   1e4f730 <GameCore::Game::Instance::GetMap()@plt>
    0x21aa8cb: mov    r14,rax
    0x21aa8ce: add    rbx,0x240
    0x21aa8d5: mov    rdi,rbx
    0x21aa8d8: call   1e7ffc0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::edit()@plt>
    0x21aa8dd: mov    rbx,rax
    0x21aa8e0: mov    rdi,rbx
    0x21aa8e3: call   1f71bf0 <GameCore::AI::TargetList::begin()@plt>
    0x21aa8e8: mov    r13,rax
    0x21aa8eb: mov    rdi,rbx
    0x21aa8ee: call   1f72130 <GameCore::AI::TargetList::end()@plt>
    0x21aa8f3: mov    r15,rax
    0x21aa8f6: cmp    r13,r15
    0x21aa8f9: je     21aa99d
    0x21aa8ff: mov    rbp,QWORD PTR [rip+0x1975772]        # 3b20078 <GameCore::AI::TARGET_LOW_PRIORITY_UNIT-0xe0844>
    0x21aa906: cs nop WORD PTR [rax+rax*1+0x0]
    0x21aa910: mov    eax,DWORD PTR [r13+0x0]
    0x21aa914: cmp    eax,DWORD PTR [rbp+0x0]
    0x21aa917: jne    21aa990
    0x21aa919: mov    rax,QWORD PTR [r14]
    0x21aa91c: mov    rdi,r14
    0x21aa91f: call   QWORD PTR [rax+0xc0]
    0x21aa925: lea    rsi,[r13+0x4]
    0x21aa929: xor    edx,edx
    0x21aa92b: mov    rdi,rax
    0x21aa92e: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x21aa933: mov    r12,rax
    0x21aa936: mov    rdi,r12
    0x21aa939: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x21aa93e: cmp    eax,0x2
    0x21aa941: jb     21aa990
    0x21aa943: mov    rdi,r12
    0x21aa946: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x21aa94b: mov    rbx,rax
    0x21aa94e: jmp    21aa954
    0x21aa950: add    rbx,0x8
    0x21aa954: mov    rdi,r12
    0x21aa957: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x21aa95c: cmp    rbx,rax
    0x21aa95f: je     21aa990
    0x21aa961: mov    rdi,rbx
    0x21aa964: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x21aa969: test   rax,rax
    0x21aa96c: je     21aa950
    0x21aa96e: mov    rdi,rax
    0x21aa971: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x21aa976: test   al,al
    0x21aa978: jne    21aa950
    0x21aa97a: mov    rax,QWORD PTR [rip+0x1971d9f]        # 3b1c720 <GameCore::AI::TARGET_MEDIUM_PRIORITY_UNIT-0xe41a0>
    0x21aa981: mov    eax,DWORD PTR [rax]
    0x21aa983: mov    DWORD PTR [r13+0x0],eax
    0x21aa987: nop    WORD PTR [rax+rax*1+0x0]
    0x21aa990: add    r13,0x28
    0x21aa994: cmp    r13,r15
    0x21aa997: jne    21aa910
    0x21aa99d: add    rsp,0x8
    0x21aa9a1: pop    rbx
    0x21aa9a2: pop    r12
    0x21aa9a4: pop    r13
    0x21aa9a6: pop    r14
    0x21aa9a8: pop    r15
    0x21aa9aa: pop    rbp
    0x21aa9ab: ret
    */
    throw "TODO: reconstruct 0x21aa8b0";
}
// XP2 pending 0x21a7d80
void GameCore::AI::Targets::PrioritizeUnitsNearMyCities() {
    /* XP2 assembly
    0x21a7d80: push   rbp
    0x21a7d81: push   r15
    0x21a7d83: push   r14
    0x21a7d85: push   r13
    0x21a7d87: push   r12
    0x21a7d89: push   rbx
    0x21a7d8a: sub    rsp,0x18
    0x21a7d8e: mov    rbx,rdi
    0x21a7d91: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21a7d96: mov    rdi,rax
    0x21a7d99: call   1e4f730 <GameCore::Game::Instance::GetMap()@plt>
    0x21a7d9e: mov    QWORD PTR [rsp+0x10],rax
    0x21a7da3: mov    rdi,rbx
    0x21a7da6: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x21a7dab: mov    r13,rax
    0x21a7dae: mov    QWORD PTR [rsp],rbx
    0x21a7db2: mov    rdi,rbx
    0x21a7db5: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x21a7dba: cmp    r13,rax
    0x21a7dbd: je     21a7f0a
    0x21a7dc3: mov    rax,QWORD PTR [rsp]
    0x21a7dc7: lea    rax,[rax+0x240]
    0x21a7dce: mov    QWORD PTR [rsp+0x8],rax
    0x21a7dd3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21a7de0: mov    eax,DWORD PTR [r13+0x0]
    0x21a7de4: mov    rcx,QWORD PTR [rip+0x1964a9d]        # 3b0c888 <GameCore::AI::TARGET_MY_CITY-0xf4010>
    0x21a7deb: cmp    eax,DWORD PTR [rcx]
    0x21a7ded: je     21a7dfe
    0x21a7def: mov    rcx,QWORD PTR [rip+0x1973d5a]        # 3b1bb50 <GameCore::AI::TARGET_ALLY_SUPPORT-0xe4d84>
    0x21a7df6: cmp    eax,DWORD PTR [rcx]
    0x21a7df8: jne    21a7ef4
    0x21a7dfe: mov    rdi,QWORD PTR [rsp+0x8]
    0x21a7e03: call   1e7ffc0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::edit()@plt>
    0x21a7e08: mov    rbp,rax
    0x21a7e0b: mov    rdi,rbp
    0x21a7e0e: call   1f71bf0 <GameCore::AI::TargetList::begin()@plt>
    0x21a7e13: mov    rbx,rax
    0x21a7e16: mov    rdi,rbp
    0x21a7e19: call   1f72130 <GameCore::AI::TargetList::end()@plt>
    0x21a7e1e: mov    rbp,rax
    0x21a7e21: cmp    rbx,rbp
    0x21a7e24: je     21a7ef4
    0x21a7e2a: lea    r12,[r13+0x4]
    0x21a7e2e: sub    rbp,rbx
    0x21a7e31: add    rbx,0x10
    0x21a7e35: jmp    21a7e60
    0x21a7e37: mov    rdi,r14
    0x21a7e3a: call   1fb8db0 <GameCore::Unit::Instance::GetMaxMoves() const@plt>
    0x21a7e3f: add    eax,eax
    0x21a7e41: cmp    r15d,eax
    0x21a7e44: jg     21a7ee6
    0x21a7e4a: mov    rdi,r14
    0x21a7e4d: call   1fb8db0 <GameCore::Unit::Instance::GetMaxMoves() const@plt>
    0x21a7e52: add    eax,eax
    0x21a7e54: cmp    r15d,eax
    0x21a7e57: jl     21a7ec4
    0x21a7e59: jmp    21a7ee6
    0x21a7e5e: xchg   ax,ax
    0x21a7e60: mov    eax,DWORD PTR [rbx-0x10]
    0x21a7e63: mov    rcx,QWORD PTR [rip+0x197820e]        # 3b20078 <GameCore::AI::TARGET_LOW_PRIORITY_UNIT-0xe0844>
    0x21a7e6a: cmp    eax,DWORD PTR [rcx]
    0x21a7e6c: je     21a7e79
    0x21a7e6e: mov    rcx,QWORD PTR [rip+0x19748ab]        # 3b1c720 <GameCore::AI::TARGET_MEDIUM_PRIORITY_UNIT-0xe41a0>
    0x21a7e75: cmp    eax,DWORD PTR [rcx]
    0x21a7e77: jne    21a7ee6
    0x21a7e79: mov    rdi,rbx
    0x21a7e7c: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x21a7e81: mov    r14,rax
    0x21a7e84: mov    rdi,r14
    0x21a7e87: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21a7e8c: mov    rdi,QWORD PTR [rsp+0x10]
    0x21a7e91: mov    rsi,rax
    0x21a7e94: mov    rdx,r12
    0x21a7e97: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x21a7e9c: mov    r15d,eax
    0x21a7e9f: mov    rdi,r14
    0x21a7ea2: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x21a7ea7: test   eax,eax
    0x21a7ea9: jg     21a7eb7
    0x21a7eab: mov    rdi,r14
    0x21a7eae: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x21a7eb3: test   eax,eax
    0x21a7eb5: jle    21a7e37
    0x21a7eb7: mov    rdi,r14
    0x21a7eba: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x21a7ebf: cmp    r15d,eax
    0x21a7ec2: jg     21a7ee6
    0x21a7ec4: mov    ecx,DWORD PTR [r13+0x0]
    0x21a7ec8: mov    rax,QWORD PTR [rip+0x1974851]        # 3b1c720 <GameCore::AI::TARGET_MEDIUM_PRIORITY_UNIT-0xe41a0>
    0x21a7ecf: mov    rdx,QWORD PTR [rip+0x19649b2]        # 3b0c888 <GameCore::AI::TARGET_MY_CITY-0xf4010>
    0x21a7ed6: cmp    ecx,DWORD PTR [rdx]
    0x21a7ed8: jne    21a7ee1
    0x21a7eda: mov    rax,QWORD PTR [rip+0x195e467]        # 3b06348 <GameCore::AI::TARGET_HIGH_PRIORITY_UNIT-0xfa57c>
    0x21a7ee1: mov    eax,DWORD PTR [rax]
    0x21a7ee3: mov    DWORD PTR [rbx-0x10],eax
    0x21a7ee6: add    rbx,0x28
    0x21a7eea: add    rbp,0xffffffffffffffd8
    0x21a7eee: jne    21a7e60
    0x21a7ef4: add    r13,0x28
    0x21a7ef8: mov    rdi,QWORD PTR [rsp]
    0x21a7efc: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x21a7f01: cmp    r13,rax
    0x21a7f04: jne    21a7de0
    0x21a7f0a: add    rsp,0x18
    0x21a7f0e: pop    rbx
    0x21a7f0f: pop    r12
    0x21a7f11: pop    r13
    0x21a7f13: pop    r14
    0x21a7f15: pop    r15
    0x21a7f17: pop    rbp
    0x21a7f18: ret
    */
    throw "TODO: reconstruct 0x21a7d80";
}
// XP2 pending 0x21a7c00
void GameCore::AI::Targets::PrioritizeUnitsNearCamps() {
    /* XP2 assembly
    0x21a7c00: push   rbp
    0x21a7c01: push   r15
    0x21a7c03: push   r14
    0x21a7c05: push   r13
    0x21a7c07: push   r12
    0x21a7c09: push   rbx
    0x21a7c0a: sub    rsp,0x28
    0x21a7c0e: mov    rbx,rdi
    0x21a7c11: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x21a7c16: mov    rdi,rax
    0x21a7c19: call   1e6f2f0 <GameCore::Game::GlobalParameters::BARBARIAN_DEFENSE_ALL_UNITS() const@plt>
    0x21a7c1e: mov    DWORD PTR [rsp+0xc],eax
    0x21a7c22: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x21a7c27: mov    rdi,rax
    0x21a7c2a: call   1eb07f0 <GameCore::Game::GlobalParameters::BARBARIAN_DEFENSE_RANGED_UNITS() const@plt>
    0x21a7c2f: mov    DWORD PTR [rsp+0x8],eax
    0x21a7c33: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21a7c38: mov    rdi,rax
    0x21a7c3b: call   1e4f730 <GameCore::Game::Instance::GetMap()@plt>
    0x21a7c40: mov    QWORD PTR [rsp+0x20],rax
    0x21a7c45: mov    rdi,rbx
    0x21a7c48: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x21a7c4d: mov    rbp,rax
    0x21a7c50: mov    QWORD PTR [rsp+0x10],rbx
    0x21a7c55: mov    rdi,rbx
    0x21a7c58: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x21a7c5d: cmp    rbp,rax
    0x21a7c60: je     21a7d6f
    0x21a7c66: mov    rax,QWORD PTR [rsp+0x10]
    0x21a7c6b: lea    rax,[rax+0x240]
    0x21a7c72: mov    QWORD PTR [rsp+0x18],rax
    0x21a7c77: nop    WORD PTR [rax+rax*1+0x0]
    0x21a7c80: mov    eax,DWORD PTR [rbp+0x0]
    0x21a7c83: mov    rcx,QWORD PTR [rip+0x19623ae]        # 3b0a038 <GameCore::AI::TARGET_BARBARIAN_CAMP-0xf6870>
    0x21a7c8a: cmp    eax,DWORD PTR [rcx]
    0x21a7c8c: jne    21a7d58
    0x21a7c92: mov    rdi,QWORD PTR [rsp+0x18]
    0x21a7c97: call   1e7ffc0 <FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::edit()@plt>
    0x21a7c9c: mov    rbx,rax
    0x21a7c9f: mov    rdi,rbx
    0x21a7ca2: call   1f71bf0 <GameCore::AI::TargetList::begin()@plt>
    0x21a7ca7: mov    r13,rax
    0x21a7caa: mov    rdi,rbx
    0x21a7cad: call   1f72130 <GameCore::AI::TargetList::end()@plt>
    0x21a7cb2: mov    r14,rax
    0x21a7cb5: cmp    r13,r14
    0x21a7cb8: je     21a7d58
    0x21a7cbe: lea    r15,[rbp+0x4]
    0x21a7cc2: sub    r14,r13
    0x21a7cc5: add    r13,0x10
    0x21a7cc9: nop    DWORD PTR [rax+0x0]
    0x21a7cd0: mov    eax,DWORD PTR [r13-0x10]
    0x21a7cd4: mov    rcx,QWORD PTR [rip+0x197839d]        # 3b20078 <GameCore::AI::TARGET_LOW_PRIORITY_UNIT-0xe0844>
    0x21a7cdb: cmp    eax,DWORD PTR [rcx]
    0x21a7cdd: je     21a7cea
    0x21a7cdf: mov    rcx,QWORD PTR [rip+0x1974a3a]        # 3b1c720 <GameCore::AI::TARGET_MEDIUM_PRIORITY_UNIT-0xe41a0>
    0x21a7ce6: cmp    eax,DWORD PTR [rcx]
    0x21a7ce8: jne    21a7d4a
    0x21a7cea: mov    rdi,r13
    0x21a7ced: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x21a7cf2: mov    r12,rax
    0x21a7cf5: mov    rdi,r12
    0x21a7cf8: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21a7cfd: mov    rdi,QWORD PTR [rsp+0x20]
    0x21a7d02: mov    rsi,rax
    0x21a7d05: mov    rdx,r15
    0x21a7d08: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x21a7d0d: mov    ebx,eax
    0x21a7d0f: cmp    ebx,DWORD PTR [rsp+0xc]
    0x21a7d13: jle    21a7d3d
    0x21a7d15: mov    rdi,r12
    0x21a7d18: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x21a7d1d: test   eax,eax
    0x21a7d1f: jg     21a7d2d
    0x21a7d21: mov    rdi,r12
    0x21a7d24: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x21a7d29: test   eax,eax
    0x21a7d2b: jle    21a7d4a
    0x21a7d2d: mov    rdi,r12
    0x21a7d30: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x21a7d35: add    eax,DWORD PTR [rsp+0x8]
    0x21a7d39: cmp    ebx,eax
    0x21a7d3b: jg     21a7d4a
    0x21a7d3d: mov    rax,QWORD PTR [rip+0x195e604]        # 3b06348 <GameCore::AI::TARGET_HIGH_PRIORITY_UNIT-0xfa57c>
    0x21a7d44: mov    eax,DWORD PTR [rax]
    0x21a7d46: mov    DWORD PTR [r13-0x10],eax
    0x21a7d4a: add    r13,0x28
    0x21a7d4e: add    r14,0xffffffffffffffd8
    0x21a7d52: jne    21a7cd0
    0x21a7d58: add    rbp,0x28
    0x21a7d5c: mov    rdi,QWORD PTR [rsp+0x10]
    0x21a7d61: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x21a7d66: cmp    rbp,rax
    0x21a7d69: jne    21a7c80
    0x21a7d6f: add    rsp,0x28
    0x21a7d73: pop    rbx
    0x21a7d74: pop    r12
    0x21a7d76: pop    r13
    0x21a7d78: pop    r14
    0x21a7d7a: pop    r15
    0x21a7d7c: pop    rbp
    0x21a7d7d: ret
    */
    throw "TODO: reconstruct 0x21a7c00";
}
// XP2 pending 0x21a8570
void GameCore::AI::Targets::InitArchive() {
    /* XP2 assembly
    0x21a8570: push   r14
    0x21a8572: push   rbx
    0x21a8573: push   rax
    0x21a8574: mov    rbx,rdi
    0x21a8577: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21a857e: call   1f76070 <GameCore::Player::Instance::IsParticipant() const@plt>
    0x21a8583: test   al,al
    0x21a8585: je     21a85b7
    0x21a8587: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21a858e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21a8593: mov    r14,rsp
    0x21a8596: xor    edx,edx
    0x21a8598: mov    ecx,0x3c
    0x21a859d: mov    rdi,r14
    0x21a85a0: mov    esi,eax
    0x21a85a2: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x21a85a7: mov    rdi,r14
    0x21a85aa: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x21a85af: mov    rdi,rbx
    0x21a85b2: mov    rsi,rax
    0x21a85b5: jmp    21a85bf
    0x21a85b7: mov    esi,0xffffffff
    0x21a85bc: mov    rdi,rbx
    0x21a85bf: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x21a85c4: add    rbx,0x270
    0x21a85cb: mov    rdi,rbx
    0x21a85ce: call   1f30930 <FAutoVariable<GameCore::AI::CivKnowledge, GameCore::AI::Targets>::edit()@plt>
    0x21a85d3: mov    rdi,rax
    0x21a85d6: call   1e54210 <GameCore::AI::CivKnowledge::InitLogging()@plt>
    0x21a85db: add    rsp,0x8
    0x21a85df: pop    rbx
    0x21a85e0: pop    r14
    0x21a85e2: ret
    */
    throw "TODO: reconstruct 0x21a8570";
}
// XP2 pending 0x21a7f20
void GameCore::AI::Targets::InitializeSignals() {
    /* XP2 assembly
    0x21a7f20: push   r15
    0x21a7f22: push   r14
    0x21a7f24: push   r12
    0x21a7f26: push   rbx
    0x21a7f27: sub    rsp,0x258
    0x21a7f2e: mov    r12,rdi
    0x21a7f31: mov    rdi,QWORD PTR [r12+0xa0]
    0x21a7f39: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21a7f3e: lea    r14,[rax+0x1f8]
    0x21a7f45: mov    rdx,QWORD PTR [rip+0x1976744]        # 3b1e690 <GameCore::AI::Targets::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19737e0>
    0x21a7f4c: lea    r15,[rsp+0x220]
    0x21a7f54: xor    ecx,ecx
    0x21a7f56: mov    rdi,r15
    0x21a7f59: mov    rsi,r12
    0x21a7f5c: call   1e05e70 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Targets, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Targets*, void (GameCore::AI::Targets::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x21a7f61: mov    rdi,rsp
    0x21a7f64: mov    rsi,r14
    0x21a7f67: mov    rdx,r15
    0x21a7f6a: call   1e24950 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>)@plt>
    0x21a7f6f: lea    rdi,[r12+0x120]
    0x21a7f77: mov    rsi,rsp
    0x21a7f7a: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21a7f7f: mov    rdi,rsp
    0x21a7f82: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a7f87: lea    rdi,[rsp+0x220]
    0x21a7f8f: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x21a7f94: mov    rdi,QWORD PTR [r12+0xa0]
    0x21a7f9c: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21a7fa1: lea    r14,[rax+0x228]
    0x21a7fa8: mov    rdx,QWORD PTR [rip+0x196cfb1]        # 3b14f60 <GameCore::AI::Targets::UpdateKnowledgeBase(GameCore::AI::Control::ControlPriority)+0x196a5b0>
    0x21a7faf: lea    r15,[rsp+0x1f0]
    0x21a7fb7: xor    ecx,ecx
    0x21a7fb9: mov    rdi,r15
    0x21a7fbc: mov    rsi,r12
    0x21a7fbf: call   1e267b0 <std::__1::function<void (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Targets, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Targets*, void (GameCore::AI::Targets::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x21a7fc4: mov    rdi,rsp
    0x21a7fc7: mov    rsi,r14
    0x21a7fca: mov    rdx,r15
    0x21a7fcd: call   1e65d60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority)>)@plt>
    0x21a7fd2: lea    rdi,[r12+0x130]
    0x21a7fda: mov    rsi,rsp
    0x21a7fdd: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21a7fe2: mov    rdi,rsp
    0x21a7fe5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a7fea: lea    rdi,[rsp+0x1f0]
    0x21a7ff2: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x21a7ff7: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21a7ffc: mov    rdi,rax
    0x21a7fff: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x21a8004: lea    r14,[rax+0x10c8]
    0x21a800b: mov    rdx,QWORD PTR [rip+0x1975d7e]        # 3b1dd90 <GameCore::AI::Targets::RevealedPlot(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*)+0x1972760>
    0x21a8012: lea    r15,[rsp+0x1c0]
    0x21a801a: xor    ecx,ecx
    0x21a801c: mov    rdi,r15
    0x21a801f: mov    rsi,r12
    0x21a8022: call   1e27630 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*)> GameCore::Message::Slot<GameCore::AI::Targets, void, GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*>(GameCore::AI::Targets*, void (GameCore::AI::Targets::*)(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*))@plt>
    0x21a8027: mov    rdi,rsp
    0x21a802a: mov    rsi,r14
    0x21a802d: mov    rdx,r15
    0x21a8030: call   1fb5fb0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*)>)@plt>
    0x21a8035: lea    rdi,[r12+0x140]
    0x21a803d: mov    rsi,rsp
    0x21a8040: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21a8045: mov    rdi,rsp
    0x21a8048: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a804d: lea    rdi,[rsp+0x1c0]
    0x21a8055: call   1e2f970 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x21a805a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21a805f: mov    rdi,rax
    0x21a8062: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x21a8067: lea    r14,[rax+0x4c8]
    0x21a806e: mov    rdx,QWORD PTR [rip+0x196561b]        # 3b0d690 <GameCore::AI::Targets::UnitKilled(GameCore::Combat::Results const&)+0x19624f0>
    0x21a8075: lea    r15,[rsp+0x190]
    0x21a807d: xor    ecx,ecx
    0x21a807f: mov    rdi,r15
    0x21a8082: mov    rsi,r12
    0x21a8085: call   1f3a7d0 <std::__1::function<void (GameCore::Combat::Results const&)> GameCore::Message::Slot<GameCore::AI::Targets, void, GameCore::Combat::Results const&>(GameCore::AI::Targets*, void (GameCore::AI::Targets::*)(GameCore::Combat::Results const&))@plt>
    0x21a808a: mov    rdi,rsp
    0x21a808d: mov    rsi,r14
    0x21a8090: mov    rdx,r15
    0x21a8093: call   1ef0b00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Combat::Results const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Combat::Results const&)>)@plt>
    0x21a8098: lea    rdi,[r12+0x190]
    0x21a80a0: mov    rsi,rsp
    0x21a80a3: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21a80a8: mov    rdi,rsp
    0x21a80ab: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a80b0: lea    rdi,[rsp+0x190]
    0x21a80b8: call   1e22240 <std::__1::function<void (GameCore::Combat::Results const&)>::~function()@plt>
    0x21a80bd: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21a80c2: mov    rdi,rax
    0x21a80c5: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x21a80ca: lea    r14,[rax+0xcc0]
    0x21a80d1: mov    rdx,QWORD PTR [rip+0x19686a0]        # 3b10778 <GameCore::AI::Targets::WarStarted(GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)+0x19651d8>
    0x21a80d8: lea    r15,[rsp+0x160]
    0x21a80e0: xor    ecx,ecx
    0x21a80e2: mov    rdi,r15
    0x21a80e5: mov    rsi,r12
    0x21a80e8: call   1f6d2c0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)> GameCore::Message::Slot<GameCore::AI::Targets, void, GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool>(GameCore::AI::Targets*, void (GameCore::AI::Targets::*)(GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool))@plt>
    0x21a80ed: mov    rdi,rsp
    0x21a80f0: mov    rsi,r14
    0x21a80f3: mov    rdx,r15
    0x21a80f6: call   1f86770 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>)@plt>
    0x21a80fb: lea    rdi,[r12+0x1c0]
    0x21a8103: mov    rsi,rsp
    0x21a8106: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21a810b: mov    rdi,rsp
    0x21a810e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8113: lea    rdi,[rsp+0x160]
    0x21a811b: call   1e34520 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::~function()@plt>
    0x21a8120: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21a8125: mov    rdi,rax
    0x21a8128: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x21a812d: lea    r14,[rax+0x930]
    0x21a8134: mov    rdx,QWORD PTR [rip+0x196e83d]        # 3b16978 <GameCore::AI::Targets::PlayerIntroduced(GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)+0x196b2c8>
    0x21a813b: lea    r15,[rsp+0x130]
    0x21a8143: xor    ecx,ecx
    0x21a8145: mov    rdi,r15
    0x21a8148: mov    rsi,r12
    0x21a814b: call   1ec4000 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)> GameCore::Message::Slot<GameCore::AI::Targets, void, GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes>(GameCore::AI::Targets*, void (GameCore::AI::Targets::*)(GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes))@plt>
    0x21a8150: mov    rdi,rsp
    0x21a8153: mov    rsi,r14
    0x21a8156: mov    rdx,r15
    0x21a8159: call   1e6d960 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)>)@plt>
    0x21a815e: lea    rdi,[r12+0x1d0]
    0x21a8166: mov    rsi,rsp
    0x21a8169: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21a816e: mov    rdi,rsp
    0x21a8171: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8176: lea    rdi,[rsp+0x130]
    0x21a817e: call   1e18300 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)>::~function()@plt>
    0x21a8183: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21a8188: mov    rdi,rax
    0x21a818b: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x21a8190: lea    r14,[rax+0x2e8]
    0x21a8197: mov    rdx,QWORD PTR [rip+0x196142a]        # 3b095c8 <GameCore::AI::Targets::CityDestroyed(GameCore::City::Instance*)+0x195e638>
    0x21a819e: lea    r15,[rsp+0x100]
    0x21a81a6: xor    ecx,ecx
    0x21a81a8: mov    rdi,r15
    0x21a81ab: mov    rsi,r12
    0x21a81ae: call   1ee1f40 <std::__1::function<void (GameCore::City::Instance*)> GameCore::Message::Slot<GameCore::AI::Targets, void, GameCore::City::Instance*>(GameCore::AI::Targets*, void (GameCore::AI::Targets::*)(GameCore::City::Instance*))@plt>
    0x21a81b3: mov    rdi,rsp
    0x21a81b6: mov    rsi,r14
    0x21a81b9: mov    rdx,r15
    0x21a81bc: call   1f81230 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance*)>)@plt>
    0x21a81c1: lea    rdi,[r12+0x150]
    0x21a81c9: mov    rsi,rsp
    0x21a81cc: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21a81d1: mov    rdi,rsp
    0x21a81d4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a81d9: lea    rdi,[rsp+0x100]
    0x21a81e1: call   1f03590 <std::__1::function<void (GameCore::City::Instance*)>::~function()@plt>
    0x21a81e6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21a81eb: mov    rdi,rax
    0x21a81ee: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x21a81f3: lea    rbx,[rax+0x900]
    0x21a81fa: lea    r14,[rsp+0xd0]
    0x21a8202: mov    rdi,r14
    0x21a8205: mov    rsi,r12
    0x21a8208: call   21ab940 <std::__1::function<void (GameCore::Player::Instance*)>::function<GameCore::AI::Targets::InitializeSignals()::$_0, void>(GameCore::AI::Targets::InitializeSignals()::$_0)>
    0x21a820d: mov    rdi,rsp
    0x21a8210: mov    rsi,rbx
    0x21a8213: mov    rdx,r14
    0x21a8216: call   1f5dc00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*)>)@plt>
    0x21a821b: lea    rdi,[r12+0x160]
    0x21a8223: mov    rsi,rsp
    0x21a8226: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21a822b: mov    rdi,rsp
    0x21a822e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8233: lea    rdi,[rsp+0xd0]
    0x21a823b: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x21a8240: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21a8245: mov    rdi,rax
    0x21a8248: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x21a824d: lea    rbx,[rax+0xc78]
    0x21a8254: lea    r14,[rsp+0xa0]
    0x21a825c: mov    rdi,r14
    0x21a825f: mov    rsi,r12
    0x21a8262: call   21ab960 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>::function<GameCore::AI::Targets::InitializeSignals()::$_1, void>(GameCore::AI::Targets::InitializeSignals()::$_1)>
    0x21a8267: mov    rdi,rsp
    0x21a826a: mov    rsi,rbx
    0x21a826d: mov    rdx,r14
    0x21a8270: call   1e5b200 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>)@plt>
    0x21a8275: lea    rdi,[r12+0x170]
    0x21a827d: mov    rsi,rsp
    0x21a8280: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21a8285: mov    rdi,rsp
    0x21a8288: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a828d: lea    rdi,[rsp+0xa0]
    0x21a8295: call   1f16da0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>::~function()@plt>
    0x21a829a: mov    rdi,QWORD PTR [r12+0xa0]
    0x21a82a2: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21a82a7: lea    rbx,[rax+0x2b8]
    0x21a82ae: mov    rdx,QWORD PTR [rip+0x1965ea3]        # 3b0e158 <GameCore::AI::Targets::UnitCaptured(GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*)+0x19630f8>
    0x21a82b5: lea    r14,[rsp+0x70]
    0x21a82ba: xor    ecx,ecx
    0x21a82bc: mov    rdi,r14
    0x21a82bf: mov    rsi,r12
    0x21a82c2: call   1e1ad90 <std::__1::function<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*)> GameCore::Message::Slot<GameCore::AI::Targets, void, GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*>(GameCore::AI::Targets*, void (GameCore::AI::Targets::*)(GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*))@plt>
    0x21a82c7: mov    rdi,rsp
    0x21a82ca: mov    rsi,rbx
    0x21a82cd: mov    rdx,r14
    0x21a82d0: call   1fa0440 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*)>)@plt>
    0x21a82d5: lea    rdi,[r12+0x180]
    0x21a82dd: mov    rsi,rsp
    0x21a82e0: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21a82e5: mov    rdi,rsp
    0x21a82e8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a82ed: lea    rdi,[rsp+0x70]
    0x21a82f2: call   1ec6100 <std::__1::function<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*)>::~function()@plt>
    0x21a82f7: mov    rdi,QWORD PTR [r12+0xa0]
    0x21a82ff: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21a8304: lea    rbx,[rax+0xc0]
    0x21a830b: mov    rdx,QWORD PTR [rip+0x1975e3e]        # 3b1e150 <GameCore::AI::Targets::UnitCreated(GameCore::Unit::Instance*, unsigned int)+0x1972c40>
    0x21a8312: lea    r14,[rsp+0x40]
    0x21a8317: xor    ecx,ecx
    0x21a8319: mov    rdi,r14
    0x21a831c: mov    rsi,r12
    0x21a831f: call   1e95580 <std::__1::function<void (GameCore::Unit::Instance*, unsigned int)> GameCore::Message::Slot<GameCore::AI::Targets, void, GameCore::Unit::Instance*, unsigned int>(GameCore::AI::Targets*, void (GameCore::AI::Targets::*)(GameCore::Unit::Instance*, unsigned int))@plt>
    0x21a8324: mov    rdi,rsp
    0x21a8327: mov    rsi,rbx
    0x21a832a: mov    rdx,r14
    0x21a832d: call   1e761f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, unsigned int)>)@plt>
    0x21a8332: lea    rdi,[r12+0x1a0]
    0x21a833a: mov    rsi,rsp
    0x21a833d: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21a8342: mov    rdi,rsp
    0x21a8345: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a834a: lea    rdi,[rsp+0x40]
    0x21a834f: call   1fa8710 <std::__1::function<void (GameCore::Unit::Instance*, unsigned int)>::~function()@plt>
    0x21a8354: mov    rdi,QWORD PTR [r12+0xa0]
    0x21a835c: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21a8361: lea    rbx,[rax+0x78]
    0x21a8365: lea    r14,[rsp+0x10]
    0x21a836a: mov    rdi,r14
    0x21a836d: mov    rsi,r12
    0x21a8370: call   21ab980 <std::__1::function<void (GameCore::Unit::Instance const*)>::function<GameCore::AI::Targets::InitializeSignals()::$_2, void>(GameCore::AI::Targets::InitializeSignals()::$_2)>
    0x21a8375: mov    rdi,rsp
    0x21a8378: mov    rsi,rbx
    0x21a837b: mov    rdx,r14
    0x21a837e: call   1f576e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance const*)>)@plt>
    0x21a8383: add    r12,0x1b0
    0x21a838a: mov    rsi,rsp
    0x21a838d: mov    rdi,r12
    0x21a8390: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21a8395: mov    rdi,rsp
    0x21a8398: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a839d: lea    rdi,[rsp+0x10]
    0x21a83a2: call   1eab5f0 <std::__1::function<void (GameCore::Unit::Instance const*)>::~function()@plt>
    0x21a83a7: add    rsp,0x258
    0x21a83ae: pop    rbx
    0x21a83af: pop    r12
    0x21a83b1: pop    r14
    0x21a83b3: pop    r15
    0x21a83b5: ret
    0x21a83b6: mov    rbx,rax
    0x21a83b9: mov    rdi,rsp
    0x21a83bc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a83c1: jmp    21a83c6
    0x21a83c3: mov    rbx,rax
    0x21a83c6: lea    rdi,[rsp+0x10]
    0x21a83cb: call   1eab5f0 <std::__1::function<void (GameCore::Unit::Instance const*)>::~function()@plt>
    0x21a83d0: mov    rdi,rbx
    0x21a83d3: call   1f76d40 <_Unwind_Resume@plt>
    0x21a83d8: mov    rbx,rax
    0x21a83db: mov    rdi,rsp
    0x21a83de: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a83e3: jmp    21a83e8
    0x21a83e5: mov    rbx,rax
    0x21a83e8: lea    rdi,[rsp+0x40]
    0x21a83ed: call   1fa8710 <std::__1::function<void (GameCore::Unit::Instance*, unsigned int)>::~function()@plt>
    0x21a83f2: mov    rdi,rbx
    0x21a83f5: call   1f76d40 <_Unwind_Resume@plt>
    0x21a83fa: mov    rbx,rax
    0x21a83fd: mov    rdi,rsp
    0x21a8400: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8405: jmp    21a840a
    0x21a8407: mov    rbx,rax
    0x21a840a: lea    rdi,[rsp+0x70]
    0x21a840f: call   1ec6100 <std::__1::function<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*)>::~function()@plt>
    0x21a8414: mov    rdi,rbx
    0x21a8417: call   1f76d40 <_Unwind_Resume@plt>
    0x21a841c: mov    rbx,rax
    0x21a841f: mov    rdi,rsp
    0x21a8422: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8427: jmp    21a842c
    0x21a8429: mov    rbx,rax
    0x21a842c: lea    rdi,[rsp+0xa0]
    0x21a8434: call   1f16da0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>::~function()@plt>
    0x21a8439: mov    rdi,rbx
    0x21a843c: call   1f76d40 <_Unwind_Resume@plt>
    0x21a8441: mov    rbx,rax
    0x21a8444: mov    rdi,rsp
    0x21a8447: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a844c: jmp    21a8451
    0x21a844e: mov    rbx,rax
    0x21a8451: lea    rdi,[rsp+0xd0]
    0x21a8459: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x21a845e: mov    rdi,rbx
    0x21a8461: call   1f76d40 <_Unwind_Resume@plt>
    0x21a8466: mov    rbx,rax
    0x21a8469: mov    rdi,rsp
    0x21a846c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8471: jmp    21a8476
    0x21a8473: mov    rbx,rax
    0x21a8476: lea    rdi,[rsp+0x100]
    0x21a847e: call   1f03590 <std::__1::function<void (GameCore::City::Instance*)>::~function()@plt>
    0x21a8483: mov    rdi,rbx
    0x21a8486: call   1f76d40 <_Unwind_Resume@plt>
    0x21a848b: mov    rbx,rax
    0x21a848e: mov    rdi,rsp
    0x21a8491: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8496: jmp    21a849b
    0x21a8498: mov    rbx,rax
    0x21a849b: lea    rdi,[rsp+0x130]
    0x21a84a3: call   1e18300 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)>::~function()@plt>
    0x21a84a8: mov    rdi,rbx
    0x21a84ab: call   1f76d40 <_Unwind_Resume@plt>
    0x21a84b0: mov    rbx,rax
    0x21a84b3: mov    rdi,rsp
    0x21a84b6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a84bb: jmp    21a84c0
    0x21a84bd: mov    rbx,rax
    0x21a84c0: lea    rdi,[rsp+0x160]
    0x21a84c8: call   1e34520 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::~function()@plt>
    0x21a84cd: mov    rdi,rbx
    0x21a84d0: call   1f76d40 <_Unwind_Resume@plt>
    0x21a84d5: mov    rbx,rax
    0x21a84d8: mov    rdi,rsp
    0x21a84db: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a84e0: jmp    21a84e5
    0x21a84e2: mov    rbx,rax
    0x21a84e5: lea    rdi,[rsp+0x190]
    0x21a84ed: call   1e22240 <std::__1::function<void (GameCore::Combat::Results const&)>::~function()@plt>
    0x21a84f2: mov    rdi,rbx
    0x21a84f5: call   1f76d40 <_Unwind_Resume@plt>
    0x21a84fa: mov    rbx,rax
    0x21a84fd: mov    rdi,rsp
    0x21a8500: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a8505: jmp    21a850a
    0x21a8507: mov    rbx,rax
    0x21a850a: lea    rdi,[rsp+0x1c0]
    0x21a8512: call   1e2f970 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x21a8517: mov    rdi,rbx
    0x21a851a: call   1f76d40 <_Unwind_Resume@plt>
    0x21a851f: mov    rbx,rax
    0x21a8522: mov    rdi,rsp
    0x21a8525: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a852a: jmp    21a852f
    0x21a852c: mov    rbx,rax
    0x21a852f: lea    rdi,[rsp+0x1f0]
    0x21a8537: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x21a853c: mov    rdi,rbx
    0x21a853f: call   1f76d40 <_Unwind_Resume@plt>
    0x21a8544: mov    rbx,rax
    0x21a8547: mov    rdi,rsp
    0x21a854a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21a854f: jmp    21a8554
    0x21a8551: mov    rbx,rax
    0x21a8554: lea    rdi,[rsp+0x220]
    0x21a855c: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x21a8561: mov    rdi,rbx
    0x21a8564: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21a7f20";
}
#endif // XP2 scaffold
