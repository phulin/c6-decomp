#include "xp2/GameCore/Trade/Route.hpp"

namespace xp2::GameCore::Trade {

// XP2 pending 0x2c117a0
Route::~Route() {
    /* XP2 assembly
    0x2c117a0: push   rbx
    0x2c117a1: mov    rbx,rdi
    0x2c117a4: lea    rdi,[rbx+0x48]
    0x2c117a8: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x2c117ad: add    rbx,0x28
    0x2c117b1: mov    rdi,rbx
    0x2c117b4: pop    rbx
    0x2c117b5: jmp    1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x2c117a0);
}

// XP2 pending 0x2c11a50
xp2::Type<"AutoVariableString"> Route::toString() const {
    /* XP2 assembly
    0x2c11a50: push   rbp
    0x2c11a51: push   r15
    0x2c11a53: push   r14
    0x2c11a55: push   r13
    0x2c11a57: push   r12
    0x2c11a59: push   rbx
    0x2c11a5a: sub    rsp,0x28
    0x2c11a5e: mov    rbp,rsi
    0x2c11a61: mov    r15,rdi
    0x2c11a64: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c11a69: mov    esi,0x100
    0x2c11a6e: mov    rdi,r15
    0x2c11a71: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c11a76: mov    eax,DWORD PTR [rbp+0x0]
    0x2c11a79: mov    DWORD PTR [rsp+0x14],eax
    0x2c11a7d: mov    eax,DWORD PTR [rbp+0x4]
    0x2c11a80: mov    DWORD PTR [rsp+0x10],eax
    0x2c11a84: lea    rbx,[rbp+0x8]
    0x2c11a88: mov    rdi,rbx
    0x2c11a8b: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2c11a90: mov    DWORD PTR [rsp+0xc],eax
    0x2c11a94: mov    rdi,rbx
    0x2c11a97: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2c11a9c: mov    r14d,eax
    0x2c11a9f: mov    eax,DWORD PTR [rbp+0x20]
    0x2c11aa2: mov    QWORD PTR [rsp+0x20],rax
    0x2c11aa7: mov    eax,DWORD PTR [rbp+0x24]
    0x2c11aaa: mov    QWORD PTR [rsp+0x18],rax
    0x2c11aaf: lea    rbx,[rbp+0x10]
    0x2c11ab3: mov    rdi,rbx
    0x2c11ab6: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2c11abb: mov    r13d,eax
    0x2c11abe: mov    rdi,rbx
    0x2c11ac1: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2c11ac6: mov    ebx,eax
    0x2c11ac8: add    rbp,0x18
    0x2c11acc: mov    rdi,rbp
    0x2c11acf: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2c11ad4: mov    r12d,eax
    0x2c11ad7: mov    rdi,rbp
    0x2c11ada: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2c11adf: mov    ebp,eax
    0x2c11ae1: lea    rsi,[rip+0x35ec48]        # 2f70730 <Serialization::CurrentVersion+0x4>
    0x2c11ae8: mov    eax,0x0
    0x2c11aed: mov    rdi,r15
    0x2c11af0: mov    edx,DWORD PTR [rsp+0x14]
    0x2c11af4: mov    ecx,DWORD PTR [rsp+0x10]
    0x2c11af8: mov    r8d,DWORD PTR [rsp+0xc]
    0x2c11afd: mov    r9d,r14d
    0x2c11b00: push   rbp
    0x2c11b01: push   r12
    0x2c11b03: push   rbx
    0x2c11b04: push   r13
    0x2c11b06: push   QWORD PTR [rsp+0x38]
    0x2c11b0a: push   QWORD PTR [rsp+0x48]
    0x2c11b0e: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c11b13: add    rsp,0x30
    0x2c11b17: mov    rax,r15
    0x2c11b1a: add    rsp,0x28
    0x2c11b1e: pop    rbx
    0x2c11b1f: pop    r12
    0x2c11b21: pop    r13
    0x2c11b23: pop    r14
    0x2c11b25: pop    r15
    0x2c11b27: pop    rbp
    0x2c11b28: ret
    0x2c11b29: mov    rbx,rax
    0x2c11b2c: mov    rdi,r15
    0x2c11b2f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c11b34: mov    rdi,rbx
    0x2c11b37: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c11a50);
}

// XP2 pending 0x2c11b40
String::Basic Route::toLogString() const {
    /* XP2 assembly
    0x2c11b40: push   rbp
    0x2c11b41: push   r15
    0x2c11b43: push   r14
    0x2c11b45: push   r13
    0x2c11b47: push   r12
    0x2c11b49: push   rbx
    0x2c11b4a: sub    rsp,0x18
    0x2c11b4e: mov    r15,rsi
    0x2c11b51: mov    r14,rdi
    0x2c11b54: lea    rbx,[rip+0x1eb1f7]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c11b5b: mov    rsi,rbx
    0x2c11b5e: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c11b63: lea    rdi,[rsp+0x8]
    0x2c11b68: mov    rsi,rbx
    0x2c11b6b: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c11b70: mov    edx,DWORD PTR [r15+0x20]
    0x2c11b74: mov    ecx,DWORD PTR [r15+0x24]
    0x2c11b78: lea    rsi,[rip+0x35eca6]        # 2f70825 <Serialization::CurrentVersion+0xf9>
    0x2c11b7f: xor    eax,eax
    0x2c11b81: mov    rdi,r14
    0x2c11b84: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2c11b89: lea    rsi,[rip+0x35eca7]        # 2f70837 <Serialization::CurrentVersion+0x10b>
    0x2c11b90: mov    rdi,r14
    0x2c11b93: call   1e9bda0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Append(char const*)@plt>
    0x2c11b98: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2c11b9d: mov    rdi,rax
    0x2c11ba0: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x2c11ba5: mov    r12d,eax
    0x2c11ba8: test   r12d,r12d
    0x2c11bab: je     2c11bfd
    0x2c11bad: xor    ebx,ebx
    0x2c11baf: lea    rbp,[rsp+0x10]
    0x2c11bb4: lea    r13,[rsp+0x8]
    0x2c11bb9: nop    DWORD PTR [rax+0x0]
    0x2c11bc0: mov    rdi,rbp
    0x2c11bc3: mov    rsi,r15
    0x2c11bc6: mov    edx,ebx
    0x2c11bc8: call   1f6c3b0 <GameCore::Trade::Route::GetOriginYieldAmount(GameCore::YieldTypes) const@plt>
    0x2c11bcd: mov    rdi,rbp
    0x2c11bd0: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2c11bd5: cvtss2sd xmm0,xmm0
    0x2c11bd9: mov    al,0x1
    0x2c11bdb: mov    rdi,r13
    0x2c11bde: lea    rsi,[rip+0x223608]        # 2e351ed <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x1cd>
    0x2c11be5: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2c11bea: mov    rdi,r14
    0x2c11bed: mov    rsi,r13
    0x2c11bf0: call   1eb3bd0 <void String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Append<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2c11bf5: add    ebx,0x1
    0x2c11bf8: cmp    ebx,r12d
    0x2c11bfb: jb     2c11bc0
    0x2c11bfd: lea    rsi,[rip+0x35ec42]        # 2f70846 <Serialization::CurrentVersion+0x11a>
    0x2c11c04: mov    rdi,r14
    0x2c11c07: call   1e9bda0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Append(char const*)@plt>
    0x2c11c0c: test   r12d,r12d
    0x2c11c0f: je     2c11c5d
    0x2c11c11: xor    ebx,ebx
    0x2c11c13: lea    rbp,[rsp+0x10]
    0x2c11c18: lea    r13,[rsp+0x8]
    0x2c11c1d: nop    DWORD PTR [rax]
    0x2c11c20: mov    rdi,rbp
    0x2c11c23: mov    rsi,r15
    0x2c11c26: mov    edx,ebx
    0x2c11c28: call   1e61cd0 <GameCore::Trade::Route::GetDestinationYieldAmount(GameCore::YieldTypes) const@plt>
    0x2c11c2d: mov    rdi,rbp
    0x2c11c30: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2c11c35: cvtss2sd xmm0,xmm0
    0x2c11c39: mov    al,0x1
    0x2c11c3b: mov    rdi,r13
    0x2c11c3e: lea    rsi,[rip+0x2235a8]        # 2e351ed <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x1cd>
    0x2c11c45: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2c11c4a: mov    rdi,r14
    0x2c11c4d: mov    rsi,r13
    0x2c11c50: call   1eb3bd0 <void String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Append<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2c11c55: add    ebx,0x1
    0x2c11c58: cmp    ebx,r12d
    0x2c11c5b: jb     2c11c20
    0x2c11c5d: lea    rdi,[rsp+0x8]
    0x2c11c62: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c11c67: mov    rax,r14
    0x2c11c6a: add    rsp,0x18
    0x2c11c6e: pop    rbx
    0x2c11c6f: pop    r12
    0x2c11c71: pop    r13
    0x2c11c73: pop    r14
    0x2c11c75: pop    r15
    0x2c11c77: pop    rbp
    0x2c11c78: ret
    0x2c11c79: mov    rbx,rax
    0x2c11c7c: jmp    2c11c95
    0x2c11c7e: jmp    2c11c88
    0x2c11c80: jmp    2c11c88
    0x2c11c82: jmp    2c11c88
    0x2c11c84: jmp    2c11c88
    0x2c11c86: jmp    2c11c88
    0x2c11c88: mov    rbx,rax
    0x2c11c8b: lea    rdi,[rsp+0x8]
    0x2c11c90: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c11c95: mov    rdi,r14
    0x2c11c98: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c11c9d: mov    rdi,rbx
    0x2c11ca0: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c11b40);
}

} // namespace xp2::GameCore::Trade
