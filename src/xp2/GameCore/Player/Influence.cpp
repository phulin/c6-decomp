#include "xp2/GameCore/Player/Influence.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2b20220
void Influence::InitializeLogging() const {
    /* XP2 assembly
    0x2b20220: push   r15
    0x2b20222: push   r14
    0x2b20224: push   rbx
    0x2b20225: sub    rsp,0x10
    0x2b20229: lea    rsi,[rip+0x44209a]        # 2f622ca <Serialization::CurrentVersion+0x386>
    0x2b20230: lea    r14,[rsp+0x8]
    0x2b20235: mov    rdi,r14
    0x2b20238: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2b2023d: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2b20242: mov    rbx,rax
    0x2b20245: mov    rax,QWORD PTR [rbx]
    0x2b20248: mov    r15,QWORD PTR [rax+0x40]
    0x2b2024c: mov    rdi,r14
    0x2b2024f: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2b20254: lea    rdx,[rip+0x4420ed]        # 2f62348 <Serialization::CurrentVersion+0x404>
    0x2b2025b: mov    esi,0x8d28d491
    0x2b20260: xor    ecx,ecx
    0x2b20262: mov    rdi,rbx
    0x2b20265: mov    r8,rax
    0x2b20268: call   r15
    0x2b2026b: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2b20270: mov    rcx,QWORD PTR [rax]
    0x2b20273: mov    esi,0x8d28d491
    0x2b20278: mov    edx,0x1
    0x2b2027d: mov    rdi,rax
    0x2b20280: call   QWORD PTR [rcx+0x28]
    0x2b20283: lea    rdi,[rsp+0x8]
    0x2b20288: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2b2028d: add    rsp,0x10
    0x2b20291: pop    rbx
    0x2b20292: pop    r14
    0x2b20294: pop    r15
    0x2b20296: ret
    0x2b20297: mov    rbx,rax
    0x2b2029a: lea    rdi,[rsp+0x8]
    0x2b2029f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2b202a4: mov    rdi,rbx
    0x2b202a7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b20220);
}

// XP2 pending 0x2b21550
void Influence::LogTokenGiven(GameCore::PlayerTypes tokenSender, GameCore::PlayerTypes tokenReceiver, bool hadUnique) const {
    /* XP2 assembly
    0x2b21550: push   rbp
    0x2b21551: push   r15
    0x2b21553: push   r14
    0x2b21555: push   rbx
    0x2b21556: push   rax
    0x2b21557: mov    r14d,ecx
    0x2b2155a: mov    ebx,edx
    0x2b2155c: mov    ebp,esi
    0x2b2155e: lea    rsi,[rip+0x2db7ed]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2b21565: mov    r15,rsp
    0x2b21568: mov    rdi,r15
    0x2b2156b: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2b21570: lea    rsi,[rip+0x440d90]        # 2f62307 <Serialization::CurrentVersion+0x3c3>
    0x2b21577: xor    eax,eax
    0x2b21579: mov    rdi,r15
    0x2b2157c: mov    edx,ebp
    0x2b2157e: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2b21583: mov    rdi,rsp
    0x2b21586: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2b2158b: mov    rsi,rax
    0x2b2158e: mov    edx,ebp
    0x2b21590: mov    ecx,ebx
    0x2b21592: call   1e4be60 <GameCore::Player::Influence::LogEvent(char const*, GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x2b21597: movzx  ecx,r14b
    0x2b2159b: mov    esi,ebp
    0x2b2159d: mov    edx,ebx
    0x2b2159f: call   1f1eee0 <GameCore::Player::Influence::LogUnique(GameCore::PlayerTypes, GameCore::PlayerTypes, bool) const@plt>
    0x2b215a4: mov    rdi,rsp
    0x2b215a7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2b215ac: add    rsp,0x8
    0x2b215b0: pop    rbx
    0x2b215b1: pop    r14
    0x2b215b3: pop    r15
    0x2b215b5: pop    rbp
    0x2b215b6: ret
    0x2b215b7: mov    rbx,rax
    0x2b215ba: mov    rdi,rsp
    0x2b215bd: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2b215c2: mov    rdi,rbx
    0x2b215c5: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b21550);
}

// XP2 pending 0x2b24cc0
void Influence::LogEvent(const char * sEvent, GameCore::PlayerTypes tokenSender, GameCore::PlayerTypes tokenReceiver) const {
    /* XP2 assembly
    0x2b24cc0: push   rbp
    0x2b24cc1: push   r15
    0x2b24cc3: push   r14
    0x2b24cc5: push   r13
    0x2b24cc7: push   r12
    0x2b24cc9: push   rbx
    0x2b24cca: sub    rsp,0x18
    0x2b24cce: mov    r14d,ecx
    0x2b24cd1: mov    ebp,edx
    0x2b24cd3: mov    r15,rsi
    0x2b24cd6: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2b24cdb: mov    rcx,QWORD PTR [rax]
    0x2b24cde: mov    esi,0x8d28d491
    0x2b24ce3: mov    rdi,rax
    0x2b24ce6: call   QWORD PTR [rcx+0x48]
    0x2b24ce9: mov    rbx,rax
    0x2b24cec: test   rbx,rbx
    0x2b24cef: je     2b24d99
    0x2b24cf5: mov    rax,QWORD PTR [rbx]
    0x2b24cf8: mov    rdi,rbx
    0x2b24cfb: call   QWORD PTR [rax+0x38]
    0x2b24cfe: test   al,al
    0x2b24d00: je     2b24d99
    0x2b24d06: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2b24d0b: mov    rdi,rax
    0x2b24d0e: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2b24d13: mov    DWORD PTR [rsp+0x14],eax
    0x2b24d17: mov    edi,ebp
    0x2b24d19: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2b24d1e: mov    edi,r14d
    0x2b24d21: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2b24d26: mov    rdi,rax
    0x2b24d29: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x2b24d2e: mov    rdi,rax
    0x2b24d31: mov    esi,ebp
    0x2b24d33: call   1fb9078 <GameCore::Player::Influence::GetTokensReceived(GameCore::PlayerTypes) const@plt>
    0x2b24d38: mov    r13d,eax
    0x2b24d3b: lea    rsi,[rip+0x2d8010]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2b24d42: lea    r12,[rsp+0x8]
    0x2b24d47: mov    rdi,r12
    0x2b24d4a: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2b24d4f: mov    DWORD PTR [rsp],r13d
    0x2b24d53: lea    rsi,[rip+0x43d5da]        # 2f62334 <Serialization::CurrentVersion+0x3f0>
    0x2b24d5a: xor    eax,eax
    0x2b24d5c: mov    rdi,r12
    0x2b24d5f: mov    edx,DWORD PTR [rsp+0x14]
    0x2b24d63: mov    rcx,r15
    0x2b24d66: mov    r8d,ebp
    0x2b24d69: mov    r9d,r14d
    0x2b24d6c: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2b24d71: mov    rax,QWORD PTR [rbx]
    0x2b24d74: mov    rbp,QWORD PTR [rax+0x10]
    0x2b24d78: lea    rdi,[rsp+0x8]
    0x2b24d7d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2b24d82: mov    rcx,rax
    0x2b24d85: xor    eax,eax
    0x2b24d87: mov    rdi,rbx
    0x2b24d8a: mov    rsi,rcx
    0x2b24d8d: call   rbp
    0x2b24d8f: lea    rdi,[rsp+0x8]
    0x2b24d94: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2b24d99: add    rsp,0x18
    0x2b24d9d: pop    rbx
    0x2b24d9e: pop    r12
    0x2b24da0: pop    r13
    0x2b24da2: pop    r14
    0x2b24da4: pop    r15
    0x2b24da6: pop    rbp
    0x2b24da7: ret
    0x2b24da8: mov    rbx,rax
    0x2b24dab: lea    rdi,[rsp+0x8]
    0x2b24db0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2b24db5: mov    rdi,rbx
    0x2b24db8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b24cc0);
}

// XP2 pending 0x2b24dc0
void Influence::LogUnique(GameCore::PlayerTypes tokenSender, GameCore::PlayerTypes tokenReceiver, bool hadUnique) const {
    /* XP2 assembly
    0x2b24dc0: push   rbp
    0x2b24dc1: push   r14
    0x2b24dc3: push   rbx
    0x2b24dc4: sub    rsp,0x10
    0x2b24dc8: mov    ebx,ecx
    0x2b24dca: mov    r14d,edx
    0x2b24dcd: mov    ebp,esi
    0x2b24dcf: mov    edi,r14d
    0x2b24dd2: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2b24dd7: mov    rdi,rax
    0x2b24dda: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x2b24ddf: mov    rdi,rax
    0x2b24de2: call   1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x2b24de7: cmp    eax,ebp
    0x2b24de9: jne    2b24e37
    0x2b24deb: test   bl,bl
    0x2b24ded: jne    2b24e37
    0x2b24def: lea    rsi,[rip+0x2d7f5c]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2b24df6: lea    rbx,[rsp+0x8]
    0x2b24dfb: mov    rdi,rbx
    0x2b24dfe: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2b24e03: lea    rsi,[rip+0x43d50e]        # 2f62318 <Serialization::CurrentVersion+0x3d4>
    0x2b24e0a: xor    eax,eax
    0x2b24e0c: mov    rdi,rbx
    0x2b24e0f: mov    edx,ebp
    0x2b24e11: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2b24e16: lea    rdi,[rsp+0x8]
    0x2b24e1b: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2b24e20: mov    rsi,rax
    0x2b24e23: mov    edx,ebp
    0x2b24e25: mov    ecx,r14d
    0x2b24e28: call   1e4be60 <GameCore::Player::Influence::LogEvent(char const*, GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x2b24e2d: lea    rdi,[rsp+0x8]
    0x2b24e32: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2b24e37: add    rsp,0x10
    0x2b24e3b: pop    rbx
    0x2b24e3c: pop    r14
    0x2b24e3e: pop    rbp
    0x2b24e3f: ret
    0x2b24e40: mov    rbx,rax
    0x2b24e43: lea    rdi,[rsp+0x8]
    0x2b24e48: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2b24e4d: mov    rdi,rbx
    0x2b24e50: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b24dc0);
}

// XP2 pending 0x2b34030
Influence::~Influence() {
    /* XP2 assembly
    0x2b34030: push   rbx
    0x2b34031: mov    rbx,rdi
    0x2b34034: lea    rdi,[rbx+0x4a0]
    0x2b3403b: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2b34040: lea    rdi,[rbx+0x488]
    0x2b34047: call   1e89d60 <FAutoVariable<int, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b3404c: lea    rdi,[rbx+0x470]
    0x2b34053: call   1e89d60 <FAutoVariable<int, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34058: lea    rdi,[rbx+0x458]
    0x2b3405f: call   1e89d60 <FAutoVariable<int, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34064: lea    rdi,[rbx+0x440]
    0x2b3406b: call   1e89d60 <FAutoVariable<int, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34070: lea    rdi,[rbx+0x428]
    0x2b34077: call   1e89d60 <FAutoVariable<int, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b3407c: lea    rdi,[rbx+0x410]
    0x2b34083: call   1f4d820 <FAutoVariable<GameCore::PlayerTypes, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34088: lea    rdi,[rbx+0x3e0]
    0x2b3408f: call   1e34a50 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34094: lea    rdi,[rbx+0x3b0]
    0x2b3409b: call   1e34a50 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b340a0: lea    rdi,[rbx+0x380]
    0x2b340a7: call   1e34a50 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b340ac: lea    rdi,[rbx+0x350]
    0x2b340b3: call   1ecf930 <FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b340b8: lea    rdi,[rbx+0x320]
    0x2b340bf: call   1e4a490 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b340c4: lea    rdi,[rbx+0x2f0]
    0x2b340cb: call   1e4a490 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b340d0: lea    rdi,[rbx+0x2c0]
    0x2b340d7: call   1e4a490 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b340dc: lea    rdi,[rbx+0x290]
    0x2b340e3: call   1e4a490 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b340e8: lea    rdi,[rbx+0x260]
    0x2b340ef: call   1e4a490 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b340f4: lea    rdi,[rbx+0x230]
    0x2b340fb: call   1e4a490 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34100: lea    rdi,[rbx+0x200]
    0x2b34107: call   1e4a490 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b3410c: lea    rdi,[rbx+0x1d0]
    0x2b34113: call   1e4a490 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34118: lea    rdi,[rbx+0x1b8]
    0x2b3411f: call   1e89d60 <FAutoVariable<int, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34124: lea    rdi,[rbx+0x1a0]
    0x2b3412b: call   1e89d60 <FAutoVariable<int, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34130: lea    rdi,[rbx+0x188]
    0x2b34137: call   1e89d60 <FAutoVariable<int, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b3413c: lea    rdi,[rbx+0x170]
    0x2b34143: call   1e89d60 <FAutoVariable<int, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34148: lea    rdi,[rbx+0x158]
    0x2b3414f: call   1e89d60 <FAutoVariable<int, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34154: lea    rdi,[rbx+0x140]
    0x2b3415b: call   1e89d60 <FAutoVariable<int, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34160: lea    rdi,[rbx+0x128]
    0x2b34167: call   1e89d60 <FAutoVariable<int, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b3416c: lea    rdi,[rbx+0x110]
    0x2b34173: call   1e89d60 <FAutoVariable<int, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34178: lea    rdi,[rbx+0xf8]
    0x2b3417f: call   1e89d60 <FAutoVariable<int, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34184: lea    rdi,[rbx+0xe0]
    0x2b3418b: call   1e86bc0 <FAutoVariable<bool, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34190: lea    rdi,[rbx+0xc8]
    0x2b34197: call   1e610f0 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b3419c: lea    rdi,[rbx+0xb0]
    0x2b341a3: call   1e610f0 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b341a8: lea    rdi,[rbx+0x98]
    0x2b341af: call   1e86bc0 <FAutoVariable<bool, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b341b4: mov    rdi,rbx
    0x2b341b7: pop    rbx
    0x2b341b8: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    xp2::unimplemented(0x2b34030);
}

} // namespace xp2::GameCore::Player
