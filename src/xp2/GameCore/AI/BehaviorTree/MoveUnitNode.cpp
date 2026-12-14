#include "xp2/GameCore/AI/BehaviorTree/MoveUnitNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26d8180
GameCore::AI::BehaviorTree::ACTION_STATE MoveUnitNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d8180: push   rbp
    0x26d8181: push   r15
    0x26d8183: push   r14
    0x26d8185: push   r13
    0x26d8187: push   r12
    0x26d8189: push   rbx
    0x26d818a: sub    rsp,0x68
    0x26d818e: mov    rbx,rdx
    0x26d8191: mov    r14,rsi
    0x26d8194: mov    r15,rdi
    0x26d8197: lea    rbp,[r15+0x40]
    0x26d819b: mov    rdi,rbp
    0x26d819e: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26d81a3: test   rax,rax
    0x26d81a6: je     26d81b5
    0x26d81a8: mov    rdi,rbp
    0x26d81ab: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26d81b0: mov    r12d,DWORD PTR [rax]
    0x26d81b3: jmp    26d81b8
    0x26d81b5: xor    r12d,r12d
    0x26d81b8: lea    rdi,[rsp+0x20]
    0x26d81bd: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d81c2: lea    r13,[r15+0x10]
    0x26d81c6: mov    rdi,r13
    0x26d81c9: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26d81ce: test   rax,rax
    0x26d81d1: je     26d822a
    0x26d81d3: mov    rdi,r15
    0x26d81d6: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d81db: test   rax,rax
    0x26d81de: je     26d82d3
    0x26d81e4: mov    rdi,r15
    0x26d81e7: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d81ec: mov    rdi,rax
    0x26d81ef: call   1e04080 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26d81f4: mov    rbx,rax
    0x26d81f7: lea    rbp,[rsp+0x20]
    0x26d81fc: jmp    26d8204
    0x26d81fe: xchg   ax,ax
    0x26d8200: add    rbx,0xc
    0x26d8204: mov    rdi,r15
    0x26d8207: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d820c: mov    rdi,rax
    0x26d820f: call   1f88cf0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d8214: cmp    rbx,rax
    0x26d8217: je     26d82f5
    0x26d821d: mov    rdi,rbp
    0x26d8220: mov    rsi,rbx
    0x26d8223: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x26d8228: jmp    26d8200
    0x26d822a: mov    rdi,r15
    0x26d822d: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d8232: test   rax,rax
    0x26d8235: je     26d81d3
    0x26d8237: mov    DWORD PTR [r15+0x50],0xffffffff
    0x26d823f: lea    rbx,[r15+0x20]
    0x26d8243: mov    rdi,rbx
    0x26d8246: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d824b: test   rax,rax
    0x26d824e: je     26d8261
    0x26d8250: mov    rdi,rbx
    0x26d8253: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d8258: cmp    BYTE PTR [rax],0x0
    0x26d825b: je     26d87a9
    0x26d8261: mov    rdi,r15
    0x26d8264: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d8269: mov    ebp,0x1
    0x26d826e: test   rax,rax
    0x26d8271: je     26d87ae
    0x26d8277: mov    rdi,r15
    0x26d827a: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d827f: mov    rdi,rax
    0x26d8282: call   1e04080 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26d8287: mov    rbx,rax
    0x26d828a: jmp    26d8294
    0x26d828c: nop    DWORD PTR [rax+0x0]
    0x26d8290: add    rbx,0xc
    0x26d8294: mov    rdi,r15
    0x26d8297: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d829c: mov    rdi,rax
    0x26d829f: call   1f88cf0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d82a4: cmp    rbx,rax
    0x26d82a7: je     26d87ae
    0x26d82ad: mov    rdi,r14
    0x26d82b0: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d82b5: mov    esi,DWORD PTR [rbx]
    0x26d82b7: mov    rdi,rax
    0x26d82ba: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d82bf: test   rax,rax
    0x26d82c2: je     26d8290
    0x26d82c4: mov    esi,0xffffffff
    0x26d82c9: mov    rdi,rax
    0x26d82cc: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x26d82d1: jmp    26d8290
    0x26d82d3: mov    rdi,r14
    0x26d82d6: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26d82db: mov    rbp,rax
    0x26d82de: mov    rdi,rbx
    0x26d82e1: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d82e6: lea    rdx,[rsp+0x20]
    0x26d82eb: mov    rdi,rbp
    0x26d82ee: mov    esi,eax
    0x26d82f0: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d82f5: lea    rdi,[rsp+0x20]
    0x26d82fa: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d82ff: test   eax,eax
    0x26d8301: je     26d87a1
    0x26d8307: mov    rdi,r13
    0x26d830a: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26d830f: test   rax,rax
    0x26d8312: je     26d832b
    0x26d8314: mov    rdi,r13
    0x26d8317: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26d831c: lea    rdi,[rsp+0x10]
    0x26d8321: mov    rsi,rax
    0x26d8324: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26d8329: jmp    26d8335
    0x26d832b: lea    rdi,[rsp+0x10]
    0x26d8330: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26d8335: lea    rbx,[r15+0x30]
    0x26d8339: mov    rdi,rbx
    0x26d833c: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d8341: test   rax,rax
    0x26d8344: je     26d8388
    0x26d8346: mov    rdi,rbx
    0x26d8349: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d834e: mov    bl,BYTE PTR [rax]
    0x26d8350: lea    rdi,[rsp+0x10]
    0x26d8355: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26d835a: cmp    bl,0x0
    0x26d835d: setne  BYTE PTR [rsp+0x8]
    0x26d8362: mov    r13b,0x1
    0x26d8365: jne    26d839a
    0x26d8367: test   al,al
    0x26d8369: je     26d839a
    0x26d836b: mov    rdi,r14
    0x26d836e: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x26d8373: lea    rsi,[rsp+0x10]
    0x26d8378: mov    rdi,rax
    0x26d837b: call   1f9ac50 <GameCore::AI::InfluenceMap::GetInfluence(GameCore::PlotCoord const&) const@plt>
    0x26d8380: test   eax,eax
    0x26d8382: sete   r13b
    0x26d8386: jmp    26d839a
    0x26d8388: lea    rdi,[rsp+0x10]
    0x26d838d: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26d8392: mov    BYTE PTR [rsp+0x8],0x1
    0x26d8397: mov    r13b,0x1
    0x26d839a: mov    eax,DWORD PTR [r15+0x50]
    0x26d839e: add    eax,0x1
    0x26d83a1: cmp    eax,0x2
    0x26d83a4: jb     26d83da
    0x26d83a6: mov    rdi,r14
    0x26d83a9: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d83ae: mov    esi,DWORD PTR [r15+0x50]
    0x26d83b2: mov    rdi,rax
    0x26d83b5: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d83ba: mov    rbx,rax
    0x26d83bd: test   rbx,rbx
    0x26d83c0: je     26d83d2
    0x26d83c2: mov    rdi,rbx
    0x26d83c5: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d83ca: test   al,al
    0x26d83cc: je     26d8764
    0x26d83d2: mov    DWORD PTR [r15+0x50],0xffffffff
    0x26d83da: mov    DWORD PTR [r15+0x50],0xffffffff
    0x26d83e2: lea    rdi,[rsp+0x10]
    0x26d83e7: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26d83ec: mov    ebp,eax
    0x26d83ee: lea    r12,[rsp+0x20]
    0x26d83f3: mov    rdi,r12
    0x26d83f6: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d83fb: mov    rbx,rax
    0x26d83fe: mov    rdi,r12
    0x26d8401: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d8406: mov    r12,rax
    0x26d8409: test   bpl,bpl
    0x26d840c: je     26d8629
    0x26d8412: mov    ebp,0x3
    0x26d8417: cmp    rbx,r12
    0x26d841a: je     26d87ae
    0x26d8420: xor    eax,eax
    0x26d8422: mov    QWORD PTR [rsp+0x8],rax
    0x26d8427: lea    r12,[rsp+0x20]
    0x26d842c: xor    eax,eax
    0x26d842e: mov    QWORD PTR [rsp+0x38],rax
    0x26d8433: xor    eax,eax
    0x26d8435: mov    QWORD PTR [rsp+0x40],rax
    0x26d843a: mov    DWORD PTR [rsp+0x18],0x0
    0x26d8442: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d8450: mov    rdi,r14
    0x26d8453: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d8458: mov    esi,DWORD PTR [rbx]
    0x26d845a: mov    rdi,rax
    0x26d845d: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d8462: mov    rbp,rax
    0x26d8465: test   rbp,rbp
    0x26d8468: je     26d85b0
    0x26d846e: mov    rdi,rbp
    0x26d8471: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d8476: test   al,al
    0x26d8478: jne    26d85b0
    0x26d847e: mov    r12d,r13d
    0x26d8481: mov    rdi,rbp
    0x26d8484: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d8489: mov    r13,rax
    0x26d848c: test   r13,r13
    0x26d848f: je     26d84ef
    0x26d8491: mov    edx,0x1
    0x26d8496: xor    ecx,ecx
    0x26d8498: xor    r8d,r8d
    0x26d849b: xor    r9d,r9d
    0x26d849e: mov    rdi,r13
    0x26d84a1: lea    rsi,[rsp+0x10]
    0x26d84a6: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26d84ab: test   al,al
    0x26d84ad: je     26d84ef
    0x26d84af: test   BYTE PTR [rsp+0x40],0x1
    0x26d84b4: jne    26d8510
    0x26d84b6: mov    edx,0x1
    0x26d84bb: mov    ecx,0x1
    0x26d84c0: xor    r8d,r8d
    0x26d84c3: xor    r9d,r9d
    0x26d84c6: mov    rdi,r13
    0x26d84c9: lea    rsi,[rsp+0x10]
    0x26d84ce: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26d84d3: test   al,al
    0x26d84d5: je     26d8510
    0x26d84d7: mov    al,0x1
    0x26d84d9: mov    QWORD PTR [rsp+0x40],rax
    0x26d84de: mov    DWORD PTR [rsp+0x18],0x1
    0x26d84e6: mov    al,0x1
    0x26d84e8: mov    QWORD PTR [rsp+0x38],rax
    0x26d84ed: jmp    26d852c
    0x26d84ef: mov    r13d,r12d
    0x26d84f2: test   r13b,r13b
    0x26d84f5: je     26d8506
    0x26d84f7: cmp    DWORD PTR [rsp+0x18],0x1
    0x26d84fc: jg     26d853b
    0x26d84fe: cmp    QWORD PTR [rsp+0x8],0x0
    0x26d8504: je     26d853b
    0x26d8506: lea    r12,[rsp+0x20]
    0x26d850b: jmp    26d85b0
    0x26d8510: mov    rax,QWORD PTR [rsp+0x8]
    0x26d8515: test   rax,rax
    0x26d8518: je     26d851d
    0x26d851a: mov    rbp,rax
    0x26d851d: mov    al,0x1
    0x26d851f: mov    QWORD PTR [rsp+0x38],rax
    0x26d8524: mov    DWORD PTR [rsp+0x18],0x1
    0x26d852c: mov    QWORD PTR [rsp+0x8],rbp
    0x26d8531: mov    r13d,r12d
    0x26d8534: lea    r12,[rsp+0x20]
    0x26d8539: jmp    26d85b0
    0x26d853b: mov    rdi,rbp
    0x26d853e: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26d8543: mov    r12,rax
    0x26d8546: lea    rax,[rsp+0x48]
    0x26d854b: mov    rdi,rax
    0x26d854e: lea    rsi,[rsp+0x10]
    0x26d8553: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26d8558: mov    edx,0x1000
    0x26d855d: mov    rdi,r12
    0x26d8560: lea    rsi,[rsp+0x48]
    0x26d8565: call   1f23110 <GameCore::Formation::Movement::TestMoveTo(GameCore::Formation::Instance const*, GameCore::PlotCoord, unsigned int)@plt>
    0x26d856a: mov    rdi,QWORD PTR [rsp+0x8]
    0x26d856f: mov    r8,rdi
    0x26d8572: test   r8,r8
    0x26d8575: sete   sil
    0x26d8579: test   eax,eax
    0x26d857b: setg   dl
    0x26d857e: mov    edi,DWORD PTR [rsp+0x18]
    0x26d8582: cmp    eax,edi
    0x26d8584: setl   cl
    0x26d8587: or     cl,sil
    0x26d858a: test   dl,cl
    0x26d858c: lea    r12,[rsp+0x20]
    0x26d8591: jne    26d8598
    0x26d8593: mov    eax,edi
    0x26d8595: mov    rbp,r8
    0x26d8598: mov    DWORD PTR [rsp+0x18],eax
    0x26d859c: mov    QWORD PTR [rsp+0x8],rbp
    0x26d85a1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d85b0: add    rbx,0x4
    0x26d85b4: mov    rdi,r12
    0x26d85b7: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d85bc: cmp    rbx,rax
    0x26d85bf: jne    26d8450
    0x26d85c5: mov    rax,QWORD PTR [rsp+0x8]
    0x26d85ca: test   rax,rax
    0x26d85cd: mov    ebp,0x3
    0x26d85d2: je     26d87ae
    0x26d85d8: mov    rdi,rax
    0x26d85db: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26d85e0: mov    DWORD PTR [r15+0x50],eax
    0x26d85e4: mov    rax,QWORD PTR [rsp+0x40]
    0x26d85e9: and    al,0x1
    0x26d85eb: mov    rbx,rax
    0x26d85ee: test   BYTE PTR [rsp+0x38],al
    0x26d85f2: je     26d8621
    0x26d85f4: add    r15,0x20
    0x26d85f8: mov    rdi,r15
    0x26d85fb: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d8600: test   rax,rax
    0x26d8603: je     26d8612
    0x26d8605: mov    rdi,r15
    0x26d8608: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d860d: cmp    BYTE PTR [rax],0x0
    0x26d8610: je     26d8621
    0x26d8612: mov    esi,0xffffffff
    0x26d8617: mov    rdi,QWORD PTR [rsp+0x8]
    0x26d861c: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x26d8621: movzx  eax,bl
    0x26d8624: jmp    26d8798
    0x26d8629: cmp    rbx,r12
    0x26d862c: je     26d87a9
    0x26d8632: lea    r15,[rsp+0x60]
    0x26d8637: mov    QWORD PTR [rsp+0x18],r12
    0x26d863c: nop    DWORD PTR [rax+0x0]
    0x26d8640: mov    ebp,DWORD PTR [rbx]
    0x26d8642: mov    rdi,r14
    0x26d8645: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d864a: mov    rdi,rax
    0x26d864d: mov    esi,ebp
    0x26d864f: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d8654: mov    r13,rax
    0x26d8657: test   r13,r13
    0x26d865a: je     26d8755
    0x26d8660: mov    rdi,r15
    0x26d8663: mov    rsi,r13
    0x26d8666: call   1f8cae0 <GameCore::Unit::Instance::GetAiGoal() const@plt>
    0x26d866b: mov    rdi,r15
    0x26d866e: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26d8673: test   al,al
    0x26d8675: je     26d8755
    0x26d867b: mov    rdi,r13
    0x26d867e: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d8683: test   rax,rax
    0x26d8686: je     26d8705
    0x26d8688: mov    r12,r14
    0x26d868b: mov    r14,r15
    0x26d868e: mov    rdi,r13
    0x26d8691: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d8696: mov    rbp,rax
    0x26d8699: lea    r15,[rsp+0x58]
    0x26d869e: mov    rdi,r15
    0x26d86a1: mov    rsi,r13
    0x26d86a4: call   1f8cae0 <GameCore::Unit::Instance::GetAiGoal() const@plt>
    0x26d86a9: mov    edx,0x1
    0x26d86ae: xor    ecx,ecx
    0x26d86b0: xor    r8d,r8d
    0x26d86b3: xor    r9d,r9d
    0x26d86b6: mov    rdi,rbp
    0x26d86b9: mov    rsi,r15
    0x26d86bc: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26d86c1: xor    al,0x1
    0x26d86c3: or     al,BYTE PTR [rsp+0x8]
    0x26d86c7: mov    r15,r14
    0x26d86ca: mov    r14,r12
    0x26d86cd: je     26d86d6
    0x26d86cf: mov    r12,QWORD PTR [rsp+0x18]
    0x26d86d4: jmp    26d8705
    0x26d86d6: mov    rdi,r14
    0x26d86d9: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x26d86de: mov    rbp,rax
    0x26d86e1: lea    r12,[rsp+0x50]
    0x26d86e6: mov    rdi,r12
    0x26d86e9: mov    rsi,r13
    0x26d86ec: call   1f8cae0 <GameCore::Unit::Instance::GetAiGoal() const@plt>
    0x26d86f1: mov    rdi,rbp
    0x26d86f4: mov    rsi,r12
    0x26d86f7: call   1f9ac50 <GameCore::AI::InfluenceMap::GetInfluence(GameCore::PlotCoord const&) const@plt>
    0x26d86fc: test   eax,eax
    0x26d86fe: mov    r12,QWORD PTR [rsp+0x18]
    0x26d8703: jne    26d8755
    0x26d8705: mov    rdi,r13
    0x26d8708: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d870d: mov    ebp,0x2
    0x26d8712: test   rax,rax
    0x26d8715: je     26d87ae
    0x26d871b: mov    rdi,r13
    0x26d871e: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d8723: mov    rbp,rax
    0x26d8726: mov    rdi,r15
    0x26d8729: mov    rsi,r13
    0x26d872c: call   1f8cae0 <GameCore::Unit::Instance::GetAiGoal() const@plt>
    0x26d8731: mov    edx,0x1
    0x26d8736: mov    ecx,0x1
    0x26d873b: xor    r8d,r8d
    0x26d873e: xor    r9d,r9d
    0x26d8741: mov    rdi,rbp
    0x26d8744: mov    rsi,r15
    0x26d8747: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26d874c: test   al,al
    0x26d874e: mov    ebp,0x2
    0x26d8753: je     26d87ae
    0x26d8755: add    rbx,0x4
    0x26d8759: cmp    r12,rbx
    0x26d875c: jne    26d8640
    0x26d8762: jmp    26d87a9
    0x26d8764: mov    rdi,rbx
    0x26d8767: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d876c: test   rax,rax
    0x26d876f: je     26d87c9
    0x26d8771: lea    rsi,[rsp+0x10]
    0x26d8776: mov    edx,0x1
    0x26d877b: xor    ecx,ecx
    0x26d877d: xor    r9d,r9d
    0x26d8780: mov    rdi,rax
    0x26d8783: mov    r8d,r12d
    0x26d8786: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26d878b: mov    ecx,eax
    0x26d878d: xor    cl,0x1
    0x26d8790: or     r13b,cl
    0x26d8793: je     26d87a1
    0x26d8795: movzx  eax,al
    0x26d8798: mov    ebp,0x2
    0x26d879d: sub    ebp,eax
    0x26d879f: jmp    26d87ae
    0x26d87a1: mov    DWORD PTR [r15+0x50],0xffffffff
    0x26d87a9: mov    ebp,0x1
    0x26d87ae: lea    rdi,[rsp+0x20]
    0x26d87b3: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d87b8: mov    eax,ebp
    0x26d87ba: add    rsp,0x68
    0x26d87be: pop    rbx
    0x26d87bf: pop    r12
    0x26d87c1: pop    r13
    0x26d87c3: pop    r14
    0x26d87c5: pop    r15
    0x26d87c7: pop    rbp
    0x26d87c8: ret
    0x26d87c9: mov    ebp,0x3
    0x26d87ce: jmp    26d87ae
    0x26d87d0: jmp    26d87f6
    0x26d87d2: jmp    26d87f6
    0x26d87d4: jmp    26d87f6
    0x26d87d6: jmp    26d87f6
    0x26d87d8: jmp    26d87f6
    0x26d87da: jmp    26d87f6
    0x26d87dc: jmp    26d87f6
    0x26d87de: jmp    26d87f6
    0x26d87e0: jmp    26d87f6
    0x26d87e2: jmp    26d87f6
    0x26d87e4: jmp    26d87f6
    0x26d87e6: jmp    26d87f6
    0x26d87e8: jmp    26d87f6
    0x26d87ea: jmp    26d87f6
    0x26d87ec: jmp    26d87f6
    0x26d87ee: jmp    26d87f6
    0x26d87f0: jmp    26d87f6
    0x26d87f2: jmp    26d87f6
    0x26d87f4: jmp    26d87f6
    0x26d87f6: mov    rbx,rax
    0x26d87f9: lea    rdi,[rsp+0x20]
    0x26d87fe: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d8803: mov    rdi,rbx
    0x26d8806: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26d8180);
}

