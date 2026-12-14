#include "xp2/GameCore/Game/History/BeliefAddedToReligionMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed590
BeliefAddedToReligionMomentDispatcher::~BeliefAddedToReligionMomentDispatcher() {
    /* XP2 assembly
    0x29ed590: push   rbx
    0x29ed591: mov    rbx,rdi
    0x29ed594: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed599: mov    rdi,rbx
    0x29ed59c: pop    rbx
    0x29ed59d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed590);
}

// XP2 pending 0x29ef420
BeliefAddedToReligionMomentDispatcher::BeliefAddedToReligionMomentDispatcher() {
    /* XP2 assembly
    0x29ef420: push   rbx
    0x29ef421: mov    rbx,rdi
    0x29ef424: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29ef429: mov    rax,QWORD PTR [rip+0x112d690]        # 3b1cac0 <vtable for GameCore::Game::History::BeliefAddedToReligionMomentDispatcher+0x4c618>
    0x29ef430: add    rax,0x10
    0x29ef434: mov    QWORD PTR [rbx],rax
    0x29ef437: pop    rbx
    0x29ef438: ret
    */
    xp2::unimplemented(0x29ef420);
}

} // namespace xp2::GameCore::Game::History
