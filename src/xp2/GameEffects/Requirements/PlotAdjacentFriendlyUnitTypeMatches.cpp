#include "xp2/GameEffects/Requirements/PlotAdjacentFriendlyUnitTypeMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238ae20
void PlotAdjacentFriendlyUnitTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238ae20: push   rbx
    0x238ae21: mov    rbx,rdi
    0x238ae24: lea    rsi,[rip+0xb1205a]        # 2e9ce85 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7755>
    0x238ae2b: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x238ae30: mov    rdi,rbx
    0x238ae33: call   1f7e4e0 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlotInterface>()@plt>
    0x238ae38: lea    rsi,[rip+0xb7ec3b]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x238ae3f: mov    rdi,rbx
    0x238ae42: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x238ae47: lea    rsi,[rip+0xb12126]        # 2e9cf74 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7844>
    0x238ae4e: mov    rdi,rax
    0x238ae51: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x238ae56: lea    rsi,[rip+0xb0d880]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x238ae5d: mov    rdi,rax
    0x238ae60: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x238ae65: lea    rsi,[rip+0xb104ad]        # 2e9b319 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5be9>
    0x238ae6c: mov    rdi,rax
    0x238ae6f: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x238ae74: mov    rdi,rax
    0x238ae77: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x238ae7c: lea    rsi,[rip+0xb1207f]        # 2e9cf02 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x77d2>
    0x238ae83: mov    rdi,rbx
    0x238ae86: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x238ae8b: lea    rsi,[rip+0xb1207e]        # 2e9cf10 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x77e0>
    0x238ae92: mov    rdi,rax
    0x238ae95: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x238ae9a: lea    rsi,[rip+0xb0d142]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x238aea1: mov    rdi,rax
    0x238aea4: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x238aea9: lea    rsi,[rip+0xb0e240]        # 2e990f0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x39c0>
    0x238aeb0: mov    rdi,rax
    0x238aeb3: pop    rbx
    0x238aeb4: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    xp2::unimplemented(0x238ae20);
}

// XP2 pending 0x238b030
// XP2 pending 0x238b090
PlotAdjacentFriendlyUnitTypeMatches::~PlotAdjacentFriendlyUnitTypeMatches() {
    /* XP2 assembly
    0x238b030: push   r15
    0x238b032: push   r14
    0x238b034: push   rbx
    0x238b035: mov    rbx,rdi
    0x238b038: mov    rax,QWORD PTR [rip+0x1794969]        # 3b1f9a8 <vtable for GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches+0xf1688>
    0x238b03f: add    rax,0x10
    0x238b043: mov    QWORD PTR [rbx],rax
    0x238b046: lea    r14,[rbx+0x90]
    0x238b04d: mov    rdi,r14
    0x238b050: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238b055: mov    rdi,r14
    0x238b058: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238b05d: mov    rdi,rbx
    0x238b060: pop    rbx
    0x238b061: pop    r14
    0x238b063: pop    r15
    0x238b065: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238b06a: mov    r15,rax
    0x238b06d: mov    rdi,r14
    0x238b070: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238b075: mov    rdi,rbx
    0x238b078: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238b07d: mov    rdi,r15
    0x238b080: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x238b090: push   rbx
    0x238b091: mov    rbx,rdi
    0x238b094: call   1ec9cd0 <GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches::~PlotAdjacentFriendlyUnitTypeMatches()@plt>
    0x238b099: mov    rdi,rbx
    0x238b09c: pop    rbx
    0x238b09d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x238b030);
}

} // namespace xp2::GameEffects::Requirements
