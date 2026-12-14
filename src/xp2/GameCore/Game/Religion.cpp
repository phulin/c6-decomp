#include "xp2/GameCore/Game/Religion.hpp"

namespace xp2::GameCore::Game {

// XP2 pending 0x2a15cf0
GameCore::Game::Religion * Religion::CreateComponent() {
    /* XP2 assembly
    0x2a15cf0: push   rbp
    0x2a15cf1: push   r14
    0x2a15cf3: push   rbx
    0x2a15cf4: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2a15cf9: mov    ebp,eax
    0x2a15cfb: lea    rdx,[rip+0x53d0c2]        # 2f52dc4 <typeinfo name for GameCore::Game::Religion+0x114>
    0x2a15d02: mov    edi,0x110
    0x2a15d07: mov    ecx,0xfc
    0x2a15d0c: mov    r8d,0x33
    0x2a15d12: xor    r9d,r9d
    0x2a15d15: mov    esi,ebp
    0x2a15d17: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2a15d1c: mov    rbx,rax
    0x2a15d1f: mov    rdi,rbx
    0x2a15d22: call   1e02170 <GameCore::Game::Religion::Religion()@plt>
    0x2a15d27: mov    rax,rbx
    0x2a15d2a: pop    rbx
    0x2a15d2b: pop    r14
    0x2a15d2d: pop    rbp
    0x2a15d2e: ret
    0x2a15d2f: mov    r14,rax
    0x2a15d32: lea    rdx,[rip+0x53d08b]        # 2f52dc4 <typeinfo name for GameCore::Game::Religion+0x114>
    0x2a15d39: mov    ecx,0xfc
    0x2a15d3e: mov    r8d,0x33
    0x2a15d44: xor    r9d,r9d
    0x2a15d47: mov    rdi,rbx
    0x2a15d4a: mov    esi,ebp
    0x2a15d4c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2a15d51: mov    rdi,r14
    0x2a15d54: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a15cf0);
}

// XP2 pending 0x2a15f30
// XP2 pending 0x2a15f80
Religion::~Religion() {
    /* XP2 assembly
    0x2a15f30: push   rbx
    0x2a15f31: mov    rbx,rdi
    0x2a15f34: mov    rax,QWORD PTR [rip+0x10f366d]        # 3b095a8 <vtable for GameCore::Game::Religion+0x35ee8>
    0x2a15f3b: add    rax,0x10
    0x2a15f3f: mov    QWORD PTR [rbx],rax
    0x2a15f42: lea    rdi,[rbx+0xf8]
    0x2a15f49: call   1f9cea0 <FAutoVariable<int, GameCore::Game::Religion>::~FAutoVariable()@plt>
    0x2a15f4e: lea    rdi,[rbx+0xe0]
    0x2a15f55: call   1f9cea0 <FAutoVariable<int, GameCore::Game::Religion>::~FAutoVariable()@plt>
    0x2a15f5a: lea    rdi,[rbx+0xb0]
    0x2a15f61: call   1e44f40 <FAutoVariable<eastl::vector<GameCore::Game::ReligionData, eastl::allocator>, GameCore::Game::Religion>::~FAutoVariable()@plt>
    0x2a15f66: lea    rdi,[rbx+0x18]
    0x2a15f6a: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2a15f6f: mov    rdi,rbx
    0x2a15f72: pop    rbx
    0x2a15f73: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2a15f80: push   rbx
    0x2a15f81: mov    rbx,rdi
    0x2a15f84: call   1f58c10 <GameCore::Game::Religion::~Religion()@plt>
    0x2a15f89: mov    rdi,rbx
    0x2a15f8c: pop    rbx
    0x2a15f8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2a15f30);
}

// XP2 pending 0x2a16e70
bool Religion::HasBeenFounded(GameCore::ReligionTypes eReligion) const {
    /* XP2 assembly
    0x2a16e70: push   rbp
    0x2a16e71: push   r14
    0x2a16e73: push   rbx
    0x2a16e74: mov    r14d,esi
    0x2a16e77: mov    rbx,rdi
    0x2a16e7a: add    rbx,0xc0
    0x2a16e81: mov    rdi,rbx
    0x2a16e84: call   1f267e0 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::begin() const@plt>
    0x2a16e89: mov    rbp,rax
    0x2a16e8c: mov    rdi,rbx
    0x2a16e8f: call   1ebba80 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::end() const@plt>
    0x2a16e94: cmp    rbp,rax
    0x2a16e97: je     2a16eba
    0x2a16e99: nop    DWORD PTR [rax+0x0]
    0x2a16ea0: cmp    DWORD PTR [rbp+0x0],r14d
    0x2a16ea4: je     2a16ebe
    0x2a16ea6: add    rbp,0x90
    0x2a16ead: mov    rdi,rbx
    0x2a16eb0: call   1ebba80 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::end() const@plt>
    0x2a16eb5: cmp    rbp,rax
    0x2a16eb8: jne    2a16ea0
    0x2a16eba: xor    eax,eax
    0x2a16ebc: jmp    2a16ec0
    0x2a16ebe: mov    al,0x1
    0x2a16ec0: pop    rbx
    0x2a16ec1: pop    r14
    0x2a16ec3: pop    rbp
    0x2a16ec4: ret
    */
    xp2::unimplemented(0x2a16e70);
}

// XP2 pending 0x2a170a0
bool Religion::IsTooManyForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const {
    /* XP2 assembly
    0x2a170a0: push   rbp
    0x2a170a1: push   r15
    0x2a170a3: push   r14
    0x2a170a5: push   rbx
    0x2a170a6: push   rax
    0x2a170a7: mov    r15d,edx
    0x2a170aa: mov    ebp,esi
    0x2a170ac: mov    rbx,rdi
    0x2a170af: call   1ee9740 <GameCore::Definitions::GetBeliefClassDefinitions()@plt>
    0x2a170b4: mov    r14,rax
    0x2a170b7: call   1ea46f0 <GameCore::Definitions::GetBeliefDefinitions()@plt>
    0x2a170bc: mov    rdi,rax
    0x2a170bf: mov    esi,ebp
    0x2a170c1: call   1e1f5e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::At(unsigned int) const@plt>
    0x2a170c6: mov    rbp,rax
    0x2a170c9: test   rbp,rbp
    0x2a170cc: je     2a1710e
    0x2a170ce: mov    rdi,rbp
    0x2a170d1: call   1f5fb40 <GameCore::Definition::Belief::GetBeliefClassTypeHash() const@plt>
    0x2a170d6: mov    rdi,rbx
    0x2a170d9: mov    esi,eax
    0x2a170db: mov    edx,r15d
    0x2a170de: call   1f85050 <GameCore::Game::Religion::GetNumBeliefsOfClass(unsigned int, GameCore::ReligionTypes) const@plt>
    0x2a170e3: mov    ebx,eax
    0x2a170e5: mov    rdi,rbp
    0x2a170e8: call   1f16030 <GameCore::Definition::Belief::GetBeliefClassTypeReference() const@plt>
    0x2a170ed: mov    rdi,rax
    0x2a170f0: call   1e347d0 <GameCore::Definition::BeliefClass::GetCollectionIndex() const@plt>
    0x2a170f5: mov    rdi,r14
    0x2a170f8: mov    esi,eax
    0x2a170fa: call   1efe260 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>::At(unsigned int) const@plt>
    0x2a170ff: mov    rdi,rax
    0x2a17102: call   1f06c90 <GameCore::Definition::BeliefClass::GetMaxInReligion() const@plt>
    0x2a17107: cmp    ebx,eax
    0x2a17109: setge  al
    0x2a1710c: jmp    2a17110
    0x2a1710e: xor    eax,eax
    0x2a17110: add    rsp,0x8
    0x2a17114: pop    rbx
    0x2a17115: pop    r14
    0x2a17117: pop    r15
    0x2a17119: pop    rbp
    0x2a1711a: ret
    */
    xp2::unimplemented(0x2a170a0);
}

// XP2 pending 0x2a17120
int Religion::GetNumBeliefsOfClass(unsigned int uiClassHash, GameCore::ReligionTypes eReligion) const {
    /* XP2 assembly
    0x2a17120: push   rbp
    0x2a17121: push   r15
    0x2a17123: push   r14
    0x2a17125: push   r13
    0x2a17127: push   r12
    0x2a17129: push   rbx
    0x2a1712a: sub    rsp,0x18
    0x2a1712e: mov    DWORD PTR [rsp+0xc],edx
    0x2a17132: mov    r12d,esi
    0x2a17135: mov    rbp,rdi
    0x2a17138: call   1ea46f0 <GameCore::Definitions::GetBeliefDefinitions()@plt>
    0x2a1713d: mov    rbx,rax
    0x2a17140: add    rbp,0xc0
    0x2a17147: mov    rdi,rbp
    0x2a1714a: call   1f267e0 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::begin() const@plt>
    0x2a1714f: mov    r13,rax
    0x2a17152: mov    QWORD PTR [rsp+0x10],rbp
    0x2a17157: mov    rdi,rbp
    0x2a1715a: call   1ebba80 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::end() const@plt>
    0x2a1715f: xor    ebp,ebp
    0x2a17161: cmp    r13,rax
    0x2a17164: jne    2a17186
    0x2a17166: jmp    2a171dd
    0x2a17168: nop    DWORD PTR [rax+rax*1+0x0]
    0x2a17170: add    r13,0x90
    0x2a17177: mov    rdi,QWORD PTR [rsp+0x10]
    0x2a1717c: call   1ebba80 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::end() const@plt>
    0x2a17181: cmp    r13,rax
    0x2a17184: je     2a171dd
    0x2a17186: mov    eax,DWORD PTR [rsp+0xc]
    0x2a1718a: cmp    DWORD PTR [r13+0x0],eax
    0x2a1718e: jne    2a17170
    0x2a17190: lea    r15,[r13+0x20]
    0x2a17194: mov    rdi,r15
    0x2a17197: call   1fa3350 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::begin() const@plt>
    0x2a1719c: mov    r14,rax
    0x2a1719f: mov    rdi,r15
    0x2a171a2: call   1eafc00 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::end() const@plt>
    0x2a171a7: mov    r15,rax
    0x2a171aa: cmp    r14,r15
    0x2a171ad: je     2a17170
    0x2a171af: nop
    0x2a171b0: mov    esi,DWORD PTR [r14]
    0x2a171b3: mov    rdi,rbx
    0x2a171b6: call   1e1f5e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::At(unsigned int) const@plt>
    0x2a171bb: test   rax,rax
    0x2a171be: je     2a171d2
    0x2a171c0: mov    rdi,rax
    0x2a171c3: call   1f5fb40 <GameCore::Definition::Belief::GetBeliefClassTypeHash() const@plt>
    0x2a171c8: xor    ecx,ecx
    0x2a171ca: cmp    eax,r12d
    0x2a171cd: sete   cl
    0x2a171d0: add    ebp,ecx
    0x2a171d2: add    r14,0x4
    0x2a171d6: cmp    r15,r14
    0x2a171d9: jne    2a171b0
    0x2a171db: jmp    2a17170
    0x2a171dd: mov    eax,ebp
    0x2a171df: add    rsp,0x18
    0x2a171e3: pop    rbx
    0x2a171e4: pop    r12
    0x2a171e6: pop    r13
    0x2a171e8: pop    r14
    0x2a171ea: pop    r15
    0x2a171ec: pop    rbp
    0x2a171ed: ret
    */
    xp2::unimplemented(0x2a17120);
}

} // namespace xp2::GameCore::Game
