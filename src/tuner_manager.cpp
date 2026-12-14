
#if 0 // XP2 scaffold
// GameCore::Tuner::Manager
// XP2 pending 0x2d56390
GameCore::Tuner::Manager::Manager() {
    /* XP2 assembly
    0x2d56390: mov    QWORD PTR [rdi],0x0
    0x2d56397: add    rdi,0x8
    0x2d5639b: jmp    1f4a550 <Types::List<GameCore::Tuner::Manager::StateEntry, 1u, 0u>::List()@plt>
    */
    throw "TODO: reconstruct 0x2d56390";
}
// XP2 pending 0x2d563a0
GameCore::Tuner::Manager::~Manager() {
    /* XP2 assembly
    0x2d563a0: push   r14
    0x2d563a2: push   rbx
    0x2d563a3: push   rax
    0x2d563a4: mov    rbx,rdi
    0x2d563a7: call   1f42d50 <GameCore::Tuner::Manager::Uninitialize()@plt>
    0x2d563ac: add    rbx,0x8
    0x2d563b0: mov    rdi,rbx
    0x2d563b3: add    rsp,0x8
    0x2d563b7: pop    rbx
    0x2d563b8: pop    r14
    0x2d563ba: jmp    1f784f0 <Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > >::~CustomList_Tail_Member()@plt>
    0x2d563bf: mov    r14,rax
    0x2d563c2: add    rbx,0x8
    0x2d563c6: mov    rdi,rbx
    0x2d563c9: call   1f784f0 <Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > >::~CustomList_Tail_Member()@plt>
    0x2d563ce: mov    rdi,r14
    0x2d563d1: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2d563a0";
}
// XP2 pending 0x2d564b0
void GameCore::Tuner::Manager::Initialize() {
    /* XP2 assembly
    0x2d564b0: push   r14
    0x2d564b2: push   rbx
    0x2d564b3: push   rax
    0x2d564b4: mov    r14,rdi
    0x2d564b7: call   1f42d50 <GameCore::Tuner::Manager::Uninitialize()@plt>
    0x2d564bc: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d564c1: mov    rbx,rax
    0x2d564c4: mov    rax,QWORD PTR [rbx]
    0x2d564c7: lea    rsi,[rip+0x232cfc]        # 2f891ca <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1aa>
    0x2d564ce: mov    edx,0x1
    0x2d564d3: mov    rdi,rbx
    0x2d564d6: call   QWORD PTR [rax]
    0x2d564d8: mov    QWORD PTR [r14],rax
    0x2d564db: test   rax,rax
    0x2d564de: je     2d564f6
    0x2d564e0: mov    rcx,QWORD PTR [rbx]
    0x2d564e3: mov    rcx,QWORD PTR [rcx+0x10]
    0x2d564e7: mov    rdi,rbx
    0x2d564ea: mov    rsi,rax
    0x2d564ed: add    rsp,0x8
    0x2d564f1: pop    rbx
    0x2d564f2: pop    r14
    0x2d564f4: jmp    rcx
    0x2d564f6: add    rsp,0x8
    0x2d564fa: pop    rbx
    0x2d564fb: pop    r14
    0x2d564fd: ret
    */
    throw "TODO: reconstruct 0x2d564b0";
}
// XP2 pending 0x2d563e0
void GameCore::Tuner::Manager::Uninitialize() {
    /* XP2 assembly
    0x2d563e0: push   r15
    0x2d563e2: push   r14
    0x2d563e4: push   r13
    0x2d563e6: push   r12
    0x2d563e8: push   rbx
    0x2d563e9: sub    rsp,0x20
    0x2d563ed: mov    r14,rdi
    0x2d563f0: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d563f5: mov    r13,rax
    0x2d563f8: mov    rsi,QWORD PTR [r14]
    0x2d563fb: test   rsi,rsi
    0x2d563fe: je     2d56411
    0x2d56400: mov    rax,QWORD PTR [r13+0x0]
    0x2d56404: mov    rdi,r13
    0x2d56407: call   QWORD PTR [rax+0x8]
    0x2d5640a: mov    QWORD PTR [r14],0x0
    0x2d56411: add    r14,0x8
    0x2d56415: mov    r15,rsp
    0x2d56418: mov    rdi,r15
    0x2d5641b: mov    rsi,r14
    0x2d5641e: call   1f9c6a0 <Types::List<GameCore::Tuner::Manager::StateEntry, 1u, 0u>::begin()@plt>
    0x2d56423: lea    r12,[rsp+0x10]
    0x2d56428: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d56430: mov    rdi,r12
    0x2d56433: mov    rsi,r14
    0x2d56436: call   1f65740 <Types::List<GameCore::Tuner::Manager::StateEntry, 1u, 0u>::end()@plt>
    0x2d5643b: mov    rdi,r15
    0x2d5643e: mov    rsi,r12
    0x2d56441: call   1fa1ab0 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail>::operator!=(Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail> const&) const@plt>
    0x2d56446: mov    ebx,eax
    0x2d56448: mov    rdi,r12
    0x2d5644b: call   1ef7db0 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail>::~base_iterator()@plt>
    0x2d56450: test   bl,bl
    0x2d56452: je     2d5647a
    0x2d56454: mov    rax,QWORD PTR [r13+0x0]
    0x2d56458: mov    rbx,QWORD PTR [rax+0x8]
    0x2d5645c: mov    rdi,r15
    0x2d5645f: call   1e21610 <Types::List<GameCore::Tuner::Manager::StateEntry, 1u, 0u>::iterator::operator*()@plt>
    0x2d56464: mov    rsi,QWORD PTR [rax+0x420]
    0x2d5646b: mov    rdi,r13
    0x2d5646e: call   rbx
    0x2d56470: mov    rdi,r15
    0x2d56473: call   1e6d6f0 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail>::operator++()@plt>
    0x2d56478: jmp    2d56430
    0x2d5647a: mov    rdi,rsp
    0x2d5647d: call   1ef7db0 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail>::~base_iterator()@plt>
    0x2d56482: mov    rdi,r14
    0x2d56485: call   1eb82f0 <Types::List<GameCore::Tuner::Manager::StateEntry, 1u, 0u>::clear()@plt>
    0x2d5648a: add    rsp,0x20
    0x2d5648e: pop    rbx
    0x2d5648f: pop    r12
    0x2d56491: pop    r13
    0x2d56493: pop    r14
    0x2d56495: pop    r15
    0x2d56497: ret
    0x2d56498: jmp    2d5649a
    0x2d5649a: mov    rbx,rax
    0x2d5649d: mov    rdi,rsp
    0x2d564a0: call   1ef7db0 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail>::~base_iterator()@plt>
    0x2d564a5: mov    rdi,rbx
    0x2d564a8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d563e0";
}
// XP2 pending 0x2d56500
bool GameCore::Tuner::Manager::IsStateLoaded(const Types::IOPath * pszPath) const {
    /* XP2 assembly
    0x2d56500: push   r15
    0x2d56502: push   r14
    0x2d56504: push   r13
    0x2d56506: push   r12
    0x2d56508: push   rbx
    0x2d56509: sub    rsp,0x450
    0x2d56510: mov    rbx,rsi
    0x2d56513: mov    r14,rdi
    0x2d56516: test   rbx,rbx
    0x2d56519: je     2d565f8
    0x2d5651f: cmp    DWORD PTR [rbx],0x0
    0x2d56522: je     2d565f8
    0x2d56528: lea    r15,[rsp+0x30]
    0x2d5652d: mov    rdi,r15
    0x2d56530: call   1eaf870 <Path::FixedBuffer::FixedBuffer()@plt>
    0x2d56535: lea    rdi,[rsp+0x8]
    0x2d5653a: mov    rsi,r15
    0x2d5653d: call   1e6f380 <String::Buffer<260u, (String::Encoding)4>::GetBufferWriter()@plt>
    0x2d56542: lea    rdi,[rsp+0x8]
    0x2d56547: call   1e54ce0 <String::Buffer<260u, (String::Encoding)4>::Writer::operator wchar_t*()@plt>
    0x2d5654c: mov    r15,rax
    0x2d5654f: lea    rdi,[rsp+0x30]
    0x2d56554: call   1e18060 <String::Buffer<260u, (String::Encoding)4>::GetBufferSize() const@plt>
    0x2d56559: mov    rdi,rbx
    0x2d5655c: mov    rsi,r15
    0x2d5655f: mov    rdx,rax
    0x2d56562: call   1e2aa40 <Path::GetFileTitle(wchar_t const*, wchar_t*, unsigned long)@plt>
    0x2d56567: lea    rdi,[rsp+0x8]
    0x2d5656c: call   1eca920 <String::Buffer<260u, (String::Encoding)4>::Writer::~Writer()@plt>
    0x2d56571: add    r14,0x8
    0x2d56575: lea    rdi,[rsp+0x10]
    0x2d5657a: mov    rsi,r14
    0x2d5657d: call   1e62460 <Types::List<GameCore::Tuner::Manager::StateEntry, 1u, 0u>::begin() const@plt>
    0x2d56582: lea    r13,[rsp+0x20]
    0x2d56587: lea    r15,[rsp+0x10]
    0x2d5658c: lea    r12,[rsp+0x30]
    0x2d56591: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d565a0: mov    rdi,r13
    0x2d565a3: mov    rsi,r14
    0x2d565a6: call   1fa3d30 <Types::List<GameCore::Tuner::Manager::StateEntry, 1u, 0u>::end() const@plt>
    0x2d565ab: mov    rdi,r15
    0x2d565ae: mov    rsi,r13
    0x2d565b1: call   1e74c40 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail_const>::operator!=(Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail_const> const&) const@plt>
    0x2d565b6: mov    ebx,eax
    0x2d565b8: mov    rdi,r13
    0x2d565bb: call   1f7b780 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail_const>::~base_iterator()@plt>
    0x2d565c0: test   bl,bl
    0x2d565c2: je     2d5660b
    0x2d565c4: mov    rdi,r12
    0x2d565c7: call   1f94280 <String::Base<(String::Encoding)4>::c_str() const@plt>
    0x2d565cc: mov    rbx,rax
    0x2d565cf: mov    rdi,r15
    0x2d565d2: call   1f536c0 <Types::List<GameCore::Tuner::Manager::StateEntry, 1u, 0u>::const_iterator::operator*() const@plt>
    0x2d565d7: mov    rdi,rax
    0x2d565da: call   1f94280 <String::Base<(String::Encoding)4>::c_str() const@plt>
    0x2d565df: mov    rdi,rbx
    0x2d565e2: mov    rsi,rax
    0x2d565e5: call   1f14ac0 <Platform::_wcsicmp(wchar_t const*, wchar_t const*)@plt>
    0x2d565ea: test   eax,eax
    0x2d565ec: je     2d56623
    0x2d565ee: mov    rdi,r15
    0x2d565f1: call   1f7bc80 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail_const>::operator++()@plt>
    0x2d565f6: jmp    2d565a0
    0x2d565f8: xor    eax,eax
    0x2d565fa: add    rsp,0x450
    0x2d56601: pop    rbx
    0x2d56602: pop    r12
    0x2d56604: pop    r13
    0x2d56606: pop    r14
    0x2d56608: pop    r15
    0x2d5660a: ret
    0x2d5660b: lea    rdi,[rsp+0x10]
    0x2d56610: call   1f7b780 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail_const>::~base_iterator()@plt>
    0x2d56615: lea    rdi,[rsp+0x30]
    0x2d5661a: call   1e56a50 <String::Base<(String::Encoding)4>::~Base()@plt>
    0x2d5661f: xor    eax,eax
    0x2d56621: jmp    2d565fa
    0x2d56623: lea    rdi,[rsp+0x10]
    0x2d56628: call   1f7b780 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail_const>::~base_iterator()@plt>
    0x2d5662d: lea    rdi,[rsp+0x30]
    0x2d56632: call   1e56a50 <String::Base<(String::Encoding)4>::~Base()@plt>
    0x2d56637: mov    al,0x1
    0x2d56639: jmp    2d565fa
    0x2d5663b: mov    rbx,rax
    0x2d5663e: jmp    2d56663
    0x2d56640: mov    rbx,rax
    0x2d56643: lea    rdi,[rsp+0x8]
    0x2d56648: call   1eca920 <String::Buffer<260u, (String::Encoding)4>::Writer::~Writer()@plt>
    0x2d5664d: jmp    2d56663
    0x2d5664f: mov    rbx,rax
    0x2d56652: jmp    2d56663
    0x2d56654: jmp    2d56656
    0x2d56656: mov    rbx,rax
    0x2d56659: lea    rdi,[rsp+0x10]
    0x2d5665e: call   1f7b780 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail_const>::~base_iterator()@plt>
    0x2d56663: lea    rdi,[rsp+0x30]
    0x2d56668: call   1e56a50 <String::Base<(String::Encoding)4>::~Base()@plt>
    0x2d5666d: mov    rdi,rbx
    0x2d56670: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d56500";
}
// XP2 pending 0x2d56680
void GameCore::Tuner::Manager::LoadState(const Types::IOPath * pszPath) {
    /* XP2 assembly
    0x2d56680: push   r15
    0x2d56682: push   r14
    0x2d56684: push   r12
    0x2d56686: push   rbx
    0x2d56687: sub    rsp,0x968
    0x2d5668e: mov    rbx,rsi
    0x2d56691: mov    r14,rdi
    0x2d56694: test   rbx,rbx
    0x2d56697: je     2d567eb
    0x2d5669d: cmp    DWORD PTR [rbx],0x0
    0x2d566a0: je     2d567eb
    0x2d566a6: mov    rdi,r14
    0x2d566a9: mov    rsi,rbx
    0x2d566ac: call   1e39000 <GameCore::Tuner::Manager::UnloadState(wchar_t const*)@plt>
    0x2d566b1: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d566b6: mov    r15,rax
    0x2d566b9: lea    r12,[rsp+0x120]
    0x2d566c1: mov    rdi,r12
    0x2d566c4: call   1eaf870 <Path::FixedBuffer::FixedBuffer()@plt>
    0x2d566c9: lea    rdi,[rsp+0x8]
    0x2d566ce: mov    rsi,r12
    0x2d566d1: call   1e6f380 <String::Buffer<260u, (String::Encoding)4>::GetBufferWriter()@plt>
    0x2d566d6: lea    rdi,[rsp+0x8]
    0x2d566db: call   1e54ce0 <String::Buffer<260u, (String::Encoding)4>::Writer::operator wchar_t*()@plt>
    0x2d566e0: mov    r12,rax
    0x2d566e3: lea    rdi,[rsp+0x120]
    0x2d566eb: call   1e18060 <String::Buffer<260u, (String::Encoding)4>::GetBufferSize() const@plt>
    0x2d566f0: mov    rdi,rbx
    0x2d566f3: mov    rsi,r12
    0x2d566f6: mov    rdx,rax
    0x2d566f9: call   1e2aa40 <Path::GetFileTitle(wchar_t const*, wchar_t*, unsigned long)@plt>
    0x2d566fe: lea    rdi,[rsp+0x8]
    0x2d56703: call   1eca920 <String::Buffer<260u, (String::Encoding)4>::Writer::~Writer()@plt>
    0x2d56708: lea    rdi,[rsp+0x10]
    0x2d5670d: call   1eec480 <String::Buffer<260u, (String::Encoding)1>::Buffer()@plt>
    0x2d56712: lea    rdi,[rsp+0x120]
    0x2d5671a: call   1f94280 <String::Base<(String::Encoding)4>::c_str() const@plt>
    0x2d5671f: lea    rdi,[rsp+0x10]
    0x2d56724: mov    rsi,rax
    0x2d56727: call   1f65300 <Platform::ConvertStringResult String::Buffer<260u, (String::Encoding)1>::TranslateFrom<(String::Encoding)4>(String::EncodingTraits<(String::Encoding)4>::CharacterType const*)@plt>
    0x2d5672c: mov    rax,QWORD PTR [r15]
    0x2d5672f: mov    r12,QWORD PTR [rax]
    0x2d56732: lea    rdi,[rsp+0x10]
    0x2d56737: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2d5673c: mov    edx,0x1
    0x2d56741: mov    rdi,r15
    0x2d56744: mov    rsi,rax
    0x2d56747: call   r12
    0x2d5674a: mov    r12,rax
    0x2d5674d: mov    rax,QWORD PTR [r15]
    0x2d56750: mov    rdi,r15
    0x2d56753: mov    rsi,r12
    0x2d56756: mov    rdx,rbx
    0x2d56759: call   QWORD PTR [rax+0x18]
    0x2d5675c: test   al,al
    0x2d5675e: je     2d567c8
    0x2d56760: test   r12,r12
    0x2d56763: je     2d567d4
    0x2d56765: lea    rdi,[rsp+0x540]
    0x2d5676d: call   1f54ff0 <GameCore::Tuner::Manager::StateEntry::StateEntry()@plt>
    0x2d56772: add    r14,0x8
    0x2d56776: lea    rsi,[rsp+0x540]
    0x2d5677e: mov    rdi,r14
    0x2d56781: call   1f51280 <Types::List<GameCore::Tuner::Manager::StateEntry, 1u, 0u>::push_back(GameCore::Tuner::Manager::StateEntry const&)@plt>
    0x2d56786: lea    rdi,[rsp+0x540]
    0x2d5678e: call   1f85c40 <GameCore::Tuner::Manager::StateEntry::~StateEntry()@plt>
    0x2d56793: mov    rdi,r14
    0x2d56796: call   1ecfb80 <Types::List<GameCore::Tuner::Manager::StateEntry, 1u, 0u>::back()@plt>
    0x2d5679b: mov    QWORD PTR [rax+0x420],r12
    0x2d567a2: mov    rdi,r14
    0x2d567a5: call   1ecfb80 <Types::List<GameCore::Tuner::Manager::StateEntry, 1u, 0u>::back()@plt>
    0x2d567aa: lea    rsi,[rsp+0x120]
    0x2d567b2: mov    rdi,rax
    0x2d567b5: call   1f37e30 <Path::FixedBuffer::operator=(Path::FixedBuffer const&)@plt>
    0x2d567ba: mov    rax,QWORD PTR [r15]
    0x2d567bd: mov    rdi,r15
    0x2d567c0: mov    rsi,r12
    0x2d567c3: call   QWORD PTR [rax+0x10]
    0x2d567c6: jmp    2d567d4
    0x2d567c8: mov    rax,QWORD PTR [r15]
    0x2d567cb: mov    rdi,r15
    0x2d567ce: mov    rsi,r12
    0x2d567d1: call   QWORD PTR [rax+0x8]
    0x2d567d4: lea    rdi,[rsp+0x10]
    0x2d567d9: call   1e37e90 <String::Base<(String::Encoding)1>::~Base()@plt>
    0x2d567de: lea    rdi,[rsp+0x120]
    0x2d567e6: call   1e56a50 <String::Base<(String::Encoding)4>::~Base()@plt>
    0x2d567eb: add    rsp,0x968
    0x2d567f2: pop    rbx
    0x2d567f3: pop    r12
    0x2d567f5: pop    r14
    0x2d567f7: pop    r15
    0x2d567f9: ret
    0x2d567fa: mov    rbx,rax
    0x2d567fd: lea    rdi,[rsp+0x540]
    0x2d56805: call   1f85c40 <GameCore::Tuner::Manager::StateEntry::~StateEntry()@plt>
    0x2d5680a: jmp    2d5682e
    0x2d5680c: jmp    2d5682b
    0x2d5680e: jmp    2d5682b
    0x2d56810: mov    rbx,rax
    0x2d56813: jmp    2d56838
    0x2d56815: mov    rbx,rax
    0x2d56818: lea    rdi,[rsp+0x8]
    0x2d5681d: call   1eca920 <String::Buffer<260u, (String::Encoding)4>::Writer::~Writer()@plt>
    0x2d56822: jmp    2d56838
    0x2d56824: mov    rbx,rax
    0x2d56827: jmp    2d56838
    0x2d56829: jmp    2d5682b
    0x2d5682b: mov    rbx,rax
    0x2d5682e: lea    rdi,[rsp+0x10]
    0x2d56833: call   1e37e90 <String::Base<(String::Encoding)1>::~Base()@plt>
    0x2d56838: lea    rdi,[rsp+0x120]
    0x2d56840: call   1e56a50 <String::Base<(String::Encoding)4>::~Base()@plt>
    0x2d56845: mov    rdi,rbx
    0x2d56848: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d56680";
}
// XP2 pending 0x2d56850
void GameCore::Tuner::Manager::UnloadState(const Types::IOPath * pszPath) {
    /* XP2 assembly
    0x2d56850: push   rbp
    0x2d56851: push   r15
    0x2d56853: push   r14
    0x2d56855: push   r13
    0x2d56857: push   r12
    0x2d56859: push   rbx
    0x2d5685a: sub    rsp,0x478
    0x2d56861: mov    rbx,rsi
    0x2d56864: mov    r15,rdi
    0x2d56867: test   rbx,rbx
    0x2d5686a: je     2d569bc
    0x2d56870: cmp    DWORD PTR [rbx],0x0
    0x2d56873: je     2d569bc
    0x2d56879: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d5687e: mov    r14,rax
    0x2d56881: lea    rbp,[rsp+0x58]
    0x2d56886: mov    rdi,rbp
    0x2d56889: call   1eaf870 <Path::FixedBuffer::FixedBuffer()@plt>
    0x2d5688e: lea    rdi,[rsp+0x18]
    0x2d56893: mov    rsi,rbp
    0x2d56896: call   1e6f380 <String::Buffer<260u, (String::Encoding)4>::GetBufferWriter()@plt>
    0x2d5689b: lea    rdi,[rsp+0x18]
    0x2d568a0: call   1e54ce0 <String::Buffer<260u, (String::Encoding)4>::Writer::operator wchar_t*()@plt>
    0x2d568a5: mov    rbp,rax
    0x2d568a8: lea    rdi,[rsp+0x58]
    0x2d568ad: call   1e18060 <String::Buffer<260u, (String::Encoding)4>::GetBufferSize() const@plt>
    0x2d568b2: mov    rdi,rbx
    0x2d568b5: mov    rsi,rbp
    0x2d568b8: mov    rdx,rax
    0x2d568bb: call   1e2aa40 <Path::GetFileTitle(wchar_t const*, wchar_t*, unsigned long)@plt>
    0x2d568c0: mov    QWORD PTR [rsp+0x30],r14
    0x2d568c5: lea    rdi,[rsp+0x18]
    0x2d568ca: call   1eca920 <String::Buffer<260u, (String::Encoding)4>::Writer::~Writer()@plt>
    0x2d568cf: add    r15,0x8
    0x2d568d3: lea    rdi,[rsp+0x8]
    0x2d568d8: mov    rsi,r15
    0x2d568db: call   1f9c6a0 <Types::List<GameCore::Tuner::Manager::StateEntry, 1u, 0u>::begin()@plt>
    0x2d568e0: lea    r12,[rsp+0x48]
    0x2d568e5: lea    r14,[rsp+0x8]
    0x2d568ea: lea    r13,[rsp+0x58]
    0x2d568ef: nop
    0x2d568f0: mov    rdi,r12
    0x2d568f3: mov    rsi,r15
    0x2d568f6: call   1f65740 <Types::List<GameCore::Tuner::Manager::StateEntry, 1u, 0u>::end()@plt>
    0x2d568fb: mov    rdi,r14
    0x2d568fe: mov    rsi,r12
    0x2d56901: call   1fa1ab0 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail>::operator!=(Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail> const&) const@plt>
    0x2d56906: mov    ebx,eax
    0x2d56908: mov    rdi,r12
    0x2d5690b: call   1ef7db0 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail>::~base_iterator()@plt>
    0x2d56910: test   bl,bl
    0x2d56912: je     2d56948
    0x2d56914: mov    rdi,r13
    0x2d56917: call   1f94280 <String::Base<(String::Encoding)4>::c_str() const@plt>
    0x2d5691c: mov    rbp,rax
    0x2d5691f: mov    rdi,r14
    0x2d56922: call   1e21610 <Types::List<GameCore::Tuner::Manager::StateEntry, 1u, 0u>::iterator::operator*()@plt>
    0x2d56927: mov    rdi,rax
    0x2d5692a: call   1f94280 <String::Base<(String::Encoding)4>::c_str() const@plt>
    0x2d5692f: mov    rdi,rbp
    0x2d56932: mov    rsi,rax
    0x2d56935: call   1f14ac0 <Platform::_wcsicmp(wchar_t const*, wchar_t const*)@plt>
    0x2d5693a: test   eax,eax
    0x2d5693c: je     2d5694f
    0x2d5693e: mov    rdi,r14
    0x2d56941: call   1e6d6f0 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail>::operator++()@plt>
    0x2d56946: jmp    2d568f0
    0x2d56948: lea    rbx,[rsp+0x8]
    0x2d5694d: jmp    2d569aa
    0x2d5694f: mov    rbp,QWORD PTR [rsp+0x30]
    0x2d56954: mov    rax,QWORD PTR [rbp+0x0]
    0x2d56958: mov    rbx,QWORD PTR [rax+0x8]
    0x2d5695c: lea    r14,[rsp+0x8]
    0x2d56961: mov    rdi,r14
    0x2d56964: call   1e21610 <Types::List<GameCore::Tuner::Manager::StateEntry, 1u, 0u>::iterator::operator*()@plt>
    0x2d56969: mov    rsi,QWORD PTR [rax+0x420]
    0x2d56970: mov    rdi,rbp
    0x2d56973: call   rbx
    0x2d56975: movups xmm0,XMMWORD PTR [rsp+0x8]
    0x2d5697a: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2d5697f: lea    rdi,[rsp+0x38]
    0x2d56984: lea    rdx,[rsp+0x20]
    0x2d56989: mov    rsi,r15
    0x2d5698c: call   1e09020 <Types::List<GameCore::Tuner::Manager::StateEntry, 1u, 0u>::erase(Types::List<GameCore::Tuner::Manager::StateEntry, 1u, 0u>::iterator)@plt>
    0x2d56991: lea    rbx,[rsp+0x8]
    0x2d56996: lea    rdi,[rsp+0x38]
    0x2d5699b: call   1ef7db0 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail>::~base_iterator()@plt>
    0x2d569a0: lea    rdi,[rsp+0x20]
    0x2d569a5: call   1ef7db0 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail>::~base_iterator()@plt>
    0x2d569aa: mov    rdi,rbx
    0x2d569ad: call   1ef7db0 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail>::~base_iterator()@plt>
    0x2d569b2: lea    rdi,[rsp+0x58]
    0x2d569b7: call   1e56a50 <String::Base<(String::Encoding)4>::~Base()@plt>
    0x2d569bc: add    rsp,0x478
    0x2d569c3: pop    rbx
    0x2d569c4: pop    r12
    0x2d569c6: pop    r13
    0x2d569c8: pop    r14
    0x2d569ca: pop    r15
    0x2d569cc: pop    rbp
    0x2d569cd: ret
    0x2d569ce: mov    rbx,rax
    0x2d569d1: lea    r14,[rsp+0x8]
    0x2d569d6: lea    rdi,[rsp+0x20]
    0x2d569db: call   1ef7db0 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail>::~base_iterator()@plt>
    0x2d569e0: jmp    2d56a0a
    0x2d569e2: jmp    2d569fd
    0x2d569e4: mov    rbx,rax
    0x2d569e7: jmp    2d56a12
    0x2d569e9: mov    rbx,rax
    0x2d569ec: lea    rdi,[rsp+0x18]
    0x2d569f1: call   1eca920 <String::Buffer<260u, (String::Encoding)4>::Writer::~Writer()@plt>
    0x2d569f6: jmp    2d56a12
    0x2d569f8: mov    rbx,rax
    0x2d569fb: jmp    2d56a12
    0x2d569fd: mov    rbx,rax
    0x2d56a00: jmp    2d56a0a
    0x2d56a02: mov    rbx,rax
    0x2d56a05: lea    r14,[rsp+0x8]
    0x2d56a0a: mov    rdi,r14
    0x2d56a0d: call   1ef7db0 <Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator<Types::CustomList_Core<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> >, Types::CustomList_Tail_Member<Types::SparseVector<Types::ListNodePolicy<GameCore::Tuner::Manager::StateEntry>, Types::LinearAlloc::Default<1u, 0u> > > >::base_iterator_tail>::~base_iterator()@plt>
    0x2d56a12: lea    rdi,[rsp+0x58]
    0x2d56a17: call   1e56a50 <String::Base<(String::Encoding)4>::~Base()@plt>
    0x2d56a1c: mov    rdi,rbx
    0x2d56a1f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d56850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Tuner::Manager::StateEntry
// XP2 pending 0x2d56c90
GameCore::Tuner::Manager::StateEntry::~StateEntry() {
    /* XP2 assembly
    0x2d56c90: jmp    1e56a50 <String::Base<(String::Encoding)4>::~Base()@plt>
    */
    throw "TODO: reconstruct 0x2d56c90";
}
// XP2 pending 0x2d57570
GameCore::Tuner::Manager::StateEntry::StateEntry(GameCore::Tuner::Manager::StateEntry &&) {
    /* XP2 assembly
    0x2d57570: push   r14
    0x2d57572: push   rbx
    0x2d57573: push   rax
    0x2d57574: mov    rbx,rsi
    0x2d57577: mov    r14,rdi
    0x2d5757a: call   1efdc70 <Path::FixedBuffer::FixedBuffer(Path::FixedBuffer const&)@plt>
    0x2d5757f: mov    rax,QWORD PTR [rbx+0x420]
    0x2d57586: mov    QWORD PTR [r14+0x420],rax
    0x2d5758d: add    rsp,0x8
    0x2d57591: pop    rbx
    0x2d57592: pop    r14
    0x2d57594: ret
    */
    throw "TODO: reconstruct 0x2d57570";
}
// XP2 pending 0x2d575a0
GameCore::Tuner::Manager::StateEntry::StateEntry(const GameCore::Tuner::Manager::StateEntry &) {
    /* XP2 assembly
    0x2d575a0: push   r14
    0x2d575a2: push   rbx
    0x2d575a3: push   rax
    0x2d575a4: mov    rbx,rsi
    0x2d575a7: mov    r14,rdi
    0x2d575aa: call   1efdc70 <Path::FixedBuffer::FixedBuffer(Path::FixedBuffer const&)@plt>
    0x2d575af: mov    rax,QWORD PTR [rbx+0x420]
    0x2d575b6: mov    QWORD PTR [r14+0x420],rax
    0x2d575bd: add    rsp,0x8
    0x2d575c1: pop    rbx
    0x2d575c2: pop    r14
    0x2d575c4: ret
    */
    throw "TODO: reconstruct 0x2d575a0";
}
// XP2 pending 0x2d56c70
GameCore::Tuner::Manager::StateEntry::StateEntry() {
    /* XP2 assembly
    0x2d56c70: push   rbx
    0x2d56c71: mov    rbx,rdi
    0x2d56c74: call   1eaf870 <Path::FixedBuffer::FixedBuffer()@plt>
    0x2d56c79: mov    QWORD PTR [rbx+0x420],0x0
    0x2d56c84: pop    rbx
    0x2d56c85: ret
    */
    throw "TODO: reconstruct 0x2d56c70";
}
#endif // XP2 scaffold
