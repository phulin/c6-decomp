#include "xp2/GameCore/Diplomacy/Statement/DeclareWar.hpp"

namespace xp2::GameCore::Diplomacy::Statement {

// XP2 pending 0x2918e80
DeclareWar::DeclareWar(GameCore::Diplomacy::Statement::Types::Type eType) {
    /* XP2 assembly
    0x2918e80: push   rbx
    0x2918e81: mov    rbx,rdi
    0x2918e84: call   1e7ba50 <GameCore::Diplomacy::Statement::Instance::Instance(GameCore::Diplomacy::Statement::Types::Type)@plt>
    0x2918e89: mov    rax,QWORD PTR [rip+0x1200838]        # 3b196c8 <vtable for GameCore::Diplomacy::Statement::DeclareWar+0x552e8>
    0x2918e90: add    rax,0x10
    0x2918e94: mov    QWORD PTR [rbx],rax
    0x2918e97: pop    rbx
    0x2918e98: ret
    */
    xp2::unimplemented(0x2918e80);
}

// XP2 pending 0x2919040
bool DeclareWar::GetNotificationText(xp2::Type<"Localization::String"> & kMessage, xp2::Type<"Localization::String"> & kSummary) const {
    /* XP2 assembly
    0x2919040: mov    r8,rdx
    0x2919043: mov    rcx,rsi
    0x2919046: mov    rdx,QWORD PTR [rdi]
    0x2919049: mov    rax,QWORD PTR [rdx+0x68]
    0x291904d: lea    rsi,[rip+0x664087]        # 2f7d0db <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x186b>
    0x2919054: mov    rdx,rcx
    0x2919057: mov    rcx,r8
    0x291905a: jmp    rax
    */
    xp2::unimplemented(0x2919040);
}

// XP2 pending 0x2919260
DeclareWar::~DeclareWar() {
    /* XP2 assembly
    0x2919260: push   rbx
    0x2919261: mov    rbx,rdi
    0x2919264: call   1facf10 <GameCore::Diplomacy::Statement::Instance::~Instance()@plt>
    0x2919269: mov    rdi,rbx
    0x291926c: pop    rbx
    0x291926d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2919260);
}

} // namespace xp2::GameCore::Diplomacy::Statement
