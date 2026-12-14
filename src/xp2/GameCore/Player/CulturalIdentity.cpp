#include "xp2/GameCore/Player/CulturalIdentity.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2a6c060
xp2::Type<"AutoVariableString"> CulturalIdentity::toString() const {
    /* XP2 assembly
    0x2a6c060: push   rbp
    0x2a6c061: push   r15
    0x2a6c063: push   r14
    0x2a6c065: push   r13
    0x2a6c067: push   r12
    0x2a6c069: push   rbx
    0x2a6c06a: sub    rsp,0x48
    0x2a6c06e: mov    rbp,rsi
    0x2a6c071: mov    rbx,rdi
    0x2a6c074: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a6c079: mov    esi,0x40
    0x2a6c07e: mov    rdi,rbx
    0x2a6c081: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a6c086: mov    eax,DWORD PTR [rbp+0xa8]
    0x2a6c08c: mov    DWORD PTR [rsp+0xc],eax
    0x2a6c090: lea    rdi,[rbp+0xc0]
    0x2a6c097: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2a6c09c: cvtss2sd xmm0,xmm0
    0x2a6c0a0: movsd  QWORD PTR [rsp+0x28],xmm0
    0x2a6c0a6: mov    r15d,DWORD PTR [rbp+0xd8]
    0x2a6c0ad: mov    r12d,DWORD PTR [rbp+0xf0]
    0x2a6c0b4: mov    r13d,DWORD PTR [rbp+0x108]
    0x2a6c0bb: mov    eax,DWORD PTR [rbp+0x120]
    0x2a6c0c1: mov    QWORD PTR [rsp+0x40],rax
    0x2a6c0c6: mov    eax,DWORD PTR [rbp+0x138]
    0x2a6c0cc: mov    QWORD PTR [rsp+0x38],rax
    0x2a6c0d1: mov    eax,DWORD PTR [rbp+0x150]
    0x2a6c0d7: mov    QWORD PTR [rsp+0x30],rax
    0x2a6c0dc: mov    r14d,DWORD PTR [rbp+0x168]
    0x2a6c0e3: lea    rdi,[rbp+0x180]
    0x2a6c0ea: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2a6c0ef: cvtss2sd xmm0,xmm0
    0x2a6c0f3: movsd  QWORD PTR [rsp+0x20],xmm0
    0x2a6c0f9: lea    rdi,[rbp+0x198]
    0x2a6c100: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2a6c105: cvtss2sd xmm0,xmm0
    0x2a6c109: movsd  QWORD PTR [rsp+0x18],xmm0
    0x2a6c10f: lea    rdi,[rbp+0x1b0]
    0x2a6c116: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2a6c11b: cvtss2sd xmm0,xmm0
    0x2a6c11f: movsd  QWORD PTR [rsp+0x10],xmm0
    0x2a6c125: lea    rdi,[rbp+0x1c8]
    0x2a6c12c: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2a6c131: cvtss2sd xmm4,xmm0
    0x2a6c135: mov    ebp,DWORD PTR [rbp+0x1e0]
    0x2a6c13b: sub    rsp,0x8
    0x2a6c13f: lea    rsi,[rip+0x4ebaba]        # 2f57c00 <Serialization::CurrentVersion+0x208>
    0x2a6c146: mov    al,0x5
    0x2a6c148: mov    rdi,rbx
    0x2a6c14b: mov    edx,DWORD PTR [rsp+0x14]
    0x2a6c14f: movsd  xmm0,QWORD PTR [rsp+0x30]
    0x2a6c155: mov    ecx,r15d
    0x2a6c158: mov    r8d,r12d
    0x2a6c15b: mov    r9d,r13d
    0x2a6c15e: movsd  xmm1,QWORD PTR [rsp+0x28]
    0x2a6c164: movsd  xmm2,QWORD PTR [rsp+0x20]
    0x2a6c16a: movsd  xmm3,QWORD PTR [rsp+0x18]
    0x2a6c170: push   rbp
    0x2a6c171: push   r14
    0x2a6c173: push   QWORD PTR [rsp+0x48]
    0x2a6c177: push   QWORD PTR [rsp+0x58]
    0x2a6c17b: push   QWORD PTR [rsp+0x68]
    0x2a6c17f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a6c184: add    rsp,0x30
    0x2a6c188: mov    rax,rbx
    0x2a6c18b: add    rsp,0x48
    0x2a6c18f: pop    rbx
    0x2a6c190: pop    r12
    0x2a6c192: pop    r13
    0x2a6c194: pop    r14
    0x2a6c196: pop    r15
    0x2a6c198: pop    rbp
    0x2a6c199: ret
    0x2a6c19a: mov    rbp,rax
    0x2a6c19d: mov    rdi,rbx
    0x2a6c1a0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a6c1a5: mov    rdi,rbp
    0x2a6c1a8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a6c060);
}

// XP2 pending 0x2b341e0
CulturalIdentity::~CulturalIdentity() {
    /* XP2 assembly
    0x2b341e0: push   rbx
    0x2b341e1: mov    rbx,rdi
    0x2b341e4: lea    rdi,[rbx+0x1e8]
    0x2b341eb: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2b341f0: lea    rdi,[rbx+0x1d0]
    0x2b341f7: call   1e5a370 <FAutoVariable<int, GameCore::Player::CulturalIdentity>::~FAutoVariable()@plt>
    0x2b341fc: lea    rdi,[rbx+0x1b8]
    0x2b34203: call   1e0f300 <FAutoVariable<FixedPointT<8u>, GameCore::Player::CulturalIdentity>::~FAutoVariable()@plt>
    0x2b34208: lea    rdi,[rbx+0x1a0]
    0x2b3420f: call   1e0f300 <FAutoVariable<FixedPointT<8u>, GameCore::Player::CulturalIdentity>::~FAutoVariable()@plt>
    0x2b34214: lea    rdi,[rbx+0x188]
    0x2b3421b: call   1e0f300 <FAutoVariable<FixedPointT<8u>, GameCore::Player::CulturalIdentity>::~FAutoVariable()@plt>
    0x2b34220: lea    rdi,[rbx+0x170]
    0x2b34227: call   1e0f300 <FAutoVariable<FixedPointT<8u>, GameCore::Player::CulturalIdentity>::~FAutoVariable()@plt>
    0x2b3422c: lea    rdi,[rbx+0x158]
    0x2b34233: call   1e5a370 <FAutoVariable<int, GameCore::Player::CulturalIdentity>::~FAutoVariable()@plt>
    0x2b34238: lea    rdi,[rbx+0x140]
    0x2b3423f: call   1e5a370 <FAutoVariable<int, GameCore::Player::CulturalIdentity>::~FAutoVariable()@plt>
    0x2b34244: lea    rdi,[rbx+0x128]
    0x2b3424b: call   1e5a370 <FAutoVariable<int, GameCore::Player::CulturalIdentity>::~FAutoVariable()@plt>
    0x2b34250: lea    rdi,[rbx+0x110]
    0x2b34257: call   1e5a370 <FAutoVariable<int, GameCore::Player::CulturalIdentity>::~FAutoVariable()@plt>
    0x2b3425c: lea    rdi,[rbx+0xf8]
    0x2b34263: call   1e5a370 <FAutoVariable<int, GameCore::Player::CulturalIdentity>::~FAutoVariable()@plt>
    0x2b34268: lea    rdi,[rbx+0xe0]
    0x2b3426f: call   1e5a370 <FAutoVariable<int, GameCore::Player::CulturalIdentity>::~FAutoVariable()@plt>
    0x2b34274: lea    rdi,[rbx+0xc8]
    0x2b3427b: call   1e5a370 <FAutoVariable<int, GameCore::Player::CulturalIdentity>::~FAutoVariable()@plt>
    0x2b34280: lea    rdi,[rbx+0xb0]
    0x2b34287: call   1e0f300 <FAutoVariable<FixedPointT<8u>, GameCore::Player::CulturalIdentity>::~FAutoVariable()@plt>
    0x2b3428c: lea    rdi,[rbx+0x98]
    0x2b34293: call   1e5a370 <FAutoVariable<int, GameCore::Player::CulturalIdentity>::~FAutoVariable()@plt>
    0x2b34298: mov    rdi,rbx
    0x2b3429b: pop    rbx
    0x2b3429c: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    xp2::unimplemented(0x2b341e0);
}

} // namespace xp2::GameCore::Player
