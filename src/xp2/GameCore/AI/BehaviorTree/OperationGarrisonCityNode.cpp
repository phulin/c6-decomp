#include "xp2/GameCore/AI/BehaviorTree/OperationGarrisonCityNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26f62b0
GameCore::AI::BehaviorTree::ACTION_STATE OperationGarrisonCityNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26f62b0: push   rbp
    0x26f62b1: push   r14
    0x26f62b3: push   rbx
    0x26f62b4: sub    rsp,0x20
    0x26f62b8: mov    rbx,rdx
    0x26f62bb: mov    r14,rsi
    0x26f62be: mov    rdi,rbx
    0x26f62c1: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f62c6: mov    rdi,rax
    0x26f62c9: call   1ed10e0 <GameCore::AI::Operation::Operation::IsFinished() const@plt>
    0x26f62ce: mov    ebp,0x1
    0x26f62d3: test   al,al
    0x26f62d5: jne    26f6323
    0x26f62d7: lea    rdi,[rsp+0x8]
    0x26f62dc: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f62e1: mov    rdi,r14
    0x26f62e4: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26f62e9: mov    rbp,rax
    0x26f62ec: mov    rdi,rbx
    0x26f62ef: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26f62f4: lea    rdx,[rsp+0x8]
    0x26f62f9: mov    rdi,rbp
    0x26f62fc: mov    esi,eax
    0x26f62fe: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26f6303: lea    rbx,[rsp+0x8]
    0x26f6308: mov    rdi,rbx
    0x26f630b: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f6310: xor    ebp,ebp
    0x26f6312: test   eax,eax
    0x26f6314: sete   bpl
    0x26f6318: or     ebp,0x2
    0x26f631b: mov    rdi,rbx
    0x26f631e: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f6323: mov    eax,ebp
    0x26f6325: add    rsp,0x20
    0x26f6329: pop    rbx
    0x26f632a: pop    r14
    0x26f632c: pop    rbp
    0x26f632d: ret
    0x26f632e: mov    rbx,rax
    0x26f6331: lea    rdi,[rsp+0x8]
    0x26f6336: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f633b: mov    rdi,rbx
    0x26f633e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26f62b0);
}

// XP2 pending 0x26f6350
const char * OperationGarrisonCityNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f6350: mov    rdi,rcx
    0x26f6353: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26f6350);
}

