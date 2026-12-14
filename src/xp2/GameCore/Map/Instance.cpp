#include "xp2/GameCore/Map/Instance.hpp"

namespace xp2::GameCore::Map {

// XP2 pending 0x2a47950
// XP2 pending 0x2a47b20
Instance::~Instance() {
    /* XP2 assembly
    0x2a47950: push   r14
    0x2a47952: push   rbx
    0x2a47953: push   rax
    0x2a47954: mov    rbx,rdi
    0x2a47957: mov    rax,QWORD PTR [rip+0x10bfcba]        # 3b07618 <vtable for GameCore::Map::Instance+0x322c8>
    0x2a4795e: add    rax,0x10
    0x2a47962: mov    QWORD PTR [rbx],rax
    0x2a47965: call   1f09a40 <GameCore::Map::Instance::Uninitialize()@plt>
    0x2a4796a: mov    r14,QWORD PTR [rbx+0x288]
    0x2a47971: test   r14,r14
    0x2a47974: je     2a47986
    0x2a47976: mov    rdi,r14
    0x2a47979: call   1f5e860 <GameCore::Map::InstanceValues::~InstanceValues()@plt>
    0x2a4797e: mov    rdi,r14
    0x2a47981: call   1e79f60 <operator delete(void*)@plt>
    0x2a47986: lea    rdi,[rbx+0x1d0]
    0x2a4798d: call   1e12990 <FAutoVariable<GameCore::Map::UnitContainer, void>::~FAutoVariable()@plt>
    0x2a47992: lea    rdi,[rbx+0x1a0]
    0x2a47999: call   1ec3260 <FAutoVariable<eastl::vector<GameCore::Map::Plot::Instance, eastl::allocator>, void>::~FAutoVariable()@plt>
    0x2a4799e: lea    rdi,[rbx+0x170]
    0x2a479a5: call   1e0db20 <FAutoVariable<eastl::vector<int, eastl::allocator>, void>::~FAutoVariable()@plt>
    0x2a479aa: lea    rdi,[rbx+0x140]
    0x2a479b1: call   1e0db20 <FAutoVariable<eastl::vector<int, eastl::allocator>, void>::~FAutoVariable()@plt>
    0x2a479b6: lea    rdi,[rbx+0x128]
    0x2a479bd: call   1eaf310 <FAutoVariable<int, void>::~FAutoVariable()@plt>
    0x2a479c2: lea    rdi,[rbx+0x110]
    0x2a479c9: call   1eaf310 <FAutoVariable<int, void>::~FAutoVariable()@plt>
    0x2a479ce: lea    rdi,[rbx+0xf8]
    0x2a479d5: call   1eaf310 <FAutoVariable<int, void>::~FAutoVariable()@plt>
    0x2a479da: lea    rdi,[rbx+0x60]
    0x2a479de: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2a479e3: mov    rdi,rbx
    0x2a479e6: add    rsp,0x8
    0x2a479ea: pop    rbx
    0x2a479eb: pop    r14
    0x2a479ed: jmp    1f57190 <GameCore::Map::IInstance::~IInstance()@plt>
    0x2a479f2: mov    r14,rax
    0x2a479f5: lea    rdi,[rbx+0x1d0]
    0x2a479fc: call   1e12990 <FAutoVariable<GameCore::Map::UnitContainer, void>::~FAutoVariable()@plt>
    0x2a47a01: lea    rdi,[rbx+0x1a0]
    0x2a47a08: call   1ec3260 <FAutoVariable<eastl::vector<GameCore::Map::Plot::Instance, eastl::allocator>, void>::~FAutoVariable()@plt>
    0x2a47a0d: lea    rdi,[rbx+0x170]
    0x2a47a14: call   1e0db20 <FAutoVariable<eastl::vector<int, eastl::allocator>, void>::~FAutoVariable()@plt>
    0x2a47a19: lea    rdi,[rbx+0x140]
    0x2a47a20: call   1e0db20 <FAutoVariable<eastl::vector<int, eastl::allocator>, void>::~FAutoVariable()@plt>
    0x2a47a25: lea    rdi,[rbx+0x128]
    0x2a47a2c: call   1eaf310 <FAutoVariable<int, void>::~FAutoVariable()@plt>
    0x2a47a31: lea    rdi,[rbx+0x110]
    0x2a47a38: call   1eaf310 <FAutoVariable<int, void>::~FAutoVariable()@plt>
    0x2a47a3d: lea    rdi,[rbx+0xf8]
    0x2a47a44: call   1eaf310 <FAutoVariable<int, void>::~FAutoVariable()@plt>
    0x2a47a49: lea    rdi,[rbx+0x60]
    0x2a47a4d: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2a47a52: mov    rdi,rbx
    0x2a47a55: call   1f57190 <GameCore::Map::IInstance::~IInstance()@plt>
    0x2a47a5a: mov    rdi,r14
    0x2a47a5d: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2a47b20: push   rbx
    0x2a47b21: mov    rbx,rdi
    0x2a47b24: call   1e02a30 <GameCore::Map::Instance::~Instance()@plt>
    0x2a47b29: mov    rdi,rbx
    0x2a47b2c: pop    rbx
    0x2a47b2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2a47950);
}

// XP2 pending 0x2a47f30
void Instance::Setup() {
    /* XP2 assembly
    0x2a47f30: ret
    */
    xp2::unimplemented(0x2a47f30);
}

// XP2 pending 0x2a48490
bool Instance::RestoreVisualState() {
    /* XP2 assembly
    0x2a48490: push   rbp
    0x2a48491: push   r14
    0x2a48493: push   rbx
    0x2a48494: mov    rbx,rdi
    0x2a48497: call   1e90910 <GameCore::Map::Instance::GetResourceBuilder()@plt>
    0x2a4849c: mov    rdi,rax
    0x2a4849f: call   1f16400 <GameCore::Map::Resource::Builder::RestoreVisualState()@plt>
    0x2a484a4: mov    ebp,eax
    0x2a484a6: mov    rdi,rbx
    0x2a484a9: call   1e198b0 <GameCore::Map::Instance::GetImprovementBuilder()@plt>
    0x2a484ae: mov    rdi,rax
    0x2a484b1: call   1ea9010 <GameCore::Map::Improvement::Builder::RestoreVisualState()@plt>
    0x2a484b6: mov    r14d,eax
    0x2a484b9: and    r14b,bpl
    0x2a484bc: mov    rdi,rbx
    0x2a484bf: call   1f48ba0 <GameCore::Map::Instance::GetRouteBuilder()@plt>
    0x2a484c4: mov    rdi,rax
    0x2a484c7: call   1e89e10 <GameCore::Map::Route::Builder::RestoreVisualState()@plt>
    0x2a484cc: mov    ebp,eax
    0x2a484ce: mov    rdi,rbx
    0x2a484d1: call   1e7dfc0 <GameCore::Map::Instance::GetStartPositioner()@plt>
    0x2a484d6: mov    rdi,rax
    0x2a484d9: call   1f91bb0 <GameCore::Map::StartPositioner::RestoreVisualState()@plt>
    0x2a484de: and    al,bpl
    0x2a484e1: and    al,r14b
    0x2a484e4: pop    rbx
    0x2a484e5: pop    r14
    0x2a484e7: pop    rbp
    0x2a484e8: ret
    */
    xp2::unimplemented(0x2a48490);
}

// XP2 pending 0x2a488a0
GameCore::Map::Improvement::Yields & Instance::GetImprovementYields() {
    /* XP2 assembly
    0x2a488a0: mov    rax,QWORD PTR [rdi+0x288]
    0x2a488a7: add    rax,0x5a
    0x2a488ab: ret
    */
    xp2::unimplemented(0x2a488a0);
}

// XP2 pending 0x2a48970
const GameCore::Game::Instance & Instance::GetParent() const {
    /* XP2 assembly
    0x2a48970: mov    rax,QWORD PTR [rdi+0x20]
    0x2a48974: ret
    */
    xp2::unimplemented(0x2a48970);
}

// XP2 pending 0x2a496d0
bool Instance::IsKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2a496d0: test   esi,esi
    0x2a496d2: sete   al
    0x2a496d5: ret
    */
    xp2::unimplemented(0x2a496d0);
}

// XP2 pending 0x2a496e0
bool Instance::IsFinalKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2a496e0: test   esi,esi
    0x2a496e2: sete   al
    0x2a496e5: ret
    */
    xp2::unimplemented(0x2a496e0);
}

} // namespace xp2::GameCore::Map
