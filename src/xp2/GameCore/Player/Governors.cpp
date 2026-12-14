#include "xp2/GameCore/Player/Governors.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x242bd00
void Governors::SetTargetGovernor(GameCore::GovernorTypes eGovernor) {
    /* XP2 assembly
    0x242bd00: push   rax
    0x242bd01: mov    DWORD PTR [rsp+0x4],esi
    0x242bd05: add    rdi,0x150
    0x242bd0c: lea    rsi,[rsp+0x4]
    0x242bd11: call   1e86560 <void CopyAssignment<GameCore::GovernorTypes, FAutoVariable<GameCore::GovernorTypes, GameCore::Player::Governors> >(FAutoVariable<GameCore::GovernorTypes, GameCore::Player::Governors>&, GameCore::GovernorTypes const&)@plt>
    0x242bd16: pop    rax
    0x242bd17: ret
    */
    xp2::unimplemented(0x242bd00);
}

// XP2 pending 0x242bd30
void Governors::ChangeDiplomaticFavor(int iDelta) {
    /* XP2 assembly
    0x242bd30: push   rax
    0x242bd31: add    esi,DWORD PTR [rdi+0x178]
    0x242bd37: add    rdi,0x168
    0x242bd3e: mov    DWORD PTR [rsp+0x4],esi
    0x242bd42: lea    rsi,[rsp+0x4]
    0x242bd47: call   1e97fd0 <FAutoVariable<int, GameCore::Player::Governors>::operator=(int&&)@plt>
    0x242bd4c: pop    rax
    0x242bd4d: ret
    */
    xp2::unimplemented(0x242bd30);
}

