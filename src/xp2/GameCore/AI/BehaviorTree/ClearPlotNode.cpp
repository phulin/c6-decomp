#include "xp2/GameCore/AI/BehaviorTree/ClearPlotNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26df560
GameCore::AI::BehaviorTree::ACTION_STATE ClearPlotNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26df560: push   rbp
    0x26df561: push   r15
    0x26df563: push   r14
    0x26df565: push   r13
    0x26df567: push   r12
    0x26df569: push   rbx
    0x26df56a: sub    rsp,0x28
    0x26df56e: mov    rbx,rdx
    0x26df571: mov    r12,rsi
    0x26df574: mov    r14,rdi
    0x26df577: lea    rdi,[r14+0x20]
    0x26df57b: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26df580: mov    QWORD PTR [rsp+0x8],rax
    0x26df585: mov    DWORD PTR [r14+0x40],0xffffffff
    0x26df58d: lea    rdi,[rsp+0x10]
    0x26df592: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26df597: mov    rdi,r14
    0x26df59a: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26df59f: test   rax,rax
    0x26df5a2: je     26df5ee
    0x26df5a4: mov    rdi,r14
    0x26df5a7: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26df5ac: mov    rbx,rax
    0x26df5af: mov    rdi,rbx
    0x26df5b2: call   1e04080 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26df5b7: mov    rbp,rax
    0x26df5ba: mov    rdi,rbx
    0x26df5bd: call   1f88cf0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26df5c2: cmp    rbp,rax
    0x26df5c5: je     26df610
    0x26df5c7: lea    r13,[rsp+0x10]
    0x26df5cc: nop    DWORD PTR [rax+0x0]
    0x26df5d0: mov    rdi,r13
    0x26df5d3: mov    rsi,rbp
    0x26df5d6: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x26df5db: add    rbp,0xc
    0x26df5df: mov    rdi,rbx
    0x26df5e2: call   1f88cf0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26df5e7: cmp    rbp,rax
    0x26df5ea: jne    26df5d0
    0x26df5ec: jmp    26df610
    0x26df5ee: mov    rdi,r12
    0x26df5f1: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26df5f6: mov    rbp,rax
    0x26df5f9: mov    rdi,rbx
    0x26df5fc: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26df601: lea    rdx,[rsp+0x10]
    0x26df606: mov    rdi,rbp
    0x26df609: mov    esi,eax
    0x26df60b: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26df610: lea    rbp,[rsp+0x10]
    0x26df615: mov    rdi,rbp
    0x26df618: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26df61d: mov    rbx,rax
    0x26df620: mov    rdi,rbp
    0x26df623: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26df628: xor    r15d,r15d
    0x26df62b: cmp    rbx,rax
    0x26df62e: je     26df735
    0x26df634: lea    r13,[rsp+0x10]
    0x26df639: nop    DWORD PTR [rax+0x0]
    0x26df640: mov    rdi,r12
    0x26df643: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26df648: mov    esi,DWORD PTR [rbx]
    0x26df64a: mov    rdi,rax
    0x26df64d: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26df652: mov    rbp,rax
    0x26df655: test   rbp,rbp
    0x26df658: je     26df720
    0x26df65e: mov    rdi,rbp
    0x26df661: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26df666: test   al,al
    0x26df668: jne    26df720
    0x26df66e: mov    rdi,rbp
    0x26df671: call   1f52500 <GameCore::Unit::Instance::GetBuildCharges() const@plt>
    0x26df676: test   eax,eax
    0x26df678: jle    26df720
    0x26df67e: cmp    QWORD PTR [rsp+0x8],0x0
    0x26df684: je     26df75c
    0x26df68a: mov    rdi,rbp
    0x26df68d: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26df692: mov    rdi,rax
    0x26df695: mov    rsi,QWORD PTR [rsp+0x8]
    0x26df69a: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26df69f: test   al,al
    0x26df6a1: jne    26df75c
    0x26df6a7: mov    rdi,rbp
    0x26df6aa: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26df6af: test   rax,rax
    0x26df6b2: je     26df6dd
    0x26df6b4: mov    rdi,rbp
    0x26df6b7: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26df6bc: mov    edx,0x1
    0x26df6c1: mov    ecx,0x1
    0x26df6c6: xor    r8d,r8d
    0x26df6c9: xor    r9d,r9d
    0x26df6cc: mov    rdi,rax
    0x26df6cf: mov    rsi,QWORD PTR [rsp+0x8]
    0x26df6d4: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26df6d9: test   al,al
    0x26df6db: jne    26df75c
    0x26df6dd: mov    rdi,rbp
    0x26df6e0: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26df6e5: test   rax,rax
    0x26df6e8: je     26df720
    0x26df6ea: mov    rdi,rbp
    0x26df6ed: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26df6f2: mov    edx,0x1
    0x26df6f7: xor    ecx,ecx
    0x26df6f9: xor    r8d,r8d
    0x26df6fc: xor    r9d,r9d
    0x26df6ff: mov    rdi,rax
    0x26df702: mov    rsi,QWORD PTR [rsp+0x8]
    0x26df707: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26df70c: mov    cl,0x1
    0x26df70e: test   al,al
    0x26df710: jne    26df715
    0x26df712: mov    ecx,r15d
    0x26df715: mov    r15d,ecx
    0x26df718: nop    DWORD PTR [rax+rax*1+0x0]
    0x26df720: add    rbx,0x4
    0x26df724: mov    rdi,r13
    0x26df727: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26df72c: cmp    rbx,rax
    0x26df72f: jne    26df640
    0x26df735: and    r15b,0x1
    0x26df739: xor    r15b,0x3
    0x26df73d: movzx  ebx,r15b
    0x26df741: lea    rdi,[rsp+0x10]
    0x26df746: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26df74b: mov    eax,ebx
    0x26df74d: add    rsp,0x28
    0x26df751: pop    rbx
    0x26df752: pop    r12
    0x26df754: pop    r13
    0x26df756: pop    r14
    0x26df758: pop    r15
    0x26df75a: pop    rbp
    0x26df75b: ret
    0x26df75c: mov    rdi,rbp
    0x26df75f: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26df764: mov    DWORD PTR [r14+0x40],eax
    0x26df768: mov    ebx,0x1
    0x26df76d: jmp    26df741
    0x26df76f: jmp    26df779
    0x26df771: jmp    26df779
    0x26df773: jmp    26df779
    0x26df775: jmp    26df779
    0x26df777: jmp    26df779
    0x26df779: mov    rbx,rax
    0x26df77c: lea    rdi,[rsp+0x10]
    0x26df781: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26df786: mov    rdi,rbx
    0x26df789: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26df560);
}

