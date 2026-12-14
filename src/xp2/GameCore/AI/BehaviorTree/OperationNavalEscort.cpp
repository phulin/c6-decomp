#include "xp2/GameCore/AI/BehaviorTree/OperationNavalEscort.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26fcfa0
GameCore::AI::BehaviorTree::ACTION_STATE OperationNavalEscort::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26fcfa0: push   rbp
    0x26fcfa1: push   r15
    0x26fcfa3: push   r14
    0x26fcfa5: push   r13
    0x26fcfa7: push   r12
    0x26fcfa9: push   rbx
    0x26fcfaa: sub    rsp,0xe8
    0x26fcfb1: mov    r13,rdx
    0x26fcfb4: mov    r15,rsi
    0x26fcfb7: mov    r12,rdi
    0x26fcfba: mov    rdi,r13
    0x26fcfbd: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26fcfc2: mov    rbx,rax
    0x26fcfc5: test   rbx,rbx
    0x26fcfc8: je     26fd1cc
    0x26fcfce: mov    QWORD PTR [r12+0x10],0x0
    0x26fcfd7: lea    rdi,[rsp+0x80]
    0x26fcfdf: call   1eb6d60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::Vector()@plt>
    0x26fcfe4: mov    rdi,rbx
    0x26fcfe7: call   1e63d70 <GameCore::AI::Operation::Operation::begin()@plt>
    0x26fcfec: mov    rbp,rax
    0x26fcfef: mov    rdi,rbx
    0x26fcff2: call   1ef9660 <GameCore::AI::Operation::Operation::end()@plt>
    0x26fcff7: mov    QWORD PTR [rsp+0x48],rbx
    0x26fcffc: cmp    rbp,rax
    0x26fcfff: je     26fd1d6
    0x26fd005: xor    ecx,ecx
    0x26fd007: mov    QWORD PTR [rsp+0x8],rcx
    0x26fd00c: mov    QWORD PTR [rsp+0x40],rax
    0x26fd011: mov    rdi,rbp
    0x26fd014: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26fd019: mov    r14,rax
    0x26fd01c: mov    QWORD PTR [rsp+0x20],rbp
    0x26fd021: mov    rdi,rbp
    0x26fd024: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26fd029: mov    rbp,rax
    0x26fd02c: jmp    26fd034
    0x26fd02e: xchg   ax,ax
    0x26fd030: add    r14,0x4
    0x26fd034: cmp    r14,rbp
    0x26fd037: je     26fd1b0
    0x26fd03d: mov    rdi,r15
    0x26fd040: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26fd045: mov    esi,DWORD PTR [r14]
    0x26fd048: mov    rdi,rax
    0x26fd04b: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26fd050: mov    rbx,rax
    0x26fd053: test   rbx,rbx
    0x26fd056: je     26fd030
    0x26fd058: mov    rdi,rbx
    0x26fd05b: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26fd060: test   al,al
    0x26fd062: jne    26fd030
    0x26fd064: mov    rdi,rbx
    0x26fd067: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26fd06c: cmp    eax,0x2
    0x26fd06f: jne    26fd12e
    0x26fd075: mov    rdi,rbx
    0x26fd078: call   1e0c1a0 <GameCore::Unit::CInstance::IsEmbarked() const@plt>
    0x26fd07d: test   al,al
    0x26fd07f: je     26fd12e
    0x26fd085: mov    rdi,rbx
    0x26fd088: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fd08d: mov    rdi,rax
    0x26fd090: lea    rsi,[rsp+0x80]
    0x26fd098: call   1e6d100 <GameCore::Formation::Instance::GetUnits(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >*) const@plt>
    0x26fd09d: mov    QWORD PTR [rsp+0x18],r15
    0x26fd0a2: lea    rbx,[rsp+0x80]
    0x26fd0aa: mov    rdi,rbx
    0x26fd0ad: call   1ee41f0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::begin()@plt>
    0x26fd0b2: mov    r15,rax
    0x26fd0b5: mov    rdi,rbx
    0x26fd0b8: call   1f2d120 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::end()@plt>
    0x26fd0bd: mov    rbx,rax
    0x26fd0c0: cmp    r15,rbx
    0x26fd0c3: je     26fd162
    0x26fd0c9: mov    QWORD PTR [rsp+0x10],rbp
    0x26fd0ce: mov    QWORD PTR [rsp+0x30],r13
    0x26fd0d3: mov    QWORD PTR [rsp+0x38],r12
    0x26fd0d8: xor    r12d,r12d
    0x26fd0db: xor    ebp,ebp
    0x26fd0dd: nop    DWORD PTR [rax]
    0x26fd0e0: mov    r13,QWORD PTR [r15]
    0x26fd0e3: mov    rdi,r13
    0x26fd0e6: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26fd0eb: cmp    eax,0x2
    0x26fd0ee: jne    26fd100
    0x26fd0f0: add    ebp,0x1
    0x26fd0f3: jmp    26fd10f
    0x26fd0f5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26fd100: mov    rdi,r13
    0x26fd103: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26fd108: cmp    eax,0x1
    0x26fd10b: adc    r12d,0x0
    0x26fd10f: add    r15,0x8
    0x26fd113: cmp    rbx,r15
    0x26fd116: jne    26fd0e0
    0x26fd118: test   r12d,r12d
    0x26fd11b: je     26fd16f
    0x26fd11d: mov    r12,QWORD PTR [rsp+0x38]
    0x26fd122: mov    r13,QWORD PTR [rsp+0x30]
    0x26fd127: mov    r15,QWORD PTR [rsp+0x18]
    0x26fd12c: jmp    26fd199
    0x26fd12e: mov    rdi,rbx
    0x26fd131: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26fd136: test   eax,eax
    0x26fd138: jne    26fd030
    0x26fd13e: mov    rdi,rbx
    0x26fd141: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fd146: mov    rdi,rax
    0x26fd149: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x26fd14e: cmp    eax,0x1
    0x26fd151: jne    26fd030
    0x26fd157: add    DWORD PTR [r12+0x10],0xffffffff
    0x26fd15d: jmp    26fd030
    0x26fd162: add    DWORD PTR [r12+0x10],0x1
    0x26fd168: mov    r15,QWORD PTR [rsp+0x18]
    0x26fd16d: jmp    26fd19e
    0x26fd16f: mov    r12,QWORD PTR [rsp+0x38]
    0x26fd174: add    DWORD PTR [r12+0x10],0x1
    0x26fd17a: cmp    ebp,0x2
    0x26fd17d: mov    r13,QWORD PTR [rsp+0x30]
    0x26fd182: mov    r15,QWORD PTR [rsp+0x18]
    0x26fd187: jl     26fd199
    0x26fd189: mov    rax,QWORD PTR [rsp+0x8]
    0x26fd18e: lea    eax,[rax+rbp*1]
    0x26fd191: add    eax,0xffffffff
    0x26fd194: mov    QWORD PTR [rsp+0x8],rax
    0x26fd199: mov    rbp,QWORD PTR [rsp+0x10]
    0x26fd19e: add    r14,0x4
    0x26fd1a2: cmp    r14,rbp
    0x26fd1a5: jne    26fd03d
    0x26fd1ab: nop    DWORD PTR [rax+rax*1+0x0]
    0x26fd1b0: mov    rbp,QWORD PTR [rsp+0x20]
    0x26fd1b5: add    rbp,0x118
    0x26fd1bc: mov    rax,QWORD PTR [rsp+0x40]
    0x26fd1c1: cmp    rbp,rax
    0x26fd1c4: jne    26fd011
    0x26fd1ca: jmp    26fd1dd
    0x26fd1cc: mov    eax,0x3
    0x26fd1d1: jmp    26fd2ec
    0x26fd1d6: xor    eax,eax
    0x26fd1d8: mov    QWORD PTR [rsp+0x8],rax
    0x26fd1dd: mov    rax,QWORD PTR [rsp+0x8]
    0x26fd1e2: sub    DWORD PTR [r12+0x10],eax
    0x26fd1e7: jle    26fd2da
    0x26fd1ed: lea    rdi,[rsp+0x50]
    0x26fd1f2: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26fd1f7: mov    r14,r15
    0x26fd1fa: mov    rdi,r15
    0x26fd1fd: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26fd202: mov    rbx,rax
    0x26fd205: mov    rdi,r13
    0x26fd208: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26fd20d: lea    rdx,[rsp+0x50]
    0x26fd212: mov    rdi,rbx
    0x26fd215: mov    esi,eax
    0x26fd217: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26fd21c: lea    rdi,[rsp+0x50]
    0x26fd221: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26fd226: mov    DWORD PTR [rsp+0x20],eax
    0x26fd22a: mov    ebx,DWORD PTR [r12+0x10]
    0x26fd22f: mov    rdi,QWORD PTR [rsp+0x48]
    0x26fd234: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26fd239: lea    rdi,[rsp+0x68]
    0x26fd23e: mov    ecx,0xffffffff
    0x26fd243: mov    esi,ebx
    0x26fd245: mov    rdx,rax
    0x26fd248: call   1f26640 <GameCore::AI::BehaviorTree::NavalEscortEvaluator::NavalEscortEvaluator(unsigned int, GameCore::PlotCoord const&, int)@plt>
    0x26fd24d: mov    rdi,r14
    0x26fd250: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26fd255: mov    r15,rax
    0x26fd258: mov    rdi,r13
    0x26fd25b: call   1e5edf0 <GameCore::AI::BehaviorTree::BehaviorTree::GetRecruitPriority() const@plt>
    0x26fd260: mov    ebx,eax
    0x26fd262: mov    rdi,r13
    0x26fd265: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26fd26a: mov    ebp,eax
    0x26fd26c: lea    rdi,[rsp+0x28]
    0x26fd271: mov    rsi,r13
    0x26fd274: call   1ebc330 <GameCore::AI::BehaviorTree::BehaviorTree::GetPresentValue() const@plt>
    0x26fd279: lea    rdi,[rsp+0x28]
    0x26fd27e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x26fd283: lea    rcx,[rsp+0x68]
    0x26fd288: xor    r9d,r9d
    0x26fd28b: mov    rdi,r15
    0x26fd28e: mov    esi,ebx
    0x26fd290: mov    edx,ebp
    0x26fd292: mov    r8d,eax
    0x26fd295: call   1e4f5a0 <GameCore::AI::Control::Manager::RecruitUnits(GameCore::AI::Control::ControlPriority, unsigned int, GameCore::AI::Control::UnitEvaluator*, int, bool) const@plt>
    0x26fd29a: mov    rdi,r14
    0x26fd29d: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26fd2a2: mov    rbx,rax
    0x26fd2a5: mov    rdi,r13
    0x26fd2a8: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26fd2ad: lea    rdx,[rsp+0x50]
    0x26fd2b2: mov    rdi,rbx
    0x26fd2b5: mov    esi,eax
    0x26fd2b7: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26fd2bc: lea    rbx,[rsp+0x50]
    0x26fd2c1: mov    rdi,rbx
    0x26fd2c4: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26fd2c9: sub    eax,DWORD PTR [rsp+0x20]
    0x26fd2cd: mov    DWORD PTR [r12+0x14],eax
    0x26fd2d2: mov    rdi,rbx
    0x26fd2d5: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fd2da: lea    rdi,[rsp+0x80]
    0x26fd2e2: call   1f279f0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::~Vector()@plt>
    0x26fd2e7: mov    eax,0x1
    0x26fd2ec: add    rsp,0xe8
    0x26fd2f3: pop    rbx
    0x26fd2f4: pop    r12
    0x26fd2f6: pop    r13
    0x26fd2f8: pop    r14
    0x26fd2fa: pop    r15
    0x26fd2fc: pop    rbp
    0x26fd2fd: ret
    0x26fd2fe: jmp    26fd31d
    0x26fd300: jmp    26fd308
    0x26fd302: jmp    26fd308
    0x26fd304: jmp    26fd31d
    0x26fd306: jmp    26fd31d
    0x26fd308: mov    rbx,rax
    0x26fd30b: lea    rdi,[rsp+0x50]
    0x26fd310: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fd315: jmp    26fd320
    0x26fd317: jmp    26fd31d
    0x26fd319: jmp    26fd31d
    0x26fd31b: jmp    26fd31d
    0x26fd31d: mov    rbx,rax
    0x26fd320: lea    rdi,[rsp+0x80]
    0x26fd328: call   1f279f0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::~Vector()@plt>
    0x26fd32d: mov    rdi,rbx
    0x26fd330: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26fcfa0);
}

