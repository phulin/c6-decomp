
#if 0 // XP2 scaffold
// GameCore::AI::FlavorManager
// XP2 pending 0x20ba6e0
GameCore::AI::FlavorManager::FlavorManager() {
    /* XP2 assembly
    0x20ba6e0: push   r15
    0x20ba6e2: push   r14
    0x20ba6e4: push   rbx
    0x20ba6e5: sub    rsp,0x20
    0x20ba6e9: mov    rbx,rdi
    0x20ba6ec: lea    rsi,[rip+0xd4e645]        # 2e08d38 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))::{lambda(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)#1}+0xa8>
    0x20ba6f3: mov    rdi,rsp
    0x20ba6f6: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20ba6fb: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x20ba700: mov    rdx,rsp
    0x20ba703: mov    rdi,rbx
    0x20ba706: mov    rsi,rbx
    0x20ba709: mov    rcx,rax
    0x20ba70c: call   1fa6620 <FAutoArchiveClassContainer<GameCore::AI::FlavorManager>::FAutoArchiveClassContainer(GameCore::AI::FlavorManager&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x20ba711: mov    rdi,rsp
    0x20ba714: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20ba719: mov    QWORD PTR [rbx+0x98],0x0
    0x20ba724: lea    rsi,[rip+0xd50032]        # 2e0a75d <typeinfo name for std::__1::__function::__base<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>+0x9d>
    0x20ba72b: mov    rdi,rsp
    0x20ba72e: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20ba733: lea    r14,[rbx+0xa0]
    0x20ba73a: mov    rsi,rsp
    0x20ba73d: mov    rdi,r14
    0x20ba740: mov    rdx,rbx
    0x20ba743: call   1eb71f0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::FlavorManager>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x20ba748: mov    rdi,rsp
    0x20ba74b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20ba750: lea    rsi,[rip+0xd5001a]        # 2e0a771 <typeinfo name for std::__1::__function::__base<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>+0xb1>
    0x20ba757: mov    rdi,rsp
    0x20ba75a: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20ba75f: lea    rdi,[rbx+0xc8]
    0x20ba766: mov    rsi,rsp
    0x20ba769: mov    rdx,rbx
    0x20ba76c: call   1eb71f0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::FlavorManager>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x20ba771: mov    rdi,rsp
    0x20ba774: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20ba779: add    rsp,0x20
    0x20ba77d: pop    rbx
    0x20ba77e: pop    r14
    0x20ba780: pop    r15
    0x20ba782: ret
    0x20ba783: mov    r15,rax
    0x20ba786: mov    rdi,rsp
    0x20ba789: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20ba78e: jmp    20ba793
    0x20ba790: mov    r15,rax
    0x20ba793: mov    rdi,r14
    0x20ba796: call   1eea200 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::FlavorManager>::~FAutoVariable()@plt>
    0x20ba79b: jmp    20ba7ad
    0x20ba79d: mov    r15,rax
    0x20ba7a0: mov    rdi,rsp
    0x20ba7a3: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20ba7a8: jmp    20ba7ad
    0x20ba7aa: mov    r15,rax
    0x20ba7ad: mov    rdi,rbx
    0x20ba7b0: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x20ba7b5: mov    rdi,r15
    0x20ba7b8: call   1f76d40 <_Unwind_Resume@plt>
    0x20ba7bd: mov    r15,rax
    0x20ba7c0: mov    rdi,rsp
    0x20ba7c3: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20ba7c8: mov    rdi,r15
    0x20ba7cb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20ba6e0";
}
// XP2 pending 0x20ba7d0
GameCore::AI::FlavorManager::~FlavorManager() {
    /* XP2 assembly
    0x20ba7d0: push   rbx
    0x20ba7d1: mov    rbx,rdi
    0x20ba7d4: lea    rdi,[rbx+0xc8]
    0x20ba7db: call   1eea200 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::FlavorManager>::~FAutoVariable()@plt>
    0x20ba7e0: lea    rdi,[rbx+0xa0]
    0x20ba7e7: call   1eea200 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::FlavorManager>::~FAutoVariable()@plt>
    0x20ba7ec: mov    rdi,rbx
    0x20ba7ef: pop    rbx
    0x20ba7f0: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    throw "TODO: reconstruct 0x20ba7d0";
}
// XP2 pending 0x20ba680
void GameCore::AI::FlavorManager::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x20ba680: push   r14
    0x20ba682: push   rbx
    0x20ba683: push   rax
    0x20ba684: mov    rbx,rsi
    0x20ba687: mov    r14,rdi
    0x20ba68a: lea    rsi,[rsp+0x4]
    0x20ba68f: mov    rdi,rbx
    0x20ba692: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x20ba697: mov    rsi,rsp
    0x20ba69a: mov    rdi,rbx
    0x20ba69d: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x20ba6a2: mov    edi,DWORD PTR [rsp]
    0x20ba6a5: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20ba6aa: mov    QWORD PTR [r14+0x98],rax
    0x20ba6b1: lea    rsi,[r14+0xc8]
    0x20ba6b8: mov    rdi,rbx
    0x20ba6bb: call   1e00ae0 <Serialization::IStream& operator>><Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::FlavorManager>(Serialization::IStream&, FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::FlavorManager>&)@plt>
    0x20ba6c0: lea    rsi,[r14+0xa0]
    0x20ba6c7: mov    rdi,rbx
    0x20ba6ca: call   1e00ae0 <Serialization::IStream& operator>><Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::FlavorManager>(Serialization::IStream&, FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::FlavorManager>&)@plt>
    0x20ba6cf: add    rsp,0x8
    0x20ba6d3: pop    rbx
    0x20ba6d4: pop    r14
    0x20ba6d6: ret
    */
    throw "TODO: reconstruct 0x20ba680";
}
// XP2 pending 0x20ba600
void GameCore::AI::FlavorManager::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x20ba600: push   r14
    0x20ba602: push   rbx
    0x20ba603: push   rax
    0x20ba604: mov    rbx,rsi
    0x20ba607: mov    r14,rdi
    0x20ba60a: mov    DWORD PTR [rsp+0x4],0x1
    0x20ba612: lea    rsi,[rsp+0x4]
    0x20ba617: mov    rdi,rbx
    0x20ba61a: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x20ba61f: mov    rdi,QWORD PTR [r14+0x98]
    0x20ba626: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20ba62b: mov    DWORD PTR [rsp],eax
    0x20ba62e: mov    rsi,rsp
    0x20ba631: mov    rdi,rbx
    0x20ba634: call   1e8d360 <Serialization::operator<<(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x20ba639: lea    rsi,[r14+0xc8]
    0x20ba640: mov    rdi,rbx
    0x20ba643: call   1e832b0 <Serialization::OStream& operator<< <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::FlavorManager>(Serialization::OStream&, FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::FlavorManager> const&)@plt>
    0x20ba648: lea    rsi,[r14+0xa0]
    0x20ba64f: mov    rdi,rbx
    0x20ba652: call   1e832b0 <Serialization::OStream& operator<< <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::FlavorManager>(Serialization::OStream&, FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::FlavorManager> const&)@plt>
    0x20ba657: add    rsp,0x8
    0x20ba65b: pop    rbx
    0x20ba65c: pop    r14
    0x20ba65e: ret
    */
    throw "TODO: reconstruct 0x20ba600";
}
#endif // XP2 scaffold
