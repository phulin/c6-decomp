#include "xp2/GameCore/Barbarian/ClansManager.hpp"

namespace xp2::GameCore::Barbarian {

// XP2 pending 0x2636e20
ClansManager::ClansManager() {
    /* XP2 assembly
    0x2636e20: push   rbp
    0x2636e21: push   r15
    0x2636e23: push   r14
    0x2636e25: push   r13
    0x2636e27: push   r12
    0x2636e29: push   rbx
    0x2636e2a: sub    rsp,0x58
    0x2636e2e: mov    r12,rdi
    0x2636e31: mov    rax,QWORD PTR [rip+0x14eac08]        # 3b21a40 <vtable for GameCore::Barbarian::ClansManager+0x78d80>
    0x2636e38: add    rax,0x10
    0x2636e3c: mov    QWORD PTR [r12],rax
    0x2636e40: lea    rdi,[r12+0x8]
    0x2636e45: mov    QWORD PTR [rsp+0x50],rdi
    0x2636e4a: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2636e4f: lea    r14,[r12+0x18]
    0x2636e54: mov    rdi,r14
    0x2636e57: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2636e5c: lea    r13,[r12+0x28]
    0x2636e61: mov    rdi,r13
    0x2636e64: mov    QWORD PTR [rsp+0x48],r14
    0x2636e69: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2636e6e: lea    r15,[r12+0x38]
    0x2636e73: mov    rdi,r15
    0x2636e76: mov    QWORD PTR [rsp+0x40],r13
    0x2636e7b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2636e80: lea    rbx,[r12+0x48]
    0x2636e85: mov    rdi,rbx
    0x2636e88: mov    QWORD PTR [rsp+0x38],r15
    0x2636e8d: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2636e92: lea    rbp,[r12+0x58]
    0x2636e97: mov    rdi,rbp
    0x2636e9a: mov    QWORD PTR [rsp+0x30],rbx
    0x2636e9f: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2636ea4: lea    rdi,[r12+0x68]
    0x2636ea9: mov    QWORD PTR [rsp+0x20],rdi
    0x2636eae: mov    QWORD PTR [rsp+0x28],rbp
    0x2636eb3: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2636eb8: lea    rdi,[r12+0x78]
    0x2636ebd: mov    QWORD PTR [rsp+0x18],rdi
    0x2636ec2: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2636ec7: lea    r14,[r12+0x88]
    0x2636ecf: mov    rdi,r14
    0x2636ed2: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2636ed7: lea    rbp,[r12+0x98]
    0x2636edf: mov    rdi,rbp
    0x2636ee2: mov    QWORD PTR [rsp+0x10],r14
    0x2636ee7: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2636eec: lea    rbx,[r12+0xa8]
    0x2636ef4: mov    rdi,rbx
    0x2636ef7: mov    QWORD PTR [rsp+0x8],rbp
    0x2636efc: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2636f01: mov    QWORD PTR [rsp],rbx
    0x2636f05: lea    r14,[r12+0xb8]
    0x2636f0d: mov    rdi,r14
    0x2636f10: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2636f15: lea    r15,[r12+0xc8]
    0x2636f1d: mov    rdi,r15
    0x2636f20: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2636f25: lea    r13,[r12+0xd8]
    0x2636f2d: mov    rdi,r13
    0x2636f30: call   1f8d7c0 <GameCore::ParentPtr<GameCore::Barbarian::Manager>::ParentPtr()@plt>
    0x2636f35: add    r12,0xe0
    0x2636f3c: mov    rdi,r12
    0x2636f3f: call   1f29480 <eastl::vector<GameCore::Barbarian::UniqueUnitClaimData, eastl::allocator>::vector()@plt>
    0x2636f44: add    rsp,0x58
    0x2636f48: pop    rbx
    0x2636f49: pop    r12
    0x2636f4b: pop    r13
    0x2636f4d: pop    r14
    0x2636f4f: pop    r15
    0x2636f51: pop    rbp
    0x2636f52: ret
    0x2636f53: mov    rbx,rax
    0x2636f56: mov    rdi,r13
    0x2636f59: call   1ed2c30 <GameCore::ParentPtr<GameCore::Barbarian::Manager>::~ParentPtr()@plt>
    0x2636f5e: mov    rdi,r15
    0x2636f61: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2636f66: jmp    2636f6b
    0x2636f68: mov    rbx,rax
    0x2636f6b: mov    rdi,r14
    0x2636f6e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2636f73: jmp    2636f78
    0x2636f75: mov    rbx,rax
    0x2636f78: mov    rdi,QWORD PTR [rsp]
    0x2636f7c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2636f81: jmp    2636f86
    0x2636f83: mov    rbx,rax
    0x2636f86: mov    rdi,QWORD PTR [rsp+0x8]
    0x2636f8b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2636f90: jmp    2636f95
    0x2636f92: mov    rbx,rax
    0x2636f95: mov    rdi,QWORD PTR [rsp+0x10]
    0x2636f9a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2636f9f: mov    rdi,QWORD PTR [rsp+0x18]
    0x2636fa4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2636fa9: mov    rdi,QWORD PTR [rsp+0x20]
    0x2636fae: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2636fb3: mov    rdi,QWORD PTR [rsp+0x28]
    0x2636fb8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2636fbd: mov    rdi,QWORD PTR [rsp+0x30]
    0x2636fc2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2636fc7: mov    rdi,QWORD PTR [rsp+0x38]
    0x2636fcc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2636fd1: mov    rdi,QWORD PTR [rsp+0x40]
    0x2636fd6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2636fdb: mov    rdi,QWORD PTR [rsp+0x48]
    0x2636fe0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2636fe5: mov    rdi,QWORD PTR [rsp+0x50]
    0x2636fea: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2636fef: mov    rdi,rbx
    0x2636ff2: call   1f76d40 <_Unwind_Resume@plt>
    0x2636ff7: mov    rbx,rax
    0x2636ffa: jmp    2636f9f
    0x2636ffc: mov    rbx,rax
    0x2636fff: jmp    2636fa9
    0x2637001: mov    rbx,rax
    0x2637004: jmp    2636fb3
    0x2637006: mov    rbx,rax
    0x2637009: jmp    2636fbd
    0x263700b: mov    rbx,rax
    0x263700e: jmp    2636fc7
    0x2637010: mov    rbx,rax
    0x2637013: jmp    2636fd1
    0x2637015: mov    rbx,rax
    0x2637018: jmp    2636fdb
    0x263701a: mov    rbx,rax
    0x263701d: jmp    2636fe5
    */
    xp2::unimplemented(0x2636e20);
}

// XP2 pending 0x26376a0
void ClansManager::InitializeLogging() {
    /* XP2 assembly
    0x26376a0: push   r15
    0x26376a2: push   r14
    0x26376a4: push   rbx
    0x26376a5: sub    rsp,0x10
    0x26376a9: lea    rsi,[rip+0x8b56ef]        # 2eecd9f <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x53f>
    0x26376b0: lea    r14,[rsp+0x8]
    0x26376b5: mov    rdi,r14
    0x26376b8: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x26376bd: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x26376c2: mov    rbx,rax
    0x26376c5: mov    rax,QWORD PTR [rbx]
    0x26376c8: mov    r15,QWORD PTR [rax+0x40]
    0x26376cc: mov    rdi,r14
    0x26376cf: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26376d4: lea    rdx,[rip+0x8b5831]        # 2eecf0c <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x6ac>
    0x26376db: mov    esi,0xbd83c46c
    0x26376e0: xor    ecx,ecx
    0x26376e2: mov    rdi,rbx
    0x26376e5: mov    r8,rax
    0x26376e8: call   r15
    0x26376eb: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x26376f0: mov    rcx,QWORD PTR [rax]
    0x26376f3: mov    esi,0xbd83c46c
    0x26376f8: mov    edx,0x1
    0x26376fd: mov    rdi,rax
    0x2637700: call   QWORD PTR [rcx+0x28]
    0x2637703: lea    rsi,[rip+0x8b572b]        # 2eece35 <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x5d5>
    0x263770a: mov    rdi,rsp
    0x263770d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2637712: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2637717: mov    rbx,rax
    0x263771a: mov    rax,QWORD PTR [rbx]
    0x263771d: mov    r14,QWORD PTR [rax+0x40]
    0x2637721: mov    rdi,rsp
    0x2637724: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2637729: lea    rdx,[rip+0x8b5864]        # 2eecf94 <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x734>
    0x2637730: mov    esi,0xcd7a5a71
    0x2637735: xor    ecx,ecx
    0x2637737: mov    rdi,rbx
    0x263773a: mov    r8,rax
    0x263773d: call   r14
    0x2637740: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2637745: mov    rcx,QWORD PTR [rax]
    0x2637748: mov    esi,0xcd7a5a71
    0x263774d: mov    edx,0x1
    0x2637752: mov    rdi,rax
    0x2637755: call   QWORD PTR [rcx+0x28]
    0x2637758: mov    rdi,rsp
    0x263775b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2637760: lea    rdi,[rsp+0x8]
    0x2637765: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263776a: add    rsp,0x10
    0x263776e: pop    rbx
    0x263776f: pop    r14
    0x2637771: pop    r15
    0x2637773: ret
    0x2637774: jmp    2637783
    0x2637776: mov    rbx,rax
    0x2637779: mov    rdi,rsp
    0x263777c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2637781: jmp    2637786
    0x2637783: mov    rbx,rax
    0x2637786: lea    rdi,[rsp+0x8]
    0x263778b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2637790: mov    rdi,rbx
    0x2637793: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26376a0);
}

// XP2 pending 0x2638560
void ClansManager::LogStats() {
    /* XP2 assembly
    0x2638560: push   rbp
    0x2638561: push   r15
    0x2638563: push   r14
    0x2638565: push   r13
    0x2638567: push   r12
    0x2638569: push   rbx
    0x263856a: sub    rsp,0xf8
    0x2638571: mov    r15,rdi
    0x2638574: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2638579: mov    rcx,QWORD PTR [rax]
    0x263857c: mov    esi,0xbd83c46c
    0x2638581: mov    rdi,rax
    0x2638584: call   QWORD PTR [rcx+0x48]
    0x2638587: mov    r13,rax
    0x263858a: test   r13,r13
    0x263858d: je     2638911
    0x2638593: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2638598: mov    rdi,rax
    0x263859b: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26385a0: mov    r12d,eax
    0x26385a3: lea    r14,[r15+0xd8]
    0x26385aa: mov    rdi,r14
    0x26385ad: call   1f70d10 <GameCore::ParentPtr<GameCore::Barbarian::Manager>::operator->()@plt>
    0x26385b2: mov    rdi,rax
    0x26385b5: call   1f2ce90 <GameCore::Barbarian::Manager::GetTribes() const@plt>
    0x26385ba: mov    rdi,rax
    0x26385bd: call   1ee6ed0 <Types::Vector<GameCore::Barbarian::Instance, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26385c2: mov    ebx,eax
    0x26385c4: test   ebx,ebx
    0x26385c6: je     26388c0
    0x26385cc: lea    rbp,[rsp+0x58]
    0x26385d1: mov    rdi,rbp
    0x26385d4: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x26385d9: mov    rdi,rbp
    0x26385dc: mov    esi,ebx
    0x26385de: call   1f4f960 <eastl::vector<int, eastl::allocator>::resize(unsigned int)@plt>
    0x26385e3: mov    rdi,r14
    0x26385e6: call   1f70d10 <GameCore::ParentPtr<GameCore::Barbarian::Manager>::operator->()@plt>
    0x26385eb: mov    rdi,rax
    0x26385ee: call   1f3db30 <GameCore::Barbarian::Manager::GetPlayer() const@plt>
    0x26385f3: mov    rdi,rax
    0x26385f6: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26385fb: mov    rbx,rax
    0x26385fe: mov    rdi,rbx
    0x2638601: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x2638606: mov    DWORD PTR [rsp+0xc],r12d
    0x263860b: mov    QWORD PTR [rsp+0x50],r15
    0x2638610: mov    QWORD PTR [rsp+0x78],rax
    0x2638615: mov    rdi,rbx
    0x2638618: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x263861d: mov    QWORD PTR [rsp],rax
    0x2638621: lea    rdi,[rsp+0x78]
    0x2638626: mov    rsi,rsp
    0x2638629: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x263862e: test   al,al
    0x2638630: je     2638686
    0x2638632: lea    rbp,[rsp+0x78]
    0x2638637: lea    r15,[rsp+0x58]
    0x263863c: mov    r12,rsp
    0x263863f: nop
    0x2638640: mov    rdi,rbp
    0x2638643: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2638648: mov    rdi,rax
    0x263864b: call   1f28580 <GameCore::Unit::Instance::GetBarbarianTribeIndex() const@plt>
    0x2638650: mov    ebx,eax
    0x2638652: test   ebx,ebx
    0x2638654: js     263866f
    0x2638656: mov    rdi,r15
    0x2638659: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x263865e: cmp    ebx,eax
    0x2638660: jge    263866f
    0x2638662: mov    rdi,r15
    0x2638665: mov    esi,ebx
    0x2638667: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x263866c: add    DWORD PTR [rax],0x1
    0x263866f: mov    rdi,rbp
    0x2638672: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2638677: mov    rdi,rbp
    0x263867a: mov    rsi,r12
    0x263867d: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2638682: test   al,al
    0x2638684: jne    2638640
    0x2638686: mov    rdi,r14
    0x2638689: call   1f70d10 <GameCore::ParentPtr<GameCore::Barbarian::Manager>::operator->()@plt>
    0x263868e: mov    rdi,rax
    0x2638691: call   1f2ce90 <GameCore::Barbarian::Manager::GetTribes() const@plt>
    0x2638696: mov    rbx,rax
    0x2638699: mov    rdi,rbx
    0x263869c: call   1f95a70 <Types::Vector<GameCore::Barbarian::Instance, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26386a1: mov    rbp,rax
    0x26386a4: mov    rdi,rbx
    0x26386a7: call   1ef9d60 <Types::Vector<GameCore::Barbarian::Instance, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26386ac: mov    rbx,rax
    0x26386af: cmp    rbp,rbx
    0x26386b2: je     26388b4
    0x26386b8: lea    r14,[rip+0x8b478e]        # 2eece4d <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x5ed>
    0x26386bf: lea    r12,[rsp+0x58]
    0x26386c4: mov    QWORD PTR [rsp+0x18],r13
    0x26386c9: mov    QWORD PTR [rsp+0x10],rbx
    0x26386ce: mov    rdi,rbp
    0x26386d1: call   1e770c0 <GameCore::Barbarian::Instance::IsAlive() const@plt>
    0x26386d6: test   al,al
    0x26386d8: je     26388a4
    0x26386de: mov    rdi,rbp
    0x26386e1: call   1f95550 <GameCore::Barbarian::Instance::GetTribeNameReference() const@plt>
    0x26386e6: test   rax,rax
    0x26386e9: je     26386f6
    0x26386eb: mov    rdi,rax
    0x26386ee: call   1e3b520 <GameCore::Definition::BarbarianTribeName::GetTribeDisplayName() const@plt>
    0x26386f3: mov    r14,rax
    0x26386f6: mov    rdi,rbp
    0x26386f9: call   1e8b820 <GameCore::Barbarian::Instance::GetTribeIndex() const@plt>
    0x26386fe: mov    r15d,eax
    0x2638701: mov    rdi,rbp
    0x2638704: call   1f59f10 <GameCore::Barbarian::Instance::GetConversionPoints() const@plt>
    0x2638709: mov    QWORD PTR [rsp+0x48],rax
    0x263870e: mov    rdi,rbp
    0x2638711: call   1f4d370 <GameCore::Barbarian::Instance::GetLocalFoodYield() const@plt>
    0x2638716: mov    DWORD PTR [rsp+0x8],eax
    0x263871a: mov    rdi,r12
    0x263871d: mov    esi,r15d
    0x2638720: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2638725: mov    r12d,DWORD PTR [rax]
    0x2638728: mov    rdi,QWORD PTR [rsp+0x50]
    0x263872d: mov    esi,r15d
    0x2638730: call   1edab40 <GameCore::Barbarian::ClansManager::CountTribeUniqueUnitClaims(int) const@plt>
    0x2638735: mov    ebx,eax
    0x2638737: mov    rdi,rbp
    0x263873a: call   1e55930 <GameCore::Barbarian::Instance::GetDynamicProperties() const@plt>
    0x263873f: mov    rcx,QWORD PTR [rax]
    0x2638742: mov    esi,0xf52acf1
    0x2638747: mov    rdi,rax
    0x263874a: call   QWORD PTR [rcx+0x70]
    0x263874d: mov    rdi,rax
    0x2638750: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2638755: mov    QWORD PTR [rsp+0x40],rax
    0x263875a: mov    rdi,rbp
    0x263875d: call   1e55930 <GameCore::Barbarian::Instance::GetDynamicProperties() const@plt>
    0x2638762: mov    rcx,QWORD PTR [rax]
    0x2638765: mov    esi,0x4bdc643a
    0x263876a: mov    rdi,rax
    0x263876d: call   QWORD PTR [rcx+0x70]
    0x2638770: mov    rdi,rax
    0x2638773: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2638778: mov    QWORD PTR [rsp+0x38],rax
    0x263877d: mov    rdi,rbp
    0x2638780: call   1e55930 <GameCore::Barbarian::Instance::GetDynamicProperties() const@plt>
    0x2638785: mov    rcx,QWORD PTR [rax]
    0x2638788: mov    esi,0x6d0cafa
    0x263878d: mov    rdi,rax
    0x2638790: call   QWORD PTR [rcx+0x70]
    0x2638793: mov    rdi,rax
    0x2638796: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x263879b: mov    QWORD PTR [rsp+0x20],rax
    0x26387a0: mov    QWORD PTR [rsp+0x28],rbx
    0x26387a5: mov    QWORD PTR [rsp+0x30],r12
    0x26387aa: mov    rdi,rbp
    0x26387ad: call   1e55930 <GameCore::Barbarian::Instance::GetDynamicProperties() const@plt>
    0x26387b2: mov    rcx,QWORD PTR [rax]
    0x26387b5: mov    esi,0x5766bce2
    0x26387ba: mov    rdi,rax
    0x26387bd: call   QWORD PTR [rcx+0x70]
    0x26387c0: mov    rdi,rax
    0x26387c3: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x26387c8: mov    r12d,eax
    0x26387cb: mov    rdi,rbp
    0x26387ce: call   1e55930 <GameCore::Barbarian::Instance::GetDynamicProperties() const@plt>
    0x26387d3: mov    rcx,QWORD PTR [rax]
    0x26387d6: mov    esi,0xbe04240d
    0x26387db: mov    rdi,rax
    0x26387de: call   QWORD PTR [rcx+0x70]
    0x26387e1: mov    rdi,rax
    0x26387e4: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x26387e9: mov    r13d,eax
    0x26387ec: mov    rdi,rsp
    0x26387ef: lea    rsi,[rip+0x7c455c]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26387f6: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x26387fb: lea    rbx,[rsp+0x78]
    0x2638800: mov    rdi,rbx
    0x2638803: mov    rsi,r14
    0x2638806: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x263880b: mov    rdi,rbx
    0x263880e: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2638813: mov    rbx,rax
    0x2638816: mov    r14,rsp
    0x2638819: mov    eax,0x0
    0x263881e: mov    rdi,r14
    0x2638821: lea    rsi,[rip+0x8b465a]        # 2eece82 <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x622>
    0x2638828: mov    edx,DWORD PTR [rsp+0xc]
    0x263882c: mov    ecx,r15d
    0x263882f: mov    r8,rbx
    0x2638832: mov    r9d,DWORD PTR [rsp+0x8]
    0x2638837: push   r13
    0x2638839: push   r12
    0x263883b: push   QWORD PTR [rsp+0x30]
    0x263883f: push   QWORD PTR [rsp+0x50]
    0x2638843: push   QWORD PTR [rsp+0x60]
    0x2638847: push   QWORD PTR [rsp+0x50]
    0x263884b: push   QWORD PTR [rsp+0x60]
    0x263884f: push   QWORD PTR [rsp+0x80]
    0x2638856: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x263885b: add    rsp,0x40
    0x263885f: lea    rdi,[rsp+0x78]
    0x2638864: call   1e2f960 <Localization::String::~String()@plt>
    0x2638869: mov    r13,QWORD PTR [rsp+0x18]
    0x263886e: mov    rax,QWORD PTR [r13+0x0]
    0x2638872: mov    rbx,QWORD PTR [rax+0x20]
    0x2638876: mov    rdi,r14
    0x2638879: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x263887e: mov    rcx,rax
    0x2638881: xor    eax,eax
    0x2638883: mov    rdi,r13
    0x2638886: mov    rsi,rcx
    0x2638889: call   rbx
    0x263888b: mov    rdi,r14
    0x263888e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2638893: mov    rbx,QWORD PTR [rsp+0x10]
    0x2638898: lea    r14,[rip+0x8b45ae]        # 2eece4d <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x5ed>
    0x263889f: lea    r12,[rsp+0x58]
    0x26388a4: add    rbp,0x1b0
    0x26388ab: cmp    rbx,rbp
    0x26388ae: jne    26386ce
    0x26388b4: lea    rdi,[rsp+0x58]
    0x26388b9: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x26388be: jmp    2638911
    0x26388c0: lea    rsi,[rip+0x7c448b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26388c7: lea    rbx,[rsp+0x78]
    0x26388cc: mov    rdi,rbx
    0x26388cf: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x26388d4: lea    rsi,[rip+0x8b458f]        # 2eece6a <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x60a>
    0x26388db: xor    eax,eax
    0x26388dd: mov    rdi,rbx
    0x26388e0: mov    edx,r12d
    0x26388e3: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26388e8: mov    rax,QWORD PTR [r13+0x0]
    0x26388ec: mov    rbx,QWORD PTR [rax+0x20]
    0x26388f0: lea    rdi,[rsp+0x78]
    0x26388f5: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26388fa: mov    rcx,rax
    0x26388fd: xor    eax,eax
    0x26388ff: mov    rdi,r13
    0x2638902: mov    rsi,rcx
    0x2638905: call   rbx
    0x2638907: lea    rdi,[rsp+0x78]
    0x263890c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2638911: add    rsp,0xf8
    0x2638918: pop    rbx
    0x2638919: pop    r12
    0x263891b: pop    r13
    0x263891d: pop    r14
    0x263891f: pop    r15
    0x2638921: pop    rbp
    0x2638922: ret
    0x2638923: jmp    2638968
    0x2638925: jmp    2638968
    0x2638927: jmp    2638968
    0x2638929: jmp    2638968
    0x263892b: mov    rbx,rax
    0x263892e: lea    rdi,[rsp+0x78]
    0x2638933: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2638938: jmp    2638975
    0x263893a: jmp    2638968
    0x263893c: jmp    2638942
    0x263893e: jmp    2638968
    0x2638940: jmp    2638968
    0x2638942: mov    rbx,rax
    0x2638945: jmp    2638954
    0x2638947: mov    rbx,rax
    0x263894a: lea    rdi,[rsp+0x78]
    0x263894f: call   1e2f960 <Localization::String::~String()@plt>
    0x2638954: mov    rdi,rsp
    0x2638957: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263895c: jmp    263896b
    0x263895e: jmp    2638968
    0x2638960: jmp    2638968
    0x2638962: jmp    2638968
    0x2638964: jmp    2638968
    0x2638966: jmp    2638968
    0x2638968: mov    rbx,rax
    0x263896b: lea    rdi,[rsp+0x58]
    0x2638970: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2638975: mov    rdi,rbx
    0x2638978: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2638560);
}

// XP2 pending 0x2638c40
GameCore::BarbarianTribeTypes ClansManager::SelectTribeTypeForPlot(GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2638c40: push   rbp
    0x2638c41: push   r15
    0x2638c43: push   r14
    0x2638c45: push   r13
    0x2638c47: push   r12
    0x2638c49: push   rbx
    0x2638c4a: sub    rsp,0x48
    0x2638c4e: mov    r14,rsi
    0x2638c51: mov    r15,rdi
    0x2638c54: test   r14,r14
    0x2638c57: je     2638d2b
    0x2638c5d: lea    rdi,[rsp+0x18]
    0x2638c62: call   1f17850 <GameCore::Utilities::WeightedVector<int, 1>::WeightedVector()@plt>
    0x2638c67: call   1f29f90 <GameCore::Definitions::GetBarbarianTribeDefinitions()@plt>
    0x2638c6c: mov    rbp,rax
    0x2638c6f: mov    rdi,rbp
    0x2638c72: call   1eb7c20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::begin() const@plt>
    0x2638c77: mov    rbx,rax
    0x2638c7a: mov    rdi,rbp
    0x2638c7d: call   1f85110 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::end() const@plt>
    0x2638c82: mov    r12,rax
    0x2638c85: cmp    rbx,r12
    0x2638c88: je     2638cf0
    0x2638c8a: add    r15,0xd8
    0x2638c91: mov    rbp,rsp
    0x2638c94: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2638ca0: mov    rdi,QWORD PTR [rbx]
    0x2638ca3: call   1f77890 <GameCore::Definition::BarbarianTribe::GetCollectionIndex() const@plt>
    0x2638ca8: mov    r13d,eax
    0x2638cab: mov    rdi,r15
    0x2638cae: call   1e1c470 <GameCore::ParentPtr<GameCore::Barbarian::Manager>::operator->() const@plt>
    0x2638cb3: xor    edx,edx
    0x2638cb5: mov    rdi,rax
    0x2638cb8: mov    esi,r13d
    0x2638cbb: call   1edaaa0 <GameCore::Barbarian::Manager::FindTribeOfType(GameCore::BarbarianTribeTypes, bool) const@plt>
    0x2638cc0: cmp    eax,0xffffffff
    0x2638cc3: je     2638ce7
    0x2638cc5: mov    esi,r13d
    0x2638cc8: mov    rdx,r14
    0x2638ccb: call   1ea22d0 <GameCore::Barbarian::ClansManager::GetTribePriorityForPlot(GameCore::BarbarianTribeTypes, GameCore::Map::Plot::Instance*) const@plt>
    0x2638cd0: test   eax,eax
    0x2638cd2: jle    2638ce7
    0x2638cd4: mov    DWORD PTR [rsp],r13d
    0x2638cd8: lea    rdi,[rsp+0x18]
    0x2638cdd: mov    rsi,rbp
    0x2638ce0: mov    edx,eax
    0x2638ce2: call   1f68ea0 <GameCore::Utilities::WeightedVector<int, 1>::push_back(int const&, int)@plt>
    0x2638ce7: add    rbx,0x8
    0x2638ceb: cmp    r12,rbx
    0x2638cee: jne    2638ca0
    0x2638cf0: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2638cf5: mov    rdx,QWORD PTR [rip+0x14e394c]        # 3b1c648 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)+0x1b37408>
    0x2638cfc: mov    rdi,rsp
    0x2638cff: xor    ecx,ecx
    0x2638d01: mov    rsi,rax
    0x2638d04: call   1f03f80 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short> fastdelegate::MakeDelegate<GameCore::Game::Instance, GameCore::Game::Instance, unsigned short, char const*, unsigned short>(GameCore::Game::Instance*, unsigned short (GameCore::Game::Instance::*)(unsigned short, char const*))@plt>
    0x2638d09: lea    rdx,[rip+0x8b3bc8]        # 2eec8d8 <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x78>
    0x2638d10: lea    rdi,[rsp+0x18]
    0x2638d15: mov    rsi,rsp
    0x2638d18: call   1e40ee0 <GameCore::Utilities::WeightedVector<int, 1>::ChooseByWeight(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)@plt>
    0x2638d1d: mov    ebx,eax
    0x2638d1f: lea    rdi,[rsp+0x18]
    0x2638d24: call   1f27690 <GameCore::Utilities::WeightedVector<int, 1>::~WeightedVector()@plt>
    0x2638d29: jmp    2638d30
    0x2638d2b: mov    ebx,0xffffffff
    0x2638d30: mov    eax,ebx
    0x2638d32: add    rsp,0x48
    0x2638d36: pop    rbx
    0x2638d37: pop    r12
    0x2638d39: pop    r13
    0x2638d3b: pop    r14
    0x2638d3d: pop    r15
    0x2638d3f: pop    rbp
    0x2638d40: ret
    0x2638d41: jmp    2638d4b
    0x2638d43: jmp    2638d4b
    0x2638d45: jmp    2638d4b
    0x2638d47: jmp    2638d4b
    0x2638d49: jmp    2638d4b
    0x2638d4b: mov    rbx,rax
    0x2638d4e: lea    rdi,[rsp+0x18]
    0x2638d53: call   1f27690 <GameCore::Utilities::WeightedVector<int, 1>::~WeightedVector()@plt>
    0x2638d58: mov    rdi,rbx
    0x2638d5b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2638c40);
}

// XP2 pending 0x2638d60
int ClansManager::GetTribePriorityForPlot(GameCore::BarbarianTribeTypes eTribeType, GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2638d60: push   rbp
    0x2638d61: push   r15
    0x2638d63: push   r14
    0x2638d65: push   r13
    0x2638d67: push   r12
    0x2638d69: push   rbx
    0x2638d6a: sub    rsp,0x18
    0x2638d6e: mov    r14,rdx
    0x2638d71: mov    ebp,esi
    0x2638d73: xor    ebx,ebx
    0x2638d75: cmp    ebp,0xffffffff
    0x2638d78: je     2638ea0
    0x2638d7e: test   r14,r14
    0x2638d81: je     2638ea0
    0x2638d87: call   1f29f90 <GameCore::Definitions::GetBarbarianTribeDefinitions()@plt>
    0x2638d8c: mov    rdi,rax
    0x2638d8f: mov    esi,ebp
    0x2638d91: call   1e077b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::At(unsigned int) const@plt>
    0x2638d96: mov    r12,rax
    0x2638d99: test   r12,r12
    0x2638d9c: je     2638ea0
    0x2638da2: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2638da7: mov    esi,0xffffffff
    0x2638dac: mov    rdi,r14
    0x2638daf: call   1fb8ea8 <GameCore::Map::Plot::Instance::IsCoastalLand(int) const@plt>
    0x2638db4: mov    ebp,eax
    0x2638db6: mov    rdi,r12
    0x2638db9: call   1e0a8c0 <GameCore::Definition::BarbarianTribe::IsIsCoastal() const@plt>
    0x2638dbe: test   bpl,bpl
    0x2638dc1: jne    2638dcb
    0x2638dc3: test   al,al
    0x2638dc5: jne    2638ea0
    0x2638dcb: mov    BYTE PTR [rsp+0xf],bpl
    0x2638dd0: call   1ef2950 <GameCore::Definitions::GetBarbarianTribe_MapConditionSetDefinitions()@plt>
    0x2638dd5: mov    rbx,rax
    0x2638dd8: mov    rdi,rbx
    0x2638ddb: call   1e55580 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::begin() const@plt>
    0x2638de0: mov    rbp,rax
    0x2638de3: mov    rdi,rbx
    0x2638de6: call   1ecf110 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::end() const@plt>
    0x2638deb: mov    rbx,rax
    0x2638dee: cmp    rbp,rbx
    0x2638df1: je     2638e68
    0x2638df3: mov    DWORD PTR [rsp+0x14],0x0
    0x2638dfb: mov    al,0x1
    0x2638dfd: mov    DWORD PTR [rsp+0x10],eax
    0x2638e01: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2638e10: mov    r15,QWORD PTR [rbp+0x0]
    0x2638e14: mov    rdi,r15
    0x2638e17: call   1e55eb0 <GameCore::Definition::BarbarianTribe_MapConditionSet::GetTribeTypeHash() const@plt>
    0x2638e1c: mov    r13d,eax
    0x2638e1f: mov    rdi,r12
    0x2638e22: call   1f9afc0 <GameCore::Definition::BarbarianTribe::GetTypeHash() const@plt>
    0x2638e27: cmp    r13d,eax
    0x2638e2a: jne    2638e5d
    0x2638e2c: mov    rdi,r15
    0x2638e2f: mov    rsi,r14
    0x2638e32: call   1e99710 <GameCore::Barbarian::ClansManager::TestBarbarianTribeMapCondition(GameCore::Definition::BarbarianTribe_MapConditionSet*, GameCore::Map::Plot::Instance*)@plt>
    0x2638e37: test   al,al
    0x2638e39: je     2638e55
    0x2638e3b: mov    rdi,r15
    0x2638e3e: call   1e98320 <GameCore::Definition::BarbarianTribe_MapConditionSet::GetPriority() const@plt>
    0x2638e43: cmp    eax,DWORD PTR [rsp+0x14]
    0x2638e47: jle    2638e55
    0x2638e49: mov    rdi,r15
    0x2638e4c: call   1e98320 <GameCore::Definition::BarbarianTribe_MapConditionSet::GetPriority() const@plt>
    0x2638e51: mov    DWORD PTR [rsp+0x14],eax
    0x2638e55: mov    DWORD PTR [rsp+0x10],0x0
    0x2638e5d: add    rbp,0x8
    0x2638e61: cmp    rbx,rbp
    0x2638e64: jne    2638e10
    0x2638e66: jmp    2638e76
    0x2638e68: mov    al,0x1
    0x2638e6a: mov    DWORD PTR [rsp+0x10],eax
    0x2638e6e: mov    DWORD PTR [rsp+0x14],0x0
    0x2638e76: test   BYTE PTR [rsp+0x10],0x1
    0x2638e7b: mov    ebx,0x1
    0x2638e80: cmove  ebx,DWORD PTR [rsp+0x14]
    0x2638e85: cmp    BYTE PTR [rsp+0xf],0x0
    0x2638e8a: je     2638ea0
    0x2638e8c: mov    rdi,r12
    0x2638e8f: call   1e0a8c0 <GameCore::Definition::BarbarianTribe::IsIsCoastal() const@plt>
    0x2638e94: lea    ecx,[rbx+rbx*2]
    0x2638e97: test   al,al
    0x2638e99: cmove  ecx,ebx
    0x2638e9c: mov    eax,ecx
    0x2638e9e: jmp    2638ea2
    0x2638ea0: mov    eax,ebx
    0x2638ea2: add    rsp,0x18
    0x2638ea6: pop    rbx
    0x2638ea7: pop    r12
    0x2638ea9: pop    r13
    0x2638eab: pop    r14
    0x2638ead: pop    r15
    0x2638eaf: pop    rbp
    0x2638eb0: ret
    */
    xp2::unimplemented(0x2638d60);
}

// XP2 pending 0x2638ec0
bool ClansManager::TestBarbarianTribeMapCondition(GameCore::Definition::BarbarianTribe_MapConditionSet * pkSetInfo, GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x2638ec0: push   rbp
    0x2638ec1: push   r15
    0x2638ec3: push   r14
    0x2638ec5: push   r13
    0x2638ec7: push   r12
    0x2638ec9: push   rbx
    0x2638eca: sub    rsp,0xc8
    0x2638ed1: mov    QWORD PTR [rsp+0x10],rsi
    0x2638ed6: mov    r15,rdi
    0x2638ed9: xor    eax,eax
    0x2638edb: test   r15,r15
    0x2638ede: je     263918c
    0x2638ee4: cmp    QWORD PTR [rsp+0x10],0x0
    0x2638eea: je     263918c
    0x2638ef0: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2638ef5: mov    QWORD PTR [rsp+0x18],rax
    0x2638efa: call   1f9b910 <GameCore::Definitions::GetBarbarianTribe_MapConditionDefinitions()@plt>
    0x2638eff: mov    rbp,rax
    0x2638f02: mov    rdi,rbp
    0x2638f05: call   1e33160 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition>::begin() const@plt>
    0x2638f0a: mov    r12,rax
    0x2638f0d: mov    rdi,rbp
    0x2638f10: call   1f85d50 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition>::end() const@plt>
    0x2638f15: mov    rbx,rax
    0x2638f18: cmp    r12,rbx
    0x2638f1b: je     263918a
    0x2638f21: mov    QWORD PTR [rsp+0x28],r15
    0x2638f26: mov    QWORD PTR [rsp+0x20],rbx
    0x2638f2b: jmp    2638f90
    0x2638f2d: mov    rdi,rbp
    0x2638f30: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x2638f35: cmp    eax,DWORD PTR [rsp+0xc]
    0x2638f39: sete   BYTE PTR [rsp+0xb]
    0x2638f3e: test   bl,bl
    0x2638f40: jne    263904d
    0x2638f46: jmp    2639052
    0x2638f4b: mov    rdi,QWORD PTR [rsp+0x10]
    0x2638f50: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x2638f55: cmp    eax,DWORD PTR [rsp+0xc]
    0x2638f59: sete   BYTE PTR [rsp+0xa]
    0x2638f5e: test   bl,bl
    0x2638f60: jne    26390d0
    0x2638f66: jmp    26390d5
    0x2638f6b: mov    rdi,QWORD PTR [rsp+0x10]
    0x2638f70: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x2638f75: cmp    eax,DWORD PTR [rsp+0xc]
    0x2638f79: sete   BYTE PTR [rsp+0x9]
    0x2638f7e: test   bl,bl
    0x2638f80: jne    2639153
    0x2638f86: jmp    2639158
    0x2638f8b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2638f90: mov    r13,QWORD PTR [r12]
    0x2638f94: mov    rdi,r13
    0x2638f97: call   1f33bc0 <GameCore::Definition::BarbarianTribe_MapCondition::GetMapConditionSetTypeHash() const@plt>
    0x2638f9c: mov    ebp,eax
    0x2638f9e: mov    rdi,r15
    0x2638fa1: call   1fb4df0 <GameCore::Definition::BarbarianTribe_MapConditionSet::GetMapConditionSetTypeHash() const@plt>
    0x2638fa6: cmp    ebp,eax
    0x2638fa8: jne    263917d
    0x2638fae: mov    rdi,r13
    0x2638fb1: call   1f32f90 <GameCore::Definition::BarbarianTribe_MapCondition::GetRange() const@plt>
    0x2638fb6: mov    r15d,eax
    0x2638fb9: mov    rdi,r13
    0x2638fbc: call   1fa1ea0 <GameCore::Definition::BarbarianTribe_MapCondition::IsInvert() const@plt>
    0x2638fc1: mov    ebx,eax
    0x2638fc3: mov    BYTE PTR [rsp+0xb],0x1
    0x2638fc8: mov    rdi,r13
    0x2638fcb: call   1e68130 <GameCore::Definition::BarbarianTribe_MapCondition::GetTerrainType() const@plt>
    0x2638fd0: test   rax,rax
    0x2638fd3: je     2639052
    0x2638fd5: mov    rbp,QWORD PTR [rsp+0x10]
    0x2638fda: mov    BYTE PTR [rsp+0xb],0x0
    0x2638fdf: call   1f96d00 <GameCore::Definitions::GetTerrainDefinitions()@plt>
    0x2638fe4: mov    r14,rax
    0x2638fe7: mov    rdi,r13
    0x2638fea: call   1e23a20 <GameCore::Definition::BarbarianTribe_MapCondition::GetTerrainTypeHash() const@plt>
    0x2638fef: mov    rdi,r14
    0x2638ff2: mov    esi,eax
    0x2638ff4: call   1fb16d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::Find(unsigned int) const@plt>
    0x2638ff9: mov    rdi,rax
    0x2638ffc: call   1f02b10 <GameCore::Definition::Terrain::GetCollectionIndex() const@plt>
    0x2639001: mov    DWORD PTR [rsp+0xc],eax
    0x2639005: test   r15d,r15d
    0x2639008: jle    2638f2d
    0x263900e: mov    r14d,ebx
    0x2639011: lea    rbx,[rsp+0x90]
    0x2639019: mov    rdi,rbx
    0x263901c: lea    rsi,[rsp+0xc]
    0x2639021: lea    rdx,[rsp+0xb]
    0x2639026: call   26391d0 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::Barbarian::ClansManager::TestBarbarianTribeMapCondition(GameCore::Definition::BarbarianTribe_MapConditionSet*, GameCore::Map::Plot::Instance*)::$_0, void>(GameCore::Barbarian::ClansManager::TestBarbarianTribeMapCondition(GameCore::Definition::BarbarianTribe_MapConditionSet*, GameCore::Map::Plot::Instance*)::$_0)>
    0x263902b: mov    rdi,QWORD PTR [rsp+0x18]
    0x2639030: mov    rsi,rbp
    0x2639033: mov    edx,r15d
    0x2639036: mov    rcx,rbx
    0x2639039: call   1f7fbd0 <GameCore::Map::IInstance::IterateNeighbors(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x263903e: mov    rdi,rbx
    0x2639041: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2639046: mov    ebx,r14d
    0x2639049: test   bl,bl
    0x263904b: je     2639052
    0x263904d: xor    BYTE PTR [rsp+0xb],0x1
    0x2639052: mov    BYTE PTR [rsp+0xa],0x1
    0x2639057: mov    rdi,r13
    0x263905a: call   1f62640 <GameCore::Definition::BarbarianTribe_MapCondition::GetFeatureType() const@plt>
    0x263905f: test   rax,rax
    0x2639062: je     26390d5
    0x2639064: mov    BYTE PTR [rsp+0xa],0x0
    0x2639069: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x263906e: mov    rbp,rax
    0x2639071: mov    rdi,r13
    0x2639074: call   1e088d0 <GameCore::Definition::BarbarianTribe_MapCondition::GetFeatureTypeHash() const@plt>
    0x2639079: mov    rdi,rbp
    0x263907c: mov    esi,eax
    0x263907e: call   1e6f930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::Find(unsigned int) const@plt>
    0x2639083: mov    rdi,rax
    0x2639086: call   1f6d570 <GameCore::Definition::Feature::GetCollectionIndex() const@plt>
    0x263908b: mov    DWORD PTR [rsp+0xc],eax
    0x263908f: test   r15d,r15d
    0x2639092: jle    2638f4b
    0x2639098: lea    rbp,[rsp+0x60]
    0x263909d: mov    rdi,rbp
    0x26390a0: lea    rsi,[rsp+0xc]
    0x26390a5: lea    rdx,[rsp+0xa]
    0x26390aa: call   26391f0 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::Barbarian::ClansManager::TestBarbarianTribeMapCondition(GameCore::Definition::BarbarianTribe_MapConditionSet*, GameCore::Map::Plot::Instance*)::$_1, void>(GameCore::Barbarian::ClansManager::TestBarbarianTribeMapCondition(GameCore::Definition::BarbarianTribe_MapConditionSet*, GameCore::Map::Plot::Instance*)::$_1)>
    0x26390af: mov    rdi,QWORD PTR [rsp+0x18]
    0x26390b4: mov    rsi,QWORD PTR [rsp+0x10]
    0x26390b9: mov    edx,r15d
    0x26390bc: mov    rcx,rbp
    0x26390bf: call   1f7fbd0 <GameCore::Map::IInstance::IterateNeighbors(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x26390c4: mov    rdi,rbp
    0x26390c7: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x26390cc: test   bl,bl
    0x26390ce: je     26390d5
    0x26390d0: xor    BYTE PTR [rsp+0xa],0x1
    0x26390d5: mov    BYTE PTR [rsp+0x9],0x1
    0x26390da: mov    rdi,r13
    0x26390dd: call   1e17bd0 <GameCore::Definition::BarbarianTribe_MapCondition::GetResourceType() const@plt>
    0x26390e2: test   rax,rax
    0x26390e5: je     2639158
    0x26390e7: mov    BYTE PTR [rsp+0x9],0x0
    0x26390ec: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x26390f1: mov    rbp,rax
    0x26390f4: mov    rdi,r13
    0x26390f7: call   1e5a1d0 <GameCore::Definition::BarbarianTribe_MapCondition::GetResourceTypeHash() const@plt>
    0x26390fc: mov    rdi,rbp
    0x26390ff: mov    esi,eax
    0x2639101: call   1f88380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::Find(unsigned int) const@plt>
    0x2639106: mov    rdi,rax
    0x2639109: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x263910e: mov    DWORD PTR [rsp+0xc],eax
    0x2639112: test   r15d,r15d
    0x2639115: jle    2638f6b
    0x263911b: lea    rbp,[rsp+0x30]
    0x2639120: mov    rdi,rbp
    0x2639123: lea    rsi,[rsp+0xc]
    0x2639128: lea    rdx,[rsp+0x9]
    0x263912d: call   2639210 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::Barbarian::ClansManager::TestBarbarianTribeMapCondition(GameCore::Definition::BarbarianTribe_MapConditionSet*, GameCore::Map::Plot::Instance*)::$_2, void>(GameCore::Barbarian::ClansManager::TestBarbarianTribeMapCondition(GameCore::Definition::BarbarianTribe_MapConditionSet*, GameCore::Map::Plot::Instance*)::$_2)>
    0x2639132: mov    rdi,QWORD PTR [rsp+0x18]
    0x2639137: mov    rsi,QWORD PTR [rsp+0x10]
    0x263913c: mov    edx,r15d
    0x263913f: mov    rcx,rbp
    0x2639142: call   1f7fbd0 <GameCore::Map::IInstance::IterateNeighbors(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x2639147: mov    rdi,rbp
    0x263914a: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x263914f: test   bl,bl
    0x2639151: je     2639158
    0x2639153: xor    BYTE PTR [rsp+0x9],0x1
    0x2639158: xor    eax,eax
    0x263915a: cmp    BYTE PTR [rsp+0xb],0x0
    0x263915f: je     263918c
    0x2639161: movzx  ecx,BYTE PTR [rsp+0xa]
    0x2639166: test   cl,cl
    0x2639168: je     263918c
    0x263916a: movzx  ecx,BYTE PTR [rsp+0x9]
    0x263916f: test   cl,cl
    0x2639171: mov    r15,QWORD PTR [rsp+0x28]
    0x2639176: mov    rbx,QWORD PTR [rsp+0x20]
    0x263917b: je     263918c
    0x263917d: add    r12,0x8
    0x2639181: cmp    rbx,r12
    0x2639184: jne    2638f90
    0x263918a: mov    al,0x1
    0x263918c: add    rsp,0xc8
    0x2639193: pop    rbx
    0x2639194: pop    r12
    0x2639196: pop    r13
    0x2639198: pop    r14
    0x263919a: pop    r15
    0x263919c: pop    rbp
    0x263919d: ret
    0x263919e: mov    rbx,rax
    0x26391a1: lea    rdi,[rsp+0x30]
    0x26391a6: jmp    26391bd
    0x26391a8: mov    rbx,rax
    0x26391ab: lea    rdi,[rsp+0x60]
    0x26391b0: jmp    26391bd
    0x26391b2: mov    rbx,rax
    0x26391b5: lea    rdi,[rsp+0x90]
    0x26391bd: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x26391c2: mov    rdi,rbx
    0x26391c5: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2638ec0);
}

// XP2 pending 0x263a260
GameCore::TechTypes ClansManager::GetBestTechStealForTribe(GameCore::Barbarian::Instance * pkTribe) const {
    /* XP2 assembly
    0x263a260: push   rbp
    0x263a261: push   r15
    0x263a263: push   r14
    0x263a265: push   r13
    0x263a267: push   r12
    0x263a269: push   rbx
    0x263a26a: sub    rsp,0x68
    0x263a26e: mov    rbx,rdi
    0x263a271: lea    rdi,[rsp+0x38]
    0x263a276: call   1f17850 <GameCore::Utilities::WeightedVector<int, 1>::WeightedVector()@plt>
    0x263a27b: add    rbx,0xd8
    0x263a282: mov    rdi,rbx
    0x263a285: call   1e1c470 <GameCore::ParentPtr<GameCore::Barbarian::Manager>::operator->() const@plt>
    0x263a28a: mov    rdi,rax
    0x263a28d: call   1f3db30 <GameCore::Barbarian::Manager::GetPlayer() const@plt>
    0x263a292: mov    rdi,rax
    0x263a295: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x263a29a: mov    r12,rax
    0x263a29d: call   1f6cc40 <GameCore::Player::Manager::Get()@plt>
    0x263a2a2: mov    QWORD PTR [rsp+0x10],rax
    0x263a2a7: call   1f5c360 <GameCore::Game::Techs::Get()@plt>
    0x263a2ac: mov    rbp,rax
    0x263a2af: mov    rdi,rbp
    0x263a2b2: call   1e2f8d0 <GameCore::Game::Techs::begin() const@plt>
    0x263a2b7: mov    rbx,rax
    0x263a2ba: mov    rdi,rbp
    0x263a2bd: call   1ebbc70 <GameCore::Game::Techs::end() const@plt>
    0x263a2c2: mov    r14,rax
    0x263a2c5: jmp    263a2d4
    0x263a2c7: nop    WORD PTR [rax+rax*1+0x0]
    0x263a2d0: add    rbx,0x4
    0x263a2d4: cmp    rbx,r14
    0x263a2d7: je     263a3cd
    0x263a2dd: mov    r13d,DWORD PTR [rbx]
    0x263a2e0: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x263a2e5: mov    rdi,rax
    0x263a2e8: mov    esi,r13d
    0x263a2eb: call   1f4e920 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::Find(unsigned int) const@plt>
    0x263a2f0: mov    rbp,rax
    0x263a2f3: test   rbp,rbp
    0x263a2f6: je     263a2d0
    0x263a2f8: mov    rdi,rbp
    0x263a2fb: call   1f00300 <GameCore::Definition::Technology::IsRepeatable() const@plt>
    0x263a300: test   al,al
    0x263a302: jne    263a2d0
    0x263a304: mov    rdi,r12
    0x263a307: mov    esi,r13d
    0x263a30a: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x263a30f: test   al,al
    0x263a311: jne    263a2d0
    0x263a313: mov    rdi,QWORD PTR [rsp+0x10]
    0x263a318: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x263a31d: mov    QWORD PTR [rsp+0x8],r12
    0x263a322: mov    r12,rax
    0x263a325: mov    rdi,r12
    0x263a328: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x263a32d: mov    r15,rax
    0x263a330: mov    rdi,r12
    0x263a333: mov    r12,QWORD PTR [rsp+0x8]
    0x263a338: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x263a33d: mov    QWORD PTR [rsp+0x18],rax
    0x263a342: cmp    r15,rax
    0x263a345: je     263a2d0
    0x263a347: mov    DWORD PTR [rsp+0x4],0x0
    0x263a34f: nop
    0x263a350: mov    r12,QWORD PTR [r15]
    0x263a353: mov    rdi,r12
    0x263a356: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x263a35b: mov    rdi,rax
    0x263a35e: mov    esi,r13d
    0x263a361: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x263a366: test   al,al
    0x263a368: jne    263a381
    0x263a36a: mov    rdi,r12
    0x263a36d: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x263a372: mov    rdi,rax
    0x263a375: mov    esi,r13d
    0x263a378: call   1fb8978 <GameCore::Player::Techs::HasBoostBeenTriggered(GameCore::TechTypes) const@plt>
    0x263a37d: test   al,al
    0x263a37f: je     263a386
    0x263a381: add    DWORD PTR [rsp+0x4],0x1
    0x263a386: add    r15,0x8
    0x263a38a: cmp    QWORD PTR [rsp+0x18],r15
    0x263a38f: jne    263a350
    0x263a391: mov    r15d,DWORD PTR [rsp+0x4]
    0x263a396: test   r15d,r15d
    0x263a399: mov    r12,QWORD PTR [rsp+0x8]
    0x263a39e: jle    263a2d0
    0x263a3a4: mov    rdi,rbp
    0x263a3a7: call   1f6bcc0 <GameCore::Definition::Technology::IsCritical() const@plt>
    0x263a3ac: mov    ecx,eax
    0x263a3ae: shl    r15d,cl
    0x263a3b1: mov    DWORD PTR [rsp+0x20],r13d
    0x263a3b6: lea    rdi,[rsp+0x38]
    0x263a3bb: lea    rsi,[rsp+0x20]
    0x263a3c0: mov    edx,r15d
    0x263a3c3: call   1f68ea0 <GameCore::Utilities::WeightedVector<int, 1>::push_back(int const&, int)@plt>
    0x263a3c8: jmp    263a2d0
    0x263a3cd: lea    rdi,[rsp+0x38]
    0x263a3d2: call   1f8c8b0 <GameCore::Utilities::WeightedVector<int, 1>::size() const@plt>
    0x263a3d7: test   eax,eax
    0x263a3d9: je     263a410
    0x263a3db: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x263a3e0: mov    rdx,QWORD PTR [rip+0x14e2261]        # 3b1c648 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)+0x1b37408>
    0x263a3e7: lea    rdi,[rsp+0x20]
    0x263a3ec: xor    ecx,ecx
    0x263a3ee: mov    rsi,rax
    0x263a3f1: call   1f03f80 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short> fastdelegate::MakeDelegate<GameCore::Game::Instance, GameCore::Game::Instance, unsigned short, char const*, unsigned short>(GameCore::Game::Instance*, unsigned short (GameCore::Game::Instance::*)(unsigned short, char const*))@plt>
    0x263a3f6: lea    rdx,[rip+0x8b25ea]        # 2eec9e7 <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x187>
    0x263a3fd: lea    rdi,[rsp+0x38]
    0x263a402: lea    rsi,[rsp+0x20]
    0x263a407: call   1e40ee0 <GameCore::Utilities::WeightedVector<int, 1>::ChooseByWeight(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)@plt>
    0x263a40c: mov    ebx,eax
    0x263a40e: jmp    263a415
    0x263a410: mov    ebx,0xffffffff
    0x263a415: lea    rdi,[rsp+0x38]
    0x263a41a: call   1f27690 <GameCore::Utilities::WeightedVector<int, 1>::~WeightedVector()@plt>
    0x263a41f: mov    eax,ebx
    0x263a421: add    rsp,0x68
    0x263a425: pop    rbx
    0x263a426: pop    r12
    0x263a428: pop    r13
    0x263a42a: pop    r14
    0x263a42c: pop    r15
    0x263a42e: pop    rbp
    0x263a42f: ret
    0x263a430: jmp    263a440
    0x263a432: jmp    263a440
    0x263a434: jmp    263a440
    0x263a436: jmp    263a440
    0x263a438: jmp    263a440
    0x263a43a: jmp    263a440
    0x263a43c: jmp    263a440
    0x263a43e: jmp    263a440
    0x263a440: mov    rbx,rax
    0x263a443: lea    rdi,[rsp+0x38]
    0x263a448: call   1f27690 <GameCore::Utilities::WeightedVector<int, 1>::~WeightedVector()@plt>
    0x263a44d: mov    rdi,rbx
    0x263a450: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x263a260);
}

// XP2 pending 0x263b140
void ClansManager::OnTribeStoleTech(GameCore::Barbarian::Instance * pkTribe, GameCore::TechTypes eTech) {
    /* XP2 assembly
    0x263b140: push   r15
    0x263b142: push   r14
    0x263b144: push   rbx
    0x263b145: sub    rsp,0x90
    0x263b14c: mov    ebx,edx
    0x263b14e: mov    r15,rsi
    0x263b151: mov    r14,rdi
    0x263b154: test   r15,r15
    0x263b157: je     263b20c
    0x263b15d: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x263b162: mov    rdi,rax
    0x263b165: mov    esi,ebx
    0x263b167: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x263b16c: test   rax,rax
    0x263b16f: je     263b17e
    0x263b171: mov    rdi,rax
    0x263b174: call   1f8af50 <GameCore::Definition::Technology::GetName() const@plt>
    0x263b179: mov    rbx,rax
    0x263b17c: jmp    263b185
    0x263b17e: lea    rbx,[rip+0x8b1986]        # 2eecb0b <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x2ab>
    0x263b185: lea    rsi,[rip+0x7c1bc6]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x263b18c: mov    rdi,rsp
    0x263b18f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x263b194: lea    rdi,[rsp+0x10]
    0x263b199: mov    rsi,rbx
    0x263b19c: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x263b1a1: lea    rdi,[rsp+0x10]
    0x263b1a6: call   1e68110 <Localization::String::toUTF8()@plt>
    0x263b1ab: mov    rcx,rax
    0x263b1ae: lea    rsi,[rip+0x8b1963]        # 2eecb18 <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x2b8>
    0x263b1b5: mov    rdi,rsp
    0x263b1b8: xor    eax,eax
    0x263b1ba: mov    rdx,rcx
    0x263b1bd: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x263b1c2: lea    rdi,[rsp+0x10]
    0x263b1c7: call   1e2f960 <Localization::String::~String()@plt>
    0x263b1cc: mov    rdi,r15
    0x263b1cf: call   1e8b820 <GameCore::Barbarian::Instance::GetTribeIndex() const@plt>
    0x263b1d4: mov    ebx,eax
    0x263b1d6: mov    rdi,rsp
    0x263b1d9: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x263b1de: lea    rdi,[rsp+0x8]
    0x263b1e3: mov    rsi,rax
    0x263b1e6: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x263b1eb: lea    rdx,[rsp+0x8]
    0x263b1f0: mov    rdi,r14
    0x263b1f3: mov    esi,ebx
    0x263b1f5: call   1fa5b90 <GameCore::Barbarian::ClansManager::LogEvent(int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x263b1fa: lea    rdi,[rsp+0x8]
    0x263b1ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263b204: mov    rdi,rsp
    0x263b207: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263b20c: add    rsp,0x90
    0x263b213: pop    rbx
    0x263b214: pop    r14
    0x263b216: pop    r15
    0x263b218: ret
    0x263b219: mov    rbx,rax
    0x263b21c: lea    rdi,[rsp+0x8]
    0x263b221: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263b226: jmp    263b23f
    0x263b228: mov    rbx,rax
    0x263b22b: jmp    263b23f
    0x263b22d: mov    rbx,rax
    0x263b230: jmp    263b23f
    0x263b232: mov    rbx,rax
    0x263b235: lea    rdi,[rsp+0x10]
    0x263b23a: call   1e2f960 <Localization::String::~String()@plt>
    0x263b23f: mov    rdi,rsp
    0x263b242: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263b247: mov    rdi,rbx
    0x263b24a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x263b140);
}

// XP2 pending 0x263b250
void ClansManager::OnTribeClaimedUniqueUnit(GameCore::Barbarian::Instance * pkTribe, GameCore::UnitTypes eUnit) {
    /* XP2 assembly
    0x263b250: push   r15
    0x263b252: push   r14
    0x263b254: push   rbx
    0x263b255: sub    rsp,0x90
    0x263b25c: mov    ebx,edx
    0x263b25e: mov    r15,rsi
    0x263b261: mov    r14,rdi
    0x263b264: test   r15,r15
    0x263b267: je     263b31c
    0x263b26d: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x263b272: mov    rdi,rax
    0x263b275: mov    esi,ebx
    0x263b277: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x263b27c: test   rax,rax
    0x263b27f: je     263b28e
    0x263b281: mov    rdi,rax
    0x263b284: call   1ea4a90 <GameCore::Definition::Unit::GetName() const@plt>
    0x263b289: mov    rbx,rax
    0x263b28c: jmp    263b295
    0x263b28e: lea    rbx,[rip+0x86a05a]        # 2ea52ef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfbbf>
    0x263b295: lea    rsi,[rip+0x7c1ab6]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x263b29c: mov    rdi,rsp
    0x263b29f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x263b2a4: lea    rdi,[rsp+0x10]
    0x263b2a9: mov    rsi,rbx
    0x263b2ac: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x263b2b1: lea    rdi,[rsp+0x10]
    0x263b2b6: call   1e68110 <Localization::String::toUTF8()@plt>
    0x263b2bb: mov    rcx,rax
    0x263b2be: lea    rsi,[rip+0x8b182e]        # 2eecaf3 <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x293>
    0x263b2c5: mov    rdi,rsp
    0x263b2c8: xor    eax,eax
    0x263b2ca: mov    rdx,rcx
    0x263b2cd: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x263b2d2: lea    rdi,[rsp+0x10]
    0x263b2d7: call   1e2f960 <Localization::String::~String()@plt>
    0x263b2dc: mov    rdi,r15
    0x263b2df: call   1e8b820 <GameCore::Barbarian::Instance::GetTribeIndex() const@plt>
    0x263b2e4: mov    ebx,eax
    0x263b2e6: mov    rdi,rsp
    0x263b2e9: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x263b2ee: lea    rdi,[rsp+0x8]
    0x263b2f3: mov    rsi,rax
    0x263b2f6: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x263b2fb: lea    rdx,[rsp+0x8]
    0x263b300: mov    rdi,r14
    0x263b303: mov    esi,ebx
    0x263b305: call   1fa5b90 <GameCore::Barbarian::ClansManager::LogEvent(int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x263b30a: lea    rdi,[rsp+0x8]
    0x263b30f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263b314: mov    rdi,rsp
    0x263b317: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263b31c: add    rsp,0x90
    0x263b323: pop    rbx
    0x263b324: pop    r14
    0x263b326: pop    r15
    0x263b328: ret
    0x263b329: mov    rbx,rax
    0x263b32c: lea    rdi,[rsp+0x8]
    0x263b331: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263b336: jmp    263b34f
    0x263b338: mov    rbx,rax
    0x263b33b: jmp    263b34f
    0x263b33d: mov    rbx,rax
    0x263b340: jmp    263b34f
    0x263b342: mov    rbx,rax
    0x263b345: lea    rdi,[rsp+0x10]
    0x263b34a: call   1e2f960 <Localization::String::~String()@plt>
    0x263b34f: mov    rdi,rsp
    0x263b352: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263b357: mov    rdi,rbx
    0x263b35a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x263b250);
}

// XP2 pending 0x263b360
void ClansManager::OnTribeConvertedToCiv(GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x263b360: push   rbp
    0x263b361: push   r14
    0x263b363: push   rbx
    0x263b364: sub    rsp,0x90
    0x263b36b: mov    ebp,edx
    0x263b36d: mov    rbx,rsi
    0x263b370: mov    r14,rdi
    0x263b373: test   rbx,rbx
    0x263b376: je     263b425
    0x263b37c: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x263b381: mov    rdi,rax
    0x263b384: mov    esi,ebp
    0x263b386: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x263b38b: mov    rdi,rax
    0x263b38e: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x263b393: mov    rdi,rax
    0x263b396: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x263b39b: mov    rbp,rax
    0x263b39e: lea    rsi,[rip+0x7c19ad]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x263b3a5: mov    rdi,rsp
    0x263b3a8: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x263b3ad: lea    rdi,[rsp+0x10]
    0x263b3b2: mov    rsi,rbp
    0x263b3b5: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x263b3ba: lea    rdi,[rsp+0x10]
    0x263b3bf: call   1e68110 <Localization::String::toUTF8()@plt>
    0x263b3c4: mov    rcx,rax
    0x263b3c7: lea    rsi,[rip+0x8b1759]        # 2eecb27 <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x2c7>
    0x263b3ce: mov    rdi,rsp
    0x263b3d1: xor    eax,eax
    0x263b3d3: mov    rdx,rcx
    0x263b3d6: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x263b3db: lea    rdi,[rsp+0x10]
    0x263b3e0: call   1e2f960 <Localization::String::~String()@plt>
    0x263b3e5: mov    rdi,rbx
    0x263b3e8: call   1e8b820 <GameCore::Barbarian::Instance::GetTribeIndex() const@plt>
    0x263b3ed: mov    ebx,eax
    0x263b3ef: mov    rdi,rsp
    0x263b3f2: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x263b3f7: lea    rdi,[rsp+0x8]
    0x263b3fc: mov    rsi,rax
    0x263b3ff: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x263b404: lea    rdx,[rsp+0x8]
    0x263b409: mov    rdi,r14
    0x263b40c: mov    esi,ebx
    0x263b40e: call   1fa5b90 <GameCore::Barbarian::ClansManager::LogEvent(int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x263b413: lea    rdi,[rsp+0x8]
    0x263b418: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263b41d: mov    rdi,rsp
    0x263b420: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263b425: add    rsp,0x90
    0x263b42c: pop    rbx
    0x263b42d: pop    r14
    0x263b42f: pop    rbp
    0x263b430: ret
    0x263b431: mov    rbx,rax
    0x263b434: lea    rdi,[rsp+0x8]
    0x263b439: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263b43e: jmp    263b457
    0x263b440: mov    rbx,rax
    0x263b443: jmp    263b457
    0x263b445: mov    rbx,rax
    0x263b448: jmp    263b457
    0x263b44a: mov    rbx,rax
    0x263b44d: lea    rdi,[rsp+0x10]
    0x263b452: call   1e2f960 <Localization::String::~String()@plt>
    0x263b457: mov    rdi,rsp
    0x263b45a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263b45f: mov    rdi,rbx
    0x263b462: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x263b360);
}

// XP2 pending 0x263c460
void ClansManager::OnGameTurnEnded(unsigned int uiCurrentTurn) {
    /* XP2 assembly
    0x263c460: push   rbp
    0x263c461: push   r15
    0x263c463: push   r14
    0x263c465: push   r13
    0x263c467: push   r12
    0x263c469: push   rbx
    0x263c46a: sub    rsp,0x18
    0x263c46e: mov    r15d,esi
    0x263c471: add    rdi,0xd8
    0x263c478: mov    QWORD PTR [rsp+0x8],rdi
    0x263c47d: call   1f70d10 <GameCore::ParentPtr<GameCore::Barbarian::Manager>::operator->()@plt>
    0x263c482: mov    rdi,rax
    0x263c485: call   1f2ce90 <GameCore::Barbarian::Manager::GetTribes() const@plt>
    0x263c48a: mov    rbp,rax
    0x263c48d: mov    rdi,rbp
    0x263c490: call   1f95a70 <Types::Vector<GameCore::Barbarian::Instance, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x263c495: mov    rbx,rax
    0x263c498: mov    rdi,rbp
    0x263c49b: call   1ef9d60 <Types::Vector<GameCore::Barbarian::Instance, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x263c4a0: mov    r13,rax
    0x263c4a3: cmp    rbx,r13
    0x263c4a6: je     263c590
    0x263c4ac: lea    r12,[rsp+0x10]
    0x263c4b1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x263c4c0: mov    rdi,rbx
    0x263c4c3: call   1e770c0 <GameCore::Barbarian::Instance::IsAlive() const@plt>
    0x263c4c8: test   al,al
    0x263c4ca: je     263c580
    0x263c4d0: mov    rdi,rbx
    0x263c4d3: call   1e55930 <GameCore::Barbarian::Instance::GetDynamicProperties() const@plt>
    0x263c4d8: mov    rcx,QWORD PTR [rax]
    0x263c4db: mov    esi,0x2e7b14d7
    0x263c4e0: mov    rdi,rax
    0x263c4e3: call   QWORD PTR [rcx+0x60]
    0x263c4e6: test   rax,rax
    0x263c4e9: je     263c580
    0x263c4ef: mov    rdi,rax
    0x263c4f2: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x263c4f7: cmp    eax,r15d
    0x263c4fa: jne    263c580
    0x263c500: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x263c505: mov    rbp,rax
    0x263c508: mov    rax,QWORD PTR [rbp+0x0]
    0x263c50c: mov    r14,QWORD PTR [rax+0xb8]
    0x263c513: mov    rdi,r12
    0x263c516: mov    rsi,rbx
    0x263c519: call   1e37ae0 <GameCore::Barbarian::Instance::GetCampLocation() const@plt>
    0x263c51e: mov    rdi,rbp
    0x263c521: mov    rsi,r12
    0x263c524: call   r14
    0x263c527: test   rax,rax
    0x263c52a: je     263c580
    0x263c52c: mov    rdi,rax
    0x263c52f: call   1fb95c8 <GameCore::Map::Plot::Instance::GetUnitCount() const@plt>
    0x263c534: test   eax,eax
    0x263c536: jle    263c580
    0x263c538: mov    rdi,QWORD PTR [rsp+0x8]
    0x263c53d: call   1f70d10 <GameCore::ParentPtr<GameCore::Barbarian::Manager>::operator->()@plt>
    0x263c542: mov    rbp,rax
    0x263c545: mov    rdi,rbx
    0x263c548: call   1e8b820 <GameCore::Barbarian::Instance::GetTribeIndex() const@plt>
    0x263c54d: mov    rdi,rbp
    0x263c550: mov    esi,eax
    0x263c552: call   1ed9b60 <GameCore::Barbarian::Manager::GetTribe(int)@plt>
    0x263c557: mov    rbp,rax
    0x263c55a: mov    rdi,rbp
    0x263c55d: call   1f4b400 <GameCore::Barbarian::Instance::ExpelForeignUnitsFromCamp()@plt>
    0x263c562: mov    rdi,r12
    0x263c565: mov    rsi,rbx
    0x263c568: call   1e37ae0 <GameCore::Barbarian::Instance::GetCampLocation() const@plt>
    0x263c56d: mov    rdi,rbp
    0x263c570: mov    rsi,r12
    0x263c573: call   1e02100 <GameCore::Barbarian::Instance::CreateDefender(GameCore::PlotCoord const&)@plt>
    0x263c578: nop    DWORD PTR [rax+rax*1+0x0]
    0x263c580: add    rbx,0x1b0
    0x263c587: cmp    r13,rbx
    0x263c58a: jne    263c4c0
    0x263c590: add    rsp,0x18
    0x263c594: pop    rbx
    0x263c595: pop    r12
    0x263c597: pop    r13
    0x263c599: pop    r14
    0x263c59b: pop    r15
    0x263c59d: pop    rbp
    0x263c59e: ret
    */
    xp2::unimplemented(0x263c460);
}

// XP2 pending 0x263c5c0
void ClansManager::LogEvent(int iTribeIndex, String::Basic sEvent) {
    /* XP2 assembly
    0x263c5c0: push   rbp
    0x263c5c1: push   r15
    0x263c5c3: push   r14
    0x263c5c5: push   r13
    0x263c5c7: push   r12
    0x263c5c9: push   rbx
    0x263c5ca: sub    rsp,0x88
    0x263c5d1: mov    r14,rdx
    0x263c5d4: mov    r12d,esi
    0x263c5d7: mov    rbp,rdi
    0x263c5da: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x263c5df: mov    rcx,QWORD PTR [rax]
    0x263c5e2: mov    esi,0xcd7a5a71
    0x263c5e7: mov    rdi,rax
    0x263c5ea: call   QWORD PTR [rcx+0x48]
    0x263c5ed: mov    rbx,rax
    0x263c5f0: test   rbx,rbx
    0x263c5f3: je     263c6d4
    0x263c5f9: mov    rax,QWORD PTR [rbx]
    0x263c5fc: mov    rdi,rbx
    0x263c5ff: call   QWORD PTR [rax+0x38]
    0x263c602: test   al,al
    0x263c604: je     263c6d4
    0x263c60a: add    rbp,0xd8
    0x263c611: mov    rdi,rbp
    0x263c614: call   1f70d10 <GameCore::ParentPtr<GameCore::Barbarian::Manager>::operator->()@plt>
    0x263c619: mov    rdi,rax
    0x263c61c: mov    esi,r12d
    0x263c61f: call   1ed9b60 <GameCore::Barbarian::Manager::GetTribe(int)@plt>
    0x263c624: mov    rdi,rax
    0x263c627: call   1f95550 <GameCore::Barbarian::Instance::GetTribeNameReference() const@plt>
    0x263c62c: test   rax,rax
    0x263c62f: je     263c63e
    0x263c631: mov    rdi,rax
    0x263c634: call   1e3b520 <GameCore::Definition::BarbarianTribeName::GetTribeDisplayName() const@plt>
    0x263c639: mov    rbp,rax
    0x263c63c: jmp    263c645
    0x263c63e: lea    rbp,[rip+0x8b0808]        # 2eece4d <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x5ed>
    0x263c645: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x263c64a: mov    rdi,rax
    0x263c64d: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x263c652: mov    r15d,eax
    0x263c655: lea    rsi,[rip+0x7c06f6]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x263c65c: mov    rdi,rsp
    0x263c65f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x263c664: lea    rdi,[rsp+0x8]
    0x263c669: mov    rsi,rbp
    0x263c66c: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x263c671: lea    rdi,[rsp+0x8]
    0x263c676: call   1e68110 <Localization::String::toUTF8()@plt>
    0x263c67b: mov    r13,rax
    0x263c67e: mov    rdi,r14
    0x263c681: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x263c686: mov    rbp,rax
    0x263c689: lea    rsi,[rip+0x8b07cb]        # 2eece5b <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x5fb>
    0x263c690: mov    rdi,rsp
    0x263c693: xor    eax,eax
    0x263c695: mov    edx,r15d
    0x263c698: mov    ecx,r12d
    0x263c69b: mov    r8,r13
    0x263c69e: mov    r9,rbp
    0x263c6a1: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x263c6a6: lea    rdi,[rsp+0x8]
    0x263c6ab: call   1e2f960 <Localization::String::~String()@plt>
    0x263c6b0: mov    rax,QWORD PTR [rbx]
    0x263c6b3: mov    rbp,QWORD PTR [rax+0x20]
    0x263c6b7: mov    rdi,rsp
    0x263c6ba: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x263c6bf: mov    rcx,rax
    0x263c6c2: xor    eax,eax
    0x263c6c4: mov    rdi,rbx
    0x263c6c7: mov    rsi,rcx
    0x263c6ca: call   rbp
    0x263c6cc: mov    rdi,rsp
    0x263c6cf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263c6d4: add    rsp,0x88
    0x263c6db: pop    rbx
    0x263c6dc: pop    r12
    0x263c6de: pop    r13
    0x263c6e0: pop    r14
    0x263c6e2: pop    r15
    0x263c6e4: pop    rbp
    0x263c6e5: ret
    0x263c6e6: jmp    263c6e8
    0x263c6e8: mov    rbx,rax
    0x263c6eb: jmp    263c6fa
    0x263c6ed: mov    rbx,rax
    0x263c6f0: lea    rdi,[rsp+0x8]
    0x263c6f5: call   1e2f960 <Localization::String::~String()@plt>
    0x263c6fa: mov    rdi,rsp
    0x263c6fd: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263c702: mov    rdi,rbx
    0x263c705: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x263c5c0);
}

// XP2 pending 0x263c7a0
xp2::Type<"AutoVariableString"> ClansManager::toString() const {
    /* XP2 assembly
    0x263c7a0: push   r14
    0x263c7a2: push   rbx
    0x263c7a3: push   rax
    0x263c7a4: mov    r14,rsi
    0x263c7a7: mov    rbx,rdi
    0x263c7aa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x263c7af: mov    esi,0x200
    0x263c7b4: mov    rdi,rbx
    0x263c7b7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x263c7bc: mov    edx,DWORD PTR [r14+0x100]
    0x263c7c3: lea    rsi,[rip+0x8b06e7]        # 2eeceb1 <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x651>
    0x263c7ca: xor    eax,eax
    0x263c7cc: mov    rdi,rbx
    0x263c7cf: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x263c7d4: mov    rax,rbx
    0x263c7d7: add    rsp,0x8
    0x263c7db: pop    rbx
    0x263c7dc: pop    r14
    0x263c7de: ret
    0x263c7df: mov    r14,rax
    0x263c7e2: mov    rdi,rbx
    0x263c7e5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x263c7ea: mov    rdi,r14
    0x263c7ed: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x263c7a0);
}

// XP2 pending 0x283b040
ClansManager::~ClansManager() {
    /* XP2 assembly
    0x283b040: push   rbx
    0x283b041: mov    rbx,rdi
    0x283b044: mov    rax,QWORD PTR [rip+0x12e69f5]        # 3b21a40 <vtable for GameCore::Barbarian::ClansManager+0x78d80>
    0x283b04b: add    rax,0x10
    0x283b04f: mov    QWORD PTR [rbx],rax
    0x283b052: lea    rdi,[rbx+0xe0]
    0x283b059: call   1ee7020 <eastl::vector<GameCore::Barbarian::UniqueUnitClaimData, eastl::allocator>::~vector()@plt>
    0x283b05e: lea    rdi,[rbx+0xd8]
    0x283b065: call   1ed2c30 <GameCore::ParentPtr<GameCore::Barbarian::Manager>::~ParentPtr()@plt>
    0x283b06a: lea    rdi,[rbx+0xc8]
    0x283b071: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283b076: lea    rdi,[rbx+0xb8]
    0x283b07d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283b082: lea    rdi,[rbx+0xa8]
    0x283b089: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283b08e: lea    rdi,[rbx+0x98]
    0x283b095: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283b09a: lea    rdi,[rbx+0x88]
    0x283b0a1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283b0a6: lea    rdi,[rbx+0x78]
    0x283b0aa: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283b0af: lea    rdi,[rbx+0x68]
    0x283b0b3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283b0b8: lea    rdi,[rbx+0x58]
    0x283b0bc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283b0c1: lea    rdi,[rbx+0x48]
    0x283b0c5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283b0ca: lea    rdi,[rbx+0x38]
    0x283b0ce: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283b0d3: lea    rdi,[rbx+0x28]
    0x283b0d7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283b0dc: lea    rdi,[rbx+0x18]
    0x283b0e0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283b0e5: add    rbx,0x8
    0x283b0e9: mov    rdi,rbx
    0x283b0ec: pop    rbx
    0x283b0ed: jmp    1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    */
    xp2::unimplemented(0x283b040);
}

// XP2 pending 0x283b160
GameCore::Barbarian::ClansManager & ClansManager::operator=(GameCore::Barbarian::ClansManager &&) {
    /* XP2 assembly
    0x283b160: push   r14
    0x283b162: push   rbx
    0x283b163: push   rax
    0x283b164: mov    r14,rsi
    0x283b167: mov    rbx,rdi
    0x283b16a: lea    rdi,[rbx+0x8]
    0x283b16e: lea    rsi,[r14+0x8]
    0x283b172: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x283b177: lea    rdi,[rbx+0x18]
    0x283b17b: lea    rsi,[r14+0x18]
    0x283b17f: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x283b184: lea    rdi,[rbx+0x28]
    0x283b188: lea    rsi,[r14+0x28]
    0x283b18c: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x283b191: lea    rdi,[rbx+0x38]
    0x283b195: lea    rsi,[r14+0x38]
    0x283b199: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x283b19e: lea    rdi,[rbx+0x48]
    0x283b1a2: lea    rsi,[r14+0x48]
    0x283b1a6: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x283b1ab: lea    rdi,[rbx+0x58]
    0x283b1af: lea    rsi,[r14+0x58]
    0x283b1b3: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x283b1b8: lea    rdi,[rbx+0x68]
    0x283b1bc: lea    rsi,[r14+0x68]
    0x283b1c0: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x283b1c5: lea    rdi,[rbx+0x78]
    0x283b1c9: lea    rsi,[r14+0x78]
    0x283b1cd: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x283b1d2: lea    rdi,[rbx+0x88]
    0x283b1d9: lea    rsi,[r14+0x88]
    0x283b1e0: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x283b1e5: lea    rdi,[rbx+0x98]
    0x283b1ec: lea    rsi,[r14+0x98]
    0x283b1f3: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x283b1f8: lea    rdi,[rbx+0xa8]
    0x283b1ff: lea    rsi,[r14+0xa8]
    0x283b206: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x283b20b: lea    rdi,[rbx+0xb8]
    0x283b212: lea    rsi,[r14+0xb8]
    0x283b219: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x283b21e: lea    rdi,[rbx+0xc8]
    0x283b225: lea    rsi,[r14+0xc8]
    0x283b22c: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x283b231: lea    rdi,[rbx+0xd8]
    0x283b238: lea    rsi,[r14+0xd8]
    0x283b23f: call   1f18f70 <GameCore::ParentPtr<GameCore::Barbarian::Manager>::operator=(GameCore::ParentPtr<GameCore::Barbarian::Manager> const&)@plt>
    0x283b244: lea    rdi,[rbx+0xe0]
    0x283b24b: lea    rsi,[r14+0xe0]
    0x283b252: call   1edbda0 <eastl::vector<GameCore::Barbarian::UniqueUnitClaimData, eastl::allocator>::operator=(eastl::vector<GameCore::Barbarian::UniqueUnitClaimData, eastl::allocator>&&)@plt>
    0x283b257: mov    rax,QWORD PTR [r14+0x100]
    0x283b25e: mov    QWORD PTR [rbx+0x100],rax
    0x283b265: mov    rax,rbx
    0x283b268: add    rsp,0x8
    0x283b26c: pop    rbx
    0x283b26d: pop    r14
    0x283b26f: ret
    */
    xp2::unimplemented(0x283b160);
}

} // namespace xp2::GameCore::Barbarian
