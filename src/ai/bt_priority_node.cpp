
#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::PriorityNode
// XP2 pending 0x26db2d0
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::PriorityNode::Update(GameCore::AI::BehaviorTree::DecisionState & decision, GameCore::AI::BehaviorTree::NodeData & data) {
    /* XP2 assembly
    0x26db2d0: xor    eax,eax
    0x26db2d2: ret
    */
    throw "TODO: reconstruct 0x26db2d0";
}
// XP2 pending 0x26db2e0
unsigned int GameCore::AI::BehaviorTree::PriorityNode::ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE & currentState, GameCore::AI::BehaviorTree::ACTION_STATE childState, unsigned int childIndex, GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::DecisionState & decision) {
    /* XP2 assembly
    0x26db2e0: mov    eax,DWORD PTR [rdi]
    0x26db2e2: test   eax,eax
    0x26db2e4: mov    ecx,0x1
    0x26db2e9: cmovg  ecx,eax
    0x26db2ec: cmp    ecx,esi
    0x26db2ee: cmovl  ecx,esi
    0x26db2f1: mov    DWORD PTR [rdi],ecx
    0x26db2f3: and    ecx,0x7fffffff
    0x26db2f9: xor    eax,eax
    0x26db2fb: cmp    ecx,0x4
    0x26db2fe: je     26db320
    0x26db300: cmp    ecx,0x5
    0x26db303: je     26db311
    0x26db305: lea    ecx,[rsi-0x1]
    0x26db308: cmp    ecx,0x1
    0x26db30b: ja     26db311
    0x26db30d: mov    DWORD PTR [rdi],esi
    0x26db30f: jmp    26db321
    0x26db311: cmp    DWORD PTR [r8+0xc],edx
    0x26db315: jne    26db320
    0x26db317: test   esi,esi
    0x26db319: je     26db320
    0x26db31b: cmp    esi,0x5
    0x26db31e: jne    26db321
    0x26db320: ret
    0x26db321: mov    eax,DWORD PTR [r8+0x4]
    0x26db325: ret
    */
    throw "TODO: reconstruct 0x26db2e0";
}
#endif // XP2 scaffold
