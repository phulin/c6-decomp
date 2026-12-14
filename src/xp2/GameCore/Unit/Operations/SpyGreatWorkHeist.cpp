#include "xp2/GameCore/Unit/Operations/SpyGreatWorkHeist.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2db0730
xp2::Type<"Localization::String"> SpyGreatWorkHeist::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2db0730: push   rbp
    0x2db0731: push   r15
    0x2db0733: push   r14
    0x2db0735: push   rbx
    0x2db0736: sub    rsp,0x108
    0x2db073d: mov    r14,rdx
    0x2db0740: mov    rbp,rsi
    0x2db0743: mov    r15,rdi
    0x2db0746: lea    rsi,[rip+0x1e77c5]        # 2f97f12 <typeinfo name for GameCore::Unit::Operations::SpyGreatWorkHeist+0xc2>
    0x2db074d: lea    rdi,[rsp+0x88]
    0x2db0755: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db075a: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db075f: mov    rbx,rax
    0x2db0762: mov    rax,QWORD PTR [rbp+0x0]
    0x2db0766: mov    rdi,rbp
    0x2db0769: call   QWORD PTR [rax+0x10]
    0x2db076c: mov    ebp,eax
    0x2db076e: lea    rdi,[rsp+0x8]
    0x2db0773: lea    rsi,[rsp+0x88]
    0x2db077b: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2db0780: lea    r8,[rsp+0x8]
    0x2db0785: mov    rdi,r15
    0x2db0788: mov    rsi,rbx
    0x2db078b: mov    edx,ebp
    0x2db078d: mov    rcx,r14
    0x2db0790: call   1f210c0 <GameCore::Rules::Espionage::Instance::BuildOperationConfirmationText(GameCore::UnitOperationTypes, GameCore::Unit::Instance*, Localization::String)@plt>
    0x2db0795: lea    rdi,[rsp+0x8]
    0x2db079a: call   1e2f960 <Localization::String::~String()@plt>
    0x2db079f: lea    rdi,[rsp+0x88]
    0x2db07a7: call   1e2f960 <Localization::String::~String()@plt>
    0x2db07ac: mov    rax,r15
    0x2db07af: add    rsp,0x108
    0x2db07b6: pop    rbx
    0x2db07b7: pop    r14
    0x2db07b9: pop    r15
    0x2db07bb: pop    rbp
    0x2db07bc: ret
    0x2db07bd: mov    rbx,rax
    0x2db07c0: lea    rdi,[rsp+0x8]
    0x2db07c5: call   1e2f960 <Localization::String::~String()@plt>
    0x2db07ca: jmp    2db07cf
    0x2db07cc: mov    rbx,rax
    0x2db07cf: lea    rdi,[rsp+0x88]
    0x2db07d7: call   1e2f960 <Localization::String::~String()@plt>
    0x2db07dc: mov    rdi,rbx
    0x2db07df: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2db0730);
}

// XP2 pending 0x2db07f0
xp2::Type<"Localization::String"> SpyGreatWorkHeist::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2db07f0: push   r15
    0x2db07f2: push   r14
    0x2db07f4: push   r13
    0x2db07f6: push   r12
    0x2db07f8: push   rbx
    0x2db07f9: sub    rsp,0x10
    0x2db07fd: mov    rbx,rcx
    0x2db0800: mov    r15,rdx
    0x2db0803: mov    r13,rsi
    0x2db0806: mov    r12,rdi
    0x2db0809: test   rbx,rbx
    0x2db080c: je     2db0887
    0x2db080e: call   1f25880 <GameCore::Definitions::GetGreatWorkDefinitions()@plt>
    0x2db0813: mov    r14,rax
    0x2db0816: mov    rax,QWORD PTR [rbx]
    0x2db0819: mov    rdi,rbx
    0x2db081c: call   QWORD PTR [rax+0x38]
    0x2db081f: lea    rbx,[rsp+0x8]
    0x2db0824: mov    rdi,rbx
    0x2db0827: mov    rsi,rax
    0x2db082a: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2db082f: mov    rdi,rbx
    0x2db0832: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x2db0837: test   rax,rax
    0x2db083a: je     2db0887
    0x2db083c: mov    rcx,QWORD PTR [r13+0x0]
    0x2db0840: mov    rdi,r13
    0x2db0843: mov    rsi,r15
    0x2db0846: mov    rdx,rax
    0x2db0849: call   QWORD PTR [rcx+0xd0]
    0x2db084f: mov    ebx,eax
    0x2db0851: cmp    ebx,0xffffffff
    0x2db0854: je     2db0887
    0x2db0856: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x2db085b: mov    rdi,rax
    0x2db085e: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x2db0863: mov    rdi,rax
    0x2db0866: mov    esi,ebx
    0x2db0868: call   1f3e2e0 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2db086d: mov    esi,DWORD PTR [rax]
    0x2db086f: mov    rdi,r14
    0x2db0872: call   1edea40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::At(unsigned int) const@plt>
    0x2db0877: mov    rdi,rax
    0x2db087a: call   1e56e60 <GameCore::Definition::GreatWork::GetName() const@plt>
    0x2db087f: mov    rdi,r12
    0x2db0882: mov    rsi,rax
    0x2db0885: jmp    2db0891
    0x2db0887: lea    rsi,[rip+0x4c4c4]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2db088e: mov    rdi,r12
    0x2db0891: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2db0896: mov    rax,r12
    0x2db0899: add    rsp,0x10
    0x2db089d: pop    rbx
    0x2db089e: pop    r12
    0x2db08a0: pop    r13
    0x2db08a2: pop    r14
    0x2db08a4: pop    r15
    0x2db08a6: ret
    */
    xp2::unimplemented(0x2db07f0);
}

// XP2 pending 0x2db1360
SpyGreatWorkHeist::~SpyGreatWorkHeist() {
    /* XP2 assembly
    0x2db1360: push   rbx
    0x2db1361: mov    rbx,rdi
    0x2db1364: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2db1369: mov    rdi,rbx
    0x2db136c: pop    rbx
    0x2db136d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2db1360);
}

} // namespace xp2::GameCore::Unit::Operations