// XP2 pending 0x2b09560
GameCore::Player::Governors * Governors::Create() {
    /* XP2 assembly
    0x2b09560: push   rbp
    0x2b09561: push   r14
    0x2b09563: push   rbx
    0x2b09564: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2b09569: mov    ebp,eax
    0x2b0956b: lea    rdx,[rip+0x457df2]        # 2f61364 <RecycledIDContainerVersion_Current+0x4>
    0x2b09572: mov    edi,0x180
    0x2b09577: mov    ecx,0x7f
    0x2b0957c: mov    r8d,0x33
    0x2b09582: xor    r9d,r9d
    0x2b09585: mov    esi,ebp
    0x2b09587: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2b0958c: mov    rbx,rax
    0x2b0958f: mov    rdi,rbx
    0x2b09592: call   1f26040 <GameCore::Player::Governors::Governors()@plt>
    0x2b09597: mov    rax,rbx
    0x2b0959a: pop    rbx
    0x2b0959b: pop    r14
    0x2b0959d: pop    rbp
    0x2b0959e: ret
    0x2b0959f: mov    r14,rax
    0x2b095a2: lea    rdx,[rip+0x457dbb]        # 2f61364 <RecycledIDContainerVersion_Current+0x4>
    0x2b095a9: mov    ecx,0x7f
    0x2b095ae: mov    r8d,0x33
    0x2b095b4: xor    r9d,r9d
    0x2b095b7: mov    rdi,rbx
    0x2b095ba: mov    esi,ebp
    0x2b095bc: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2b095c1: mov    rdi,r14
    0x2b095c4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b09560);
}

// XP2 pending 0x2b095d0
Governors::Governors() {
    /* XP2 assembly
    0x2b095d0: push   rbp
    0x2b095d1: push   r15
    0x2b095d3: push   r14
    0x2b095d5: push   r13
    0x2b095d7: push   r12
    0x2b095d9: push   rbx
    0x2b095da: sub    rsp,0x48
    0x2b095de: mov    rbx,rdi
    0x2b095e1: call   1ea9d10 <GameCore::Player::Component::IInstance::IInstance()@plt>
    0x2b095e6: mov    rax,QWORD PTR [rip+0xffe193]        # 3b07780 <vtable for GameCore::Player::Governors+0x2c0d0>
    0x2b095ed: add    rax,0x10
    0x2b095f1: mov    QWORD PTR [rbx],rax
    0x2b095f4: mov    DWORD PTR [rbx+0x14],0x0
    0x2b095fb: lea    r14,[rbx+0x18]
    0x2b095ff: mov    rdi,r14
    0x2b09602: call   1e51fc0 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::RecycledIDContainer()@plt>
    0x2b09607: lea    rdi,[rbx+0x68]
    0x2b0960b: mov    QWORD PTR [rsp+0x38],rdi
    0x2b09610: call   1efd710 <GameCore::ParentPtr<GameCore::Player::Instance>::ParentPtr()@plt>
    0x2b09615: lea    rsi,[rip+0x457d94]        # 2f613b0 <RecycledIDContainerVersion_Current+0x50>
    0x2b0961c: lea    rdi,[rsp+0x10]
    0x2b09621: mov    QWORD PTR [rsp+0x40],r14
    0x2b09626: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2b0962b: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x2b09630: lea    r12,[rbx+0x70]
    0x2b09634: lea    rdx,[rsp+0x10]
    0x2b09639: mov    rdi,r12
    0x2b0963c: mov    rsi,rbx
    0x2b0963f: mov    rcx,rax
    0x2b09642: call   1e6d2f0 <FAutoArchiveClassContainer<GameCore::Player::Governors>::FAutoArchiveClassContainer(GameCore::Player::Governors&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x2b09647: lea    rdi,[rsp+0x10]
    0x2b0964c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b09651: lea    rsi,[rip+0x457d6a]        # 2f613c2 <RecycledIDContainerVersion_Current+0x62>
    0x2b09658: lea    rdi,[rsp+0x10]
    0x2b0965d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2b09662: lea    rbp,[rbx+0x108]
    0x2b09669: mov    DWORD PTR [rsp+0xc],0x0
    0x2b09671: lea    rsi,[rsp+0x10]
    0x2b09676: lea    rcx,[rsp+0xc]
    0x2b0967b: xor    r8d,r8d
    0x2b0967e: mov    rdi,rbp
    0x2b09681: mov    rdx,r12
    0x2b09684: call   1f4f370 <FAutoVariable<int, GameCore::Player::Governors>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2b09689: lea    rdi,[rsp+0x10]
    0x2b0968e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b09693: lea    rsi,[rip+0x457d3a]        # 2f613d4 <RecycledIDContainerVersion_Current+0x74>
    0x2b0969a: lea    rdi,[rsp+0x10]
    0x2b0969f: mov    QWORD PTR [rsp+0x30],rbp
    0x2b096a4: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2b096a9: lea    r13,[rbx+0x120]
    0x2b096b0: mov    DWORD PTR [rsp+0xc],0x0
    0x2b096b8: lea    rsi,[rsp+0x10]
    0x2b096bd: lea    rcx,[rsp+0xc]
    0x2b096c2: xor    r8d,r8d
    0x2b096c5: mov    rdi,r13
    0x2b096c8: mov    rdx,r12
    0x2b096cb: call   1f4f370 <FAutoVariable<int, GameCore::Player::Governors>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2b096d0: lea    rdi,[rsp+0x10]
    0x2b096d5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b096da: lea    rsi,[rip+0x457d0e]        # 2f613ef <RecycledIDContainerVersion_Current+0x8f>
    0x2b096e1: lea    rdi,[rsp+0x10]
    0x2b096e6: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2b096eb: lea    r14,[rbx+0x138]
    0x2b096f2: mov    BYTE PTR [rsp+0xc],0x0
    0x2b096f7: lea    rsi,[rsp+0x10]
    0x2b096fc: lea    rcx,[rsp+0xc]
    0x2b09701: xor    r8d,r8d
    0x2b09704: mov    rdi,r14
    0x2b09707: mov    rdx,r12
    0x2b0970a: call   1f07670 <FAutoVariable<bool, GameCore::Player::Governors>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x2b0970f: lea    rdi,[rsp+0x10]
    0x2b09714: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b09719: lea    rsi,[rip+0x457ce2]        # 2f61402 <RecycledIDContainerVersion_Current+0xa2>
    0x2b09720: lea    rdi,[rsp+0x10]
    0x2b09725: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2b0972a: lea    r15,[rbx+0x150]
    0x2b09731: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x2b09739: lea    rsi,[rsp+0x10]
    0x2b0973e: lea    rcx,[rsp+0xc]
    0x2b09743: xor    r8d,r8d
    0x2b09746: mov    rdi,r15
    0x2b09749: mov    rdx,r12
    0x2b0974c: call   1e0c380 <FAutoVariable<GameCore::GovernorTypes, GameCore::Player::Governors>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::GovernorTypes&&, bool)@plt>
    0x2b09751: lea    rdi,[rsp+0x10]
    0x2b09756: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b0975b: lea    rsi,[rip+0x457cb3]        # 2f61415 <RecycledIDContainerVersion_Current+0xb5>
    0x2b09762: lea    rdi,[rsp+0x10]
    0x2b09767: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2b0976c: lea    rdi,[rbx+0x168]
    0x2b09773: mov    DWORD PTR [rsp+0xc],0x0
    0x2b0977b: lea    rsi,[rsp+0x10]
    0x2b09780: lea    rcx,[rsp+0xc]
    0x2b09785: xor    r8d,r8d
    0x2b09788: mov    rdx,r12
    0x2b0978b: call   1f4f370 <FAutoVariable<int, GameCore::Player::Governors>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2b09790: lea    rdi,[rsp+0x10]
    0x2b09795: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b0979a: add    rsp,0x48
    0x2b0979e: pop    rbx
    0x2b0979f: pop    r12
    0x2b097a1: pop    r13
    0x2b097a3: pop    r14
    0x2b097a5: pop    r15
    0x2b097a7: pop    rbp
    0x2b097a8: ret
    0x2b097a9: mov    rbp,rax
    0x2b097ac: lea    rdi,[rsp+0x10]
    0x2b097b1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b097b6: jmp    2b097bb
    0x2b097b8: mov    rbp,rax
    0x2b097bb: mov    rdi,r15
    0x2b097be: call   1e5cae0 <FAutoVariable<GameCore::GovernorTypes, GameCore::Player::Governors>::~FAutoVariable()@plt>
    0x2b097c3: jmp    2b097d7
    0x2b097c5: mov    rbp,rax
    0x2b097c8: lea    rdi,[rsp+0x10]
    0x2b097cd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b097d2: jmp    2b097d7
    0x2b097d4: mov    rbp,rax
    0x2b097d7: mov    rdi,r14
    0x2b097da: call   1ecf2a0 <FAutoVariable<bool, GameCore::Player::Governors>::~FAutoVariable()@plt>
    0x2b097df: jmp    2b097f3
    0x2b097e1: mov    rbp,rax
    0x2b097e4: lea    rdi,[rsp+0x10]
    0x2b097e9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b097ee: jmp    2b097f3
    0x2b097f0: mov    rbp,rax
    0x2b097f3: mov    rdi,r13
    0x2b097f6: call   1e714e0 <FAutoVariable<int, GameCore::Player::Governors>::~FAutoVariable()@plt>
    0x2b097fb: mov    rdi,QWORD PTR [rsp+0x30]
    0x2b09800: call   1e714e0 <FAutoVariable<int, GameCore::Player::Governors>::~FAutoVariable()@plt>
    0x2b09805: mov    rdi,r12
    0x2b09808: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2b0980d: mov    rdi,QWORD PTR [rsp+0x38]
    0x2b09812: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2b09817: mov    rdi,QWORD PTR [rsp+0x40]
    0x2b0981c: call   1e84ac0 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::~RecycledIDContainer()@plt>
    0x2b09821: mov    rdi,rbx
    0x2b09824: call   1e51380 <GameCore::Player::Component::IInstance::~IInstance()@plt>
    0x2b09829: mov    rdi,rbp
    0x2b0982c: call   1f76d40 <_Unwind_Resume@plt>
    0x2b09831: mov    rbp,rax
    0x2b09834: lea    rdi,[rsp+0x10]
    0x2b09839: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b0983e: jmp    2b097fb
    0x2b09840: mov    rbp,rax
    0x2b09843: jmp    2b097fb
    0x2b09845: mov    rbp,rax
    0x2b09848: lea    rdi,[rsp+0x10]
    0x2b0984d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b09852: jmp    2b09805
    0x2b09854: mov    rbp,rax
    0x2b09857: jmp    2b09805
    0x2b09859: mov    rbp,rax
    0x2b0985c: jmp    2b0980d
    0x2b0985e: mov    rbp,rax
    0x2b09861: jmp    2b09821
    0x2b09863: mov    rbp,rax
    0x2b09866: lea    rdi,[rsp+0x10]
    0x2b0986b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b09870: jmp    2b0980d
    */
    xp2::unimplemented(0x2b095d0);
}

