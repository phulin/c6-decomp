
#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SequenceNode
// XP2 pending 0x26dcc60
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::SequenceNode::Update(GameCore::AI::BehaviorTree::DecisionState & decision, GameCore::AI::BehaviorTree::NodeData & data) {
    /* XP2 assembly
    0x26dcc60: xor    eax,eax
    0x26dcc62: ret
    */
    throw "TODO: reconstruct 0x26dcc60";
}
// XP2 pending 0x26dcc70
unsigned int GameCore::AI::BehaviorTree::SequenceNode::Next(unsigned int current, const GameCore::AI::BehaviorTree::DecisionState & decision) {
    /* XP2 assembly
    0x26dcc70: mov    ecx,DWORD PTR [rsi+0x10]
    0x26dcc73: lea    eax,[rdi+0x1]
    0x26dcc76: cmp    ecx,edi
    0x26dcc78: cmova  eax,ecx
    0x26dcc7b: ret
    */
    throw "TODO: reconstruct 0x26dcc70";
}
// XP2 pending 0x26dcc80
unsigned int GameCore::AI::BehaviorTree::SequenceNode::ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE & currentState, GameCore::AI::BehaviorTree::ACTION_STATE childState, unsigned int index, GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::DecisionState & decision) {
    /* XP2 assembly
    0x26dcc80: mov    eax,DWORD PTR [rdi]
    0x26dcc82: test   eax,eax
    0x26dcc84: mov    ecx,0x1
    0x26dcc89: cmovg  ecx,eax
    0x26dcc8c: cmp    ecx,esi
    0x26dcc8e: cmovl  ecx,esi
    0x26dcc91: mov    DWORD PTR [rdi],ecx
    0x26dcc93: cmp    ecx,0x5
    0x26dcc96: je     26dcca9
    0x26dcc98: cmp    ecx,0x2
    0x26dcc9b: jl     26dcca9
    0x26dcc9d: je     26dcca3
    0x26dcc9f: mov    edx,DWORD PTR [r8+0x8]
    0x26dcca3: mov    DWORD PTR [r8+0x10],edx
    0x26dcca7: jmp    26dccc2
    0x26dcca9: xor    eax,eax
    0x26dccab: test   esi,esi
    0x26dccad: je     26dccc6
    0x26dccaf: cmp    DWORD PTR [r8+0xc],edx
    0x26dccb3: jne    26dccc6
    0x26dccb5: cmp    ecx,0x1
    0x26dccb8: jne    26dccc2
    0x26dccba: mov    eax,DWORD PTR [r8+0x8]
    0x26dccbe: mov    DWORD PTR [r8+0x10],eax
    0x26dccc2: mov    eax,DWORD PTR [r8+0x4]
    0x26dccc6: ret
    */
    throw "TODO: reconstruct 0x26dcc80";
}
#endif // XP2 scaffold
