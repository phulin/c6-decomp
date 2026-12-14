#include "c6/game_effects_instance.hpp"

namespace c6::modifiers {

// Linux XP2 RVA 0x2328d60
void DatabaseUtility::Initialize(const Loaders& load) {
    if (load.modifiers) load.modifiers(modifiers);
    if (load.requirements) load.requirements(requirements);
    if (load.sets) load.sets(requirements);
}

// Linux XP2 RVA 0x23282d0
Instance::Instance(ObjectPool& pool, EffectBindings bindings)
    : pool_(pool), bindings_(std::move(bindings)), requirements_(std::move(bindings_.requirements)),
      database_(modifiers_, requirements_), metadata_(*this), text_(*this),
      combat_(&modifiers_), plots_(&modifiers_) {
    if (bindings_.bind_events) bindings_.bind_events(events_);
    if (!bindings_.modifiers.resolve) bindings_.modifiers.resolve = requirements_.Resolver();
    Initialize();
}

// Linux XP2 RVA 0x2328480
void Instance::Initialize() {
    if (bindings_.initialize_logging) bindings_.initialize_logging();
    Validation validation(*this);
    pool_.ClearObjects();
    if (bindings_.before_load) bindings_.before_load(validation);
    modifiers_.Initialize(bindings_.modifiers);
    requirements_.Initialize();
    database_.Initialize(bindings_.loaders);
    if (bindings_.after_load) bindings_.after_load(validation);
}

}  // namespace c6::modifiers


