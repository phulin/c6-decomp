#include "xp2/GameCore/Barbarian/Manager.hpp"

namespace xp2::GameCore::Barbarian {

// XP2 pending 0x282ea30
void Manager::AdjustForceNeeded(int tribe, unsigned int & numMelee, unsigned int & numRanged, unsigned int & numSiege, unsigned int & numSupport, GameCore::HandicapTypes handicap, bool raidingForce) const {
    /* XP2 assembly
    0x282ea30: push   rbp
    0x282ea31: push   r15
    0x282ea33: push   r14
    0x282ea35: push   r13
    0x282ea37: push   r12
    0x282ea39: push   rbx
    0x282ea3a: push   rax
    0x282ea3b: mov    r14,r9
    0x282ea3e: mov    r15,r8
    0x282ea41: mov    r12,rcx
    0x282ea44: mov    r13,rdx
    0x282ea47: mov    ebp,esi
    0x282ea49: mov    rbx,rdi
    0x282ea4c: test   ebp,ebp
    0x282ea4e: js     282ea8f
    0x282ea50: add    rbx,0x180
    0x282ea57: mov    rdi,rbx
    0x282ea5a: call   1ee6ed0 <Types::Vector<GameCore::Barbarian::Instance, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x282ea5f: cmp    eax,ebp
    0x282ea61: jle    282ea8f
    0x282ea63: movsxd rsi,ebp
    0x282ea66: mov    rdi,rbx
    0x282ea69: call   1eea3b0 <Types::Vector<GameCore::Barbarian::Instance, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x282ea6e: movzx  ecx,BYTE PTR [rsp+0x48]
    0x282ea73: mov    DWORD PTR [rsp],ecx
    0x282ea76: mov    rdi,rax
    0x282ea79: mov    rsi,r13
    0x282ea7c: mov    rdx,r12
    0x282ea7f: mov    rcx,r15
    0x282ea82: mov    r8,r14
    0x282ea85: mov    r9d,DWORD PTR [rsp+0x40]
    0x282ea8a: call   1f31b90 <GameCore::Barbarian::Instance::AdjustForceNeeded(unsigned int&, unsigned int&, unsigned int&, unsigned int&, GameCore::HandicapTypes, bool) const@plt>
    0x282ea8f: add    rsp,0x8
    0x282ea93: pop    rbx
    0x282ea94: pop    r12
    0x282ea96: pop    r13
    0x282ea98: pop    r14
    0x282ea9a: pop    r15
    0x282ea9c: pop    rbp
    0x282ea9d: ret
    */
    xp2::unimplemented(0x282ea30);
}

// XP2 pending 0x282eb00
GameCore::Definition::BarbarianAttackForceReference Manager::GetAttackForceForTribe(int tribe, GameCore::HandicapTypes targetHandicap, bool raidingForce) const {
    /* XP2 assembly
    0x282eb00: push   rbp
    0x282eb01: push   r15
    0x282eb03: push   r14
    0x282eb05: push   rbx
    0x282eb06: push   rax
    0x282eb07: mov    r15d,ecx
    0x282eb0a: mov    r14d,edx
    0x282eb0d: mov    ebp,esi
    0x282eb0f: mov    rbx,rdi
    0x282eb12: test   ebp,ebp
    0x282eb14: js     282eb4d
    0x282eb16: add    rbx,0x180
    0x282eb1d: mov    rdi,rbx
    0x282eb20: call   1ee6ed0 <Types::Vector<GameCore::Barbarian::Instance, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x282eb25: cmp    eax,ebp
    0x282eb27: jle    282eb4d
    0x282eb29: movsxd rsi,ebp
    0x282eb2c: mov    rdi,rbx
    0x282eb2f: call   1eea3b0 <Types::Vector<GameCore::Barbarian::Instance, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x282eb34: movzx  edx,r15b
    0x282eb38: mov    rdi,rax
    0x282eb3b: mov    esi,r14d
    0x282eb3e: add    rsp,0x8
    0x282eb42: pop    rbx
    0x282eb43: pop    r14
    0x282eb45: pop    r15
    0x282eb47: pop    rbp
    0x282eb48: jmp    1f8be50 <GameCore::Barbarian::Instance::GetAttackForceForTribe(GameCore::HandicapTypes, bool) const@plt>
    0x282eb4d: xor    eax,eax
    0x282eb4f: add    rsp,0x8
    0x282eb53: pop    rbx
    0x282eb54: pop    r14
    0x282eb56: pop    r15
    0x282eb58: pop    rbp
    0x282eb59: ret
    */
    xp2::unimplemented(0x282eb00);
}

// XP2 pending 0x28332c0
// XP2 pending 0x28333e0
Manager::~Manager() {
    /* XP2 assembly
    0x28332c0: push   rbx
    0x28332c1: mov    rbx,rdi
    0x28332c4: mov    rax,QWORD PTR [rip+0x12e268d]        # 3b15958 <vtable for GameCore::Barbarian::Manager+0x5ae08>
    0x28332cb: add    rax,0x10
    0x28332cf: mov    QWORD PTR [rbx],rax
    0x28332d2: lea    rdi,[rbx+0x3a0]
    0x28332d9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x28332de: lea    rdi,[rbx+0x390]
    0x28332e5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x28332ea: lea    rdi,[rbx+0x380]
    0x28332f1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x28332f6: lea    rdi,[rbx+0x370]
    0x28332fd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2833302: lea    rdi,[rbx+0x360]
    0x2833309: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283330e: lea    rdi,[rbx+0x350]
    0x2833315: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283331a: lea    rdi,[rbx+0x340]
    0x2833321: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2833326: lea    rdi,[rbx+0x330]
    0x283332d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2833332: lea    rdi,[rbx+0x320]
    0x2833339: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283333e: lea    rdi,[rbx+0x308]
    0x2833345: call   1f14ab0 <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x283334a: lea    rdi,[rbx+0x1f0]
    0x2833351: call   1f61b50 <FAutoVariable<GameCore::Barbarian::ClansManager, GameCore::Barbarian::Manager>::~FAutoVariable()@plt>
    0x2833356: lea    rdi,[rbx+0x1c0]
    0x283335d: call   1f4c7d0 <FAutoVariable<eastl::vector<GameCore::Barbarian::CampLocation, eastl::allocator>, GameCore::Barbarian::Manager>::~FAutoVariable()@plt>
    0x2833362: lea    rdi,[rbx+0x198]
    0x2833369: call   1eca1b0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Barbarian::Manager>::~FAutoVariable()@plt>
    0x283336e: lea    rdi,[rbx+0x170]
    0x2833375: call   1e54710 <FAutoVariable<Types::Vector<GameCore::Barbarian::Instance, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Barbarian::Manager>::~FAutoVariable()@plt>
    0x283337a: lea    rdi,[rbx+0x158]
    0x2833381: call   1f9b1b0 <FAutoVariable<bool, GameCore::Barbarian::Manager>::~FAutoVariable()@plt>
    0x2833386: lea    rdi,[rbx+0x130]
    0x283338d: call   1e471a0 <FAutoVariable<Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Barbarian::Manager>::~FAutoVariable()@plt>
    0x2833392: lea    rdi,[rbx+0x118]
    0x2833399: call   1f55a10 <FAutoVariable<GameCore::ImprovementTypes, GameCore::Barbarian::Manager>::~FAutoVariable()@plt>
    0x283339e: lea    rdi,[rbx+0x100]
    0x28333a5: call   1f44ae0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::Barbarian::Manager>::~FAutoVariable()@plt>
    0x28333aa: lea    rdi,[rbx+0xe8]
    0x28333b1: call   1f66c00 <FAutoVariable<unsigned int, GameCore::Barbarian::Manager>::~FAutoVariable()@plt>
    0x28333b6: lea    rdi,[rbx+0xd0]
    0x28333bd: call   1f66c00 <FAutoVariable<unsigned int, GameCore::Barbarian::Manager>::~FAutoVariable()@plt>
    0x28333c2: lea    rdi,[rbx+0xb8]
    0x28333c9: call   1f66c00 <FAutoVariable<unsigned int, GameCore::Barbarian::Manager>::~FAutoVariable()@plt>
    0x28333ce: lea    rdi,[rbx+0x18]
    0x28333d2: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x28333d7: mov    rdi,rbx
    0x28333da: pop    rbx
    0x28333db: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x28333e0: push   rbx
    0x28333e1: mov    rbx,rdi
    0x28333e4: call   1e89980 <GameCore::Barbarian::Manager::~Manager()@plt>
    0x28333e9: mov    rdi,rbx
    0x28333ec: pop    rbx
    0x28333ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x28332c0);
}

} // namespace xp2::GameCore::Barbarian