// XP2 pending 0x26d8810
const char * MoveUnitNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d8810: push   rbp
    0x26d8811: push   r14
    0x26d8813: push   rbx
    0x26d8814: mov    rbx,rcx
    0x26d8817: mov    ebp,esi
    0x26d8819: mov    r14,rdi
    0x26d881c: lea    rsi,[rip+0x72452f]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26d8823: mov    rdi,rbx
    0x26d8826: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d882b: test   ebp,ebp
    0x26d882d: je     26d886a
    0x26d882f: cmp    ebp,0x3
    0x26d8832: je     26d886a
    0x26d8834: cmp    DWORD PTR [r14+0x50],0xffffffff
    0x26d8839: je     26d886a
    0x26d883b: add    r14,0x10
    0x26d883f: mov    rdi,r14
    0x26d8842: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26d8847: test   rax,rax
    0x26d884a: je     26d886a
    0x26d884c: mov    rdi,r14
    0x26d884f: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26d8854: mov    edx,DWORD PTR [rax]
    0x26d8856: mov    ecx,DWORD PTR [rax+0x4]
    0x26d8859: lea    rsi,[rip+0x82c68d]        # 2f04eed <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x2d>
    0x26d8860: xor    eax,eax
    0x26d8862: mov    rdi,rbx
    0x26d8865: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26d886a: mov    rdi,rbx
    0x26d886d: pop    rbx
    0x26d886e: pop    r14
    0x26d8870: pop    rbp
    0x26d8871: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26d8810);
}

