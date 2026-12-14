
#if 0 // XP2 scaffold
// GameCore::Cache::Game::Gossip::Manager
// XP2 pending 0x2756000
GameCore::Cache::Game::Gossip::Manager::Manager() {
    /* XP2 assembly
    0x2756000: push   rbp
    0x2756001: push   r15
    0x2756003: push   r14
    0x2756005: push   r13
    0x2756007: push   r12
    0x2756009: push   rbx
    0x275600a: sub    rsp,0x28
    0x275600e: mov    rbp,rdi
    0x2756011: xorps  xmm0,xmm0
    0x2756014: movups XMMWORD PTR [rbp+0x0],xmm0
    0x2756018: lea    r14,[rbp+0x10]
    0x275601c: mov    rdi,r14
    0x275601f: call   1e265c0 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::list()@plt>
    0x2756024: lea    r15,[rbp+0x28]
    0x2756028: mov    rdi,r15
    0x275602b: call   1ed0c90 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>, eastl::allocator>::list()@plt>
    0x2756030: lea    r12,[rbp+0x40]
    0x2756034: mov    rdi,r12
    0x2756037: call   1e9e120 <GameCore::Cache::Game::Gossip::OccurrenceStringList::OccurrenceStringList()@plt>
    0x275603c: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2756041: lea    rdx,[rip+0x7b2b6c]        # 2f08bb4 <typeinfo name for GameCore::Cache::Game::Fallout::EventStream::Manager+0x34>
    0x2756048: mov    edi,0xc
    0x275604d: mov    ecx,0x2f
    0x2756052: mov    r8d,0x33
    0x2756058: xor    r9d,r9d
    0x275605b: mov    esi,eax
    0x275605d: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2756062: mov    rbx,rax
    0x2756065: mov    rdi,rbx
    0x2756068: call   1ec2080 <GameCore::Game::Gossip::TurnVisibility::TurnVisibility()@plt>
    0x275606d: mov    rdi,rsp
    0x2756070: xor    edx,edx
    0x2756072: mov    rsi,rbx
    0x2756075: call   1ed4220 <std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>::shared_ptr<GameCore::Game::Gossip::TurnVisibility>(GameCore::Game::Gossip::TurnVisibility*, std::__1::enable_if<is_convertible<GameCore::Game::Gossip::TurnVisibility*, GameCore::Game::Gossip::TurnVisibility*>::value, std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>::__nat>::type)@plt>
    0x275607a: mov    rax,QWORD PTR [rsp]
    0x275607e: mov    rcx,QWORD PTR [rsp+0x8]
    0x2756083: xorps  xmm0,xmm0
    0x2756086: movaps XMMWORD PTR [rsp],xmm0
    0x275608a: mov    rdx,QWORD PTR [rbp+0x0]
    0x275608e: mov    QWORD PTR [rsp+0x18],rdx
    0x2756093: mov    QWORD PTR [rbp+0x0],rax
    0x2756097: mov    rax,QWORD PTR [rbp+0x8]
    0x275609b: mov    QWORD PTR [rsp+0x20],rax
    0x27560a0: mov    QWORD PTR [rbp+0x8],rcx
    0x27560a4: lea    rdi,[rsp+0x18]
    0x27560a9: call   1e6f120 <std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>::~shared_ptr()@plt>
    0x27560ae: mov    rdi,rsp
    0x27560b1: call   1e6f120 <std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>::~shared_ptr()@plt>
    0x27560b6: add    rsp,0x28
    0x27560ba: pop    rbx
    0x27560bb: pop    r12
    0x27560bd: pop    r13
    0x27560bf: pop    r14
    0x27560c1: pop    r15
    0x27560c3: pop    rbp
    0x27560c4: ret
    0x27560c5: mov    r13,rax
    0x27560c8: jmp    27560df
    0x27560ca: mov    r13,rax
    0x27560cd: jmp    27560e7
    0x27560cf: mov    r13,rax
    0x27560d2: jmp    27560ef
    0x27560d4: mov    r13,rax
    0x27560d7: mov    rdi,r12
    0x27560da: call   1f658f0 <eastl::ListBase<GameCore::Cache::Game::Gossip::OccurenceString, eastl::allocator>::~ListBase()@plt>
    0x27560df: mov    rdi,r15
    0x27560e2: call   1eab8d0 <eastl::ListBase<std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>, eastl::allocator>::~ListBase()@plt>
    0x27560e7: mov    rdi,r14
    0x27560ea: call   1e0b6d0 <eastl::ListBase<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::~ListBase()@plt>
    0x27560ef: mov    rdi,rbp
    0x27560f2: call   1e6f120 <std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>::~shared_ptr()@plt>
    0x27560f7: mov    rdi,r13
    0x27560fa: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2756000";
}
// XP2 pending 0x2756100
GameCore::Cache::Game::Gossip::Manager::~Manager() {
    /* XP2 assembly
    0x2756100: push   rbx
    0x2756101: mov    rbx,rdi
    0x2756104: lea    rdi,[rbx+0x40]
    0x2756108: call   1f658f0 <eastl::ListBase<GameCore::Cache::Game::Gossip::OccurenceString, eastl::allocator>::~ListBase()@plt>
    0x275610d: lea    rdi,[rbx+0x28]
    0x2756111: call   1eab8d0 <eastl::ListBase<std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>, eastl::allocator>::~ListBase()@plt>
    0x2756116: lea    rdi,[rbx+0x10]
    0x275611a: call   1e0b6d0 <eastl::ListBase<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::~ListBase()@plt>
    0x275611f: mov    rdi,rbx
    0x2756122: pop    rbx
    0x2756123: jmp    1e6f120 <std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>::~shared_ptr()@plt>
    */
    throw "TODO: reconstruct 0x2756100";
}
// XP2 pending 0x2756130
void GameCore::Cache::Game::Gossip::Manager::Initialize(const GameCore::Game::Gossip::Manager * pkParent) {
    /* XP2 assembly
    0x2756130: mov    QWORD PTR [rdi+0x60],rsi
    0x2756134: xor    edx,edx
    0x2756136: xor    ecx,ecx
    0x2756138: jmp    1fb7e10 <GameCore::Cache::Game::Gossip::Manager::Update(GameCore::Game::Gossip::Manager const*, bool, bool)@plt>
    */
    throw "TODO: reconstruct 0x2756130";
}
// XP2 pending 0x27562e0
void GameCore::Cache::Game::Gossip::Manager::Uninitialize() {
    /* XP2 assembly
    0x27562e0: push   rbx
    0x27562e1: mov    rbx,rdi
    0x27562e4: lea    rdi,[rbx+0x10]
    0x27562e8: call   1e6f780 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::clear()@plt>
    0x27562ed: lea    rdi,[rbx+0x28]
    0x27562f1: call   1f95130 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>, eastl::allocator>::clear()@plt>
    0x27562f6: add    rbx,0x40
    0x27562fa: mov    rdi,rbx
    0x27562fd: pop    rbx
    0x27562fe: jmp    1f56600 <eastl::list<GameCore::Cache::Game::Gossip::OccurenceString, eastl::allocator>::clear()@plt>
    */
    throw "TODO: reconstruct 0x27562e0";
}
// XP2 pending 0x2756140
void GameCore::Cache::Game::Gossip::Manager::Update(const GameCore::Game::Gossip::Manager * pkParent, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x2756140: push   rbp
    0x2756141: push   r15
    0x2756143: push   r14
    0x2756145: push   r13
    0x2756147: push   r12
    0x2756149: push   rbx
    0x275614a: sub    rsp,0x28
    0x275614e: mov    r15,rdi
    0x2756151: mov    QWORD PTR [rsp+0x20],rsi
    0x2756156: lea    r14,[rsi+0x110]
    0x275615d: mov    rdi,r14
    0x2756160: call   1e925c0 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::size() const@plt>
    0x2756165: mov    ebx,eax
    0x2756167: lea    r12,[r15+0x10]
    0x275616b: mov    rdi,r12
    0x275616e: call   1e925c0 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::size() const@plt>
    0x2756173: mov    ebp,eax
    0x2756175: cmp    ebx,ebp
    0x2756177: jbe    2756217
    0x275617d: mov    rdi,r14
    0x2756180: call   1e33a70 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::begin() const@plt>
    0x2756185: mov    QWORD PTR [rsp+0x10],rax
    0x275618a: test   ebp,ebp
    0x275618c: je     27561ad
    0x275618e: lea    rbx,[rsp+0x10]
    0x2756193: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27561a0: mov    rdi,rbx
    0x27561a3: call   1f22050 <eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const&>::operator++()@plt>
    0x27561a8: add    ebp,0xffffffff
    0x27561ab: jne    27561a0
    0x27561ad: mov    rdi,r14
    0x27561b0: call   1e3c0d0 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::end() const@plt>
    0x27561b5: mov    QWORD PTR [rsp+0x8],rax
    0x27561ba: lea    rdi,[rsp+0x10]
    0x27561bf: lea    rsi,[rsp+0x8]
    0x27561c4: call   1f963c0 <bool eastl::operator!=<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const&>(eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const&> const&, eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const&> const&)@plt>
    0x27561c9: test   al,al
    0x27561cb: je     2756217
    0x27561cd: lea    rbp,[rsp+0x10]
    0x27561d2: lea    r13,[rsp+0x8]
    0x27561d7: nop    WORD PTR [rax+rax*1+0x0]
    0x27561e0: mov    rdi,rbp
    0x27561e3: call   1f1e150 <eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const&>::operator*() const@plt>
    0x27561e8: mov    rdi,r12
    0x27561eb: mov    rsi,rax
    0x27561ee: call   1f54fb0 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::push_back(std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const&)@plt>
    0x27561f3: mov    rdi,rbp
    0x27561f6: call   1f22050 <eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const&>::operator++()@plt>
    0x27561fb: mov    rdi,r14
    0x27561fe: call   1e3c0d0 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::end() const@plt>
    0x2756203: mov    QWORD PTR [rsp+0x8],rax
    0x2756208: mov    rdi,rbp
    0x275620b: mov    rsi,r13
    0x275620e: call   1f963c0 <bool eastl::operator!=<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const&>(eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const&> const&, eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const&> const&)@plt>
    0x2756213: test   al,al
    0x2756215: jne    27561e0
    0x2756217: mov    rdi,QWORD PTR [rsp+0x20]
    0x275621c: add    rdi,0x138
    0x2756223: mov    r12,rdi
    0x2756226: call   1e21400 <eastl::vector<GameCore::Game::Gossip::TurnVisibility, eastl::allocator>::size() const@plt>
    0x275622b: mov    r13d,eax
    0x275622e: add    r15,0x28
    0x2756232: mov    rdi,r15
    0x2756235: call   1ed15d0 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>, eastl::allocator>::size() const@plt>
    0x275623a: mov    ebp,eax
    0x275623c: cmp    ebp,r13d
    0x275623f: jae    27562b6
    0x2756241: lea    r14,[rsp+0x10]
    0x2756246: cs nop WORD PTR [rax+rax*1+0x0]
    0x2756250: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2756255: mov    edi,0xc
    0x275625a: mov    ecx,0x60
    0x275625f: mov    r8d,0x33
    0x2756265: xor    r9d,r9d
    0x2756268: mov    esi,eax
    0x275626a: lea    rdx,[rip+0x7b2943]        # 2f08bb4 <typeinfo name for GameCore::Cache::Game::Fallout::EventStream::Manager+0x34>
    0x2756271: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2756276: mov    rbx,rax
    0x2756279: mov    rdi,r12
    0x275627c: mov    esi,ebp
    0x275627e: call   1fa02f0 <eastl::vector<GameCore::Game::Gossip::TurnVisibility, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2756283: mov    rdi,rbx
    0x2756286: mov    rsi,rax
    0x2756289: call   1fb4b10 <GameCore::Game::Gossip::TurnVisibility::TurnVisibility(GameCore::Game::Gossip::TurnVisibility const&)@plt>
    0x275628e: xor    edx,edx
    0x2756290: mov    rdi,r14
    0x2756293: mov    rsi,rbx
    0x2756296: call   1ed4220 <std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>::shared_ptr<GameCore::Game::Gossip::TurnVisibility>(GameCore::Game::Gossip::TurnVisibility*, std::__1::enable_if<is_convertible<GameCore::Game::Gossip::TurnVisibility*, GameCore::Game::Gossip::TurnVisibility*>::value, std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>::__nat>::type)@plt>
    0x275629b: mov    rdi,r15
    0x275629e: mov    rsi,r14
    0x27562a1: call   1f6c430 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>, eastl::allocator>::push_back(std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility> const&)@plt>
    0x27562a6: mov    rdi,r14
    0x27562a9: call   1e6f120 <std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>::~shared_ptr()@plt>
    0x27562ae: add    ebp,0x1
    0x27562b1: cmp    ebp,r13d
    0x27562b4: jb     2756250
    0x27562b6: add    rsp,0x28
    0x27562ba: pop    rbx
    0x27562bb: pop    r12
    0x27562bd: pop    r13
    0x27562bf: pop    r14
    0x27562c1: pop    r15
    0x27562c3: pop    rbp
    0x27562c4: ret
    0x27562c5: mov    rbx,rax
    0x27562c8: lea    rdi,[rsp+0x10]
    0x27562cd: call   1e6f120 <std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>::~shared_ptr()@plt>
    0x27562d2: mov    rdi,rbx
    0x27562d5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2756140";
}
// XP2 pending 0x2756310
void GameCore::Cache::Game::Gossip::Manager::GetVisibleGossip(GameCore::PlayerTypes eViewingPlayer, GameCore::PlayerTypes eViewedPlayer, GameCore::Cache::Game::Gossip::VisibleOccurrencList & kVisibleGossips) {
    /* XP2 assembly
    0x2756310: push   rbp
    0x2756311: push   r15
    0x2756313: push   r14
    0x2756315: push   r13
    0x2756317: push   r12
    0x2756319: push   rbx
    0x275631a: sub    rsp,0x88
    0x2756321: mov    QWORD PTR [rsp+0x28],rcx
    0x2756326: mov    DWORD PTR [rsp+0x8],edx
    0x275632a: mov    DWORD PTR [rsp+0xc],esi
    0x275632e: mov    rbp,rdi
    0x2756331: call   1e5e4d0 <GameCore::Definitions::GetGossipDefinitions()@plt>
    0x2756336: mov    QWORD PTR [rsp+0x30],rax
    0x275633b: mov    QWORD PTR [rsp+0x38],rbp
    0x2756340: lea    rbp,[rbp+0x10]
    0x2756344: lea    rbx,[rsp+0x68]
    0x2756349: mov    rdi,rbx
    0x275634c: mov    rsi,rbp
    0x275634f: call   1e72f00 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::rbegin()@plt>
    0x2756354: lea    r15,[rsp+0x10]
    0x2756359: mov    rdi,r15
    0x275635c: mov    rsi,rbx
    0x275635f: call   1e083c0 <eastl::reverse_iterator<eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const&> >::reverse_iterator<eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>&> >(eastl::reverse_iterator<eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>&> > const&)@plt>
    0x2756364: lea    rbx,[rsp+0x68]
    0x2756369: mov    rdi,rbx
    0x275636c: mov    QWORD PTR [rsp+0x40],rbp
    0x2756371: mov    rsi,rbp
    0x2756374: call   1fa5750 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::rend()@plt>
    0x2756379: mov    rdi,r15
    0x275637c: mov    rsi,rbx
    0x275637f: call   1e7dd40 <bool eastl::operator!=<eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const&>, eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>&> >(eastl::reverse_iterator<eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const&> > const&, eastl::reverse_iterator<eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>&> > const&)@plt>
    0x2756384: test   al,al
    0x2756386: je     27564cb
    0x275638c: lea    rbx,[rsp+0x10]
    0x2756391: lea    r14,[rsp+0x18]
    0x2756396: lea    r12,[rsp+0x68]
    0x275639b: nop    DWORD PTR [rax+rax*1+0x0]
    0x27563a0: mov    rdi,rbx
    0x27563a3: call   1e697c0 <eastl::reverse_iterator<eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const&> >::operator*() const@plt>
    0x27563a8: mov    r15,rax
    0x27563ab: cmp    DWORD PTR [rsp+0x8],0xffffffff
    0x27563b0: je     27563c2
    0x27563b2: mov    rax,QWORD PTR [r15]
    0x27563b5: mov    ecx,DWORD PTR [rsp+0x8]
    0x27563b9: cmp    DWORD PTR [rax+0x10],ecx
    0x27563bc: jne    27564a3
    0x27563c2: mov    rax,QWORD PTR [r15]
    0x27563c5: mov    edx,DWORD PTR [rax+0xc]
    0x27563c8: mov    r8d,DWORD PTR [rax+0x10]
    0x27563cc: mov    rdi,r14
    0x27563cf: mov    rsi,QWORD PTR [rsp+0x38]
    0x27563d4: mov    ecx,DWORD PTR [rsp+0xc]
    0x27563d8: call   1e0bfe0 <GameCore::Cache::Game::Gossip::Manager::GetVisibilityForTurn(int, GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x27563dd: mov    rax,QWORD PTR [r15]
    0x27563e0: mov    esi,DWORD PTR [rax+0x8]
    0x27563e3: mov    rdi,QWORD PTR [rsp+0x30]
    0x27563e8: call   1e7c5b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::Find(unsigned int) const@plt>
    0x27563ed: mov    r13,rax
    0x27563f0: test   r13,r13
    0x27563f3: je     275649b
    0x27563f9: mov    rdi,QWORD PTR [rsp+0x18]
    0x27563fe: call   1dfe2a0 <GameCore::Game::Gossip::TurnVisibility::GetVisibility() const@plt>
    0x2756403: mov    ebx,eax
    0x2756405: mov    rdi,r13
    0x2756408: call   1f15f40 <GameCore::Definition::Gossip::GetVisibilityLevel() const@plt>
    0x275640d: cmp    ebx,eax
    0x275640f: lea    rbx,[rsp+0x10]
    0x2756414: jl     275649b
    0x275641a: mov    rax,QWORD PTR [r15]
    0x275641d: mov    QWORD PTR [rsp+0x58],rax
    0x2756422: mov    rax,QWORD PTR [r15+0x8]
    0x2756426: mov    QWORD PTR [rsp+0x60],rax
    0x275642b: test   rax,rax
    0x275642e: je     2756439
    0x2756430: lock add QWORD PTR [rax+0x8],0x1
    0x2756439: mov    rax,QWORD PTR [rsp+0x18]
    0x275643e: mov    QWORD PTR [rsp+0x48],rax
    0x2756443: mov    rax,QWORD PTR [rsp+0x20]
    0x2756448: mov    QWORD PTR [rsp+0x50],rax
    0x275644d: test   rax,rax
    0x2756450: mov    rbp,r12
    0x2756453: lea    r15,[rsp+0x58]
    0x2756458: lea    r13,[rsp+0x48]
    0x275645d: je     2756468
    0x275645f: lock add QWORD PTR [rax+0x8],0x1
    0x2756468: mov    rdi,rbp
    0x275646b: mov    rsi,r15
    0x275646e: mov    rdx,r13
    0x2756471: call   1e91000 <GameCore::Cache::Game::Gossip::VisibleOccurrencEntry::VisibleOccurrencEntry(std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>)@plt>
    0x2756476: mov    rdi,QWORD PTR [rsp+0x28]
    0x275647b: mov    rsi,rbp
    0x275647e: call   1f5e0b0 <eastl::list<GameCore::Cache::Game::Gossip::VisibleOccurrencEntry, eastl::allocator>::push_back(GameCore::Cache::Game::Gossip::VisibleOccurrencEntry const&)@plt>
    0x2756483: mov    rdi,rbp
    0x2756486: call   1e977d0 <GameCore::Cache::Game::Gossip::VisibleOccurrencEntry::~VisibleOccurrencEntry()@plt>
    0x275648b: mov    rdi,r13
    0x275648e: call   1e6f120 <std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>::~shared_ptr()@plt>
    0x2756493: mov    rdi,r15
    0x2756496: call   1e1da60 <std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>::~shared_ptr()@plt>
    0x275649b: mov    rdi,r14
    0x275649e: call   1e6f120 <std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>::~shared_ptr()@plt>
    0x27564a3: mov    rdi,rbx
    0x27564a6: call   1ea0020 <eastl::reverse_iterator<eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const&> >::operator++()@plt>
    0x27564ab: mov    rdi,r12
    0x27564ae: mov    rsi,QWORD PTR [rsp+0x40]
    0x27564b3: call   1fa5750 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>::rend()@plt>
    0x27564b8: mov    rdi,rbx
    0x27564bb: mov    rsi,r12
    0x27564be: call   1e7dd40 <bool eastl::operator!=<eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const&>, eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>&> >(eastl::reverse_iterator<eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence> const&> > const&, eastl::reverse_iterator<eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>*, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>&> > const&)@plt>
    0x27564c3: test   al,al
    0x27564c5: jne    27563a0
    0x27564cb: add    rsp,0x88
    0x27564d2: pop    rbx
    0x27564d3: pop    r12
    0x27564d5: pop    r13
    0x27564d7: pop    r14
    0x27564d9: pop    r15
    0x27564db: pop    rbp
    0x27564dc: ret
    0x27564dd: mov    rbx,rax
    0x27564e0: lea    rdi,[rsp+0x68]
    0x27564e5: call   1e977d0 <GameCore::Cache::Game::Gossip::VisibleOccurrencEntry::~VisibleOccurrencEntry()@plt>
    0x27564ea: lea    rdi,[rsp+0x48]
    0x27564ef: call   1e6f120 <std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>::~shared_ptr()@plt>
    0x27564f4: lea    rdi,[rsp+0x58]
    0x27564f9: call   1e1da60 <std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>::~shared_ptr()@plt>
    0x27564fe: jmp    2756503
    0x2756500: mov    rbx,rax
    0x2756503: lea    rdi,[rsp+0x18]
    0x2756508: call   1e6f120 <std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>::~shared_ptr()@plt>
    0x275650d: mov    rdi,rbx
    0x2756510: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2756310";
}
// XP2 pending 0x2756690
GameCore::Cache::Game::Gossip::OccurrenceStringList & GameCore::Cache::Game::Gossip::Manager::GetVisibleGossipStrings(GameCore::PlayerTypes eViewingPlayer, GameCore::PlayerTypes eViewedPlayer) {
    /* XP2 assembly
    0x2756690: push   rbp
    0x2756691: push   r14
    0x2756693: push   rbx
    0x2756694: mov    r14d,edx
    0x2756697: mov    rbx,rdi
    0x275669a: lea    rbp,[rbx+0x40]
    0x275669e: mov    rdi,rbp
    0x27566a1: call   1eef6b0 <GameCore::Cache::Game::Gossip::OccurrenceStringList::SetViewingPlayer(GameCore::PlayerTypes)@plt>
    0x27566a6: mov    rdi,rbp
    0x27566a9: mov    esi,r14d
    0x27566ac: call   1f19890 <GameCore::Cache::Game::Gossip::OccurrenceStringList::SetViewedPlayer(GameCore::PlayerTypes)@plt>
    0x27566b1: mov    rdi,rbx
    0x27566b4: mov    rsi,rbp
    0x27566b7: call   1f67ae0 <GameCore::Cache::Game::Gossip::Manager::PopulateVisibileGossipStringList(GameCore::Cache::Game::Gossip::OccurrenceStringList&)@plt>
    0x27566bc: mov    rax,rbp
    0x27566bf: pop    rbx
    0x27566c0: pop    r14
    0x27566c2: pop    rbp
    0x27566c3: ret
    */
    throw "TODO: reconstruct 0x2756690";
}
// XP2 pending 0x2756520
GameCore::Cache::Game::Gossip::TurnVisibilityRef GameCore::Cache::Game::Gossip::Manager::GetVisibilityForTurn(int iTurn, GameCore::PlayerTypes eViewingPlayer, GameCore::PlayerTypes eViewedPlayer) const {
    /* XP2 assembly
    0x2756520: push   rbp
    0x2756521: push   r15
    0x2756523: push   r14
    0x2756525: push   r13
    0x2756527: push   r12
    0x2756529: push   rbx
    0x275652a: sub    rsp,0x28
    0x275652e: mov    r15d,r8d
    0x2756531: mov    r13d,ecx
    0x2756534: mov    r12d,edx
    0x2756537: mov    rbp,rsi
    0x275653a: mov    rax,QWORD PTR [rbp+0x0]
    0x275653e: mov    QWORD PTR [rdi],rax
    0x2756541: mov    rax,QWORD PTR [rbp+0x8]
    0x2756545: mov    QWORD PTR [rdi+0x8],rax
    0x2756549: test   rax,rax
    0x275654c: je     2756557
    0x275654e: lock add QWORD PTR [rax+0x8],0x1
    0x2756557: cmp    r15d,r13d
    0x275655a: je     2756661
    0x2756560: cmp    r13d,0xffffffff
    0x2756564: je     2756661
    0x275656a: cmp    r15d,0xffffffff
    0x275656e: je     2756661
    0x2756574: mov    QWORD PTR [rsp+0x8],rdi
    0x2756579: add    rbp,0x28
    0x275657d: lea    rdi,[rsp+0x20]
    0x2756582: mov    rsi,rbp
    0x2756585: call   1dff050 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>, eastl::allocator>::rbegin() const@plt>
    0x275658a: lea    rbx,[rsp+0x10]
    0x275658f: lea    r14,[rsp+0x20]
    0x2756594: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27565a0: mov    rdi,rbx
    0x27565a3: mov    rsi,rbp
    0x27565a6: call   1f6dc00 <eastl::list<std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>, eastl::allocator>::rend() const@plt>
    0x27565ab: mov    rdi,r14
    0x27565ae: mov    rsi,rbx
    0x27565b1: call   1eea140 <bool eastl::operator!=<eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>, std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility> const*, std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility> const&>, eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>, std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility> const*, std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility> const&> >(eastl::reverse_iterator<eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>, std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility> const*, std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility> const&> > const&, eastl::reverse_iterator<eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>, std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility> const*, std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility> const&> > const&)@plt>
    0x27565b6: test   al,al
    0x27565b8: je     275665c
    0x27565be: mov    rdi,r14
    0x27565c1: call   1ed6000 <eastl::reverse_iterator<eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>, std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility> const*, std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility> const&> >::operator*() const@plt>
    0x27565c6: mov    rdi,QWORD PTR [rax]
    0x27565c9: call   1fadf70 <GameCore::Game::Gossip::TurnVisibility::GetTurn() const@plt>
    0x27565ce: cmp    eax,r12d
    0x27565d1: jg     27565fd
    0x27565d3: mov    rdi,r14
    0x27565d6: call   1ed6000 <eastl::reverse_iterator<eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>, std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility> const*, std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility> const&> >::operator*() const@plt>
    0x27565db: mov    rdi,QWORD PTR [rax]
    0x27565de: call   1f0e650 <GameCore::Game::Gossip::TurnVisibility::GetViewingPlayer() const@plt>
    0x27565e3: cmp    eax,r13d
    0x27565e6: jne    27565fd
    0x27565e8: mov    rdi,r14
    0x27565eb: call   1ed6000 <eastl::reverse_iterator<eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>, std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility> const*, std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility> const&> >::operator*() const@plt>
    0x27565f0: mov    rdi,QWORD PTR [rax]
    0x27565f3: call   1f3ae60 <GameCore::Game::Gossip::TurnVisibility::GetViewedPlayer() const@plt>
    0x27565f8: cmp    eax,r15d
    0x27565fb: je     2756607
    0x27565fd: mov    rdi,r14
    0x2756600: call   1f81ce0 <eastl::reverse_iterator<eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>, std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility> const*, std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility> const&> >::operator++()@plt>
    0x2756605: jmp    27565a0
    0x2756607: lea    rdi,[rsp+0x20]
    0x275660c: call   1ed6000 <eastl::reverse_iterator<eastl::ListIterator<std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>, std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility> const*, std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility> const&> >::operator*() const@plt>
    0x2756611: mov    rcx,QWORD PTR [rax]
    0x2756614: mov    QWORD PTR [rsp+0x10],rcx
    0x2756619: mov    rax,QWORD PTR [rax+0x8]
    0x275661d: mov    QWORD PTR [rsp+0x18],rax
    0x2756622: test   rax,rax
    0x2756625: je     2756630
    0x2756627: lock add QWORD PTR [rax+0x8],0x1
    0x2756630: mov    rdx,QWORD PTR [rsp+0x8]
    0x2756635: mov    rax,QWORD PTR [rdx]
    0x2756638: mov    QWORD PTR [rsp+0x10],rax
    0x275663d: mov    QWORD PTR [rdx],rcx
    0x2756640: mov    rax,QWORD PTR [rsp+0x18]
    0x2756645: mov    rcx,QWORD PTR [rdx+0x8]
    0x2756649: mov    QWORD PTR [rsp+0x18],rcx
    0x275664e: mov    QWORD PTR [rdx+0x8],rax
    0x2756652: lea    rdi,[rsp+0x10]
    0x2756657: call   1e6f120 <std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>::~shared_ptr()@plt>
    0x275665c: mov    rdi,QWORD PTR [rsp+0x8]
    0x2756661: mov    rax,rdi
    0x2756664: add    rsp,0x28
    0x2756668: pop    rbx
    0x2756669: pop    r12
    0x275666b: pop    r13
    0x275666d: pop    r14
    0x275666f: pop    r15
    0x2756671: pop    rbp
    0x2756672: ret
    0x2756673: jmp    2756677
    0x2756675: jmp    2756677
    0x2756677: mov    rbx,rax
    0x275667a: mov    rdi,QWORD PTR [rsp+0x8]
    0x275667f: call   1e6f120 <std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>::~shared_ptr()@plt>
    0x2756684: mov    rdi,rbx
    0x2756687: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2756520";
}
// XP2 pending 0x27566d0
void GameCore::Cache::Game::Gossip::Manager::PopulateVisibileGossipStringList(GameCore::Cache::Game::Gossip::OccurrenceStringList & kStringList) {
    /* XP2 assembly
    0x27566d0: push   rbp
    0x27566d1: push   r15
    0x27566d3: push   r14
    0x27566d5: push   r13
    0x27566d7: push   r12
    0x27566d9: push   rbx
    0x27566da: sub    rsp,0x178
    0x27566e1: mov    r13,rsi
    0x27566e4: mov    r14,rdi
    0x27566e7: mov    rdi,r13
    0x27566ea: call   1f11b80 <GameCore::Cache::Game::Gossip::OccurrenceStringList::GetViewingPlayer() const@plt>
    0x27566ef: cmp    eax,0xffffffff
    0x27566f2: je     2756968
    0x27566f8: lea    rbx,[rsp+0x40]
    0x27566fd: mov    rdi,rbx
    0x2756700: call   1f6c660 <eastl::list<GameCore::Cache::Game::Gossip::VisibleOccurrencEntry, eastl::allocator>::list()@plt>
    0x2756705: mov    rdi,r13
    0x2756708: call   1f11b80 <GameCore::Cache::Game::Gossip::OccurrenceStringList::GetViewingPlayer() const@plt>
    0x275670d: mov    ebp,eax
    0x275670f: mov    rdi,r13
    0x2756712: call   1f91bc0 <GameCore::Cache::Game::Gossip::OccurrenceStringList::GetViewedPlayer() const@plt>
    0x2756717: mov    rdi,r14
    0x275671a: mov    esi,ebp
    0x275671c: mov    edx,eax
    0x275671e: mov    rcx,rbx
    0x2756721: call   1f9e090 <GameCore::Cache::Game::Gossip::Manager::GetVisibleGossip(GameCore::PlayerTypes, GameCore::PlayerTypes, eastl::list<GameCore::Cache::Game::Gossip::VisibleOccurrencEntry, eastl::allocator>&)@plt>
    0x2756726: lea    rdi,[rsp+0x40]
    0x275672b: call   1f34200 <eastl::list<GameCore::Cache::Game::Gossip::VisibleOccurrencEntry, eastl::allocator>::size() const@plt>
    0x2756730: mov    r15d,eax
    0x2756733: mov    rdi,r13
    0x2756736: call   1eccca0 <eastl::list<GameCore::Cache::Game::Gossip::OccurenceString, eastl::allocator>::size() const@plt>
    0x275673b: mov    ebp,eax
    0x275673d: mov    ebx,r15d
    0x2756740: sub    ebx,ebp
    0x2756742: jbe    275695e
    0x2756748: lea    rdi,[rsp+0x60]
    0x275674d: lea    rsi,[rsp+0x40]
    0x2756752: call   1e83aa0 <eastl::list<GameCore::Cache::Game::Gossip::VisibleOccurrencEntry, eastl::allocator>::begin()@plt>
    0x2756757: mov    QWORD PTR [rsp+0x20],r14
    0x275675c: lea    rdi,[rsp+0x10]
    0x2756761: lea    rsi,[rsp+0x60]
    0x2756766: call   1e5d100 <eastl::ListIterator<GameCore::Cache::Game::Gossip::VisibleOccurrencEntry, GameCore::Cache::Game::Gossip::VisibleOccurrencEntry const*, GameCore::Cache::Game::Gossip::VisibleOccurrencEntry const&>::ListIterator(eastl::ListIterator<GameCore::Cache::Game::Gossip::VisibleOccurrencEntry, GameCore::Cache::Game::Gossip::VisibleOccurrencEntry*, GameCore::Cache::Game::Gossip::VisibleOccurrencEntry&> const&)@plt>
    0x275676b: lea    rdi,[rsp+0x8]
    0x2756770: mov    rsi,r13
    0x2756773: call   1eede80 <eastl::list<GameCore::Cache::Game::Gossip::OccurenceString, eastl::allocator>::begin()@plt>
    0x2756778: test   ebx,ebx
    0x275677a: je     275695e
    0x2756780: sub    ebp,r15d
    0x2756783: lea    r14,[rsp+0x60]
    0x2756788: lea    r15,[rsp+0x30]
    0x275678d: nop    DWORD PTR [rax]
    0x2756790: mov    rdi,r14
    0x2756793: lea    rsi,[rsp+0x40]
    0x2756798: call   1f944e0 <eastl::list<GameCore::Cache::Game::Gossip::VisibleOccurrencEntry, eastl::allocator>::end()@plt>
    0x275679d: lea    rdi,[rsp+0x10]
    0x27567a2: mov    rsi,r14
    0x27567a5: call   1f251b0 <bool eastl::operator!=<GameCore::Cache::Game::Gossip::VisibleOccurrencEntry, GameCore::Cache::Game::Gossip::VisibleOccurrencEntry const*, GameCore::Cache::Game::Gossip::VisibleOccurrencEntry const&, GameCore::Cache::Game::Gossip::VisibleOccurrencEntry*, GameCore::Cache::Game::Gossip::VisibleOccurrencEntry&>(eastl::ListIterator<GameCore::Cache::Game::Gossip::VisibleOccurrencEntry, GameCore::Cache::Game::Gossip::VisibleOccurrencEntry const*, GameCore::Cache::Game::Gossip::VisibleOccurrencEntry const&> const&, eastl::ListIterator<GameCore::Cache::Game::Gossip::VisibleOccurrencEntry, GameCore::Cache::Game::Gossip::VisibleOccurrencEntry*, GameCore::Cache::Game::Gossip::VisibleOccurrencEntry&> const&)@plt>
    0x27567aa: test   al,al
    0x27567ac: je     275695e
    0x27567b2: lea    rdi,[rsp+0xf8]
    0x27567ba: call   1eeb740 <Localization::String::String()@plt>
    0x27567bf: mov    DWORD PTR [rsp+0x1c],ebp
    0x27567c3: mov    rbp,r14
    0x27567c6: mov    rax,QWORD PTR [rsp+0x20]
    0x27567cb: mov    rbx,QWORD PTR [rax+0x60]
    0x27567cf: lea    rdi,[rsp+0x10]
    0x27567d4: call   1e40f50 <eastl::ListIterator<GameCore::Cache::Game::Gossip::VisibleOccurrencEntry, GameCore::Cache::Game::Gossip::VisibleOccurrencEntry const*, GameCore::Cache::Game::Gossip::VisibleOccurrencEntry const&>::operator->() const@plt>
    0x27567d9: mov    rcx,QWORD PTR [rax]
    0x27567dc: mov    QWORD PTR [rsp+0x30],rcx
    0x27567e1: mov    rax,QWORD PTR [rax+0x8]
    0x27567e5: mov    QWORD PTR [rsp+0x38],rax
    0x27567ea: test   rax,rax
    0x27567ed: je     27567f8
    0x27567ef: lock add QWORD PTR [rax+0x8],0x1
    0x27567f8: lea    rdi,[rsp+0x10]
    0x27567fd: call   1e40f50 <eastl::ListIterator<GameCore::Cache::Game::Gossip::VisibleOccurrencEntry, GameCore::Cache::Game::Gossip::VisibleOccurrencEntry const*, GameCore::Cache::Game::Gossip::VisibleOccurrencEntry const&>::operator->() const@plt>
    0x2756802: mov    rcx,QWORD PTR [rax+0x10]
    0x2756806: mov    rdi,rbx
    0x2756809: lea    rsi,[rsp+0xf8]
    0x2756811: mov    r14,r15
    0x2756814: mov    rdx,r14
    0x2756817: call   1e1e600 <GameCore::Game::Gossip::Manager::FormatGossip(Localization::String&, std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>, GameCore::Game::Gossip::TurnVisibility const&) const@plt>
    0x275681c: mov    ebx,eax
    0x275681e: mov    rdi,r14
    0x2756821: call   1e1da60 <std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>::~shared_ptr()@plt>
    0x2756826: test   bl,bl
    0x2756828: mov    r14,rbp
    0x275682b: mov    ebp,DWORD PTR [rsp+0x1c]
    0x275682f: lea    r12,[rsp+0x8]
    0x2756834: je     275693e
    0x275683a: lea    rbx,[rsp+0x58]
    0x275683f: mov    rdi,rbx
    0x2756842: mov    rsi,r12
    0x2756845: call   1f80730 <eastl::ListIterator<GameCore::Cache::Game::Gossip::OccurenceString, GameCore::Cache::Game::Gossip::OccurenceString*, GameCore::Cache::Game::Gossip::OccurenceString&>::ListIterator(eastl::ListIterator<GameCore::Cache::Game::Gossip::OccurenceString, GameCore::Cache::Game::Gossip::OccurenceString*, GameCore::Cache::Game::Gossip::OccurenceString&> const&)@plt>
    0x275684a: xorps  xmm0,xmm0
    0x275684d: movaps XMMWORD PTR [rsp+0xe0],xmm0
    0x2756855: movaps XMMWORD PTR [rsp+0xd0],xmm0
    0x275685d: movaps XMMWORD PTR [rsp+0xc0],xmm0
    0x2756865: movaps XMMWORD PTR [rsp+0xb0],xmm0
    0x275686d: movaps XMMWORD PTR [rsp+0xa0],xmm0
    0x2756875: movaps XMMWORD PTR [rsp+0x90],xmm0
    0x275687d: movaps XMMWORD PTR [rsp+0x80],xmm0
    0x2756885: movaps XMMWORD PTR [rsp+0x70],xmm0
    0x275688a: movaps XMMWORD PTR [rsp+0x60],xmm0
    0x275688f: mov    rdi,r14
    0x2756892: call   1e4afa0 <GameCore::Cache::Game::Gossip::OccurenceString::OccurenceString()@plt>
    0x2756897: lea    rdi,[rsp+0x28]
    0x275689c: mov    rsi,r13
    0x275689f: mov    rdx,rbx
    0x27568a2: mov    rcx,r14
    0x27568a5: call   1e812e0 <eastl::list<GameCore::Cache::Game::Gossip::OccurenceString, eastl::allocator>::insert(eastl::ListIterator<GameCore::Cache::Game::Gossip::OccurenceString, GameCore::Cache::Game::Gossip::OccurenceString*, GameCore::Cache::Game::Gossip::OccurenceString&>, GameCore::Cache::Game::Gossip::OccurenceString const&)@plt>
    0x27568aa: mov    rax,QWORD PTR [rsp+0x28]
    0x27568af: mov    QWORD PTR [rsp+0x8],rax
    0x27568b4: mov    rdi,r14
    0x27568b7: call   1f2e330 <GameCore::Cache::Game::Gossip::OccurenceString::~OccurenceString()@plt>
    0x27568bc: mov    rdi,r12
    0x27568bf: call   1ec7f20 <eastl::ListIterator<GameCore::Cache::Game::Gossip::OccurenceString, GameCore::Cache::Game::Gossip::OccurenceString*, GameCore::Cache::Game::Gossip::OccurenceString&>::operator*() const@plt>
    0x27568c4: mov    rdi,rax
    0x27568c7: lea    rsi,[rsp+0xf8]
    0x27568cf: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x27568d4: lea    r12,[rsp+0x10]
    0x27568d9: mov    rdi,r12
    0x27568dc: call   1e40f50 <eastl::ListIterator<GameCore::Cache::Game::Gossip::VisibleOccurrencEntry, GameCore::Cache::Game::Gossip::VisibleOccurrencEntry const*, GameCore::Cache::Game::Gossip::VisibleOccurrencEntry const&>::operator->() const@plt>
    0x27568e1: mov    rax,QWORD PTR [rax]
    0x27568e4: mov    ebx,DWORD PTR [rax+0xc]
    0x27568e7: lea    rdi,[rsp+0x8]
    0x27568ec: call   1ec7f20 <eastl::ListIterator<GameCore::Cache::Game::Gossip::OccurenceString, GameCore::Cache::Game::Gossip::OccurenceString*, GameCore::Cache::Game::Gossip::OccurenceString&>::operator*() const@plt>
    0x27568f1: mov    DWORD PTR [rax+0x80],ebx
    0x27568f7: mov    rdi,r12
    0x27568fa: call   1e40f50 <eastl::ListIterator<GameCore::Cache::Game::Gossip::VisibleOccurrencEntry, GameCore::Cache::Game::Gossip::VisibleOccurrencEntry const*, GameCore::Cache::Game::Gossip::VisibleOccurrencEntry const&>::operator->() const@plt>
    0x27568ff: mov    rax,QWORD PTR [rax]
    0x2756902: mov    ebx,DWORD PTR [rax+0x10]
    0x2756905: lea    rdi,[rsp+0x8]
    0x275690a: call   1ec7f20 <eastl::ListIterator<GameCore::Cache::Game::Gossip::OccurenceString, GameCore::Cache::Game::Gossip::OccurenceString*, GameCore::Cache::Game::Gossip::OccurenceString&>::operator*() const@plt>
    0x275690f: mov    DWORD PTR [rax+0x84],ebx
    0x2756915: mov    rdi,r12
    0x2756918: lea    r12,[rsp+0x8]
    0x275691d: call   1e40f50 <eastl::ListIterator<GameCore::Cache::Game::Gossip::VisibleOccurrencEntry, GameCore::Cache::Game::Gossip::VisibleOccurrencEntry const*, GameCore::Cache::Game::Gossip::VisibleOccurrencEntry const&>::operator->() const@plt>
    0x2756922: mov    rax,QWORD PTR [rax]
    0x2756925: mov    ebx,DWORD PTR [rax+0x8]
    0x2756928: mov    rdi,r12
    0x275692b: call   1ec7f20 <eastl::ListIterator<GameCore::Cache::Game::Gossip::OccurenceString, GameCore::Cache::Game::Gossip::OccurenceString*, GameCore::Cache::Game::Gossip::OccurenceString&>::operator*() const@plt>
    0x2756930: mov    DWORD PTR [rax+0x88],ebx
    0x2756936: mov    rdi,r12
    0x2756939: call   1eaec30 <eastl::ListIterator<GameCore::Cache::Game::Gossip::OccurenceString, GameCore::Cache::Game::Gossip::OccurenceString*, GameCore::Cache::Game::Gossip::OccurenceString&>::operator++()@plt>
    0x275693e: lea    rdi,[rsp+0x10]
    0x2756943: call   1e7f780 <eastl::ListIterator<GameCore::Cache::Game::Gossip::VisibleOccurrencEntry, GameCore::Cache::Game::Gossip::VisibleOccurrencEntry const*, GameCore::Cache::Game::Gossip::VisibleOccurrencEntry const&>::operator++()@plt>
    0x2756948: lea    rdi,[rsp+0xf8]
    0x2756950: call   1e2f960 <Localization::String::~String()@plt>
    0x2756955: add    ebp,0x1
    0x2756958: jne    2756790
    0x275695e: lea    rdi,[rsp+0x40]
    0x2756963: call   1e82f90 <eastl::ListBase<GameCore::Cache::Game::Gossip::VisibleOccurrencEntry, eastl::allocator>::~ListBase()@plt>
    0x2756968: add    rsp,0x178
    0x275696f: pop    rbx
    0x2756970: pop    r12
    0x2756972: pop    r13
    0x2756974: pop    r14
    0x2756976: pop    r15
    0x2756978: pop    rbp
    0x2756979: ret
    0x275697a: jmp    27569b8
    0x275697c: jmp    27569b8
    0x275697e: jmp    27569b8
    0x2756980: jmp    27569b8
    0x2756982: jmp    27569b8
    0x2756984: jmp    2756995
    0x2756986: mov    rbx,rax
    0x2756989: lea    rdi,[rsp+0x60]
    0x275698e: call   1f2e330 <GameCore::Cache::Game::Gossip::OccurenceString::~OccurenceString()@plt>
    0x2756993: jmp    27569a7
    0x2756995: mov    rbx,rax
    0x2756998: jmp    27569a7
    0x275699a: mov    rbx,rax
    0x275699d: lea    rdi,[rsp+0x30]
    0x27569a2: call   1e1da60 <std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>::~shared_ptr()@plt>
    0x27569a7: lea    rdi,[rsp+0xf8]
    0x27569af: call   1e2f960 <Localization::String::~String()@plt>
    0x27569b4: jmp    27569bb
    0x27569b6: jmp    27569b8
    0x27569b8: mov    rbx,rax
    0x27569bb: lea    rdi,[rsp+0x40]
    0x27569c0: call   1e82f90 <eastl::ListBase<GameCore::Cache::Game::Gossip::VisibleOccurrencEntry, eastl::allocator>::~ListBase()@plt>
    0x27569c5: mov    rdi,rbx
    0x27569c8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27566d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Gossip::OccurenceString
// XP2 pending 0x2757170
GameCore::Cache::Game::Gossip::OccurenceString::OccurenceString() {
    /* XP2 assembly
    0x2757170: jmp    1eeb740 <Localization::String::String()@plt>
    */
    throw "TODO: reconstruct 0x2757170";
}
// XP2 pending 0x2757180
GameCore::Cache::Game::Gossip::OccurenceString::~OccurenceString() {
    /* XP2 assembly
    0x2757180: jmp    1e2f960 <Localization::String::~String()@plt>
    */
    throw "TODO: reconstruct 0x2757180";
}
// XP2 pending 0x2757b70
GameCore::Cache::Game::Gossip::OccurenceString::OccurenceString(const GameCore::Cache::Game::Gossip::OccurenceString &) {
    /* XP2 assembly
    0x2757b70: push   r14
    0x2757b72: push   rbx
    0x2757b73: push   rax
    0x2757b74: mov    rbx,rsi
    0x2757b77: mov    r14,rdi
    0x2757b7a: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2757b7f: mov    eax,DWORD PTR [rbx+0x88]
    0x2757b85: mov    DWORD PTR [r14+0x88],eax
    0x2757b8c: mov    rax,QWORD PTR [rbx+0x80]
    0x2757b93: mov    QWORD PTR [r14+0x80],rax
    0x2757b9a: add    rsp,0x8
    0x2757b9e: pop    rbx
    0x2757b9f: pop    r14
    0x2757ba1: ret
    */
    throw "TODO: reconstruct 0x2757b70";
}
// XP2 pending 0x278efb0
Localization::String & GameCore::Cache::Game::Gossip::OccurenceString::GetShort() {
    /* XP2 assembly
    0x278efb0: mov    rax,rdi
    0x278efb3: ret
    */
    throw "TODO: reconstruct 0x278efb0";
}
// XP2 pending 0x278efc0
int32 GameCore::Cache::Game::Gossip::OccurenceString::GetType() {
    /* XP2 assembly
    0x278efc0: mov    eax,DWORD PTR [rdi+0x88]
    0x278efc6: ret
    */
    throw "TODO: reconstruct 0x278efc0";
}
// XP2 pending 0x278efa0
uint GameCore::Cache::Game::Gossip::OccurenceString::GetTurn() const {
    /* XP2 assembly
    0x278efa0: mov    eax,DWORD PTR [rdi+0x80]
    0x278efa6: ret
    */
    throw "TODO: reconstruct 0x278efa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Gossip::OccurrenceStringList
// XP2 pending 0x2755fc0
GameCore::Cache::Game::Gossip::OccurrenceStringList::OccurrenceStringList() {
    /* XP2 assembly
    0x2755fc0: push   rbx
    0x2755fc1: mov    rbx,rdi
    0x2755fc4: call   1f37e20 <eastl::list<GameCore::Cache::Game::Gossip::OccurenceString, eastl::allocator>::list()@plt>
    0x2755fc9: mov    QWORD PTR [rbx+0x14],0xffffffffffffffff
    0x2755fd1: pop    rbx
    0x2755fd2: ret
    */
    throw "TODO: reconstruct 0x2755fc0";
}
// XP2 pending 0x2756ff0
GameCore::PlayerTypes GameCore::Cache::Game::Gossip::OccurrenceStringList::GetViewingPlayer() const {
    /* XP2 assembly
    0x2756ff0: mov    eax,DWORD PTR [rdi+0x14]
    0x2756ff3: ret
    */
    throw "TODO: reconstruct 0x2756ff0";
}
// XP2 pending 0x2755fe0
void GameCore::Cache::Game::Gossip::OccurrenceStringList::SetViewingPlayer(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2755fe0: cmp    DWORD PTR [rdi+0x14],esi
    0x2755fe3: jne    2755fe6
    0x2755fe5: ret
    0x2755fe6: mov    DWORD PTR [rdi+0x14],esi
    0x2755fe9: jmp    1f56600 <eastl::list<GameCore::Cache::Game::Gossip::OccurenceString, eastl::allocator>::clear()@plt>
    */
    throw "TODO: reconstruct 0x2755fe0";
}
// XP2 pending 0x2757010
GameCore::PlayerTypes GameCore::Cache::Game::Gossip::OccurrenceStringList::GetViewedPlayer() const {
    /* XP2 assembly
    0x2757010: mov    eax,DWORD PTR [rdi+0x18]
    0x2757013: ret
    */
    throw "TODO: reconstruct 0x2757010";
}
// XP2 pending 0x2755ff0
void GameCore::Cache::Game::Gossip::OccurrenceStringList::SetViewedPlayer(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2755ff0: cmp    DWORD PTR [rdi+0x18],esi
    0x2755ff3: jne    2755ff6
    0x2755ff5: ret
    0x2755ff6: mov    DWORD PTR [rdi+0x18],esi
    0x2755ff9: jmp    1f56600 <eastl::list<GameCore::Cache::Game::Gossip::OccurenceString, eastl::allocator>::clear()@plt>
    */
    throw "TODO: reconstruct 0x2755ff0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Gossip::VisibleOccurrencEntry
// XP2 pending 0x2756e90
GameCore::Cache::Game::Gossip::VisibleOccurrencEntry::~VisibleOccurrencEntry() {
    /* XP2 assembly
    0x2756e90: push   rbx
    0x2756e91: mov    rbx,rdi
    0x2756e94: lea    rdi,[rbx+0x10]
    0x2756e98: call   1e6f120 <std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>::~shared_ptr()@plt>
    0x2756e9d: mov    rdi,rbx
    0x2756ea0: pop    rbx
    0x2756ea1: jmp    1e1da60 <std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>::~shared_ptr()@plt>
    */
    throw "TODO: reconstruct 0x2756e90";
}
// XP2 pending 0x2757910
GameCore::Cache::Game::Gossip::VisibleOccurrencEntry::VisibleOccurrencEntry(const GameCore::Cache::Game::Gossip::VisibleOccurrencEntry &) {
    /* XP2 assembly
    0x2757910: mov    rax,QWORD PTR [rsi]
    0x2757913: mov    QWORD PTR [rdi],rax
    0x2757916: mov    rax,QWORD PTR [rsi+0x8]
    0x275791a: mov    QWORD PTR [rdi+0x8],rax
    0x275791e: test   rax,rax
    0x2757921: je     275792c
    0x2757923: lock add QWORD PTR [rax+0x8],0x1
    0x275792c: mov    rax,QWORD PTR [rsi+0x10]
    0x2757930: mov    QWORD PTR [rdi+0x10],rax
    0x2757934: mov    rax,QWORD PTR [rsi+0x18]
    0x2757938: mov    QWORD PTR [rdi+0x18],rax
    0x275793c: test   rax,rax
    0x275793f: je     275794a
    0x2757941: lock add QWORD PTR [rax+0x8],0x1
    0x275794a: ret
    */
    throw "TODO: reconstruct 0x2757910";
}
// XP2 pending 0x2756e50
GameCore::Cache::Game::Gossip::VisibleOccurrencEntry::VisibleOccurrencEntry(GameCore::Cache::Game::Gossip::OccurrenceRef pkOccurrence, GameCore::Cache::Game::Gossip::TurnVisibilityRef pkVisibility) {
    /* XP2 assembly
    0x2756e50: mov    rax,QWORD PTR [rsi]
    0x2756e53: mov    QWORD PTR [rdi],rax
    0x2756e56: mov    rax,QWORD PTR [rsi+0x8]
    0x2756e5a: mov    QWORD PTR [rdi+0x8],rax
    0x2756e5e: test   rax,rax
    0x2756e61: je     2756e6c
    0x2756e63: lock add QWORD PTR [rax+0x8],0x1
    0x2756e6c: mov    rax,QWORD PTR [rdx]
    0x2756e6f: mov    QWORD PTR [rdi+0x10],rax
    0x2756e73: mov    rax,QWORD PTR [rdx+0x8]
    0x2756e77: mov    QWORD PTR [rdi+0x18],rax
    0x2756e7b: test   rax,rax
    0x2756e7e: je     2756e89
    0x2756e80: lock add QWORD PTR [rax+0x8],0x1
    0x2756e89: ret
    */
    throw "TODO: reconstruct 0x2756e50";
}
#endif // XP2 scaffold
