#include "xp2/GameCore/Diplomacy/Statement/MakeDeal.hpp"

namespace xp2::GameCore::Diplomacy::Statement {

// XP2 pending 0x291afc0
bool MakeDeal::GetNotificationText(xp2::Type<"Localization::String"> & kMessage, xp2::Type<"Localization::String"> & kSummary) const {
    /* XP2 assembly
    0x291afc0: push   r15
    0x291afc2: push   r14
    0x291afc4: push   r12
    0x291afc6: push   rbx
    0x291afc7: push   rax
    0x291afc8: mov    r14,rdx
    0x291afcb: mov    r15,rsi
    0x291afce: mov    rbx,rdi
    0x291afd1: call   1e1fc00 <GameCore::Diplomacy::Statement::MakeDeal::GetDealAction() const@plt>
    0x291afd6: cmp    eax,0x3
    0x291afd9: jne    291afe7
    0x291afdb: lea    r12,[rip+0x615687]        # 2f30669 <typeinfo name for GameCore::Diplomacy::Statement::MakeDeal+0x29>
    0x291afe2: jmp    291b0cc
    0x291afe7: mov    rdi,rbx
    0x291afea: call   1e1fc00 <GameCore::Diplomacy::Statement::MakeDeal::GetDealAction() const@plt>
    0x291afef: cmp    eax,0x5
    0x291aff2: jne    291b000
    0x291aff4: lea    r12,[rip+0x615677]        # 2f30672 <typeinfo name for GameCore::Diplomacy::Statement::MakeDeal+0x32>
    0x291affb: jmp    291b0cc
    0x291b000: mov    rdi,rbx
    0x291b003: call   1e1fc00 <GameCore::Diplomacy::Statement::MakeDeal::GetDealAction() const@plt>
    0x291b008: cmp    eax,0x4
    0x291b00b: jne    291b019
    0x291b00d: lea    r12,[rip+0x615667]        # 2f3067b <typeinfo name for GameCore::Diplomacy::Statement::MakeDeal+0x3b>
    0x291b014: jmp    291b0cc
    0x291b019: mov    rdi,rbx
    0x291b01c: call   1e1fc00 <GameCore::Diplomacy::Statement::MakeDeal::GetDealAction() const@plt>
    0x291b021: cmp    eax,0x6
    0x291b024: jne    291b032
    0x291b026: lea    r12,[rip+0x615657]        # 2f30684 <typeinfo name for GameCore::Diplomacy::Statement::MakeDeal+0x44>
    0x291b02d: jmp    291b0cc
    0x291b032: mov    rdi,rbx
    0x291b035: call   1e1fc00 <GameCore::Diplomacy::Statement::MakeDeal::GetDealAction() const@plt>
    0x291b03a: cmp    eax,0x7
    0x291b03d: jne    291b04b
    0x291b03f: lea    r12,[rip+0x615647]        # 2f3068d <typeinfo name for GameCore::Diplomacy::Statement::MakeDeal+0x4d>
    0x291b046: jmp    291b0cc
    0x291b04b: mov    rdi,rbx
    0x291b04e: call   1e1fc00 <GameCore::Diplomacy::Statement::MakeDeal::GetDealAction() const@plt>
    0x291b053: cmp    eax,0x8
    0x291b056: jne    291b061
    0x291b058: lea    r12,[rip+0x60ae72]        # 2f25ed1 <GameCore::Configuration::Game::CurrentVersion+0x5f5>
    0x291b05f: jmp    291b0cc
    0x291b061: mov    rdi,rbx
    0x291b064: call   1ef7b20 <GameCore::Diplomacy::Statement::Instance::GetResponseType() const@plt>
    0x291b069: cmp    eax,0x7e9d1c4a
    0x291b06e: jne    291b079
    0x291b070: lea    r12,[rip+0x61531f]        # 2f30396 <typeinfo name for GameCore::Diplomacy::Statement::Embassy+0x56>
    0x291b077: jmp    291b0cc
    0x291b079: mov    rdi,rbx
    0x291b07c: call   1e1fc00 <GameCore::Diplomacy::Statement::MakeDeal::GetDealAction() const@plt>
    0x291b081: lea    r12,[rip+0x57f556]        # 2e9a5de <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4eae>
    0x291b088: cmp    eax,0x1
    0x291b08b: je     291b0cc
    0x291b08d: mov    rdi,rbx
    0x291b090: call   1ef7b20 <GameCore::Diplomacy::Statement::Instance::GetResponseType() const@plt>
    0x291b095: cmp    eax,0x7332f7d6
    0x291b09a: je     291b0cc
    0x291b09c: mov    rdi,rbx
    0x291b09f: call   1e1fc00 <GameCore::Diplomacy::Statement::MakeDeal::GetDealAction() const@plt>
    0x291b0a4: cmp    eax,0x2
    0x291b0a7: je     291b0c5
    0x291b0a9: mov    rdi,rbx
    0x291b0ac: call   1ef7b20 <GameCore::Diplomacy::Statement::Instance::GetResponseType() const@plt>
    0x291b0b1: cmp    eax,0x164480cd
    0x291b0b6: je     291b0c5
    0x291b0b8: mov    rdi,rbx
    0x291b0bb: call   1e1fc00 <GameCore::Diplomacy::Statement::MakeDeal::GetDealAction() const@plt>
    0x291b0c0: cmp    eax,0xc
    0x291b0c3: jne    291b0f3
    0x291b0c5: lea    r12,[rip+0x57f547]        # 2e9a613 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4ee3>
    0x291b0cc: mov    rax,QWORD PTR [rbx]
    0x291b0cf: mov    rax,QWORD PTR [rax+0x70]
    0x291b0d3: lea    rsi,[rip+0x6155bb]        # 2f30695 <typeinfo name for GameCore::Diplomacy::Statement::MakeDeal+0x55>
    0x291b0da: mov    rdi,rbx
    0x291b0dd: mov    rdx,r12
    0x291b0e0: mov    rcx,r15
    0x291b0e3: mov    r8,r14
    0x291b0e6: add    rsp,0x8
    0x291b0ea: pop    rbx
    0x291b0eb: pop    r12
    0x291b0ed: pop    r14
    0x291b0ef: pop    r15
    0x291b0f1: jmp    rax
    0x291b0f3: xor    r12d,r12d
    0x291b0f6: jmp    291b0cc
    */
    xp2::unimplemented(0x291afc0);
}

// XP2 pending 0x291b2b0
// XP2 pending 0x291b2e0
MakeDeal::~MakeDeal() {
    /* XP2 assembly
    0x291b2b0: push   rbx
    0x291b2b1: mov    rbx,rdi
    0x291b2b4: mov    rax,QWORD PTR [rip+0x120265d]        # 3b1d918 <vtable for GameCore::Diplomacy::Statement::MakeDeal+0x58fb8>
    0x291b2bb: add    rax,0x10
    0x291b2bf: mov    QWORD PTR [rbx],rax
    0x291b2c2: lea    rdi,[rbx+0x38]
    0x291b2c6: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x291b2cb: mov    rdi,rbx
    0x291b2ce: pop    rbx
    0x291b2cf: jmp    1facf10 <GameCore::Diplomacy::Statement::Instance::~Instance()@plt>
    */
    /* XP2 assembly
    0x291b2e0: push   rbx
    0x291b2e1: mov    rbx,rdi
    0x291b2e4: call   1e45450 <GameCore::Diplomacy::Statement::MakeDeal::~MakeDeal()@plt>
    0x291b2e9: mov    rdi,rbx
    0x291b2ec: pop    rbx
    0x291b2ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x291b2b0);
}

} // namespace xp2::GameCore::Diplomacy::Statement