// XP2 pending 0x26d8880
void MoveUnitNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26d8880: push   rbp
    0x26d8881: push   r15
    0x26d8883: push   r14
    0x26d8885: push   r13
    0x26d8887: push   r12
    0x26d8889: push   rbx
    0x26d888a: sub    rsp,0x58
    0x26d888e: mov    r12,rcx
    0x26d8891: mov    r15,rsi
    0x26d8894: mov    rbp,rdi
    0x26d8897: lea    rbx,[rbp+0x30]
    0x26d889b: mov    rdi,rbx
    0x26d889e: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d88a3: test   rax,rax
    0x26d88a6: je     26d88b9
    0x26d88a8: mov    rdi,rbx
    0x26d88ab: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d88b0: cmp    BYTE PTR [rax],0x0
    0x26d88b3: setne  r14b
    0x26d88b7: jmp    26d88bc
    0x26d88b9: mov    r14b,0x1
    0x26d88bc: lea    rbx,[rbp+0x40]
    0x26d88c0: mov    rdi,rbx
    0x26d88c3: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26d88c8: test   rax,rax
    0x26d88cb: je     26d88da
    0x26d88cd: mov    rdi,rbx
    0x26d88d0: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26d88d5: mov    r13d,DWORD PTR [rax]
    0x26d88d8: jmp    26d88dd
    0x26d88da: xor    r13d,r13d
    0x26d88dd: mov    BYTE PTR [rsp+0x7],r14b
    0x26d88e2: test   r14b,r14b
    0x26d88e5: mov    eax,0x1000
    0x26d88ea: mov    ebx,0x100a
    0x26d88ef: cmovne ebx,eax
    0x26d88f2: mov    rdi,r12
    0x26d88f5: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26d88fa: test   al,al
    0x26d88fc: je     26d890d
    0x26d88fe: add    rsp,0x58
    0x26d8902: pop    rbx
    0x26d8903: pop    r12
    0x26d8905: pop    r13
    0x26d8907: pop    r14
    0x26d8909: pop    r15
    0x26d890b: pop    rbp
    0x26d890c: ret
    0x26d890d: cmp    DWORD PTR [rbp+0x50],0xffffffff
    0x26d8911: je     26d8a64
    0x26d8917: mov    rdi,r12
    0x26d891a: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d891f: mov    esi,DWORD PTR [rbp+0x50]
    0x26d8922: mov    rdi,rax
    0x26d8925: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d892a: mov    r15,rax
    0x26d892d: test   r15,r15
    0x26d8930: je     26d88fe
    0x26d8932: mov    rdi,r15
    0x26d8935: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d893a: test   al,al
    0x26d893c: jne    26d88fe
    0x26d893e: add    rbp,0x10
    0x26d8942: mov    rdi,rbp
    0x26d8945: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26d894a: test   rax,rax
    0x26d894d: je     26d88fe
    0x26d894f: mov    rdi,rbp
    0x26d8952: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26d8957: lea    rdi,[rsp+0x18]
    0x26d895c: mov    rsi,rax
    0x26d895f: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26d8964: mov    rdi,r15
    0x26d8967: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d896c: test   rax,rax
    0x26d896f: je     26d8993
    0x26d8971: mov    rdi,r15
    0x26d8974: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d8979: lea    rsi,[rsp+0x18]
    0x26d897e: mov    edx,0x1
    0x26d8983: xor    ecx,ecx
    0x26d8985: mov    rdi,rax
    0x26d8988: mov    r8d,r13d
    0x26d898b: mov    r9,rsi
    0x26d898e: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26d8993: mov    esi,0x1
    0x26d8998: mov    rdi,r15
    0x26d899b: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26d89a0: cmp    BYTE PTR [rsp+0x7],0x0
    0x26d89a5: jne    26d89c4
    0x26d89a7: mov    rdi,r12
    0x26d89aa: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x26d89af: lea    rsi,[rsp+0x18]
    0x26d89b4: mov    rdi,rax
    0x26d89b7: call   1f9ac50 <GameCore::AI::InfluenceMap::GetInfluence(GameCore::PlotCoord const&) const@plt>
    0x26d89bc: test   eax,eax
    0x26d89be: jne    26d88fe
    0x26d89c4: mov    rdi,r15
    0x26d89c7: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d89cc: lea    rsi,[rsp+0x18]
    0x26d89d1: mov    rdi,rax
    0x26d89d4: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26d89d9: test   al,al
    0x26d89db: je     26d88fe
    0x26d89e1: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26d89e6: mov    rbp,rax
    0x26d89e9: mov    rax,QWORD PTR [rbp+0x0]
    0x26d89ed: mov    r14,QWORD PTR [rax+0x68]
    0x26d89f1: mov    esi,DWORD PTR [rsp+0x18]
    0x26d89f5: mov    edx,DWORD PTR [rsp+0x1c]
    0x26d89f9: lea    r12,[rsp+0x30]
    0x26d89fe: mov    rdi,r12
    0x26d8a01: mov    ecx,ebx
    0x26d8a03: call   1f4f220 <GameCore::Unit::Operations::SwapUnits::MakeRequest(int, int, int)@plt>
    0x26d8a08: xor    ecx,ecx
    0x26d8a0a: mov    rdi,rbp
    0x26d8a0d: mov    rsi,r15
    0x26d8a10: mov    rdx,r12
    0x26d8a13: call   r14
    0x26d8a16: lea    rdi,[rsp+0x30]
    0x26d8a1b: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d8a20: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26d8a25: mov    rbp,rax
    0x26d8a28: mov    rax,QWORD PTR [rbp+0x0]
    0x26d8a2c: mov    r14,QWORD PTR [rax+0x68]
    0x26d8a30: mov    esi,DWORD PTR [rsp+0x18]
    0x26d8a34: mov    edx,DWORD PTR [rsp+0x1c]
    0x26d8a38: lea    r12,[rsp+0x30]
    0x26d8a3d: mov    rdi,r12
    0x26d8a40: mov    ecx,ebx
    0x26d8a42: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26d8a47: xor    ecx,ecx
    0x26d8a49: mov    rdi,rbp
    0x26d8a4c: mov    rsi,r15
    0x26d8a4f: mov    rdx,r12
    0x26d8a52: call   r14
    0x26d8a55: lea    rdi,[rsp+0x30]
    0x26d8a5a: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d8a5f: jmp    26d88fe
    0x26d8a64: mov    DWORD PTR [rsp+0x14],ebx
    0x26d8a68: lea    rdi,[rsp+0x18]
    0x26d8a6d: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d8a72: mov    rdi,r12
    0x26d8a75: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26d8a7a: mov    rbp,rax
    0x26d8a7d: mov    rdi,r15
    0x26d8a80: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d8a85: lea    rdx,[rsp+0x18]
    0x26d8a8a: mov    rdi,rbp
    0x26d8a8d: mov    esi,eax
    0x26d8a8f: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d8a94: lea    rbx,[rsp+0x18]
    0x26d8a99: mov    rdi,rbx
    0x26d8a9c: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d8aa1: mov    rbp,rax
    0x26d8aa4: mov    rdi,rbx
    0x26d8aa7: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d8aac: mov    r15,rax
    0x26d8aaf: cmp    rbp,r15
    0x26d8ab2: je     26d8c6d
    0x26d8ab8: nop    DWORD PTR [rax+rax*1+0x0]
    0x26d8ac0: mov    ebx,DWORD PTR [rbp+0x0]
    0x26d8ac3: mov    rdi,r12
    0x26d8ac6: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d8acb: mov    rdi,rax
    0x26d8ace: mov    esi,ebx
    0x26d8ad0: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d8ad5: mov    r13,rax
    0x26d8ad8: test   r13,r13
    0x26d8adb: je     26d8c60
    0x26d8ae1: lea    rbx,[rsp+0x30]
    0x26d8ae6: mov    rdi,rbx
    0x26d8ae9: mov    rsi,r13
    0x26d8aec: call   1f8cae0 <GameCore::Unit::Instance::GetAiGoal() const@plt>
    0x26d8af1: mov    rdi,rbx
    0x26d8af4: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26d8af9: test   al,al
    0x26d8afb: je     26d8c60
    0x26d8b01: mov    rdi,r13
    0x26d8b04: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d8b09: mov    rbx,rax
    0x26d8b0c: mov    r14,r12
    0x26d8b0f: mov    r12,r15
    0x26d8b12: lea    r15,[rsp+0x8]
    0x26d8b17: mov    rdi,r15
    0x26d8b1a: mov    rsi,r13
    0x26d8b1d: call   1f8cae0 <GameCore::Unit::Instance::GetAiGoal() const@plt>
    0x26d8b22: mov    rdi,rbx
    0x26d8b25: mov    rsi,r15
    0x26d8b28: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26d8b2d: test   al,al
    0x26d8b2f: mov    rbx,r15
    0x26d8b32: mov    r15,r12
    0x26d8b35: mov    r12,r14
    0x26d8b38: je     26d8c60
    0x26d8b3e: mov    esi,0x1
    0x26d8b43: mov    rdi,r13
    0x26d8b46: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26d8b4b: mov    rdi,rbx
    0x26d8b4e: mov    rsi,r13
    0x26d8b51: call   1f8cae0 <GameCore::Unit::Instance::GetAiGoal() const@plt>
    0x26d8b56: mov    rdi,r13
    0x26d8b59: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d8b5e: mov    rdi,rax
    0x26d8b61: lea    rbx,[rsp+0x8]
    0x26d8b66: mov    rsi,rbx
    0x26d8b69: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26d8b6e: test   al,al
    0x26d8b70: je     26d8c60
    0x26d8b76: cmp    BYTE PTR [rsp+0x7],0x0
    0x26d8b7b: jne    26d8bd5
    0x26d8b7d: mov    rdi,r12
    0x26d8b80: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x26d8b85: mov    rdi,rax
    0x26d8b88: mov    rsi,rbx
    0x26d8b8b: call   1f9ac50 <GameCore::AI::InfluenceMap::GetInfluence(GameCore::PlotCoord const&) const@plt>
    0x26d8b90: test   eax,eax
    0x26d8b92: lea    rbx,[rsp+0x8]
    0x26d8b97: je     26d8bd5
    0x26d8b99: mov    rdi,r13
    0x26d8b9c: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d8ba1: test   rax,rax
    0x26d8ba4: je     26d8c60
    0x26d8baa: mov    rdi,r13
    0x26d8bad: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d8bb2: mov    edx,0x1
    0x26d8bb7: mov    ecx,0x1
    0x26d8bbc: xor    r8d,r8d
    0x26d8bbf: xor    r9d,r9d
    0x26d8bc2: mov    rdi,rax
    0x26d8bc5: mov    rsi,rbx
    0x26d8bc8: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26d8bcd: test   al,al
    0x26d8bcf: je     26d8c60
    0x26d8bd5: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26d8bda: mov    rbx,rax
    0x26d8bdd: mov    rax,QWORD PTR [rbx]
    0x26d8be0: mov    rax,QWORD PTR [rax+0x68]
    0x26d8be4: mov    QWORD PTR [rsp+0x50],rax
    0x26d8be9: mov    esi,DWORD PTR [rsp+0x8]
    0x26d8bed: mov    edx,DWORD PTR [rsp+0xc]
    0x26d8bf1: lea    r14,[rsp+0x30]
    0x26d8bf6: mov    rdi,r14
    0x26d8bf9: mov    ecx,DWORD PTR [rsp+0x14]
    0x26d8bfd: call   1f4f220 <GameCore::Unit::Operations::SwapUnits::MakeRequest(int, int, int)@plt>
    0x26d8c02: xor    ecx,ecx
    0x26d8c04: mov    rdi,rbx
    0x26d8c07: mov    rsi,r13
    0x26d8c0a: mov    rdx,r14
    0x26d8c0d: call   QWORD PTR [rsp+0x50]
    0x26d8c11: mov    rdi,r14
    0x26d8c14: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d8c19: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26d8c1e: mov    rbx,rax
    0x26d8c21: mov    rax,QWORD PTR [rbx]
    0x26d8c24: mov    r14,QWORD PTR [rax+0x68]
    0x26d8c28: mov    esi,DWORD PTR [rsp+0x8]
    0x26d8c2c: mov    edx,DWORD PTR [rsp+0xc]
    0x26d8c30: lea    rax,[rsp+0x30]
    0x26d8c35: mov    rdi,rax
    0x26d8c38: mov    ecx,DWORD PTR [rsp+0x14]
    0x26d8c3c: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26d8c41: xor    ecx,ecx
    0x26d8c43: mov    rdi,rbx
    0x26d8c46: mov    rsi,r13
    0x26d8c49: lea    rbx,[rsp+0x30]
    0x26d8c4e: mov    rdx,rbx
    0x26d8c51: call   r14
    0x26d8c54: mov    rdi,rbx
    0x26d8c57: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d8c5c: nop    DWORD PTR [rax+0x0]
    0x26d8c60: add    rbp,0x4
    0x26d8c64: cmp    r15,rbp
    0x26d8c67: jne    26d8ac0
    0x26d8c6d: lea    rdi,[rsp+0x18]
    0x26d8c72: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d8c77: jmp    26d88fe
    0x26d8c7c: jmp    26d8c7e
    0x26d8c7e: mov    rbx,rax
    0x26d8c81: lea    rdi,[rsp+0x30]
    0x26d8c86: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d8c8b: mov    rdi,rbx
    0x26d8c8e: call   1f76d40 <_Unwind_Resume@plt>
    0x26d8c93: jmp    26d8cb0
    0x26d8c95: jmp    26d8c99
    0x26d8c97: jmp    26d8cb0
    0x26d8c99: mov    rbx,rax
    0x26d8c9c: lea    rdi,[rsp+0x30]
    0x26d8ca1: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d8ca6: jmp    26d8cb3
    0x26d8ca8: jmp    26d8cb0
    0x26d8caa: jmp    26d8cb0
    0x26d8cac: jmp    26d8cb0
    0x26d8cae: jmp    26d8cb0
    0x26d8cb0: mov    rbx,rax
    0x26d8cb3: lea    rdi,[rsp+0x18]
    0x26d8cb8: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d8cbd: mov    rdi,rbx
    0x26d8cc0: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26d8880);
}

} // namespace xp2::GameCore::AI::BehaviorTree