// XP2 pending 0x26fd340
const char * OperationNavalEscort::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26fd340: push   rbx
    0x26fd341: mov    rbx,rcx
    0x26fd344: mov    edx,DWORD PTR [rdi+0x10]
    0x26fd347: mov    ecx,DWORD PTR [rdi+0x14]
    0x26fd34a: lea    rsi,[rip+0x809f55]        # 2f072a6 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x2a6>
    0x26fd351: xor    eax,eax
    0x26fd353: mov    rdi,rbx
    0x26fd356: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26fd35b: mov    rdi,rbx
    0x26fd35e: pop    rbx
    0x26fd35f: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26fd340);
}

// XP2 pending 0x26fd370
void OperationNavalEscort::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26fd370: push   rbp
    0x26fd371: push   r15
    0x26fd373: push   r14
    0x26fd375: push   r13
    0x26fd377: push   r12
    0x26fd379: push   rbx
    0x26fd37a: sub    rsp,0xd8
    0x26fd381: mov    r12,rcx
    0x26fd384: mov    rbx,rsi
    0x26fd387: mov    rbp,rdi
    0x26fd38a: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fd38f: test   rax,rax
    0x26fd392: je     26fd3a1
    0x26fd394: mov    rdi,rbp
    0x26fd397: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fd39c: mov    r14d,DWORD PTR [rax]
    0x26fd39f: jmp    26fd3a7
    0x26fd3a1: mov    r14d,0x1
    0x26fd3a7: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26fd3ac: mov    QWORD PTR [rsp+0x90],rax
    0x26fd3b4: mov    rdi,rbx
    0x26fd3b7: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26fd3bc: mov    rbp,rax
    0x26fd3bf: mov    rdi,r12
    0x26fd3c2: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26fd3c7: test   al,al
    0x26fd3c9: je     26fd3dd
    0x26fd3cb: add    rsp,0xd8
    0x26fd3d2: pop    rbx
    0x26fd3d3: pop    r12
    0x26fd3d5: pop    r13
    0x26fd3d7: pop    r14
    0x26fd3d9: pop    r15
    0x26fd3db: pop    rbp
    0x26fd3dc: ret
    0x26fd3dd: mov    rdi,rbp
    0x26fd3e0: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26fd3e5: mov    rdi,rax
    0x26fd3e8: mov    esi,r14d
    0x26fd3eb: call   1eafe00 <GameCore::AI::Operation::OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x26fd3f0: mov    QWORD PTR [rsp+0x30],rax
    0x26fd3f5: lea    rdi,[rsp+0x50]
    0x26fd3fa: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26fd3ff: mov    rdi,r12
    0x26fd402: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26fd407: mov    rbp,rax
    0x26fd40a: mov    rdi,rbx
    0x26fd40d: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26fd412: lea    rdx,[rsp+0x50]
    0x26fd417: mov    rdi,rbp
    0x26fd41a: mov    esi,eax
    0x26fd41c: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26fd421: lea    rdi,[rsp+0x38]
    0x26fd426: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26fd42b: lea    rdi,[rsp+0x50]
    0x26fd430: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26fd435: mov    esi,eax
    0x26fd437: lea    rdi,[rsp+0x38]
    0x26fd43c: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26fd441: lea    rdi,[rsp+0xc0]
    0x26fd449: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26fd44e: lea    rdi,[rsp+0x50]
    0x26fd453: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26fd458: mov    esi,eax
    0x26fd45a: lea    rdi,[rsp+0xc0]
    0x26fd462: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26fd467: lea    rdi,[rsp+0xa8]
    0x26fd46f: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26fd474: lea    rdi,[rsp+0x50]
    0x26fd479: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26fd47e: mov    esi,eax
    0x26fd480: lea    rdi,[rsp+0xa8]
    0x26fd488: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26fd48d: lea    rbx,[rsp+0x50]
    0x26fd492: mov    rdi,rbx
    0x26fd495: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fd49a: mov    rbp,rax
    0x26fd49d: mov    rdi,rbx
    0x26fd4a0: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fd4a5: mov    rbx,rax
    0x26fd4a8: cmp    rbp,rbx
    0x26fd4ab: je     26fd5a3
    0x26fd4b1: xor    r15d,r15d
    0x26fd4b4: mov    r13,rsp
    0x26fd4b7: lea    r14,[rsp+0x38]
    0x26fd4bc: nop    DWORD PTR [rax+0x0]
    0x26fd4c0: mov    rdi,r12
    0x26fd4c3: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26fd4c8: mov    esi,DWORD PTR [rbp+0x0]
    0x26fd4cb: mov    rdi,rax
    0x26fd4ce: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26fd4d3: mov    QWORD PTR [rsp],rax
    0x26fd4d7: test   rax,rax
    0x26fd4da: je     26fd590
    0x26fd4e0: mov    rdi,rax
    0x26fd4e3: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26fd4e8: test   al,al
    0x26fd4ea: jne    26fd590
    0x26fd4f0: mov    rdi,QWORD PTR [rsp]
    0x26fd4f4: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26fd4f9: mov    rdi,QWORD PTR [rsp]
    0x26fd4fd: test   eax,eax
    0x26fd4ff: je     26fd55b
    0x26fd501: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26fd506: cmp    eax,0x2
    0x26fd509: jne    26fd590
    0x26fd50f: mov    rdi,QWORD PTR [rsp]
    0x26fd513: call   1e0c1a0 <GameCore::Unit::CInstance::IsEmbarked() const@plt>
    0x26fd518: test   al,al
    0x26fd51a: je     26fd590
    0x26fd51c: mov    rdi,QWORD PTR [rsp]
    0x26fd520: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fd525: mov    rdi,rax
    0x26fd528: call   1e83990 <GameCore::Formation::Instance::GetDomain() const@plt>
    0x26fd52d: test   eax,eax
    0x26fd52f: je     26fd590
    0x26fd531: mov    rdi,QWORD PTR [rsp]
    0x26fd535: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fd53a: mov    rdi,rax
    0x26fd53d: call   1e83990 <GameCore::Formation::Instance::GetDomain() const@plt>
    0x26fd542: mov    r15b,0x1
    0x26fd545: test   eax,eax
    0x26fd547: je     26fd590
    0x26fd549: lea    rdi,[rsp+0xa8]
    0x26fd551: mov    rsi,r13
    0x26fd554: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26fd559: jmp    26fd590
    0x26fd55b: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fd560: mov    rdi,rax
    0x26fd563: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x26fd568: cmp    eax,0x2
    0x26fd56b: jb     26fd57f
    0x26fd56d: lea    rdi,[rsp+0xc0]
    0x26fd575: mov    rsi,r13
    0x26fd578: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26fd57d: jmp    26fd590
    0x26fd57f: mov    rdi,r14
    0x26fd582: mov    rsi,r13
    0x26fd585: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26fd58a: nop    WORD PTR [rax+rax*1+0x0]
    0x26fd590: add    rbp,0x4
    0x26fd594: cmp    rbx,rbp
    0x26fd597: jne    26fd4c0
    0x26fd59d: test   r15b,0x1
    0x26fd5a1: jne    26fd5e6
    0x26fd5a3: lea    rbp,[rsp+0x38]
    0x26fd5a8: mov    rdi,rbp
    0x26fd5ab: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fd5b0: mov    rbx,rax
    0x26fd5b3: mov    rdi,rbp
    0x26fd5b6: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fd5bb: mov    rbp,rax
    0x26fd5be: cmp    rbx,rbp
    0x26fd5c1: je     26fd5e6
    0x26fd5c3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26fd5d0: mov    rdi,QWORD PTR [rbx]
    0x26fd5d3: mov    esi,0xffffffff
    0x26fd5d8: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x26fd5dd: add    rbx,0x8
    0x26fd5e1: cmp    rbp,rbx
    0x26fd5e4: jne    26fd5d0
    0x26fd5e6: lea    rbp,[rsp+0xc0]
    0x26fd5ee: mov    rdi,rbp
    0x26fd5f1: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fd5f6: mov    rbx,rax
    0x26fd5f9: mov    rdi,rbp
    0x26fd5fc: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fd601: mov    r12,rax
    0x26fd604: cmp    rbx,r12
    0x26fd607: je     26fd6cd
    0x26fd60d: lea    r14,[rsp+0xa0]
    0x26fd615: mov    r15,rsp
    0x26fd618: lea    r13,[rsp+0x68]
    0x26fd61d: nop    DWORD PTR [rax]
    0x26fd620: mov    rsi,QWORD PTR [rbx]
    0x26fd623: mov    rdi,r14
    0x26fd626: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x26fd62b: xor    esi,esi
    0x26fd62d: mov    rdi,r15
    0x26fd630: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26fd635: mov    rdi,r14
    0x26fd638: mov    rsi,r15
    0x26fd63b: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26fd640: test   al,al
    0x26fd642: je     26fd6c0
    0x26fd644: mov    rax,QWORD PTR [rsp+0x30]
    0x26fd649: mov    esi,DWORD PTR [rax]
    0x26fd64b: mov    edx,DWORD PTR [rax+0x4]
    0x26fd64e: xor    ecx,ecx
    0x26fd650: mov    rdi,r15
    0x26fd653: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26fd658: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26fd65d: mov    rbp,QWORD PTR [rax]
    0x26fd660: mov    rsi,QWORD PTR [rbx]
    0x26fd663: xor    ecx,ecx
    0x26fd665: mov    rdi,rax
    0x26fd668: mov    rdx,r15
    0x26fd66b: call   QWORD PTR [rbp+0x68]
    0x26fd66e: mov    rdi,QWORD PTR [rbx]
    0x26fd671: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fd676: mov    rdi,rax
    0x26fd679: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x26fd67e: cmp    eax,0x1
    0x26fd681: jne    26fd6b8
    0x26fd683: mov    rsi,QWORD PTR [rbx]
    0x26fd686: lea    rdi,[rsp+0x28]
    0x26fd68b: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x26fd690: xor    esi,esi
    0x26fd692: mov    rdi,r13
    0x26fd695: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26fd69a: lea    rdi,[rsp+0x28]
    0x26fd69f: mov    rsi,r13
    0x26fd6a2: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26fd6a7: test   al,al
    0x26fd6a9: je     26fd6b8
    0x26fd6ab: lea    rdi,[rsp+0x38]
    0x26fd6b0: mov    rsi,rbx
    0x26fd6b3: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26fd6b8: mov    rdi,r15
    0x26fd6bb: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26fd6c0: add    rbx,0x8
    0x26fd6c4: cmp    r12,rbx
    0x26fd6c7: jne    26fd620
    0x26fd6cd: lea    rbx,[rsp+0xa8]
    0x26fd6d5: mov    rdi,rbx
    0x26fd6d8: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fd6dd: mov    r14,rax
    0x26fd6e0: mov    rdi,rbx
    0x26fd6e3: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fd6e8: mov    r12,rax
    0x26fd6eb: cmp    r14,r12
    0x26fd6ee: je     26fd9ee
    0x26fd6f4: lea    r13,[rsp+0x38]
    0x26fd6f9: mov    QWORD PTR [rsp+0x88],r12
    0x26fd701: mov    rdi,r13
    0x26fd704: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fd709: mov    rbx,rax
    0x26fd70c: mov    rdi,r13
    0x26fd70f: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fd714: mov    rbp,rax
    0x26fd717: cmp    rbx,rbp
    0x26fd71a: je     26fd9e1
    0x26fd720: xor    r15d,r15d
    0x26fd723: xor    r12d,r12d
    0x26fd726: cs nop WORD PTR [rax+rax*1+0x0]
    0x26fd730: mov    rdi,QWORD PTR [r14]
    0x26fd733: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fd738: mov    r13,rax
    0x26fd73b: mov    rdi,QWORD PTR [rbx]
    0x26fd73e: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fd743: mov    rdi,QWORD PTR [rsp+0x90]
    0x26fd74b: mov    rsi,r13
    0x26fd74e: mov    rdx,rax
    0x26fd751: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26fd756: test   r15,r15
    0x26fd759: je     26fd760
    0x26fd75b: cmp    eax,r12d
    0x26fd75e: jge    26fd766
    0x26fd760: mov    r15,QWORD PTR [rbx]
    0x26fd763: mov    r12d,eax
    0x26fd766: add    rbx,0x8
    0x26fd76a: cmp    rbp,rbx
    0x26fd76d: jne    26fd730
    0x26fd76f: test   r15,r15
    0x26fd772: mov    r12,QWORD PTR [rsp+0x88]
    0x26fd77a: lea    r13,[rsp+0x38]
    0x26fd77f: je     26fd9e1
    0x26fd785: mov    rdi,QWORD PTR [r14]
    0x26fd788: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fd78d: mov    ebx,DWORD PTR [rax]
    0x26fd78f: mov    rdi,QWORD PTR [r14]
    0x26fd792: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fd797: mov    edx,DWORD PTR [rax+0x4]
    0x26fd79a: xor    ecx,ecx
    0x26fd79c: mov    rdi,rsp
    0x26fd79f: mov    esi,ebx
    0x26fd7a1: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26fd7a6: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26fd7ab: mov    rbp,QWORD PTR [rax]
    0x26fd7ae: xor    ecx,ecx
    0x26fd7b0: mov    rdi,rax
    0x26fd7b3: mov    rsi,r15
    0x26fd7b6: mov    rdx,rsp
    0x26fd7b9: call   QWORD PTR [rbp+0x68]
    0x26fd7bc: mov    rdi,r15
    0x26fd7bf: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fd7c4: mov    rbx,rax
    0x26fd7c7: mov    rdi,QWORD PTR [r14]
    0x26fd7ca: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fd7cf: mov    rdi,rbx
    0x26fd7d2: mov    rsi,rax
    0x26fd7d5: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26fd7da: test   al,al
    0x26fd7dc: je     26fd842
    0x26fd7de: lea    rbx,[rsp+0x68]
    0x26fd7e3: mov    rdi,rbx
    0x26fd7e6: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x26fd7eb: lea    rbp,[rsp+0x98]
    0x26fd7f3: mov    rdi,rbp
    0x26fd7f6: mov    rsi,r15
    0x26fd7f9: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x26fd7fe: mov    rdi,rbp
    0x26fd801: mov    rsi,rbx
    0x26fd804: call   1f52960 <GameCore::Unit::Commands::EnterFormation::MakeRequests(GameCore::Player::UnitID const&, GameCore::Unit::Commands::Request*)@plt>
    0x26fd809: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26fd80e: mov    rbp,QWORD PTR [rax]
    0x26fd811: xor    ecx,ecx
    0x26fd813: xor    r8d,r8d
    0x26fd816: mov    rdi,rax
    0x26fd819: mov    rsi,r15
    0x26fd81c: mov    rdx,rbx
    0x26fd81f: call   QWORD PTR [rbp+0x50]
    0x26fd822: test   al,al
    0x26fd824: je     26fd83a
    0x26fd826: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26fd82b: mov    rcx,QWORD PTR [rax]
    0x26fd82e: mov    rdi,rax
    0x26fd831: mov    rsi,r15
    0x26fd834: mov    rdx,rbx
    0x26fd837: call   QWORD PTR [rcx+0x68]
    0x26fd83a: mov    rdi,rbx
    0x26fd83d: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26fd842: mov    rdi,QWORD PTR [r14]
    0x26fd845: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fd84a: lea    rdi,[rsp+0x20]
    0x26fd84f: mov    rsi,rax
    0x26fd852: call   1f0cea0 <GameCore::Formation::Instance::GetMovesRemaining() const@plt>
    0x26fd857: xor    esi,esi
    0x26fd859: lea    rbx,[rsp+0x68]
    0x26fd85e: mov    rdi,rbx
    0x26fd861: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26fd866: lea    rdi,[rsp+0x20]
    0x26fd86b: mov    rsi,rbx
    0x26fd86e: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26fd873: test   al,al
    0x26fd875: je     26fd9d9
    0x26fd87b: mov    rdi,QWORD PTR [r14]
    0x26fd87e: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fd883: mov    rbx,rax
    0x26fd886: mov    rdi,r15
    0x26fd889: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fd88e: mov    rdi,rbx
    0x26fd891: mov    rsi,rax
    0x26fd894: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26fd899: test   al,al
    0x26fd89b: je     26fd97b
    0x26fd8a1: mov    rdi,r15
    0x26fd8a4: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fd8a9: mov    ebx,DWORD PTR [rax]
    0x26fd8ab: mov    rdi,r15
    0x26fd8ae: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fd8b3: mov    edx,DWORD PTR [rax+0x4]
    0x26fd8b6: mov    ecx,0x8
    0x26fd8bb: lea    rdi,[rsp+0x68]
    0x26fd8c0: mov    esi,ebx
    0x26fd8c2: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26fd8c7: mov    rdi,rsp
    0x26fd8ca: lea    rbx,[rsp+0x68]
    0x26fd8cf: mov    rsi,rbx
    0x26fd8d2: call   1fa1a90 <GameCore::Unit::Operations::Request::operator=(GameCore::Unit::Operations::Request&&)@plt>
    0x26fd8d7: mov    rdi,rbx
    0x26fd8da: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26fd8df: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26fd8e4: mov    rbp,QWORD PTR [rax]
    0x26fd8e7: mov    rsi,QWORD PTR [r14]
    0x26fd8ea: xor    ecx,ecx
    0x26fd8ec: mov    rdi,rax
    0x26fd8ef: mov    rdx,rsp
    0x26fd8f2: call   QWORD PTR [rbp+0x68]
    0x26fd8f5: mov    rdi,r15
    0x26fd8f8: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fd8fd: mov    rbx,rax
    0x26fd900: mov    rdi,QWORD PTR [r14]
    0x26fd903: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fd908: mov    rdi,rbx
    0x26fd90b: mov    rsi,rax
    0x26fd90e: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26fd913: test   al,al
    0x26fd915: je     26fd97b
    0x26fd917: lea    rbx,[rsp+0x68]
    0x26fd91c: mov    rdi,rbx
    0x26fd91f: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x26fd924: mov    rsi,QWORD PTR [r14]
    0x26fd927: lea    rbp,[rsp+0x98]
    0x26fd92f: mov    rdi,rbp
    0x26fd932: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x26fd937: mov    rdi,rbp
    0x26fd93a: mov    rsi,rbx
    0x26fd93d: call   1f52960 <GameCore::Unit::Commands::EnterFormation::MakeRequests(GameCore::Player::UnitID const&, GameCore::Unit::Commands::Request*)@plt>
    0x26fd942: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26fd947: mov    rbp,QWORD PTR [rax]
    0x26fd94a: mov    rsi,QWORD PTR [r14]
    0x26fd94d: xor    ecx,ecx
    0x26fd94f: xor    r8d,r8d
    0x26fd952: mov    rdi,rax
    0x26fd955: mov    rdx,rbx
    0x26fd958: call   QWORD PTR [rbp+0x50]
    0x26fd95b: test   al,al
    0x26fd95d: je     26fd973
    0x26fd95f: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26fd964: mov    rcx,QWORD PTR [rax]
    0x26fd967: mov    rsi,QWORD PTR [r14]
    0x26fd96a: mov    rdi,rax
    0x26fd96d: mov    rdx,rbx
    0x26fd970: call   QWORD PTR [rcx+0x68]
    0x26fd973: mov    rdi,rbx
    0x26fd976: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26fd97b: mov    rax,QWORD PTR [rsp+0x30]
    0x26fd980: mov    ebx,DWORD PTR [rax]
    0x26fd982: mov    ebp,DWORD PTR [rax+0x4]
    0x26fd985: mov    rdi,QWORD PTR [r14]
    0x26fd988: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fd98d: mov    rdi,rax
    0x26fd990: call   1e83990 <GameCore::Formation::Instance::GetDomain() const@plt>
    0x26fd995: lea    r15,[rsp+0x68]
    0x26fd99a: xor    ecx,ecx
    0x26fd99c: test   eax,eax
    0x26fd99e: setne  cl
    0x26fd9a1: shl    ecx,0x3
    0x26fd9a4: mov    rdi,r15
    0x26fd9a7: mov    esi,ebx
    0x26fd9a9: mov    edx,ebp
    0x26fd9ab: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26fd9b0: mov    rdi,rsp
    0x26fd9b3: mov    rsi,r15
    0x26fd9b6: call   1fa1a90 <GameCore::Unit::Operations::Request::operator=(GameCore::Unit::Operations::Request&&)@plt>
    0x26fd9bb: mov    rdi,r15
    0x26fd9be: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26fd9c3: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26fd9c8: mov    rbp,QWORD PTR [rax]
    0x26fd9cb: mov    rsi,QWORD PTR [r14]
    0x26fd9ce: xor    ecx,ecx
    0x26fd9d0: mov    rdi,rax
    0x26fd9d3: mov    rdx,rsp
    0x26fd9d6: call   QWORD PTR [rbp+0x68]
    0x26fd9d9: mov    rdi,rsp
    0x26fd9dc: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26fd9e1: add    r14,0x8
    0x26fd9e5: cmp    r14,r12
    0x26fd9e8: jne    26fd701
    0x26fd9ee: lea    rdi,[rsp+0xa8]
    0x26fd9f6: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fd9fb: lea    rdi,[rsp+0xc0]
    0x26fda03: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fda08: lea    rdi,[rsp+0x38]
    0x26fda0d: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fda12: lea    rdi,[rsp+0x50]
    0x26fda17: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fda1c: jmp    26fd3cb
    0x26fda21: jmp    26fda7d
    0x26fda23: mov    rbx,rax
    0x26fda26: jmp    26fda8d
    0x26fda28: mov    rbx,rax
    0x26fda2b: jmp    26fda8d
    0x26fda2d: mov    rbx,rax
    0x26fda30: jmp    26fda9a
    0x26fda32: mov    rbx,rax
    0x26fda35: jmp    26fda9a
    0x26fda37: mov    rbx,rax
    0x26fda3a: jmp    26fdaa4
    0x26fda3c: mov    rbx,rax
    0x26fda3f: jmp    26fdaa4
    0x26fda41: jmp    26fda6c
    0x26fda43: jmp    26fda51
    0x26fda45: jmp    26fda51
    0x26fda47: jmp    26fda6c
    0x26fda49: jmp    26fda6c
    0x26fda4b: jmp    26fda6c
    0x26fda4d: jmp    26fda6c
    0x26fda4f: jmp    26fda51
    0x26fda51: mov    rbx,rax
    0x26fda54: lea    rdi,[rsp+0x68]
    0x26fda59: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26fda5e: jmp    26fda6f
    0x26fda60: jmp    26fda7d
    0x26fda62: jmp    26fda6c
    0x26fda64: jmp    26fda6c
    0x26fda66: jmp    26fda7d
    0x26fda68: jmp    26fda7d
    0x26fda6a: jmp    26fda7d
    0x26fda6c: mov    rbx,rax
    0x26fda6f: mov    rdi,rsp
    0x26fda72: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26fda77: jmp    26fda80
    0x26fda79: jmp    26fda7d
    0x26fda7b: jmp    26fda7d
    0x26fda7d: mov    rbx,rax
    0x26fda80: lea    rdi,[rsp+0xa8]
    0x26fda88: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fda8d: lea    rdi,[rsp+0xc0]
    0x26fda95: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fda9a: lea    rdi,[rsp+0x38]
    0x26fda9f: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fdaa4: lea    rdi,[rsp+0x50]
    0x26fdaa9: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fdaae: mov    rdi,rbx
    0x26fdab1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26fd370);
}

} // namespace xp2::GameCore::AI::BehaviorTree