// XP2 pending 0x26f6360
void OperationGarrisonCityNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26f6360: push   rbp
    0x26f6361: push   r15
    0x26f6363: push   r14
    0x26f6365: push   r13
    0x26f6367: push   r12
    0x26f6369: push   rbx
    0x26f636a: sub    rsp,0x78
    0x26f636e: mov    rbp,rcx
    0x26f6371: mov    rbx,rsi
    0x26f6374: mov    rdi,rbx
    0x26f6377: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f637c: mov    QWORD PTR [rsp+0x50],rax
    0x26f6381: mov    rdi,rax
    0x26f6384: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f6389: lea    rdi,[rsp+0x8]
    0x26f638e: mov    rsi,rax
    0x26f6391: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f6396: lea    rdi,[rsp+0x60]
    0x26f639b: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f63a0: mov    QWORD PTR [rsp+0x58],rbp
    0x26f63a5: mov    rdi,rbp
    0x26f63a8: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26f63ad: mov    rbp,rax
    0x26f63b0: mov    rdi,rbx
    0x26f63b3: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26f63b8: lea    rdx,[rsp+0x60]
    0x26f63bd: mov    rdi,rbp
    0x26f63c0: mov    esi,eax
    0x26f63c2: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26f63c7: lea    rbx,[rsp+0x60]
    0x26f63cc: mov    rdi,rbx
    0x26f63cf: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26f63d4: mov    r12,rax
    0x26f63d7: mov    rdi,rbx
    0x26f63da: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26f63df: mov    r13,rax
    0x26f63e2: xor    eax,eax
    0x26f63e4: cmp    r12,r13
    0x26f63e7: je     26f6585
    0x26f63ed: mov    QWORD PTR [rsp+0x20],rax
    0x26f63f2: lea    rbp,[rsp+0x8]
    0x26f63f7: xor    r15d,r15d
    0x26f63fa: mov    DWORD PTR [rsp+0x14],0x0
    0x26f6402: mov    DWORD PTR [rsp+0x4],0x0
    0x26f640a: xor    ebx,ebx
    0x26f640c: xor    eax,eax
    0x26f640e: mov    QWORD PTR [rsp+0x18],rax
    0x26f6413: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f6420: mov    rdi,QWORD PTR [rsp+0x58]
    0x26f6425: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f642a: mov    esi,DWORD PTR [r12]
    0x26f642e: mov    rdi,rax
    0x26f6431: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f6436: mov    r14,rax
    0x26f6439: mov    rdi,r14
    0x26f643c: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f6441: mov    rdi,rax
    0x26f6444: mov    rsi,rbp
    0x26f6447: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f644c: test   al,al
    0x26f644e: je     26f6490
    0x26f6450: xor    esi,esi
    0x26f6452: mov    rdi,r14
    0x26f6455: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x26f645a: mov    QWORD PTR [rsp+0x20],rax
    0x26f645f: mov    rbx,rbp
    0x26f6462: mov    rdi,r14
    0x26f6465: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x26f646a: mov    ebp,eax
    0x26f646c: mov    rdi,r14
    0x26f646f: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x26f6474: mov    r15d,eax
    0x26f6477: add    r15d,0xfffffffb
    0x26f647b: cmp    ebp,r15d
    0x26f647e: cmovge r15d,ebp
    0x26f6482: mov    rbp,rbx
    0x26f6485: jmp    26f6573
    0x26f648a: nop    WORD PTR [rax+rax*1+0x0]
    0x26f6490: mov    rdi,r14
    0x26f6493: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26f6498: test   rax,rax
    0x26f649b: je     26f6570
    0x26f64a1: mov    rdi,r14
    0x26f64a4: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26f64a9: mov    edx,0x1
    0x26f64ae: xor    ecx,ecx
    0x26f64b0: xor    r8d,r8d
    0x26f64b3: xor    r9d,r9d
    0x26f64b6: mov    rdi,rax
    0x26f64b9: mov    rsi,rbp
    0x26f64bc: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26f64c1: test   al,al
    0x26f64c3: je     26f6570
    0x26f64c9: mov    rdi,r14
    0x26f64cc: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x26f64d1: cmp    eax,DWORD PTR [rsp+0x4]
    0x26f64d5: jle    26f64f2
    0x26f64d7: mov    rdi,r14
    0x26f64da: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x26f64df: cmp    eax,r15d
    0x26f64e2: jle    26f64f2
    0x26f64e4: mov    rdi,r14
    0x26f64e7: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x26f64ec: mov    DWORD PTR [rsp+0x4],eax
    0x26f64f0: jmp    26f6519
    0x26f64f2: mov    rdi,r14
    0x26f64f5: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x26f64fa: test   r15d,r15d
    0x26f64fd: jne    26f651e
    0x26f64ff: add    eax,0xfffffffb
    0x26f6502: cmp    eax,DWORD PTR [rsp+0x4]
    0x26f6506: jle    26f651e
    0x26f6508: mov    rdi,r14
    0x26f650b: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x26f6510: mov    DWORD PTR [rsp+0x4],eax
    0x26f6514: add    DWORD PTR [rsp+0x4],0xfffffffb
    0x26f6519: mov    QWORD PTR [rsp+0x18],r14
    0x26f651e: xor    esi,esi
    0x26f6520: mov    rdi,r14
    0x26f6523: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x26f6528: cmp    eax,DWORD PTR [rsp+0x14]
    0x26f652c: jle    26f6570
    0x26f652e: xor    esi,esi
    0x26f6530: mov    rdi,r14
    0x26f6533: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x26f6538: cmp    eax,DWORD PTR [rsp+0x20]
    0x26f653c: jle    26f6570
    0x26f653e: xor    esi,esi
    0x26f6540: mov    rdi,r14
    0x26f6543: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x26f6548: mov    DWORD PTR [rsp+0x14],eax
    0x26f654c: mov    eax,DWORD PTR [rsp+0x4]
    0x26f6550: or     eax,r15d
    0x26f6553: mov    rax,QWORD PTR [rsp+0x18]
    0x26f6558: cmovne r14,rax
    0x26f655c: test   rax,rax
    0x26f655f: cmove  rax,r14
    0x26f6563: mov    QWORD PTR [rsp+0x18],rax
    0x26f6568: nop    DWORD PTR [rax+rax*1+0x0]
    0x26f6570: mov    r14,rbx
    0x26f6573: add    r12,0x4
    0x26f6577: mov    rbx,r14
    0x26f657a: cmp    r13,r12
    0x26f657d: jne    26f6420
    0x26f6583: jmp    26f65a7
    0x26f6585: mov    QWORD PTR [rsp+0x18],rax
    0x26f658a: xor    r14d,r14d
    0x26f658d: mov    DWORD PTR [rsp+0x4],0x0
    0x26f6595: mov    DWORD PTR [rsp+0x14],0x0
    0x26f659d: xor    r15d,r15d
    0x26f65a0: xor    eax,eax
    0x26f65a2: mov    QWORD PTR [rsp+0x20],rax
    0x26f65a7: mov    rbx,QWORD PTR [rsp+0x50]
    0x26f65ac: mov    rdi,rbx
    0x26f65af: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26f65b4: mov    rbp,rax
    0x26f65b7: mov    rdi,rbx
    0x26f65ba: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26f65bf: mov    rbx,rax
    0x26f65c2: mov    r13,QWORD PTR [rsp+0x18]
    0x26f65c7: mov    r12b,0x1
    0x26f65ca: cmp    rbp,rbx
    0x26f65cd: je     26f65f0
    0x26f65cf: nop
    0x26f65d0: mov    rdi,rbp
    0x26f65d3: call   1ed6fa0 <GameCore::AI::Operation::OperationTeam::GetStrengthAdvantage() const@plt>
    0x26f65d8: cmp    eax,0xa
    0x26f65db: jle    26f65e0
    0x26f65dd: xor    r12d,r12d
    0x26f65e0: add    rbp,0x118
    0x26f65e7: cmp    rbx,rbp
    0x26f65ea: jne    26f65d0
    0x26f65ec: and    r12b,0x1
    0x26f65f0: test   r14,r14
    0x26f65f3: je     26f661b
    0x26f65f5: mov    esi,0x1
    0x26f65fa: mov    rdi,r14
    0x26f65fd: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f6602: cmp    r15d,DWORD PTR [rsp+0x4]
    0x26f6607: jge    26f6766
    0x26f660d: test   r13,r13
    0x26f6610: jne    26f6786
    0x26f6616: jmp    26f68b0
    0x26f661b: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26f6620: mov    rcx,QWORD PTR [rax]
    0x26f6623: mov    rdi,rax
    0x26f6626: call   QWORD PTR [rcx+0xc0]
    0x26f662c: lea    rsi,[rsp+0x8]
    0x26f6631: xor    edx,edx
    0x26f6633: mov    rdi,rax
    0x26f6636: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x26f663b: mov    rbx,rax
    0x26f663e: mov    rdi,rbx
    0x26f6641: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x26f6646: mov    rbp,rax
    0x26f6649: mov    rdi,rbx
    0x26f664c: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x26f6651: mov    rbx,rax
    0x26f6654: cmp    rbp,rbx
    0x26f6657: je     26f669a
    0x26f6659: nop    DWORD PTR [rax+0x0]
    0x26f6660: mov    rdi,rbp
    0x26f6663: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x26f6668: mov    r14,rax
    0x26f666b: test   r14,r14
    0x26f666e: je     26f6691
    0x26f6670: mov    rdi,r14
    0x26f6673: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x26f6678: test   eax,eax
    0x26f667a: je     26f65f5
    0x26f6680: mov    rdi,r14
    0x26f6683: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x26f6688: cmp    eax,0x3
    0x26f668b: je     26f65f5
    0x26f6691: add    rbp,0x8
    0x26f6695: cmp    rbx,rbp
    0x26f6698: jne    26f6660
    0x26f669a: test   r13,r13
    0x26f669d: je     26f6908
    0x26f66a3: mov    esi,0x1
    0x26f66a8: mov    rdi,r13
    0x26f66ab: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f66b0: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26f66b5: mov    rcx,QWORD PTR [rax]
    0x26f66b8: mov    rdi,rax
    0x26f66bb: call   QWORD PTR [rcx+0xc0]
    0x26f66c1: mov    rbx,rax
    0x26f66c4: mov    rdi,r13
    0x26f66c7: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x26f66cc: lea    rsi,[rsp+0x8]
    0x26f66d1: mov    rdi,rbx
    0x26f66d4: mov    edx,eax
    0x26f66d6: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x26f66db: xor    edx,edx
    0x26f66dd: mov    rdi,r13
    0x26f66e0: mov    rsi,rax
    0x26f66e3: call   1e35a90 <GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(GameCore::Unit::Instance const*, GameCore::Map::ComponentIDFixedVector const&, bool)@plt>
    0x26f66e8: test   eax,eax
    0x26f66ea: jne    26f6908
    0x26f66f0: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f66f5: mov    rbx,rax
    0x26f66f8: mov    rax,QWORD PTR [rbx]
    0x26f66fb: mov    rbp,QWORD PTR [rax+0x68]
    0x26f66ff: mov    esi,DWORD PTR [rsp+0x8]
    0x26f6703: mov    edx,DWORD PTR [rsp+0xc]
    0x26f6707: lea    rdi,[rsp+0x30]
    0x26f670c: xor    ecx,ecx
    0x26f670e: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26f6713: lea    rdx,[rsp+0x30]
    0x26f6718: xor    ecx,ecx
    0x26f671a: mov    rdi,rbx
    0x26f671d: mov    rsi,r13
    0x26f6720: call   rbp
    0x26f6722: lea    rdi,[rsp+0x30]
    0x26f6727: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f672c: mov    rdi,r13
    0x26f672f: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f6734: lea    rsi,[rsp+0x8]
    0x26f6739: mov    rdi,rax
    0x26f673c: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f6741: test   al,al
    0x26f6743: je     26f6908
    0x26f6749: mov    rdi,r13
    0x26f674c: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x26f6751: test   eax,eax
    0x26f6753: jne    26f6908
    0x26f6759: mov    rdi,r13
    0x26f675c: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x26f6761: jmp    26f6908
    0x26f6766: test   r13,r13
    0x26f6769: je     26f68b0
    0x26f676f: test   r15d,r15d
    0x26f6772: jg     26f68b0
    0x26f6778: mov    eax,DWORD PTR [rsp+0x14]
    0x26f677c: cmp    DWORD PTR [rsp+0x20],eax
    0x26f6780: jge    26f68b0
    0x26f6786: mov    esi,0x1
    0x26f678b: mov    rdi,r13
    0x26f678e: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f6793: lea    rbx,[rsp+0x28]
    0x26f6798: mov    rdi,rbx
    0x26f679b: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26f67a0: mov    rdi,r13
    0x26f67a3: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26f67a8: lea    rsi,[rsp+0x8]
    0x26f67ad: mov    edx,0x1
    0x26f67b2: mov    ecx,0x1
    0x26f67b7: mov    r8d,0x1
    0x26f67bd: mov    rdi,rax
    0x26f67c0: mov    r9,rbx
    0x26f67c3: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26f67c8: lea    rdi,[rsp+0x28]
    0x26f67cd: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26f67d2: test   al,al
    0x26f67d4: je     26f682b
    0x26f67d6: mov    rdi,r13
    0x26f67d9: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f67de: lea    rdi,[rsp+0x28]
    0x26f67e3: mov    rsi,rax
    0x26f67e6: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f67eb: test   al,al
    0x26f67ed: je     26f682b
    0x26f67ef: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f67f4: mov    rbx,rax
    0x26f67f7: mov    rax,QWORD PTR [rbx]
    0x26f67fa: mov    rbp,QWORD PTR [rax+0x68]
    0x26f67fe: mov    esi,DWORD PTR [rsp+0x28]
    0x26f6802: mov    edx,DWORD PTR [rsp+0x2c]
    0x26f6806: lea    rdi,[rsp+0x30]
    0x26f680b: xor    ecx,ecx
    0x26f680d: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26f6812: lea    rdx,[rsp+0x30]
    0x26f6817: xor    ecx,ecx
    0x26f6819: mov    rdi,rbx
    0x26f681c: mov    rsi,r13
    0x26f681f: call   rbp
    0x26f6821: lea    rdi,[rsp+0x30]
    0x26f6826: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f682b: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f6830: mov    rbx,rax
    0x26f6833: mov    rax,QWORD PTR [rbx]
    0x26f6836: mov    rbp,QWORD PTR [rax+0x68]
    0x26f683a: mov    esi,DWORD PTR [rsp+0x8]
    0x26f683e: mov    edx,DWORD PTR [rsp+0xc]
    0x26f6842: lea    rdi,[rsp+0x30]
    0x26f6847: xor    ecx,ecx
    0x26f6849: call   1f4f220 <GameCore::Unit::Operations::SwapUnits::MakeRequest(int, int, int)@plt>
    0x26f684e: lea    rdx,[rsp+0x30]
    0x26f6853: xor    ecx,ecx
    0x26f6855: mov    rdi,rbx
    0x26f6858: mov    rsi,r13
    0x26f685b: call   rbp
    0x26f685d: lea    rdi,[rsp+0x30]
    0x26f6862: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f6867: mov    rdi,r13
    0x26f686a: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f686f: lea    rsi,[rsp+0x8]
    0x26f6874: mov    rdi,rax
    0x26f6877: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f687c: test   al,al
    0x26f687e: je     26f6888
    0x26f6880: mov    rdi,r13
    0x26f6883: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x26f6888: mov    esi,0x4
    0x26f688d: mov    rdi,r13
    0x26f6890: call   1e5f180 <GameCore::Unit::Instance::SetAIType(GameCore::UnitAITypes)@plt>
    0x26f6895: mov    rdi,r14
    0x26f6898: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26f689d: mov    edi,eax
    0x26f689f: call   1e81280 <GameCore::AI::UnitProduction::DefaultUnitAi(GameCore::UnitTypes)@plt>
    0x26f68a4: mov    rdi,r14
    0x26f68a7: mov    esi,eax
    0x26f68a9: call   1e5f180 <GameCore::Unit::Instance::SetAIType(GameCore::UnitAITypes)@plt>
    0x26f68ae: jmp    26f6908
    0x26f68b0: mov    rdi,r14
    0x26f68b3: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x26f68b8: test   r12b,r12b
    0x26f68bb: je     26f68fb
    0x26f68bd: test   eax,eax
    0x26f68bf: jne    26f68fb
    0x26f68c1: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f68c6: mov    rbx,rax
    0x26f68c9: mov    rax,QWORD PTR [rbx]
    0x26f68cc: mov    rbp,QWORD PTR [rax+0x68]
    0x26f68d0: lea    rdi,[rsp+0x30]
    0x26f68d5: call   1f2afd0 <GameCore::Unit::Operations::Fortify::MakeRequest()@plt>
    0x26f68da: lea    rdx,[rsp+0x30]
    0x26f68df: xor    ecx,ecx
    0x26f68e1: mov    rdi,rbx
    0x26f68e4: mov    rsi,r14
    0x26f68e7: call   rbp
    0x26f68e9: lea    rdi,[rsp+0x30]
    0x26f68ee: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f68f3: mov    rdi,r14
    0x26f68f6: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x26f68fb: mov    esi,0x4
    0x26f6900: mov    rdi,r14
    0x26f6903: call   1e5f180 <GameCore::Unit::Instance::SetAIType(GameCore::UnitAITypes)@plt>
    0x26f6908: lea    rdi,[rsp+0x60]
    0x26f690d: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f6912: add    rsp,0x78
    0x26f6916: pop    rbx
    0x26f6917: pop    r12
    0x26f6919: pop    r13
    0x26f691b: pop    r14
    0x26f691d: pop    r15
    0x26f691f: pop    rbp
    0x26f6920: ret
    0x26f6921: jmp    26f692f
    0x26f6923: jmp    26f6954
    0x26f6925: jmp    26f692f
    0x26f6927: jmp    26f6954
    0x26f6929: jmp    26f692f
    0x26f692b: jmp    26f6954
    0x26f692d: jmp    26f6954
    0x26f692f: mov    rbx,rax
    0x26f6932: lea    rdi,[rsp+0x30]
    0x26f6937: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f693c: jmp    26f6957
    0x26f693e: jmp    26f6954
    0x26f6940: jmp    26f6954
    0x26f6942: jmp    26f6954
    0x26f6944: jmp    26f6954
    0x26f6946: jmp    26f6954
    0x26f6948: jmp    26f6954
    0x26f694a: jmp    26f6954
    0x26f694c: jmp    26f6954
    0x26f694e: jmp    26f6954
    0x26f6950: jmp    26f6954
    0x26f6952: jmp    26f6954
    0x26f6954: mov    rbx,rax
    0x26f6957: lea    rdi,[rsp+0x60]
    0x26f695c: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f6961: mov    rdi,rbx
    0x26f6964: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26f6360);
}

} // namespace xp2::GameCore::AI::BehaviorTree
