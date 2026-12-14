#include "xp2/GameCore/Diplomacy/Statement/MakeDemand.hpp"

namespace xp2::GameCore::Diplomacy::Statement {

// XP2 pending 0x291b460
MakeDemand::~MakeDemand() {
    /* XP2 assembly
    0x291b460: push   rbx
    0x291b461: mov    rbx,rdi
    0x291b464: call   1e45450 <GameCore::Diplomacy::Statement::MakeDeal::~MakeDeal()@plt>
    0x291b469: mov    rdi,rbx
    0x291b46c: pop    rbx
    0x291b46d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x291b460);
}

} // namespace xp2::GameCore::Diplomacy::Statement
