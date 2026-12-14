
#if 0 // XP2 scaffold
// GameCore::Analysis::Technology
// XP2 pending 0x21e39c0
GameCore::Analysis::Technology::~Technology() {
    /* XP2 assembly
    0x21e39c0: jmp    1ec41e0 <eastl::vector<GameCore::Analysis::Technology::GraphSearchNode, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x21e39c0";
}
// XP2 pending 0x21e5240
GameCore::Analysis::Technology::Technology() {
    /* XP2 assembly
    0x21e5240: jmp    1f17ab0 <eastl::vector<GameCore::Analysis::Technology::GraphSearchNode, eastl::allocator>::vector()@plt>
    */
    throw "TODO: reconstruct 0x21e5240";
}
// XP2 pending 0x21e5250
void GameCore::Analysis::Technology::Initialize() {
    /* XP2 assembly
    0x21e5250: jmp    1e23a60 <GameCore::Analysis::Technology::BuildTechGraph()@plt>
    */
    throw "TODO: reconstruct 0x21e5250";
}
// XP2 pending 0x21e5520
void GameCore::Analysis::Technology::FindFullResearchPath(GameCore::TechTypes target, GameCore::Analysis::Technology::TechPath & techPath) const {
    /* XP2 assembly
    0x21e5520: push   rbp
    0x21e5521: push   r15
    0x21e5523: push   r14
    0x21e5525: push   r13
    0x21e5527: push   r12
    0x21e5529: push   rbx
    0x21e552a: sub    rsp,0x48
    0x21e552e: mov    rbx,rdx
    0x21e5531: mov    r14,rdi
    0x21e5534: mov    DWORD PTR [rsp+0x8],esi
    0x21e5538: lea    rdi,[rsp+0x10]
    0x21e553d: call   1ec9360 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::Queue()@plt>
    0x21e5542: mov    edi,DWORD PTR [rsp+0x8]
    0x21e5546: call   1f8f060 <GameCore::Types::GetIndex(GameCore::TechTypes)@plt>
    0x21e554b: mov    DWORD PTR [rsp+0x8],eax
    0x21e554f: mov    rdi,rbx
    0x21e5552: call   1eeedd0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::clear()@plt>
    0x21e5557: lea    rdi,[rsp+0x10]
    0x21e555c: lea    rsi,[rsp+0x8]
    0x21e5561: call   1f74020 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::PushBack(GameCore::TechTypes const&)@plt>
    0x21e5566: lea    r15,[rsp+0x10]
    0x21e556b: lea    r13,[rsp+0xc]
    0x21e5570: mov    rdi,r15
    0x21e5573: call   1faac50 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::IsEmpty() const@plt>
    0x21e5578: test   al,al
    0x21e557a: jne    21e5658
    0x21e5580: mov    rdi,r15
    0x21e5583: call   1ee6c40 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::Front()@plt>
    0x21e5588: mov    ebp,DWORD PTR [rax]
    0x21e558a: mov    DWORD PTR [rsp+0x4],ebp
    0x21e558e: mov    rdi,r14
    0x21e5591: call   1e498a0 <eastl::vector<GameCore::Analysis::Technology::GraphSearchNode, eastl::allocator>::size() const@plt>
    0x21e5596: cmp    ebp,eax
    0x21e5598: jae    21e5658
    0x21e559e: mov    esi,DWORD PTR [rsp+0x4]
    0x21e55a2: mov    rdi,r14
    0x21e55a5: call   1e59d80 <eastl::vector<GameCore::Analysis::Technology::GraphSearchNode, eastl::allocator>::operator[](unsigned int) const@plt>
    0x21e55aa: mov    rbp,rax
    0x21e55ad: add    rbp,0x10
    0x21e55b1: mov    rdi,rbp
    0x21e55b4: call   1e9c8b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::size() const@plt>
    0x21e55b9: test   eax,eax
    0x21e55bb: je     21e55f2
    0x21e55bd: xor    r12d,r12d
    0x21e55c0: mov    rdi,rbp
    0x21e55c3: mov    esi,r12d
    0x21e55c6: call   1e86fb0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::operator[](unsigned int) const@plt>
    0x21e55cb: mov    eax,DWORD PTR [rax]
    0x21e55cd: mov    DWORD PTR [rsp+0xc],eax
    0x21e55d1: cmp    eax,0xffffffff
    0x21e55d4: je     21e55e1
    0x21e55d6: mov    rdi,r15
    0x21e55d9: mov    rsi,r13
    0x21e55dc: call   1f74020 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::PushBack(GameCore::TechTypes const&)@plt>
    0x21e55e1: add    r12d,0x1
    0x21e55e5: mov    rdi,rbp
    0x21e55e8: call   1e9c8b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::size() const@plt>
    0x21e55ed: cmp    r12d,eax
    0x21e55f0: jb     21e55c0
    0x21e55f2: mov    rdi,r15
    0x21e55f5: call   1f02430 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::PopFront()@plt>
    0x21e55fa: mov    rdi,rbx
    0x21e55fd: call   1e9c8b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::size() const@plt>
    0x21e5602: test   eax,eax
    0x21e5604: je     21e5646
    0x21e5606: xor    ebp,ebp
    0x21e5608: nop    DWORD PTR [rax+rax*1+0x0]
    0x21e5610: mov    rdi,rbx
    0x21e5613: mov    esi,ebp
    0x21e5615: call   1e3e000 <eastl::vector<GameCore::TechTypes, eastl::allocator>::operator[](unsigned int)@plt>
    0x21e561a: mov    eax,DWORD PTR [rax]
    0x21e561c: cmp    eax,DWORD PTR [rsp+0x4]
    0x21e5620: jne    21e5637
    0x21e5622: mov    rdi,rbx
    0x21e5625: mov    esi,ebp
    0x21e5627: call   1e3e000 <eastl::vector<GameCore::TechTypes, eastl::allocator>::operator[](unsigned int)@plt>
    0x21e562c: mov    rdi,rbx
    0x21e562f: mov    rsi,rax
    0x21e5632: call   1e621d0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::erase(GameCore::TechTypes*)@plt>
    0x21e5637: add    ebp,0x1
    0x21e563a: mov    rdi,rbx
    0x21e563d: call   1e9c8b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::size() const@plt>
    0x21e5642: cmp    ebp,eax
    0x21e5644: jb     21e5610
    0x21e5646: mov    rdi,rbx
    0x21e5649: lea    rsi,[rsp+0x4]
    0x21e564e: call   1f12240 <eastl::vector<GameCore::TechTypes, eastl::allocator>::push_back(GameCore::TechTypes const&)@plt>
    0x21e5653: jmp    21e5570
    0x21e5658: mov    rdi,rbx
    0x21e565b: call   1ecb150 <eastl::vector<GameCore::TechTypes, eastl::allocator>::begin()@plt>
    0x21e5660: mov    rbp,rax
    0x21e5663: mov    rdi,rbx
    0x21e5666: call   1e659a0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::end()@plt>
    0x21e566b: mov    rdi,rbp
    0x21e566e: mov    rsi,rax
    0x21e5671: call   1f3a560 <void eastl::reverse<GameCore::TechTypes*>(GameCore::TechTypes*, GameCore::TechTypes*)@plt>
    0x21e5676: lea    rdi,[rsp+0x10]
    0x21e567b: call   1f187e0 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::~Queue()@plt>
    0x21e5680: add    rsp,0x48
    0x21e5684: pop    rbx
    0x21e5685: pop    r12
    0x21e5687: pop    r13
    0x21e5689: pop    r14
    0x21e568b: pop    r15
    0x21e568d: pop    rbp
    0x21e568e: ret
    0x21e568f: jmp    21e5699
    0x21e5691: jmp    21e5699
    0x21e5693: jmp    21e5699
    0x21e5695: jmp    21e5699
    0x21e5697: jmp    21e5699
    0x21e5699: mov    rbx,rax
    0x21e569c: lea    rdi,[rsp+0x10]
    0x21e56a1: call   1f187e0 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::~Queue()@plt>
    0x21e56a6: mov    rdi,rbx
    0x21e56a9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e5520";
}
// XP2 pending 0x21e56b0
int GameCore::Analysis::Technology::ComputeScienceCost(const GameCore::Analysis::Technology::TechPath & techPath) const {
    /* XP2 assembly
    0x21e56b0: push   rbp
    0x21e56b1: push   r15
    0x21e56b3: push   r14
    0x21e56b5: push   rbx
    0x21e56b6: push   rax
    0x21e56b7: mov    rbp,rsi
    0x21e56ba: call   1f5c360 <GameCore::Game::Techs::Get()@plt>
    0x21e56bf: mov    r14,rax
    0x21e56c2: mov    rdi,rbp
    0x21e56c5: call   1e0ed30 <eastl::vector<GameCore::TechTypes, eastl::allocator>::begin() const@plt>
    0x21e56ca: mov    rbx,rax
    0x21e56cd: mov    rdi,rbp
    0x21e56d0: call   1f7d9b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::end() const@plt>
    0x21e56d5: mov    r15,rax
    0x21e56d8: xor    ebp,ebp
    0x21e56da: cmp    rbx,r15
    0x21e56dd: je     21e56fa
    0x21e56df: nop
    0x21e56e0: mov    esi,DWORD PTR [rbx]
    0x21e56e2: mov    edx,0x1
    0x21e56e7: mov    rdi,r14
    0x21e56ea: call   1f4cff0 <GameCore::Game::Techs::GetTechCost(GameCore::TechTypes, bool) const@plt>
    0x21e56ef: add    ebp,eax
    0x21e56f1: add    rbx,0x4
    0x21e56f5: cmp    r15,rbx
    0x21e56f8: jne    21e56e0
    0x21e56fa: mov    eax,ebp
    0x21e56fc: add    rsp,0x8
    0x21e5700: pop    rbx
    0x21e5701: pop    r14
    0x21e5703: pop    r15
    0x21e5705: pop    rbp
    0x21e5706: ret
    */
    throw "TODO: reconstruct 0x21e56b0";
}
// XP2 pending 0x21e5260
void GameCore::Analysis::Technology::BuildTechGraph() {
    /* XP2 assembly
    0x21e5260: push   rbp
    0x21e5261: push   r15
    0x21e5263: push   r14
    0x21e5265: push   r13
    0x21e5267: push   r12
    0x21e5269: push   rbx
    0x21e526a: sub    rsp,0x58
    0x21e526e: mov    r13,rdi
    0x21e5271: call   1f5c360 <GameCore::Game::Techs::Get()@plt>
    0x21e5276: mov    r14,rax
    0x21e5279: mov    rdi,r13
    0x21e527c: call   1f62450 <eastl::vector<GameCore::Analysis::Technology::GraphSearchNode, eastl::allocator>::clear()@plt>
    0x21e5281: mov    rdi,r14
    0x21e5284: call   1e2f8d0 <GameCore::Game::Techs::begin() const@plt>
    0x21e5289: mov    rbp,rax
    0x21e528c: mov    rdi,r14
    0x21e528f: call   1ebbc70 <GameCore::Game::Techs::end() const@plt>
    0x21e5294: mov    r15,rax
    0x21e5297: cmp    rbp,r15
    0x21e529a: je     21e5302
    0x21e529c: lea    r12,[rsp+0x28]
    0x21e52a1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21e52b0: mov    ebx,DWORD PTR [rbp+0x0]
    0x21e52b3: mov    rdi,r12
    0x21e52b6: mov    esi,ebx
    0x21e52b8: call   1e61ae0 <GameCore::Analysis::Technology::GraphSearchNode::GraphSearchNode(GameCore::TechTypes)@plt>
    0x21e52bd: mov    rdi,r14
    0x21e52c0: mov    esi,ebx
    0x21e52c2: call   1e47180 <GameCore::Game::Techs::GetTechPrerequisites(GameCore::TechTypes) const@plt>
    0x21e52c7: mov    rdi,rax
    0x21e52ca: call   1ea1750 <eastl::vector<GameCore::TechTypes, eastl::allocator>::empty() const@plt>
    0x21e52cf: test   al,al
    0x21e52d1: je     21e52e6
    0x21e52d3: mov    edx,0x1
    0x21e52d8: mov    rdi,r14
    0x21e52db: mov    esi,ebx
    0x21e52dd: call   1f4cff0 <GameCore::Game::Techs::GetTechCost(GameCore::TechTypes, bool) const@plt>
    0x21e52e2: mov    DWORD PTR [rsp+0x30],eax
    0x21e52e6: mov    rdi,r13
    0x21e52e9: mov    rsi,r12
    0x21e52ec: call   1ee7090 <eastl::vector<GameCore::Analysis::Technology::GraphSearchNode, eastl::allocator>::push_back(GameCore::Analysis::Technology::GraphSearchNode const&)@plt>
    0x21e52f1: mov    rdi,r12
    0x21e52f4: call   1e8f8b0 <GameCore::Analysis::Technology::GraphSearchNode::~GraphSearchNode()@plt>
    0x21e52f9: add    rbp,0x4
    0x21e52fd: cmp    r15,rbp
    0x21e5300: jne    21e52b0
    0x21e5302: lea    rdi,[rsp+0x28]
    0x21e5307: call   1e44f80 <eastl::vector<GameCore::Analysis::Technology::GraphSearchNode const*, eastl::allocator>::vector()@plt>
    0x21e530c: mov    rdi,r13
    0x21e530f: call   1f2c6f0 <eastl::vector<GameCore::Analysis::Technology::GraphSearchNode, eastl::allocator>::begin()@plt>
    0x21e5314: mov    rbx,rax
    0x21e5317: mov    rdi,r13
    0x21e531a: call   1efe070 <eastl::vector<GameCore::Analysis::Technology::GraphSearchNode, eastl::allocator>::end()@plt>
    0x21e531f: mov    rbp,rax
    0x21e5322: cmp    rbx,rbp
    0x21e5325: je     21e5348
    0x21e5327: lea    r15,[rsp+0x28]
    0x21e532c: mov    r12,rsp
    0x21e532f: nop
    0x21e5330: mov    QWORD PTR [rsp],rbx
    0x21e5334: mov    rdi,r15
    0x21e5337: mov    rsi,r12
    0x21e533a: call   1f0b020 <eastl::vector<GameCore::Analysis::Technology::GraphSearchNode const*, eastl::allocator>::push_back(GameCore::Analysis::Technology::GraphSearchNode const*&&)@plt>
    0x21e533f: add    rbx,0x30
    0x21e5343: cmp    rbp,rbx
    0x21e5346: jne    21e5330
    0x21e5348: lea    rdi,[rsp+0x28]
    0x21e534d: call   1e323f0 <eastl::vector<GameCore::Analysis::Technology::GraphSearchNode const*, eastl::allocator>::empty() const@plt>
    0x21e5352: test   al,al
    0x21e5354: je     21e536f
    0x21e5356: lea    rdi,[rsp+0x28]
    0x21e535b: call   1ee7430 <eastl::vector<GameCore::Analysis::Technology::GraphSearchNode const*, eastl::allocator>::~vector()@plt>
    0x21e5360: add    rsp,0x58
    0x21e5364: pop    rbx
    0x21e5365: pop    r12
    0x21e5367: pop    r13
    0x21e5369: pop    r14
    0x21e536b: pop    r15
    0x21e536d: pop    rbp
    0x21e536e: ret
    0x21e536f: lea    rbp,[rsp+0x28]
    0x21e5374: mov    QWORD PTR [rsp+0x8],r14
    0x21e5379: mov    rdi,rbp
    0x21e537c: call   1e62e50 <eastl::vector<GameCore::Analysis::Technology::GraphSearchNode const*, eastl::allocator>::begin()@plt>
    0x21e5381: mov    rbx,rax
    0x21e5384: mov    rdi,rbp
    0x21e5387: call   1ed5080 <eastl::vector<GameCore::Analysis::Technology::GraphSearchNode const*, eastl::allocator>::end()@plt>
    0x21e538c: mov    rdi,rbx
    0x21e538f: mov    rsi,rax
    0x21e5392: call   21e5750 <void eastl::sort<GameCore::Analysis::Technology::GraphSearchNode const**, GameCore::Analysis::Technology::BuildTechGraph()::$_0>(GameCore::Analysis::Technology::GraphSearchNode const**, GameCore::Analysis::Technology::GraphSearchNode const**, GameCore::Analysis::Technology::BuildTechGraph()::$_0)>
    0x21e5397: mov    rdi,rbp
    0x21e539a: call   1e81cf0 <eastl::vector<GameCore::Analysis::Technology::GraphSearchNode const*, eastl::allocator>::back()@plt>
    0x21e539f: mov    rbx,QWORD PTR [rax]
    0x21e53a2: mov    rdi,rbp
    0x21e53a5: call   1f15820 <eastl::vector<GameCore::Analysis::Technology::GraphSearchNode const*, eastl::allocator>::pop_back()@plt>
    0x21e53aa: test   rbx,rbx
    0x21e53ad: je     21e54ce
    0x21e53b3: mov    eax,DWORD PTR [rbx]
    0x21e53b5: mov    DWORD PTR [rsp],eax
    0x21e53b8: mov    rdi,r14
    0x21e53bb: call   1e2f8d0 <GameCore::Game::Techs::begin() const@plt>
    0x21e53c0: mov    rbp,rax
    0x21e53c3: mov    rdi,r14
    0x21e53c6: call   1ebbc70 <GameCore::Game::Techs::end() const@plt>
    0x21e53cb: mov    r15,rax
    0x21e53ce: mov    QWORD PTR [rsp+0x20],rbx
    0x21e53d3: cmp    rbp,r15
    0x21e53d6: mov    QWORD PTR [rsp+0x10],r15
    0x21e53db: je     21e54c9
    0x21e53e1: mov    r12d,DWORD PTR [rbp+0x0]
    0x21e53e5: mov    rdi,r14
    0x21e53e8: mov    esi,r12d
    0x21e53eb: call   1e47180 <GameCore::Game::Techs::GetTechPrerequisites(GameCore::TechTypes) const@plt>
    0x21e53f0: mov    rbx,rax
    0x21e53f3: mov    QWORD PTR [rsp+0x18],rbp
    0x21e53f8: mov    rdi,rbx
    0x21e53fb: call   1e0ed30 <eastl::vector<GameCore::TechTypes, eastl::allocator>::begin() const@plt>
    0x21e5400: mov    r15,rax
    0x21e5403: mov    rdi,rbx
    0x21e5406: call   1f7d9b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::end() const@plt>
    0x21e540b: mov    rbp,rax
    0x21e540e: cmp    r15,rbp
    0x21e5411: je     21e54ad
    0x21e5417: nop    WORD PTR [rax+rax*1+0x0]
    0x21e5420: mov    eax,DWORD PTR [rsp]
    0x21e5423: cmp    eax,DWORD PTR [r15]
    0x21e5426: jne    21e54a0
    0x21e5428: mov    rdi,r13
    0x21e542b: call   1f2c6f0 <eastl::vector<GameCore::Analysis::Technology::GraphSearchNode, eastl::allocator>::begin()@plt>
    0x21e5430: mov    rbx,rax
    0x21e5433: mov    rdi,r13
    0x21e5436: call   1efe070 <eastl::vector<GameCore::Analysis::Technology::GraphSearchNode, eastl::allocator>::end()@plt>
    0x21e543b: mov    rdi,rbx
    0x21e543e: mov    rsi,rax
    0x21e5441: mov    edx,r12d
    0x21e5444: call   21e5760 <GameCore::Analysis::Technology::GraphSearchNode* eastl::find_if<GameCore::Analysis::Technology::GraphSearchNode*, GameCore::Analysis::Technology::BuildTechGraph()::$_1>(GameCore::Analysis::Technology::GraphSearchNode*, GameCore::Analysis::Technology::GraphSearchNode*, GameCore::Analysis::Technology::BuildTechGraph()::$_1)>
    0x21e5449: mov    rbx,rax
    0x21e544c: test   rbx,rbx
    0x21e544f: je     21e54a0
    0x21e5451: mov    rdi,r13
    0x21e5454: call   1efe070 <eastl::vector<GameCore::Analysis::Technology::GraphSearchNode, eastl::allocator>::end()@plt>
    0x21e5459: cmp    rbx,rax
    0x21e545c: je     21e54a0
    0x21e545e: mov    rax,QWORD PTR [rsp+0x20]
    0x21e5463: mov    r14d,DWORD PTR [rax+0x8]
    0x21e5467: mov    edx,0x1
    0x21e546c: mov    rdi,QWORD PTR [rsp+0x8]
    0x21e5471: mov    esi,r12d
    0x21e5474: call   1f4cff0 <GameCore::Game::Techs::GetTechCost(GameCore::TechTypes, bool) const@plt>
    0x21e5479: add    eax,r14d
    0x21e547c: cmp    eax,DWORD PTR [rbx+0x8]
    0x21e547f: jg     21e548a
    0x21e5481: mov    DWORD PTR [rbx+0x8],eax
    0x21e5484: mov    eax,DWORD PTR [rsp]
    0x21e5487: mov    DWORD PTR [rbx+0x4],eax
    0x21e548a: add    rbx,0x10
    0x21e548e: mov    rdi,rbx
    0x21e5491: mov    rsi,rsp
    0x21e5494: call   1f12240 <eastl::vector<GameCore::TechTypes, eastl::allocator>::push_back(GameCore::TechTypes const&)@plt>
    0x21e5499: nop    DWORD PTR [rax+0x0]
    0x21e54a0: add    r15,0x4
    0x21e54a4: cmp    rbp,r15
    0x21e54a7: jne    21e5420
    0x21e54ad: mov    rbp,QWORD PTR [rsp+0x18]
    0x21e54b2: add    rbp,0x4
    0x21e54b6: mov    r15,QWORD PTR [rsp+0x10]
    0x21e54bb: cmp    rbp,r15
    0x21e54be: mov    r14,QWORD PTR [rsp+0x8]
    0x21e54c3: jne    21e53e1
    0x21e54c9: lea    rbp,[rsp+0x28]
    0x21e54ce: mov    rdi,rbp
    0x21e54d1: call   1e323f0 <eastl::vector<GameCore::Analysis::Technology::GraphSearchNode const*, eastl::allocator>::empty() const@plt>
    0x21e54d6: test   al,al
    0x21e54d8: je     21e5379
    0x21e54de: jmp    21e5356
    0x21e54e3: jmp    21e54ed
    0x21e54e5: jmp    21e54ed
    0x21e54e7: jmp    21e54ed
    0x21e54e9: jmp    21e54ed
    0x21e54eb: jmp    21e54ed
    0x21e54ed: mov    rbx,rax
    0x21e54f0: lea    rdi,[rsp+0x28]
    0x21e54f5: call   1ee7430 <eastl::vector<GameCore::Analysis::Technology::GraphSearchNode const*, eastl::allocator>::~vector()@plt>
    0x21e54fa: mov    rdi,rbx
    0x21e54fd: call   1f76d40 <_Unwind_Resume@plt>
    0x21e5502: mov    rbx,rax
    0x21e5505: lea    rdi,[rsp+0x28]
    0x21e550a: call   1e8f8b0 <GameCore::Analysis::Technology::GraphSearchNode::~GraphSearchNode()@plt>
    0x21e550f: mov    rdi,rbx
    0x21e5512: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e5260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Analysis::Technology::GraphSearchNode
// XP2 pending 0x21e4060
GameCore::Analysis::Technology::GraphSearchNode::~GraphSearchNode() {
    /* XP2 assembly
    0x21e4060: add    rdi,0x10
    0x21e4064: jmp    1f88920 <eastl::vector<GameCore::TechTypes, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x21e4060";
}
// XP2 pending 0x21e6870
GameCore::Analysis::Technology::GraphSearchNode::GraphSearchNode(const GameCore::Analysis::Technology::GraphSearchNode &) {
    /* XP2 assembly
    0x21e6870: mov    eax,DWORD PTR [rsi+0x8]
    0x21e6873: mov    DWORD PTR [rdi+0x8],eax
    0x21e6876: mov    rax,QWORD PTR [rsi]
    0x21e6879: mov    QWORD PTR [rdi],rax
    0x21e687c: add    rdi,0x10
    0x21e6880: add    rsi,0x10
    0x21e6884: jmp    1e470d0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::vector(eastl::vector<GameCore::TechTypes, eastl::allocator> const&)@plt>
    */
    throw "TODO: reconstruct 0x21e6870";
}
// XP2 pending 0x21e6b80
GameCore::Analysis::Technology::GraphSearchNode::GraphSearchNode(GameCore::Analysis::Technology::GraphSearchNode &&) {
    /* XP2 assembly
    0x21e6b80: mov    eax,DWORD PTR [rsi+0x8]
    0x21e6b83: mov    DWORD PTR [rdi+0x8],eax
    0x21e6b86: mov    rax,QWORD PTR [rsi]
    0x21e6b89: mov    QWORD PTR [rdi],rax
    0x21e6b8c: add    rdi,0x10
    0x21e6b90: add    rsi,0x10
    0x21e6b94: jmp    1e73d50 <eastl::vector<GameCore::TechTypes, eastl::allocator>::vector(eastl::vector<GameCore::TechTypes, eastl::allocator>&&)@plt>
    */
    throw "TODO: reconstruct 0x21e6b80";
}
// XP2 pending 0x21e6bb0
GameCore::Analysis::Technology::GraphSearchNode & GameCore::Analysis::Technology::GraphSearchNode::operator=(const GameCore::Analysis::Technology::GraphSearchNode &) {
    /* XP2 assembly
    0x21e6bb0: push   rbx
    0x21e6bb1: mov    rbx,rdi
    0x21e6bb4: mov    eax,DWORD PTR [rsi+0x8]
    0x21e6bb7: mov    DWORD PTR [rbx+0x8],eax
    0x21e6bba: mov    rax,QWORD PTR [rsi]
    0x21e6bbd: mov    QWORD PTR [rbx],rax
    0x21e6bc0: lea    rdi,[rbx+0x10]
    0x21e6bc4: add    rsi,0x10
    0x21e6bc8: call   1e872e0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::operator=(eastl::vector<GameCore::TechTypes, eastl::allocator> const&)@plt>
    0x21e6bcd: mov    rax,rbx
    0x21e6bd0: pop    rbx
    0x21e6bd1: ret
    */
    throw "TODO: reconstruct 0x21e6bb0";
}
// XP2 pending 0x21e6f10
GameCore::Analysis::Technology::GraphSearchNode & GameCore::Analysis::Technology::GraphSearchNode::operator=(GameCore::Analysis::Technology::GraphSearchNode &&) {
    /* XP2 assembly
    0x21e6f10: push   rbx
    0x21e6f11: mov    rbx,rdi
    0x21e6f14: mov    eax,DWORD PTR [rsi+0x8]
    0x21e6f17: mov    DWORD PTR [rbx+0x8],eax
    0x21e6f1a: mov    rax,QWORD PTR [rsi]
    0x21e6f1d: mov    QWORD PTR [rbx],rax
    0x21e6f20: lea    rdi,[rbx+0x10]
    0x21e6f24: add    rsi,0x10
    0x21e6f28: call   1f98730 <eastl::vector<GameCore::TechTypes, eastl::allocator>::operator=(eastl::vector<GameCore::TechTypes, eastl::allocator>&&)@plt>
    0x21e6f2d: mov    rax,rbx
    0x21e6f30: pop    rbx
    0x21e6f31: ret
    */
    throw "TODO: reconstruct 0x21e6f10";
}
// XP2 pending 0x21e5710
GameCore::Analysis::Technology::GraphSearchNode::GraphSearchNode() {
    /* XP2 assembly
    0x21e5710: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x21e5717: mov    DWORD PTR [rdi+0x8],0x7fffffff
    0x21e571e: add    rdi,0x10
    0x21e5722: jmp    1f2dfa0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::vector()@plt>
    */
    throw "TODO: reconstruct 0x21e5710";
}
// XP2 pending 0x21e5730
GameCore::Analysis::Technology::GraphSearchNode::GraphSearchNode(GameCore::TechTypes id) {
    /* XP2 assembly
    0x21e5730: mov    DWORD PTR [rdi],esi
    0x21e5732: movabs rax,0x7fffffffffffffff
    0x21e573c: mov    QWORD PTR [rdi+0x4],rax
    0x21e5740: add    rdi,0x10
    0x21e5744: jmp    1f2dfa0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::vector()@plt>
    */
    throw "TODO: reconstruct 0x21e5730";
}
#endif // XP2 scaffold