// XP2 pending 0x26df790
const char * ClearPlotNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26df790: push   r14
    0x26df792: push   rbx
    0x26df793: push   rax
    0x26df794: mov    rbx,rcx
    0x26df797: mov    r14,rdi
    0x26df79a: lea    rsi,[rip+0x71d5b1]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26df7a1: mov    rdi,rbx
    0x26df7a4: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26df7a9: mov    edx,DWORD PTR [r14+0x40]
    0x26df7ad: lea    rsi,[rip+0x825b29]        # 2f052dd <typeinfo name for GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0+0xad>
    0x26df7b4: xor    eax,eax
    0x26df7b6: mov    rdi,rbx
    0x26df7b9: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26df7be: mov    rdi,rbx
    0x26df7c1: add    rsp,0x8
    0x26df7c5: pop    rbx
    0x26df7c6: pop    r14
    0x26df7c8: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26df790);
}

// XP2 pending 0x26df7d0
void ClearPlotNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26df7d0: push   r15
    0x26df7d2: push   r14
    0x26df7d4: push   r13
    0x26df7d6: push   r12
    0x26df7d8: push   rbx
    0x26df7d9: sub    rsp,0x20
    0x26df7dd: mov    rbx,rcx
    0x26df7e0: mov    r14,rdi
    0x26df7e3: mov    rdi,rbx
    0x26df7e6: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26df7eb: mov    esi,DWORD PTR [r14+0x40]
    0x26df7ef: mov    rdi,rax
    0x26df7f2: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26df7f7: mov    r12,rax
    0x26df7fa: mov    rdi,rbx
    0x26df7fd: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26df802: test   r12,r12
    0x26df805: je     26df905
    0x26df80b: test   al,al
    0x26df80d: jne    26df905
    0x26df813: mov    rdi,r12
    0x26df816: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26df81b: test   al,al
    0x26df81d: jne    26df905
    0x26df823: mov    rdi,r12
    0x26df826: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26df82b: mov    rdi,rax
    0x26df82e: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x26df833: cmp    eax,0xffffffff
    0x26df836: je     26df862
    0x26df838: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26df83d: mov    rbx,rax
    0x26df840: mov    rax,QWORD PTR [rbx]
    0x26df843: mov    r13,QWORD PTR [rax+0x68]
    0x26df847: mov    r15,rsp
    0x26df84a: mov    rdi,r15
    0x26df84d: call   1f3e280 <GameCore::Unit::Operations::RemoveImprovement::MakeRequest()@plt>
    0x26df852: xor    ecx,ecx
    0x26df854: mov    rdi,rbx
    0x26df857: mov    rsi,r12
    0x26df85a: mov    rdx,r15
    0x26df85d: call   r13
    0x26df860: jmp    26df8d2
    0x26df862: lea    r15,[r14+0x30]
    0x26df866: mov    rdi,r15
    0x26df869: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26df86e: test   rax,rax
    0x26df871: je     26df8aa
    0x26df873: mov    rdi,r15
    0x26df876: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26df87b: cmp    BYTE PTR [rax],0x0
    0x26df87e: je     26df8aa
    0x26df880: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26df885: mov    rbx,rax
    0x26df888: mov    rax,QWORD PTR [rbx]
    0x26df88b: mov    r13,QWORD PTR [rax+0x68]
    0x26df88f: mov    r15,rsp
    0x26df892: mov    rdi,r15
    0x26df895: call   1ea3bd0 <GameCore::Unit::Operations::HarvestResource::MakeRequest()@plt>
    0x26df89a: xor    ecx,ecx
    0x26df89c: mov    rdi,rbx
    0x26df89f: mov    rsi,r12
    0x26df8a2: mov    rdx,r15
    0x26df8a5: call   r13
    0x26df8a8: jmp    26df8d2
    0x26df8aa: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26df8af: mov    rbx,rax
    0x26df8b2: mov    rax,QWORD PTR [rbx]
    0x26df8b5: mov    r13,QWORD PTR [rax+0x68]
    0x26df8b9: mov    r15,rsp
    0x26df8bc: mov    rdi,r15
    0x26df8bf: call   1f26c10 <GameCore::Unit::Operations::RemoveFeature::MakeRequest()@plt>
    0x26df8c4: xor    ecx,ecx
    0x26df8c6: mov    rdi,rbx
    0x26df8c9: mov    rsi,r12
    0x26df8cc: mov    rdx,r15
    0x26df8cf: call   r13
    0x26df8d2: mov    rdi,rsp
    0x26df8d5: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26df8da: add    r14,0x10
    0x26df8de: mov    rdi,r14
    0x26df8e1: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26df8e6: test   rax,rax
    0x26df8e9: je     26df905
    0x26df8eb: mov    rdi,r14
    0x26df8ee: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26df8f3: cmp    BYTE PTR [rax],0x0
    0x26df8f6: je     26df905
    0x26df8f8: mov    esi,0xffffffff
    0x26df8fd: mov    rdi,r12
    0x26df900: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x26df905: add    rsp,0x20
    0x26df909: pop    rbx
    0x26df90a: pop    r12
    0x26df90c: pop    r13
    0x26df90e: pop    r14
    0x26df910: pop    r15
    0x26df912: ret
    0x26df913: jmp    26df917
    0x26df915: jmp    26df917
    0x26df917: mov    rbx,rax
    0x26df91a: mov    rdi,rsp
    0x26df91d: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26df922: mov    rdi,rbx
    0x26df925: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26df7d0);
}

} // namespace xp2::GameCore::AI::BehaviorTree
