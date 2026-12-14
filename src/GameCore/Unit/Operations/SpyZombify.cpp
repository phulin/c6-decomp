#include "GameCore/Unit/Operations/SpyZombify.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db63b0
bool SpyZombify::Register(Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2db63e0
std::unique_ptr<SpyZombify> SpyZombify::Create(World& world) {
    return std::make_unique<SpyZombify>(world);
}

// Linux XP2 RVA 0x2db6450
int SpyZombify::GetOperationType(const Registry& registry) {
    return registry.GetHandlerIDFromHash(static_cast<std::uint32_t>(GetOperationHash()));
}

// Linux XP2 RVA 0x2db6480
SpyZombify::SpyZombify(World& state) : SpyBaseHandler(state, static_cast<std::uint32_t>(GetOperationHash())) {}

// XP2 pending 0x2db6940
Localization::String SpyZombify::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2db6940: push   rbp
    0x2db6941: push   r15
    0x2db6943: push   r14
    0x2db6945: push   rbx
    0x2db6946: sub    rsp,0x108
    0x2db694d: mov    r14,rdx
    0x2db6950: mov    rbp,rsi
    0x2db6953: mov    r15,rdi
    0x2db6956: lea    rsi,[rip+0x1e1821]        # 2f9817e <typeinfo name for GameCore::Unit::Operations::SpyListeningPost+0x9e>
    0x2db695d: lea    rdi,[rsp+0x88]
    0x2db6965: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db696a: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db696f: mov    rbx,rax
    0x2db6972: mov    rax,QWORD PTR [rbp+0x0]
    0x2db6976: mov    rdi,rbp
    0x2db6979: call   QWORD PTR [rax+0x10]
    0x2db697c: mov    ebp,eax
    0x2db697e: lea    rdi,[rsp+0x8]
    0x2db6983: lea    rsi,[rsp+0x88]
    0x2db698b: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2db6990: lea    r8,[rsp+0x8]
    0x2db6995: mov    rdi,r15
    0x2db6998: mov    rsi,rbx
    0x2db699b: mov    edx,ebp
    0x2db699d: mov    rcx,r14
    0x2db69a0: call   1f210c0 <GameCore::Rules::Espionage::Instance::BuildOperationConfirmationText(GameCore::UnitOperationTypes, GameCore::Unit::Instance*, Localization::String)@plt>
    0x2db69a5: lea    rdi,[rsp+0x8]
    0x2db69aa: call   1e2f960 <Localization::String::~String()@plt>
    0x2db69af: lea    rdi,[rsp+0x88]
    0x2db69b7: call   1e2f960 <Localization::String::~String()@plt>
    0x2db69bc: mov    rax,r15
    0x2db69bf: add    rsp,0x108
    0x2db69c6: pop    rbx
    0x2db69c7: pop    r14
    0x2db69c9: pop    r15
    0x2db69cb: pop    rbp
    0x2db69cc: ret
    0x2db69cd: mov    rbx,rax
    0x2db69d0: lea    rdi,[rsp+0x8]
    0x2db69d5: call   1e2f960 <Localization::String::~String()@plt>
    0x2db69da: jmp    2db69df
    0x2db69dc: mov    rbx,rax
    0x2db69df: lea    rdi,[rsp+0x88]
    0x2db69e7: call   1e2f960 <Localization::String::~String()@plt>
    0x2db69ec: mov    rdi,rbx
    0x2db69ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2db6940);
}

// XP2 pending 0x2db6a00
Localization::String SpyZombify::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2db6a00: push   r15
    0x2db6a02: push   r14
    0x2db6a04: push   rbx
    0x2db6a05: sub    rsp,0x80
    0x2db6a0c: mov    rbx,rsi
    0x2db6a0f: mov    r15,rdi
    0x2db6a12: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2db6a17: mov    r14,rax
    0x2db6a1a: mov    rax,QWORD PTR [rbx]
    0x2db6a1d: mov    rdi,rbx
    0x2db6a20: call   QWORD PTR [rax+0x10]
    0x2db6a23: mov    rdi,r14
    0x2db6a26: mov    esi,eax
    0x2db6a28: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x2db6a2d: test   rax,rax
    0x2db6a30: je     2db6a5e
    0x2db6a32: mov    rdi,r15
    0x2db6a35: call   1eeb740 <Localization::String::String()@plt>
    0x2db6a3a: lea    rsi,[rip+0x1e1e3e]        # 2f9887f <typeinfo name for GameCore::Unit::Operations::SpyZombify+0x8f>
    0x2db6a41: mov    rdi,rsp
    0x2db6a44: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db6a49: mov    rsi,rsp
    0x2db6a4c: mov    rdi,r15
    0x2db6a4f: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2db6a54: mov    rdi,rsp
    0x2db6a57: call   1e2f960 <Localization::String::~String()@plt>
    0x2db6a5c: jmp    2db6a6d
    0x2db6a5e: lea    rsi,[rip+0x462ed]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2db6a65: mov    rdi,r15
    0x2db6a68: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2db6a6d: mov    rax,r15
    0x2db6a70: add    rsp,0x80
    0x2db6a77: pop    rbx
    0x2db6a78: pop    r14
    0x2db6a7a: pop    r15
    0x2db6a7c: ret
    0x2db6a7d: mov    r14,rax
    0x2db6a80: mov    rdi,rsp
    0x2db6a83: call   1e2f960 <Localization::String::~String()@plt>
    0x2db6a88: jmp    2db6a8d
    0x2db6a8a: mov    r14,rax
    0x2db6a8d: mov    rdi,r15
    0x2db6a90: call   1e2f960 <Localization::String::~String()@plt>
    0x2db6a95: mov    rdi,r14
    0x2db6a98: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2db6a00);
}

// Linux XP2 RVA 0x2db76a0
GameCore::Unit::Operations::Types::TypeHash SpyZombify::GetOperationHash() {
    return Types::TypeHash::SPY_ZOMBIFY;
}

// Linux XP2 RVA 0x2db76b0
SpyZombify::~SpyZombify() = default;

} // namespace GameCore::Unit::Operations
