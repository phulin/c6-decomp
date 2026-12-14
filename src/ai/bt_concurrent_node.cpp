
#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::ConcurrentNode
// XP2 pending 0x26d5150
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::ConcurrentNode::Update(GameCore::AI::BehaviorTree::DecisionState & decision, GameCore::AI::BehaviorTree::NodeData & data) {
    /* XP2 assembly
    0x26d5150: mov    QWORD PTR [rsi+0x20],0x0
    0x26d5158: xor    eax,eax
    0x26d515a: ret
    */
    throw "TODO: reconstruct 0x26d5150";
}
// XP2 pending 0x26d5160
unsigned int GameCore::AI::BehaviorTree::ConcurrentNode::ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE & currentState, GameCore::AI::BehaviorTree::ACTION_STATE childState, unsigned int childIndex, GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::DecisionState & decision) {
    /* XP2 assembly
    0x26d5160: push   rbp
    0x26d5161: push   r15
    0x26d5163: push   r14
    0x26d5165: push   r12
    0x26d5167: push   rbx
    0x26d5168: mov    r14,r8
    0x26d516b: mov    rbx,rcx
    0x26d516e: mov    r15d,edx
    0x26d5171: mov    ebp,esi
    0x26d5173: mov    r12,rdi
    0x26d5176: mov    rdi,rbx
    0x26d5179: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26d517e: cmp    ebp,0x3
    0x26d5181: jne    26d51a8
    0x26d5183: test   rax,rax
    0x26d5186: je     26d51df
    0x26d5188: cmp    DWORD PTR [rbx+0x24],r15d
    0x26d518c: jae    26d519b
    0x26d518e: mov    ecx,DWORD PTR [rbx+0x20]
    0x26d5191: add    ecx,0x1
    0x26d5194: mov    DWORD PTR [rbx+0x20],ecx
    0x26d5197: cmp    ecx,DWORD PTR [rax]
    0x26d5199: jge    26d51df
    0x26d519b: mov    ecx,DWORD PTR [r12]
    0x26d519f: test   ecx,ecx
    0x26d51a1: mov    eax,0x1
    0x26d51a6: jmp    26d51eb
    0x26d51a8: mov    DWORD PTR [rbx+0x24],r15d
    0x26d51ac: add    rbx,0x10
    0x26d51b0: mov    rdi,rbx
    0x26d51b3: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d51b8: test   rax,rax
    0x26d51bb: je     26d51d4
    0x26d51bd: mov    rdi,rbx
    0x26d51c0: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d51c5: cmp    ebp,0x1
    0x26d51c8: jne    26d51d4
    0x26d51ca: mov    dl,BYTE PTR [rax]
    0x26d51cc: mov    cl,0x1
    0x26d51ce: mov    eax,ebp
    0x26d51d0: test   dl,dl
    0x26d51d2: jne    26d51f0
    0x26d51d4: mov    eax,DWORD PTR [r12]
    0x26d51d8: cmp    eax,ebp
    0x26d51da: cmovl  eax,ebp
    0x26d51dd: jmp    26d51ee
    0x26d51df: mov    ecx,DWORD PTR [r12]
    0x26d51e3: cmp    ecx,0x2
    0x26d51e6: mov    eax,0x3
    0x26d51eb: cmovg  eax,ecx
    0x26d51ee: xor    ecx,ecx
    0x26d51f0: mov    DWORD PTR [r12],eax
    0x26d51f4: add    eax,0xfffffffd
    0x26d51f7: cmp    eax,0x2
    0x26d51fa: jb     26d5213
    0x26d51fc: cmp    DWORD PTR [r14+0xc],r15d
    0x26d5200: sete   al
    0x26d5203: test   ebp,ebp
    0x26d5205: setne  dl
    0x26d5208: and    dl,al
    0x26d520a: or     cl,dl
    0x26d520c: xor    eax,eax
    0x26d520e: cmp    cl,0x1
    0x26d5211: jne    26d5217
    0x26d5213: mov    eax,DWORD PTR [r14+0x4]
    0x26d5217: pop    rbx
    0x26d5218: pop    r12
    0x26d521a: pop    r14
    0x26d521c: pop    r15
    0x26d521e: pop    rbp
    0x26d521f: ret
    */
    throw "TODO: reconstruct 0x26d5160";
}
#endif // XP2 scaffold
