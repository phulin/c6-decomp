#include "xp2/GameCore/Diplomacy/Statement/Warning.hpp"

namespace xp2::GameCore::Diplomacy::Statement {

// XP2 pending 0x291c7d0
bool Warning::GetNotificationText(xp2::Type<"Localization::String"> & kMessage, xp2::Type<"Localization::String"> & kSummary) const {
    /* XP2 assembly
    0x291c7d0: push   r15
    0x291c7d2: push   r14
    0x291c7d4: push   rbx
    0x291c7d5: mov    r14,rdx
    0x291c7d8: mov    r15,rsi
    0x291c7db: mov    rbx,rdi
    0x291c7de: call   1f9d830 <GameCore::Diplomacy::Statement::Instance::GetType() const@plt>
    0x291c7e3: cmp    eax,0xbdc2fdab
    0x291c7e8: je     291c853
    0x291c7ea: mov    rdi,rbx
    0x291c7ed: call   1f9d830 <GameCore::Diplomacy::Statement::Instance::GetType() const@plt>
    0x291c7f2: cmp    eax,0xfd477c47
    0x291c7f7: je     291c853
    0x291c7f9: mov    rdi,rbx
    0x291c7fc: call   1f9d830 <GameCore::Diplomacy::Statement::Instance::GetType() const@plt>
    0x291c801: cmp    eax,0x20592d83
    0x291c806: je     291c853
    0x291c808: mov    rdi,rbx
    0x291c80b: call   1f9d830 <GameCore::Diplomacy::Statement::Instance::GetType() const@plt>
    0x291c810: cmp    eax,0x9ba93cc2
    0x291c815: je     291c853
    0x291c817: mov    rdi,rbx
    0x291c81a: call   1f9d830 <GameCore::Diplomacy::Statement::Instance::GetType() const@plt>
    0x291c81f: cmp    eax,0x7e1dc89c
    0x291c824: je     291c853
    0x291c826: mov    rdi,rbx
    0x291c829: call   1f9d830 <GameCore::Diplomacy::Statement::Instance::GetType() const@plt>
    0x291c82e: cmp    eax,0x379ac48b
    0x291c833: je     291c853
    0x291c835: mov    rdi,rbx
    0x291c838: call   1f9d830 <GameCore::Diplomacy::Statement::Instance::GetType() const@plt>
    0x291c83d: cmp    eax,0x8e012493
    0x291c842: je     291c853
    0x291c844: mov    rdi,rbx
    0x291c847: call   1f9d830 <GameCore::Diplomacy::Statement::Instance::GetType() const@plt>
    0x291c84c: cmp    eax,0x7e1dc89c
    0x291c851: jne    291c871
    0x291c853: mov    rax,QWORD PTR [rbx]
    0x291c856: mov    rax,QWORD PTR [rax+0x68]
    0x291c85a: lea    rsi,[rip+0x622e6d]        # 2f3f6ce <typeinfo name for GameCore::Game::Gossip::Occurrence+0x4e>
    0x291c861: mov    rdi,rbx
    0x291c864: mov    rdx,r15
    0x291c867: mov    rcx,r14
    0x291c86a: pop    rbx
    0x291c86b: pop    r14
    0x291c86d: pop    r15
    0x291c86f: jmp    rax
    0x291c871: mov    rdi,rbx
    0x291c874: call   1f9d830 <GameCore::Diplomacy::Statement::Instance::GetType() const@plt>
    0x291c879: cmp    eax,0x601660d6
    0x291c87e: je     291c88f
    0x291c880: mov    rdi,rbx
    0x291c883: call   1f9d830 <GameCore::Diplomacy::Statement::Instance::GetType() const@plt>
    0x291c888: cmp    eax,0x3bde59e3
    0x291c88d: jne    291c89f
    0x291c88f: mov    rax,QWORD PTR [rbx]
    0x291c892: mov    rax,QWORD PTR [rax+0x68]
    0x291c896: lea    rsi,[rip+0x6141dc]        # 2f30a79 <typeinfo name for GameCore::Diplomacy::Statement::Response+0x29>
    0x291c89d: jmp    291c861
    0x291c89f: mov    rax,QWORD PTR [rbx]
    0x291c8a2: mov    rax,QWORD PTR [rax+0x68]
    0x291c8a6: lea    rsi,[rip+0x621a90]        # 2f3e33d <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x327d>
    0x291c8ad: jmp    291c861
    */
    xp2::unimplemented(0x291c7d0);
}

// XP2 pending 0x291cb10
Warning::~Warning() {
    /* XP2 assembly
    0x291cb10: push   rbx
    0x291cb11: mov    rbx,rdi
    0x291cb14: call   1facf10 <GameCore::Diplomacy::Statement::Instance::~Instance()@plt>
    0x291cb19: mov    rdi,rbx
    0x291cb1c: pop    rbx
    0x291cb1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x291cb10);
}

} // namespace xp2::GameCore::Diplomacy::Statement