// XP2 pending 0x2b09880
// XP2 pending 0x2b09900
Governors::~Governors() {
    /* XP2 assembly
    0x2b09880: push   rbx
    0x2b09881: mov    rbx,rdi
    0x2b09884: mov    rax,QWORD PTR [rip+0xffdef5]        # 3b07780 <vtable for GameCore::Player::Governors+0x2c0d0>
    0x2b0988b: add    rax,0x10
    0x2b0988f: mov    QWORD PTR [rbx],rax
    0x2b09892: lea    rdi,[rbx+0x168]
    0x2b09899: call   1e714e0 <FAutoVariable<int, GameCore::Player::Governors>::~FAutoVariable()@plt>
    0x2b0989e: lea    rdi,[rbx+0x150]
    0x2b098a5: call   1e5cae0 <FAutoVariable<GameCore::GovernorTypes, GameCore::Player::Governors>::~FAutoVariable()@plt>
    0x2b098aa: lea    rdi,[rbx+0x138]
    0x2b098b1: call   1ecf2a0 <FAutoVariable<bool, GameCore::Player::Governors>::~FAutoVariable()@plt>
    0x2b098b6: lea    rdi,[rbx+0x120]
    0x2b098bd: call   1e714e0 <FAutoVariable<int, GameCore::Player::Governors>::~FAutoVariable()@plt>
    0x2b098c2: lea    rdi,[rbx+0x108]
    0x2b098c9: call   1e714e0 <FAutoVariable<int, GameCore::Player::Governors>::~FAutoVariable()@plt>
    0x2b098ce: lea    rdi,[rbx+0x70]
    0x2b098d2: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2b098d7: lea    rdi,[rbx+0x68]
    0x2b098db: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2b098e0: lea    rdi,[rbx+0x18]
    0x2b098e4: call   1e84ac0 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::~RecycledIDContainer()@plt>
    0x2b098e9: mov    rdi,rbx
    0x2b098ec: pop    rbx
    0x2b098ed: jmp    1e51380 <GameCore::Player::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2b09900: push   rbx
    0x2b09901: mov    rbx,rdi
    0x2b09904: call   1efcbe0 <GameCore::Player::Governors::~Governors()@plt>
    0x2b09909: mov    rdi,rbx
    0x2b0990c: pop    rbx
    0x2b0990d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2b09880);
}

// XP2 pending 0x2b0ae20
void Governors::HandleLogging(String::Basic sEventType, GameCore::Governor::Instance * pkGovernor, GameCore::City::Instance * pkCity) {
    /* XP2 assembly
    0x2b0ae20: push   rbp
    0x2b0ae21: push   r15
    0x2b0ae23: push   r14
    0x2b0ae25: push   r13
    0x2b0ae27: push   r12
    0x2b0ae29: push   rbx
    0x2b0ae2a: sub    rsp,0x28
    0x2b0ae2e: mov    rbp,rcx
    0x2b0ae31: mov    r14,rdx
    0x2b0ae34: mov    r13,rsi
    0x2b0ae37: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2b0ae3c: mov    rcx,QWORD PTR [rax]
    0x2b0ae3f: mov    esi,0x6599adae
    0x2b0ae44: mov    rdi,rax
    0x2b0ae47: call   QWORD PTR [rcx+0x48]
    0x2b0ae4a: mov    rbx,rax
    0x2b0ae4d: test   rbx,rbx
    0x2b0ae50: je     2b0af12
    0x2b0ae56: mov    rax,QWORD PTR [rbx]
    0x2b0ae59: mov    rdi,rbx
    0x2b0ae5c: call   QWORD PTR [rax+0x38]
    0x2b0ae5f: test   al,al
    0x2b0ae61: je     2b0af12
    0x2b0ae67: test   rbp,rbp
    0x2b0ae6a: je     2b0ae78
    0x2b0ae6c: mov    rax,QWORD PTR [rbp+0x0]
    0x2b0ae70: mov    rdi,rbp
    0x2b0ae73: call   QWORD PTR [rax+0x30]
    0x2b0ae76: jmp    2b0ae7f
    0x2b0ae78: lea    rax,[rip+0x456817]        # 2f61696 <RecycledIDContainerVersion_Current+0x336>
    0x2b0ae7f: mov    QWORD PTR [rsp+0x10],rax
    0x2b0ae84: mov    rax,QWORD PTR [rbx]
    0x2b0ae87: mov    rax,QWORD PTR [rax+0x10]
    0x2b0ae8b: mov    QWORD PTR [rsp+0x20],rax
    0x2b0ae90: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2b0ae95: mov    rdi,rax
    0x2b0ae98: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2b0ae9d: mov    r12d,eax
    0x2b0aea0: mov    rdi,r13
    0x2b0aea3: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2b0aea8: mov    r13,rax
    0x2b0aeab: lea    rbp,[rsp+0x18]
    0x2b0aeb0: mov    rdi,rbp
    0x2b0aeb3: mov    rsi,r14
    0x2b0aeb6: call   1f3e150 <GameCore::Governor::Instance::GetName() const@plt>
    0x2b0aebb: mov    rdi,rbp
    0x2b0aebe: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2b0aec3: mov    r15,rax
    0x2b0aec6: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2b0aecb: mov    rbp,rax
    0x2b0aece: mov    rdi,r14
    0x2b0aed1: call   1e1e550 <GameCore::Governor::Instance::GetOwner() const@plt>
    0x2b0aed6: mov    rdi,rbp
    0x2b0aed9: mov    esi,eax
    0x2b0aedb: call   1ee6e10 <GameCore::Player::Manager::GetCivilizationName(GameCore::PlayerTypes) const@plt>
    0x2b0aee0: mov    rbp,rax
    0x2b0aee3: mov    rax,QWORD PTR [rsp+0x10]
    0x2b0aee8: mov    QWORD PTR [rsp],rax
    0x2b0aeec: lea    rsi,[rip+0x2f1d88]        # 2dfcc7b <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x4ab>
    0x2b0aef3: xor    eax,eax
    0x2b0aef5: mov    rdi,rbx
    0x2b0aef8: mov    edx,r12d
    0x2b0aefb: mov    rcx,r13
    0x2b0aefe: mov    r8,r15
    0x2b0af01: mov    r9,rbp
    0x2b0af04: call   QWORD PTR [rsp+0x20]
    0x2b0af08: lea    rdi,[rsp+0x18]
    0x2b0af0d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2b0af12: add    rsp,0x28
    0x2b0af16: pop    rbx
    0x2b0af17: pop    r12
    0x2b0af19: pop    r13
    0x2b0af1b: pop    r14
    0x2b0af1d: pop    r15
    0x2b0af1f: pop    rbp
    0x2b0af20: ret
    0x2b0af21: mov    rbx,rax
    0x2b0af24: lea    rdi,[rsp+0x18]
    0x2b0af29: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2b0af2e: mov    rdi,rbx
    0x2b0af31: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b0ae20);
}

// XP2 pending 0x2b0b100
const bool Governors::CanEverEarnPromotion(GameCore::GovernorTypes eGovernor, GameCore::GovernorPromotionTypes ePromotion) const {
    /* XP2 assembly
    0x2b0b100: push   rbp
    0x2b0b101: push   r14
    0x2b0b103: push   rbx
    0x2b0b104: mov    ebx,edx
    0x2b0b106: mov    r14d,esi
    0x2b0b109: xor    eax,eax
    0x2b0b10b: cmp    r14d,0xffffffff
    0x2b0b10f: je     2b0b16c
    0x2b0b111: cmp    ebx,0xffffffff
    0x2b0b114: je     2b0b16c
    0x2b0b116: call   1e47910 <GameCore::Definitions::GetGovernorPromotionDefinitions()@plt>
    0x2b0b11b: mov    rdi,rax
    0x2b0b11e: mov    esi,ebx
    0x2b0b120: call   1f1e470 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::At(unsigned int) const@plt>
    0x2b0b125: mov    rdi,rax
    0x2b0b128: call   1f499b0 <GameCore::Definition::GovernorPromotion::GetGovernorCollection() const@plt>
    0x2b0b12d: mov    rbp,rax
    0x2b0b130: mov    rdi,rbp
    0x2b0b133: call   1ed9aa0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Governor>::begin() const@plt>
    0x2b0b138: mov    rbx,rax
    0x2b0b13b: mov    rdi,rbp
    0x2b0b13e: call   1f641e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Governor>::end() const@plt>
    0x2b0b143: mov    rbp,rax
    0x2b0b146: cmp    rbx,rbp
    0x2b0b149: je     2b0b166
    0x2b0b14b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2b0b150: mov    rdi,QWORD PTR [rbx]
    0x2b0b153: call   1f3e4f0 <GameCore::Definition::Governor::GetCollectionIndex() const@plt>
    0x2b0b158: cmp    eax,r14d
    0x2b0b15b: je     2b0b16a
    0x2b0b15d: add    rbx,0x8
    0x2b0b161: cmp    rbp,rbx
    0x2b0b164: jne    2b0b150
    0x2b0b166: xor    eax,eax
    0x2b0b168: jmp    2b0b16c
    0x2b0b16a: mov    al,0x1
    0x2b0b16c: pop    rbx
    0x2b0b16d: pop    r14
    0x2b0b16f: pop    rbp
    0x2b0b170: ret
    */
    xp2::unimplemented(0x2b0b100);
}

// XP2 pending 0x2b0c910
bool Governors::IsGovernorEstablished(GameCore::Governor::Instance * pkGovernor) {
    /* XP2 assembly
    0x2b0c910: test   rsi,rsi
    0x2b0c913: je     2b0c91d
    0x2b0c915: mov    rdi,rsi
    0x2b0c918: jmp    1e0e080 <GameCore::Governor::Instance::IsEstablished() const@plt>
    0x2b0c91d: xor    eax,eax
    0x2b0c91f: ret
    */
    xp2::unimplemented(0x2b0c910);
}

// XP2 pending 0x2b0ccb0
xp2::Type<"AutoVariableString"> Governors::toString() const {
    /* XP2 assembly
    0x2b0ccb0: push   rbx
    0x2b0ccb1: mov    rbx,rdi
    0x2b0ccb4: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2b0ccb9: mov    rax,rbx
    0x2b0ccbc: pop    rbx
    0x2b0ccbd: ret
    */
    xp2::unimplemented(0x2b0ccb0);
}

} // namespace xp2::GameCore::Player
