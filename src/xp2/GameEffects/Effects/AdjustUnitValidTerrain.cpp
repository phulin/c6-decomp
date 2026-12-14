#include "xp2/GameEffects/Effects/AdjustUnitValidTerrain.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a9cd0
const char * AdjustUnitValidTerrain::GetTypeName() {
    /* XP2 assembly
    0x23a9cd0: lea    rax,[rip+0xaf5235]        # 2e9ef0c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x97dc>
    0x23a9cd7: ret
    */
    xp2::unimplemented(0x23a9cd0);
}

// XP2 pending 0x23a9ce0
void AdjustUnitValidTerrain::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a9ce0: push   rbx
    0x23a9ce1: mov    rbx,rdi
    0x23a9ce4: lea    rsi,[rip+0xaf5242]        # 2e9ef2d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x97fd>
    0x23a9ceb: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23a9cf0: mov    rdi,rbx
    0x23a9cf3: call   1e7c640 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IUnitInterface>()@plt>
    0x23a9cf8: lea    rsi,[rip+0xb794bc]        # 2f231bb <typeinfo name for GameCore::City::Instance::SubscribeToSignals()::$_5+0x3ab>
    0x23a9cff: mov    rdi,rbx
    0x23a9d02: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a9d07: lea    rsi,[rip+0xaee9cf]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x23a9d0e: mov    rdi,rax
    0x23a9d11: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a9d16: lea    rsi,[rip+0xaf5247]        # 2e9ef64 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9834>
    0x23a9d1d: mov    rdi,rax
    0x23a9d20: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23a9d25: mov    rdi,rax
    0x23a9d28: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23a9d2d: lea    rsi,[rip+0xbd7907]        # 2f8163b <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe7b>
    0x23a9d34: mov    rdi,rbx
    0x23a9d37: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a9d3c: lea    rsi,[rip+0xaf522e]        # 2e9ef71 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9841>
    0x23a9d43: mov    rdi,rax
    0x23a9d46: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23a9d4b: lea    rsi,[rip+0xaee291]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x23a9d52: mov    rdi,rax
    0x23a9d55: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a9d5a: lea    rsi,[rip+0xa85b02]        # 2e2f863 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x1d3>
    0x23a9d61: mov    rdi,rax
    0x23a9d64: pop    rbx
    0x23a9d65: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    xp2::unimplemented(0x23a9ce0);
}

// XP2 pending 0x2436660
AdjustUnitValidTerrain::~AdjustUnitValidTerrain() {
    /* XP2 assembly
    0x2436660: push   rbx
    0x2436661: mov    rbx,rdi
    0x2436664: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436669: mov    rdi,rbx
    0x243666c: pop    rbx
    0x243666d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436660);
}

// XP2 pending 0x2596e50
AdjustUnitValidTerrain::AdjustUnitValidTerrain() {
    /* XP2 assembly
    0x2596e50: push   rbx
    0x2596e51: mov    rbx,rdi
    0x2596e54: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2596e59: mov    rax,QWORD PTR [rip+0x157e778]        # 3b155d8 <vtable for GameEffects::Effects::AdjustUnitValidTerrain+0xc1680>
    0x2596e60: add    rax,0x10
    0x2596e64: mov    QWORD PTR [rbx],rax
    0x2596e67: pop    rbx
    0x2596e68: ret
    */
    xp2::unimplemented(0x2596e50);
}

} // namespace xp2::GameEffects::Effects