#if 0 // XP2 scaffold
// GameEffects::Instance
// XP2 pending 0x23284e0
GameEffects::Instance::~Instance() {
    /* XP2 assembly
    0x23284e0: push   r15
    0x23284e2: push   r14
    0x23284e4: push   r12
    0x23284e6: push   rbx
    0x23284e7: push   rax
    0x23284e8: mov    r12,rdi
    0x23284eb: mov    rdi,QWORD PTR [r12]
    0x23284ef: call   1e0a430 <GameEffects::ModifierSystem::DisableAllModifiers()@plt>
    0x23284f4: mov    rdi,QWORD PTR [r12+0xa0]
    0x23284fc: call   1e3f050 <GameEffects::CombatProposals::ForgetAllCombat()@plt>
    0x2328501: mov    rdi,QWORD PTR [r12+0xa8]
    0x2328509: call   1e95570 <GameEffects::PlotYields::RemoveAllPlotYields()@plt>
    0x232850e: mov    rdi,QWORD PTR [r12]
    0x2328512: call   1e8fd60 <GameEffects::ModifierSystem::ClearAllModifiers()@plt>
    0x2328517: mov    rdi,QWORD PTR [r12]
    0x232851b: call   1eb0b30 <GameEffects::ModifierSystem::ClearAllModifierDefinitions()@plt>
    0x2328520: mov    rdi,QWORD PTR [r12+0x8]
    0x2328525: call   1f629d0 <GameEffects::RequirementSystem::ClearAllRequirementSetDefinitions()@plt>
    0x232852a: mov    rdi,QWORD PTR [r12+0x8]
    0x232852f: call   1f8b790 <GameEffects::RequirementSystem::ClearAllRequirementDefinitions()@plt>
    0x2328534: lea    rdi,[rip+0x18d8f9d]        # 3c014d8 <s_ObjectPool>
    0x232853b: call   1e6e350 <GameEffects::ObjectPool::ClearObjects()@plt>
    0x2328540: mov    r14,QWORD PTR [r12+0xa8]
    0x2328548: mov    QWORD PTR [r12+0xa8],0x0
    0x2328554: test   r14,r14
    0x2328557: je     2328569
    0x2328559: mov    rdi,r14
    0x232855c: call   1e34ce0 <GameEffects::PlotYields::~PlotYields()@plt>
    0x2328561: mov    rdi,r14
    0x2328564: call   1e79f60 <operator delete(void*)@plt>
    0x2328569: mov    r14,QWORD PTR [r12+0xa0]
    0x2328571: mov    QWORD PTR [r12+0xa0],0x0
    0x232857d: test   r14,r14
    0x2328580: je     2328592
    0x2328582: mov    rdi,r14
    0x2328585: call   1f94850 <GameEffects::CombatProposals::~CombatProposals()@plt>
    0x232858a: mov    rdi,r14
    0x232858d: call   1e79f60 <operator delete(void*)@plt>
    0x2328592: lea    rdi,[r12+0x20]
    0x2328597: call   1f166c0 <GameEffects::GameEventHandler::~GameEventHandler()@plt>
    0x232859c: mov    r14,QWORD PTR [r12+0x8]
    0x23285a1: mov    QWORD PTR [r12+0x8],0x0
    0x23285aa: test   r14,r14
    0x23285ad: je     23285bf
    0x23285af: mov    rdi,r14
    0x23285b2: call   1e83c20 <GameEffects::RequirementSystem::~RequirementSystem()@plt>
    0x23285b7: mov    rdi,r14
    0x23285ba: call   1e79f60 <operator delete(void*)@plt>
    0x23285bf: mov    rbx,QWORD PTR [r12]
    0x23285c3: mov    QWORD PTR [r12],0x0
    0x23285cb: test   rbx,rbx
    0x23285ce: je     23285eb
    0x23285d0: mov    rdi,rbx
    0x23285d3: call   1e621a0 <GameEffects::ModifierSystem::~ModifierSystem()@plt>
    0x23285d8: mov    rdi,rbx
    0x23285db: add    rsp,0x8
    0x23285df: pop    rbx
    0x23285e0: pop    r12
    0x23285e2: pop    r14
    0x23285e4: pop    r15
    0x23285e6: jmp    1e79f60 <operator delete(void*)@plt>
    0x23285eb: add    rsp,0x8
    0x23285ef: pop    rbx
    0x23285f0: pop    r12
    0x23285f2: pop    r14
    0x23285f4: pop    r15
    0x23285f6: ret
    0x23285f7: mov    r14,rax
    0x23285fa: mov    r15,QWORD PTR [r12+0xa8]
    0x2328602: mov    QWORD PTR [r12+0xa8],0x0
    0x232860e: test   r15,r15
    0x2328611: je     2328623
    0x2328613: mov    rdi,r15
    0x2328616: call   1e34ce0 <GameEffects::PlotYields::~PlotYields()@plt>
    0x232861b: mov    rdi,r15
    0x232861e: call   1e79f60 <operator delete(void*)@plt>
    0x2328623: mov    r15,QWORD PTR [r12+0xa0]
    0x232862b: mov    QWORD PTR [r12+0xa0],0x0
    0x2328637: test   r15,r15
    0x232863a: je     232864c
    0x232863c: mov    rdi,r15
    0x232863f: call   1f94850 <GameEffects::CombatProposals::~CombatProposals()@plt>
    0x2328644: mov    rdi,r15
    0x2328647: call   1e79f60 <operator delete(void*)@plt>
    0x232864c: lea    rdi,[r12+0x20]
    0x2328651: call   1f166c0 <GameEffects::GameEventHandler::~GameEventHandler()@plt>
    0x2328656: mov    r15,QWORD PTR [r12+0x8]
    0x232865b: mov    QWORD PTR [r12+0x8],0x0
    0x2328664: test   r15,r15
    0x2328667: je     2328679
    0x2328669: mov    rdi,r15
    0x232866c: call   1e83c20 <GameEffects::RequirementSystem::~RequirementSystem()@plt>
    0x2328671: mov    rdi,r15
    0x2328674: call   1e79f60 <operator delete(void*)@plt>
    0x2328679: mov    r15,QWORD PTR [r12]
    0x232867d: mov    QWORD PTR [r12],0x0
    0x2328685: test   r15,r15
    0x2328688: je     232869a
    0x232868a: mov    rdi,r15
    0x232868d: call   1e621a0 <GameEffects::ModifierSystem::~ModifierSystem()@plt>
    0x2328692: mov    rdi,r15
    0x2328695: call   1e79f60 <operator delete(void*)@plt>
    0x232869a: mov    rdi,r14
    0x232869d: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23284e0";
}
// XP2 pending 0x2329200
GameCore::Game::Signals & GameEffects::Instance::GetSignals() {
    /* XP2 assembly
    0x2329200: push   rax
    0x2329201: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2329206: mov    rdi,rax
    0x2329209: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x232920e: pop    rcx
    0x232920f: ret
    */
    throw "TODO: reconstruct 0x2329200";
}
// XP2 pending 0x2329210
const GameCore::Game::Signals & GameEffects::Instance::GetSignals() const {
    /* XP2 assembly
    0x2329210: push   rax
    0x2329211: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2329216: mov    rdi,rax
    0x2329219: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x232921e: pop    rcx
    0x232921f: ret
    */
    throw "TODO: reconstruct 0x2329210";
}
#endif // XP2 scaffold
