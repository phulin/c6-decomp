
#if 0 // XP2 scaffold
// GameCore::Analysis::Civic
// XP2 pending 0x21e39b0
GameCore::Analysis::Civic::~Civic() {
    /* XP2 assembly
    0x21e39b0: jmp    1e8b3b0 <eastl::vector<GameCore::Analysis::Civic::GraphSearchNode, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x21e39b0";
}
// XP2 pending 0x21df270
GameCore::Analysis::Civic::Civic() {
    /* XP2 assembly
    0x21df270: jmp    1ef90b0 <eastl::vector<GameCore::Analysis::Civic::GraphSearchNode, eastl::allocator>::vector()@plt>
    */
    throw "TODO: reconstruct 0x21df270";
}
// XP2 pending 0x21df280
void GameCore::Analysis::Civic::Initialize() {
    /* XP2 assembly
    0x21df280: jmp    1edfe20 <GameCore::Analysis::Civic::BuildCivicGraph()@plt>
    */
    throw "TODO: reconstruct 0x21df280";
}
// XP2 pending 0x21df550
void GameCore::Analysis::Civic::FindFullCulturePath(GameCore::CivicTypes target, GameCore::Analysis::Civic::CivicPath & civicPath) const {
    /* XP2 assembly
    0x21df550: push   rbp
    0x21df551: push   r15
    0x21df553: push   r14
    0x21df555: push   r13
    0x21df557: push   r12
    0x21df559: push   rbx
    0x21df55a: sub    rsp,0x48
    0x21df55e: mov    rbx,rdx
    0x21df561: mov    r14,rdi
    0x21df564: mov    DWORD PTR [rsp+0x8],esi
    0x21df568: lea    rdi,[rsp+0x10]
    0x21df56d: call   1fa07f0 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::Queue()@plt>
    0x21df572: mov    edi,DWORD PTR [rsp+0x8]
    0x21df576: call   1ee13e0 <GameCore::Types::GetIndex(GameCore::CivicTypes)@plt>
    0x21df57b: mov    DWORD PTR [rsp+0x8],eax
    0x21df57f: mov    rdi,rbx
    0x21df582: call   1fb6d90 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::clear()@plt>
    0x21df587: lea    rdi,[rsp+0x10]
    0x21df58c: lea    rsi,[rsp+0x8]
    0x21df591: call   1e734d0 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::PushBack(GameCore::CivicTypes const&)@plt>
    0x21df596: lea    r15,[rsp+0x10]
    0x21df59b: lea    r13,[rsp+0xc]
    0x21df5a0: mov    rdi,r15
    0x21df5a3: call   1e238b0 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::IsEmpty() const@plt>
    0x21df5a8: test   al,al
    0x21df5aa: jne    21df688
    0x21df5b0: mov    rdi,r15
    0x21df5b3: call   1ed9b80 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::Front()@plt>
    0x21df5b8: mov    ebp,DWORD PTR [rax]
    0x21df5ba: mov    DWORD PTR [rsp+0x4],ebp
    0x21df5be: mov    rdi,r14
    0x21df5c1: call   1e4c350 <eastl::vector<GameCore::Analysis::Civic::GraphSearchNode, eastl::allocator>::size() const@plt>
    0x21df5c6: cmp    ebp,eax
    0x21df5c8: jae    21df688
    0x21df5ce: mov    esi,DWORD PTR [rsp+0x4]
    0x21df5d2: mov    rdi,r14
    0x21df5d5: call   1eae4c0 <eastl::vector<GameCore::Analysis::Civic::GraphSearchNode, eastl::allocator>::operator[](unsigned int) const@plt>
    0x21df5da: mov    rbp,rax
    0x21df5dd: add    rbp,0x10
    0x21df5e1: mov    rdi,rbp
    0x21df5e4: call   1ed7cd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::size() const@plt>
    0x21df5e9: test   eax,eax
    0x21df5eb: je     21df622
    0x21df5ed: xor    r12d,r12d
    0x21df5f0: mov    rdi,rbp
    0x21df5f3: mov    esi,r12d
    0x21df5f6: call   1f00850 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::operator[](unsigned int) const@plt>
    0x21df5fb: mov    eax,DWORD PTR [rax]
    0x21df5fd: mov    DWORD PTR [rsp+0xc],eax
    0x21df601: cmp    eax,0xffffffff
    0x21df604: je     21df611
    0x21df606: mov    rdi,r15
    0x21df609: mov    rsi,r13
    0x21df60c: call   1e734d0 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::PushBack(GameCore::CivicTypes const&)@plt>
    0x21df611: add    r12d,0x1
    0x21df615: mov    rdi,rbp
    0x21df618: call   1ed7cd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::size() const@plt>
    0x21df61d: cmp    r12d,eax
    0x21df620: jb     21df5f0
    0x21df622: mov    rdi,r15
    0x21df625: call   1e48760 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::PopFront()@plt>
    0x21df62a: mov    rdi,rbx
    0x21df62d: call   1ed7cd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::size() const@plt>
    0x21df632: test   eax,eax
    0x21df634: je     21df676
    0x21df636: xor    ebp,ebp
    0x21df638: nop    DWORD PTR [rax+rax*1+0x0]
    0x21df640: mov    rdi,rbx
    0x21df643: mov    esi,ebp
    0x21df645: call   1fb1b50 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::operator[](unsigned int)@plt>
    0x21df64a: mov    eax,DWORD PTR [rax]
    0x21df64c: cmp    eax,DWORD PTR [rsp+0x4]
    0x21df650: jne    21df667
    0x21df652: mov    rdi,rbx
    0x21df655: mov    esi,ebp
    0x21df657: call   1fb1b50 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::operator[](unsigned int)@plt>
    0x21df65c: mov    rdi,rbx
    0x21df65f: mov    rsi,rax
    0x21df662: call   1ef8870 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::erase(GameCore::CivicTypes*)@plt>
    0x21df667: add    ebp,0x1
    0x21df66a: mov    rdi,rbx
    0x21df66d: call   1ed7cd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::size() const@plt>
    0x21df672: cmp    ebp,eax
    0x21df674: jb     21df640
    0x21df676: mov    rdi,rbx
    0x21df679: lea    rsi,[rsp+0x4]
    0x21df67e: call   1fad650 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::push_back(GameCore::CivicTypes const&)@plt>
    0x21df683: jmp    21df5a0
    0x21df688: mov    rdi,rbx
    0x21df68b: call   1f56650 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::begin()@plt>
    0x21df690: mov    rbp,rax
    0x21df693: mov    rdi,rbx
    0x21df696: call   1e31c60 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::end()@plt>
    0x21df69b: mov    rdi,rbp
    0x21df69e: mov    rsi,rax
    0x21df6a1: call   1ed8120 <void eastl::reverse<GameCore::CivicTypes*>(GameCore::CivicTypes*, GameCore::CivicTypes*)@plt>
    0x21df6a6: lea    rdi,[rsp+0x10]
    0x21df6ab: call   1f5c3e0 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::~Queue()@plt>
    0x21df6b0: add    rsp,0x48
    0x21df6b4: pop    rbx
    0x21df6b5: pop    r12
    0x21df6b7: pop    r13
    0x21df6b9: pop    r14
    0x21df6bb: pop    r15
    0x21df6bd: pop    rbp
    0x21df6be: ret
    0x21df6bf: jmp    21df6c9
    0x21df6c1: jmp    21df6c9
    0x21df6c3: jmp    21df6c9
    0x21df6c5: jmp    21df6c9
    0x21df6c7: jmp    21df6c9
    0x21df6c9: mov    rbx,rax
    0x21df6cc: lea    rdi,[rsp+0x10]
    0x21df6d1: call   1f5c3e0 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::~Queue()@plt>
    0x21df6d6: mov    rdi,rbx
    0x21df6d9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21df550";
}
// XP2 pending 0x21df6e0
int GameCore::Analysis::Civic::ComputeCultureCost(const GameCore::Analysis::Civic::CivicPath & civicPath) const {
    /* XP2 assembly
    0x21df6e0: push   rbp
    0x21df6e1: push   r15
    0x21df6e3: push   r14
    0x21df6e5: push   rbx
    0x21df6e6: push   rax
    0x21df6e7: mov    rbp,rsi
    0x21df6ea: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x21df6ef: mov    r14,rax
    0x21df6f2: mov    rdi,rbp
    0x21df6f5: call   1e6c440 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::begin() const@plt>
    0x21df6fa: mov    rbx,rax
    0x21df6fd: mov    rdi,rbp
    0x21df700: call   1f493c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::end() const@plt>
    0x21df705: mov    r15,rax
    0x21df708: xor    ebp,ebp
    0x21df70a: cmp    rbx,r15
    0x21df70d: je     21df72a
    0x21df70f: nop
    0x21df710: mov    esi,DWORD PTR [rbx]
    0x21df712: mov    edx,0x1
    0x21df717: mov    rdi,r14
    0x21df71a: call   1ed4bd0 <GameCore::Game::Culture::GetCivicCost(GameCore::CivicTypes, bool) const@plt>
    0x21df71f: add    ebp,eax
    0x21df721: add    rbx,0x4
    0x21df725: cmp    r15,rbx
    0x21df728: jne    21df710
    0x21df72a: mov    eax,ebp
    0x21df72c: add    rsp,0x8
    0x21df730: pop    rbx
    0x21df731: pop    r14
    0x21df733: pop    r15
    0x21df735: pop    rbp
    0x21df736: ret
    */
    throw "TODO: reconstruct 0x21df6e0";
}
// XP2 pending 0x21df290
void GameCore::Analysis::Civic::BuildCivicGraph() {
    /* XP2 assembly
    0x21df290: push   rbp
    0x21df291: push   r15
    0x21df293: push   r14
    0x21df295: push   r13
    0x21df297: push   r12
    0x21df299: push   rbx
    0x21df29a: sub    rsp,0x58
    0x21df29e: mov    r13,rdi
    0x21df2a1: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x21df2a6: mov    r14,rax
    0x21df2a9: mov    rdi,r13
    0x21df2ac: call   1e22020 <eastl::vector<GameCore::Analysis::Civic::GraphSearchNode, eastl::allocator>::clear()@plt>
    0x21df2b1: mov    rdi,r14
    0x21df2b4: call   1f53e60 <GameCore::Game::Culture::begin() const@plt>
    0x21df2b9: mov    rbp,rax
    0x21df2bc: mov    rdi,r14
    0x21df2bf: call   1f7b160 <GameCore::Game::Culture::end() const@plt>
    0x21df2c4: mov    r15,rax
    0x21df2c7: cmp    rbp,r15
    0x21df2ca: je     21df332
    0x21df2cc: lea    r12,[rsp+0x28]
    0x21df2d1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21df2e0: mov    ebx,DWORD PTR [rbp+0x0]
    0x21df2e3: mov    rdi,r12
    0x21df2e6: mov    esi,ebx
    0x21df2e8: call   1ef6670 <GameCore::Analysis::Civic::GraphSearchNode::GraphSearchNode(GameCore::CivicTypes)@plt>
    0x21df2ed: mov    rdi,r14
    0x21df2f0: mov    esi,ebx
    0x21df2f2: call   1e60970 <GameCore::Game::Culture::GetCivicPrerequisites(GameCore::CivicTypes) const@plt>
    0x21df2f7: mov    rdi,rax
    0x21df2fa: call   1e2cc10 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::empty() const@plt>
    0x21df2ff: test   al,al
    0x21df301: je     21df316
    0x21df303: mov    edx,0x1
    0x21df308: mov    rdi,r14
    0x21df30b: mov    esi,ebx
    0x21df30d: call   1ed4bd0 <GameCore::Game::Culture::GetCivicCost(GameCore::CivicTypes, bool) const@plt>
    0x21df312: mov    DWORD PTR [rsp+0x30],eax
    0x21df316: mov    rdi,r13
    0x21df319: mov    rsi,r12
    0x21df31c: call   1e44dc0 <eastl::vector<GameCore::Analysis::Civic::GraphSearchNode, eastl::allocator>::push_back(GameCore::Analysis::Civic::GraphSearchNode const&)@plt>
    0x21df321: mov    rdi,r12
    0x21df324: call   1e1de40 <GameCore::Analysis::Civic::GraphSearchNode::~GraphSearchNode()@plt>
    0x21df329: add    rbp,0x4
    0x21df32d: cmp    r15,rbp
    0x21df330: jne    21df2e0
    0x21df332: lea    rdi,[rsp+0x28]
    0x21df337: call   1f29fe0 <eastl::vector<GameCore::Analysis::Civic::GraphSearchNode const*, eastl::allocator>::vector()@plt>
    0x21df33c: mov    rdi,r13
    0x21df33f: call   1e68dd0 <eastl::vector<GameCore::Analysis::Civic::GraphSearchNode, eastl::allocator>::begin()@plt>
    0x21df344: mov    rbx,rax
    0x21df347: mov    rdi,r13
    0x21df34a: call   1f406e0 <eastl::vector<GameCore::Analysis::Civic::GraphSearchNode, eastl::allocator>::end()@plt>
    0x21df34f: mov    rbp,rax
    0x21df352: cmp    rbx,rbp
    0x21df355: je     21df378
    0x21df357: lea    r15,[rsp+0x28]
    0x21df35c: mov    r12,rsp
    0x21df35f: nop
    0x21df360: mov    QWORD PTR [rsp],rbx
    0x21df364: mov    rdi,r15
    0x21df367: mov    rsi,r12
    0x21df36a: call   1f89580 <eastl::vector<GameCore::Analysis::Civic::GraphSearchNode const*, eastl::allocator>::push_back(GameCore::Analysis::Civic::GraphSearchNode const*&&)@plt>
    0x21df36f: add    rbx,0x30
    0x21df373: cmp    rbp,rbx
    0x21df376: jne    21df360
    0x21df378: lea    rdi,[rsp+0x28]
    0x21df37d: call   1ef5e60 <eastl::vector<GameCore::Analysis::Civic::GraphSearchNode const*, eastl::allocator>::empty() const@plt>
    0x21df382: test   al,al
    0x21df384: je     21df39f
    0x21df386: lea    rdi,[rsp+0x28]
    0x21df38b: call   1f67d70 <eastl::vector<GameCore::Analysis::Civic::GraphSearchNode const*, eastl::allocator>::~vector()@plt>
    0x21df390: add    rsp,0x58
    0x21df394: pop    rbx
    0x21df395: pop    r12
    0x21df397: pop    r13
    0x21df399: pop    r14
    0x21df39b: pop    r15
    0x21df39d: pop    rbp
    0x21df39e: ret
    0x21df39f: lea    rbp,[rsp+0x28]
    0x21df3a4: mov    QWORD PTR [rsp+0x8],r14
    0x21df3a9: mov    rdi,rbp
    0x21df3ac: call   1e35ff0 <eastl::vector<GameCore::Analysis::Civic::GraphSearchNode const*, eastl::allocator>::begin()@plt>
    0x21df3b1: mov    rbx,rax
    0x21df3b4: mov    rdi,rbp
    0x21df3b7: call   1e1b5b0 <eastl::vector<GameCore::Analysis::Civic::GraphSearchNode const*, eastl::allocator>::end()@plt>
    0x21df3bc: mov    rdi,rbx
    0x21df3bf: mov    rsi,rax
    0x21df3c2: call   21df780 <void eastl::sort<GameCore::Analysis::Civic::GraphSearchNode const**, GameCore::Analysis::Civic::BuildCivicGraph()::$_0>(GameCore::Analysis::Civic::GraphSearchNode const**, GameCore::Analysis::Civic::GraphSearchNode const**, GameCore::Analysis::Civic::BuildCivicGraph()::$_0)>
    0x21df3c7: mov    rdi,rbp
    0x21df3ca: call   1e8d100 <eastl::vector<GameCore::Analysis::Civic::GraphSearchNode const*, eastl::allocator>::back()@plt>
    0x21df3cf: mov    rbx,QWORD PTR [rax]
    0x21df3d2: mov    rdi,rbp
    0x21df3d5: call   1e6f010 <eastl::vector<GameCore::Analysis::Civic::GraphSearchNode const*, eastl::allocator>::pop_back()@plt>
    0x21df3da: test   rbx,rbx
    0x21df3dd: je     21df4fe
    0x21df3e3: mov    eax,DWORD PTR [rbx]
    0x21df3e5: mov    DWORD PTR [rsp],eax
    0x21df3e8: mov    rdi,r14
    0x21df3eb: call   1f53e60 <GameCore::Game::Culture::begin() const@plt>
    0x21df3f0: mov    rbp,rax
    0x21df3f3: mov    rdi,r14
    0x21df3f6: call   1f7b160 <GameCore::Game::Culture::end() const@plt>
    0x21df3fb: mov    r15,rax
    0x21df3fe: mov    QWORD PTR [rsp+0x20],rbx
    0x21df403: cmp    rbp,r15
    0x21df406: mov    QWORD PTR [rsp+0x10],r15
    0x21df40b: je     21df4f9
    0x21df411: mov    r12d,DWORD PTR [rbp+0x0]
    0x21df415: mov    rdi,r14
    0x21df418: mov    esi,r12d
    0x21df41b: call   1e60970 <GameCore::Game::Culture::GetCivicPrerequisites(GameCore::CivicTypes) const@plt>
    0x21df420: mov    rbx,rax
    0x21df423: mov    QWORD PTR [rsp+0x18],rbp
    0x21df428: mov    rdi,rbx
    0x21df42b: call   1e6c440 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::begin() const@plt>
    0x21df430: mov    r15,rax
    0x21df433: mov    rdi,rbx
    0x21df436: call   1f493c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::end() const@plt>
    0x21df43b: mov    rbp,rax
    0x21df43e: cmp    r15,rbp
    0x21df441: je     21df4dd
    0x21df447: nop    WORD PTR [rax+rax*1+0x0]
    0x21df450: mov    eax,DWORD PTR [rsp]
    0x21df453: cmp    eax,DWORD PTR [r15]
    0x21df456: jne    21df4d0
    0x21df458: mov    rdi,r13
    0x21df45b: call   1e68dd0 <eastl::vector<GameCore::Analysis::Civic::GraphSearchNode, eastl::allocator>::begin()@plt>
    0x21df460: mov    rbx,rax
    0x21df463: mov    rdi,r13
    0x21df466: call   1f406e0 <eastl::vector<GameCore::Analysis::Civic::GraphSearchNode, eastl::allocator>::end()@plt>
    0x21df46b: mov    rdi,rbx
    0x21df46e: mov    rsi,rax
    0x21df471: mov    edx,r12d
    0x21df474: call   21df790 <GameCore::Analysis::Civic::GraphSearchNode* eastl::find_if<GameCore::Analysis::Civic::GraphSearchNode*, GameCore::Analysis::Civic::BuildCivicGraph()::$_1>(GameCore::Analysis::Civic::GraphSearchNode*, GameCore::Analysis::Civic::GraphSearchNode*, GameCore::Analysis::Civic::BuildCivicGraph()::$_1)>
    0x21df479: mov    rbx,rax
    0x21df47c: test   rbx,rbx
    0x21df47f: je     21df4d0
    0x21df481: mov    rdi,r13
    0x21df484: call   1f406e0 <eastl::vector<GameCore::Analysis::Civic::GraphSearchNode, eastl::allocator>::end()@plt>
    0x21df489: cmp    rbx,rax
    0x21df48c: je     21df4d0
    0x21df48e: mov    rax,QWORD PTR [rsp+0x20]
    0x21df493: mov    r14d,DWORD PTR [rax+0x8]
    0x21df497: mov    edx,0x1
    0x21df49c: mov    rdi,QWORD PTR [rsp+0x8]
    0x21df4a1: mov    esi,r12d
    0x21df4a4: call   1ed4bd0 <GameCore::Game::Culture::GetCivicCost(GameCore::CivicTypes, bool) const@plt>
    0x21df4a9: add    eax,r14d
    0x21df4ac: cmp    eax,DWORD PTR [rbx+0x8]
    0x21df4af: jg     21df4ba
    0x21df4b1: mov    DWORD PTR [rbx+0x8],eax
    0x21df4b4: mov    eax,DWORD PTR [rsp]
    0x21df4b7: mov    DWORD PTR [rbx+0x4],eax
    0x21df4ba: add    rbx,0x10
    0x21df4be: mov    rdi,rbx
    0x21df4c1: mov    rsi,rsp
    0x21df4c4: call   1fad650 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::push_back(GameCore::CivicTypes const&)@plt>
    0x21df4c9: nop    DWORD PTR [rax+0x0]
    0x21df4d0: add    r15,0x4
    0x21df4d4: cmp    rbp,r15
    0x21df4d7: jne    21df450
    0x21df4dd: mov    rbp,QWORD PTR [rsp+0x18]
    0x21df4e2: add    rbp,0x4
    0x21df4e6: mov    r15,QWORD PTR [rsp+0x10]
    0x21df4eb: cmp    rbp,r15
    0x21df4ee: mov    r14,QWORD PTR [rsp+0x8]
    0x21df4f3: jne    21df411
    0x21df4f9: lea    rbp,[rsp+0x28]
    0x21df4fe: mov    rdi,rbp
    0x21df501: call   1ef5e60 <eastl::vector<GameCore::Analysis::Civic::GraphSearchNode const*, eastl::allocator>::empty() const@plt>
    0x21df506: test   al,al
    0x21df508: je     21df3a9
    0x21df50e: jmp    21df386
    0x21df513: jmp    21df51d
    0x21df515: jmp    21df51d
    0x21df517: jmp    21df51d
    0x21df519: jmp    21df51d
    0x21df51b: jmp    21df51d
    0x21df51d: mov    rbx,rax
    0x21df520: lea    rdi,[rsp+0x28]
    0x21df525: call   1f67d70 <eastl::vector<GameCore::Analysis::Civic::GraphSearchNode const*, eastl::allocator>::~vector()@plt>
    0x21df52a: mov    rdi,rbx
    0x21df52d: call   1f76d40 <_Unwind_Resume@plt>
    0x21df532: mov    rbx,rax
    0x21df535: lea    rdi,[rsp+0x28]
    0x21df53a: call   1e1de40 <GameCore::Analysis::Civic::GraphSearchNode::~GraphSearchNode()@plt>
    0x21df53f: mov    rdi,rbx
    0x21df542: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21df290";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Analysis::Civic::GraphSearchNode
// XP2 pending 0x21e0040
GameCore::Analysis::Civic::GraphSearchNode::~GraphSearchNode() {
    /* XP2 assembly
    0x21e0040: add    rdi,0x10
    0x21e0044: jmp    1f954c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x21e0040";
}
// XP2 pending 0x21e0720
GameCore::Analysis::Civic::GraphSearchNode::GraphSearchNode(const GameCore::Analysis::Civic::GraphSearchNode &) {
    /* XP2 assembly
    0x21e0720: mov    eax,DWORD PTR [rsi+0x8]
    0x21e0723: mov    DWORD PTR [rdi+0x8],eax
    0x21e0726: mov    rax,QWORD PTR [rsi]
    0x21e0729: mov    QWORD PTR [rdi],rax
    0x21e072c: add    rdi,0x10
    0x21e0730: add    rsi,0x10
    0x21e0734: jmp    1e3a570 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::vector(eastl::vector<GameCore::CivicTypes, eastl::allocator> const&)@plt>
    */
    throw "TODO: reconstruct 0x21e0720";
}
// XP2 pending 0x21e0a30
GameCore::Analysis::Civic::GraphSearchNode::GraphSearchNode(GameCore::Analysis::Civic::GraphSearchNode &&) {
    /* XP2 assembly
    0x21e0a30: mov    eax,DWORD PTR [rsi+0x8]
    0x21e0a33: mov    DWORD PTR [rdi+0x8],eax
    0x21e0a36: mov    rax,QWORD PTR [rsi]
    0x21e0a39: mov    QWORD PTR [rdi],rax
    0x21e0a3c: add    rdi,0x10
    0x21e0a40: add    rsi,0x10
    0x21e0a44: jmp    1f490b0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::vector(eastl::vector<GameCore::CivicTypes, eastl::allocator>&&)@plt>
    */
    throw "TODO: reconstruct 0x21e0a30";
}
// XP2 pending 0x21e0a60
GameCore::Analysis::Civic::GraphSearchNode & GameCore::Analysis::Civic::GraphSearchNode::operator=(const GameCore::Analysis::Civic::GraphSearchNode &) {
    /* XP2 assembly
    0x21e0a60: push   rbx
    0x21e0a61: mov    rbx,rdi
    0x21e0a64: mov    eax,DWORD PTR [rsi+0x8]
    0x21e0a67: mov    DWORD PTR [rbx+0x8],eax
    0x21e0a6a: mov    rax,QWORD PTR [rsi]
    0x21e0a6d: mov    QWORD PTR [rbx],rax
    0x21e0a70: lea    rdi,[rbx+0x10]
    0x21e0a74: add    rsi,0x10
    0x21e0a78: call   1f31f80 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::operator=(eastl::vector<GameCore::CivicTypes, eastl::allocator> const&)@plt>
    0x21e0a7d: mov    rax,rbx
    0x21e0a80: pop    rbx
    0x21e0a81: ret
    */
    throw "TODO: reconstruct 0x21e0a60";
}
// XP2 pending 0x21e0dc0
GameCore::Analysis::Civic::GraphSearchNode & GameCore::Analysis::Civic::GraphSearchNode::operator=(GameCore::Analysis::Civic::GraphSearchNode &&) {
    /* XP2 assembly
    0x21e0dc0: push   rbx
    0x21e0dc1: mov    rbx,rdi
    0x21e0dc4: mov    eax,DWORD PTR [rsi+0x8]
    0x21e0dc7: mov    DWORD PTR [rbx+0x8],eax
    0x21e0dca: mov    rax,QWORD PTR [rsi]
    0x21e0dcd: mov    QWORD PTR [rbx],rax
    0x21e0dd0: lea    rdi,[rbx+0x10]
    0x21e0dd4: add    rsi,0x10
    0x21e0dd8: call   1f40740 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::operator=(eastl::vector<GameCore::CivicTypes, eastl::allocator>&&)@plt>
    0x21e0ddd: mov    rax,rbx
    0x21e0de0: pop    rbx
    0x21e0de1: ret
    */
    throw "TODO: reconstruct 0x21e0dc0";
}
// XP2 pending 0x21df740
GameCore::Analysis::Civic::GraphSearchNode::GraphSearchNode() {
    /* XP2 assembly
    0x21df740: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x21df747: mov    DWORD PTR [rdi+0x8],0x7fffffff
    0x21df74e: add    rdi,0x10
    0x21df752: jmp    1f3afd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::vector()@plt>
    */
    throw "TODO: reconstruct 0x21df740";
}
// XP2 pending 0x21df760
GameCore::Analysis::Civic::GraphSearchNode::GraphSearchNode(GameCore::CivicTypes id) {
    /* XP2 assembly
    0x21df760: mov    DWORD PTR [rdi],esi
    0x21df762: movabs rax,0x7fffffffffffffff
    0x21df76c: mov    QWORD PTR [rdi+0x4],rax
    0x21df770: add    rdi,0x10
    0x21df774: jmp    1f3afd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::vector()@plt>
    */
    throw "TODO: reconstruct 0x21df760";
}
#endif // XP2 scaffold
