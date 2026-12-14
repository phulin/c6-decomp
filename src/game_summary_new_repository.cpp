
#if 0 // XP2 scaffold
// GameCore::GameSummary::DataPoint
// XP2 pending 0x2a29eb0
GameCore::GameSummary::DataPoint::DataPoint(const GameCore::GameSummary::DataPoint &) {
    /* XP2 assembly
    0x2a29eb0: push   r14
    0x2a29eb2: push   rbx
    0x2a29eb3: push   rax
    0x2a29eb4: mov    rbx,rsi
    0x2a29eb7: mov    r14,rdi
    0x2a29eba: movups xmm0,XMMWORD PTR [rbx]
    0x2a29ebd: movups XMMWORD PTR [r14],xmm0
    0x2a29ec1: lea    rdi,[r14+0x10]
    0x2a29ec5: lea    rsi,[rbx+0x10]
    0x2a29ec9: call   1ea72a0 <GameCore::Optional<int>::Optional(GameCore::Optional<int> const&)@plt>
    0x2a29ece: movups xmm0,XMMWORD PTR [rbx+0x18]
    0x2a29ed2: movups XMMWORD PTR [r14+0x18],xmm0
    0x2a29ed7: add    rsp,0x8
    0x2a29edb: pop    rbx
    0x2a29edc: pop    r14
    0x2a29ede: ret
    */
    throw "TODO: reconstruct 0x2a29eb0";
}
// XP2 pending 0x2d37320
GameCore::GameSummary::DataPoint::DataPoint() {
    /* XP2 assembly
    0x2d37320: push   rbx
    0x2d37321: mov    rbx,rdi
    0x2d37324: call   1f9c5c0 <GameCore::GameSummary::InternedString::InternedString()@plt>
    0x2d37329: lea    rdi,[rbx+0x10]
    0x2d3732d: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2d37332: lea    rdi,[rbx+0x18]
    0x2d37336: call   1f9c5c0 <GameCore::GameSummary::InternedString::InternedString()@plt>
    0x2d3733b: add    rbx,0x20
    0x2d3733f: mov    rdi,rbx
    0x2d37342: pop    rbx
    0x2d37343: jmp    1f9c5c0 <GameCore::GameSummary::InternedString::InternedString()@plt>
    */
    throw "TODO: reconstruct 0x2d37320";
}
// XP2 pending 0x2d38830
GameCore::GameSummary::DataPoint & GameCore::GameSummary::DataPoint::operator=(GameCore::GameSummary::DataPoint &&) {
    /* XP2 assembly
    0x2d38830: push   r14
    0x2d38832: push   rbx
    0x2d38833: push   rax
    0x2d38834: mov    r14,rsi
    0x2d38837: mov    rbx,rdi
    0x2d3883a: movups xmm0,XMMWORD PTR [r14]
    0x2d3883e: movups XMMWORD PTR [rbx],xmm0
    0x2d38841: lea    rdi,[rbx+0x10]
    0x2d38845: lea    rsi,[r14+0x10]
    0x2d38849: call   1f829b0 <GameCore::Optional<int>::operator=(GameCore::Optional<int>&&)@plt>
    0x2d3884e: movups xmm0,XMMWORD PTR [r14+0x18]
    0x2d38853: movups XMMWORD PTR [rbx+0x18],xmm0
    0x2d38857: mov    rax,rbx
    0x2d3885a: add    rsp,0x8
    0x2d3885e: pop    rbx
    0x2d3885f: pop    r14
    0x2d38861: ret
    */
    throw "TODO: reconstruct 0x2d38830";
}
// XP2 pending 0x2d355f0
int GameCore::GameSummary::DataPoint::AdjustValue(int v) {
    /* XP2 assembly
    0x2d355f0: push   rbx
    0x2d355f1: sub    rsp,0x10
    0x2d355f5: mov    rbx,rdi
    0x2d355f8: mov    DWORD PTR [rsp+0x8],esi
    0x2d355fc: add    rbx,0x10
    0x2d35600: mov    rdi,rbx
    0x2d35603: call   1e70ee0 <GameCore::Optional<int>::operator bool() const@plt>
    0x2d35608: test   al,al
    0x2d3560a: je     2d35625
    0x2d3560c: mov    rdi,rbx
    0x2d3560f: call   1eed380 <GameCore::Optional<int>::Get()@plt>
    0x2d35614: mov    ecx,DWORD PTR [rsp+0x8]
    0x2d35618: add    ecx,DWORD PTR [rax]
    0x2d3561a: mov    DWORD PTR [rsp+0xc],ecx
    0x2d3561e: lea    rsi,[rsp+0xc]
    0x2d35623: jmp    2d3562a
    0x2d35625: lea    rsi,[rsp+0x8]
    0x2d3562a: mov    rdi,rbx
    0x2d3562d: call   1e9f1b0 <GameCore::Optional<int>::Assign(int const&)@plt>
    0x2d35632: mov    rdi,rbx
    0x2d35635: call   1eed380 <GameCore::Optional<int>::Get()@plt>
    0x2d3563a: mov    eax,DWORD PTR [rax]
    0x2d3563c: add    rsp,0x10
    0x2d35640: pop    rbx
    0x2d35641: ret
    */
    throw "TODO: reconstruct 0x2d355f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameSummary::DataSet
// XP2 pending 0x2a266a0
GameCore::GameSummary::DataSet::~DataSet() {
    /* XP2 assembly
    0x2a266a0: add    rdi,0x18
    0x2a266a4: jmp    1e47050 <std::__1::__deque_base<std::__1::pair<int, int>, std::__1::allocator<std::__1::pair<int, int> > >::~__deque_base()@plt>
    */
    throw "TODO: reconstruct 0x2a266a0";
}
// XP2 pending 0x2a2ad80
GameCore::GameSummary::DataSet::DataSet(const GameCore::GameSummary::DataSet &) {
    /* XP2 assembly
    0x2a2ad80: mov    rax,QWORD PTR [rsi+0x10]
    0x2a2ad84: mov    QWORD PTR [rdi+0x10],rax
    0x2a2ad88: movups xmm0,XMMWORD PTR [rsi]
    0x2a2ad8b: movups XMMWORD PTR [rdi],xmm0
    0x2a2ad8e: add    rdi,0x18
    0x2a2ad92: add    rsi,0x18
    0x2a2ad96: jmp    1f43140 <std::__1::deque<std::__1::pair<int, int>, std::__1::allocator<std::__1::pair<int, int> > >::deque(std::__1::deque<std::__1::pair<int, int>, std::__1::allocator<std::__1::pair<int, int> > > const&)@plt>
    */
    throw "TODO: reconstruct 0x2a2ad80";
}
// XP2 pending 0x2d373d0
GameCore::GameSummary::DataSet::DataSet() {
    /* XP2 assembly
    0x2d373d0: push   rbx
    0x2d373d1: mov    rbx,rdi
    0x2d373d4: call   1f9c5c0 <GameCore::GameSummary::InternedString::InternedString()@plt>
    0x2d373d9: lea    rdi,[rbx+0x10]
    0x2d373dd: call   1f9c5c0 <GameCore::GameSummary::InternedString::InternedString()@plt>
    0x2d373e2: xorps  xmm0,xmm0
    0x2d373e5: movups XMMWORD PTR [rbx+0x38],xmm0
    0x2d373e9: movups XMMWORD PTR [rbx+0x28],xmm0
    0x2d373ed: movups XMMWORD PTR [rbx+0x18],xmm0
    0x2d373f1: pop    rbx
    0x2d373f2: ret
    */
    throw "TODO: reconstruct 0x2d373d0";
}
// XP2 pending 0x2d38c40
GameCore::GameSummary::DataSet & GameCore::GameSummary::DataSet::operator=(GameCore::GameSummary::DataSet &&) {
    /* XP2 assembly
    0x2d38c40: push   rbx
    0x2d38c41: mov    rbx,rdi
    0x2d38c44: mov    rax,QWORD PTR [rsi+0x10]
    0x2d38c48: mov    QWORD PTR [rbx+0x10],rax
    0x2d38c4c: movups xmm0,XMMWORD PTR [rsi]
    0x2d38c4f: movups XMMWORD PTR [rbx],xmm0
    0x2d38c52: lea    rdi,[rbx+0x18]
    0x2d38c56: add    rsi,0x18
    0x2d38c5a: call   1e38a20 <std::__1::deque<std::__1::pair<int, int>, std::__1::allocator<std::__1::pair<int, int> > >::__move_assign(std::__1::deque<std::__1::pair<int, int>, std::__1::allocator<std::__1::pair<int, int> > >&, std::__1::integral_constant<bool, true>)@plt>
    0x2d38c5f: mov    rax,rbx
    0x2d38c62: pop    rbx
    0x2d38c63: ret
    */
    throw "TODO: reconstruct 0x2d38c40";
}
// XP2 pending 0x2d35650
bool GameCore::GameSummary::DataSet::GetValue(int x, int & y) const {
    /* XP2 assembly
    0x2d35650: push   rbp
    0x2d35651: push   r15
    0x2d35653: push   r14
    0x2d35655: push   r12
    0x2d35657: push   rbx
    0x2d35658: sub    rsp,0x10
    0x2d3565c: mov    r14,rdx
    0x2d3565f: mov    r15d,esi
    0x2d35662: mov    rbp,rdi
    0x2d35665: mov    DWORD PTR [rsp+0xc],r15d
    0x2d3566a: add    rbp,0x18
    0x2d3566e: mov    rdi,rbp
    0x2d35671: call   1e49870 <std::__1::__deque_base<std::__1::pair<int, int>, std::__1::allocator<std::__1::pair<int, int> > >::begin() const@plt>
    0x2d35676: mov    rbx,rax
    0x2d35679: mov    r12,rdx
    0x2d3567c: mov    rdi,rbp
    0x2d3567f: call   1f71960 <std::__1::__deque_base<std::__1::pair<int, int>, std::__1::allocator<std::__1::pair<int, int> > >::end() const@plt>
    0x2d35684: mov    rcx,rdx
    0x2d35687: lea    r8,[rsp+0xc]
    0x2d3568c: mov    rdi,rbx
    0x2d3568f: mov    rsi,r12
    0x2d35692: mov    rdx,rax
    0x2d35695: call   2d356d0 <std::__1::__deque_iterator<std::__1::pair<int, int>, std::__1::pair<int, int> const*, std::__1::pair<int, int> const&, std::__1::pair<int, int> const* const*, long, 512l> ASL::StdLib::Lower_bound::lower_bound<std::__1::__deque_iterator<std::__1::pair<int, int>, std::__1::pair<int, int> const*, std::__1::pair<int, int> const&, std::__1::pair<int, int> const* const*, long, 512l>, int, GameCore::GameSummary::DataSet::GetValue(int, int&) const::$_2>(std::__1::__deque_iterator<std::__1::pair<int, int>, std::__1::pair<int, int> const*, std::__1::pair<int, int> const&, std::__1::pair<int, int> const* const*, long, 512l>, std::__1::__deque_iterator<std::__1::pair<int, int>, std::__1::pair<int, int> const*, std::__1::pair<int, int> const&, std::__1::pair<int, int> const* const*, long, 512l>, int const&, GameCore::GameSummary::DataSet::GetValue(int, int&) const::$_2)>
    0x2d3569a: mov    rbx,rdx
    0x2d3569d: mov    rdi,rbp
    0x2d356a0: call   1f71960 <std::__1::__deque_base<std::__1::pair<int, int>, std::__1::allocator<std::__1::pair<int, int> > >::end() const@plt>
    0x2d356a5: cmp    rbx,rdx
    0x2d356a8: je     2d356b9
    0x2d356aa: cmp    DWORD PTR [rbx],r15d
    0x2d356ad: jne    2d356b9
    0x2d356af: mov    eax,DWORD PTR [rbx+0x4]
    0x2d356b2: mov    DWORD PTR [r14],eax
    0x2d356b5: mov    al,0x1
    0x2d356b7: jmp    2d356bb
    0x2d356b9: xor    eax,eax
    0x2d356bb: add    rsp,0x10
    0x2d356bf: pop    rbx
    0x2d356c0: pop    r12
    0x2d356c2: pop    r14
    0x2d356c4: pop    r15
    0x2d356c6: pop    rbp
    0x2d356c7: ret
    */
    throw "TODO: reconstruct 0x2d35650";
}
// XP2 pending 0x2d354d0
void GameCore::GameSummary::DataSet::SetValue(int x, int y) {
    /* XP2 assembly
    0x2d354d0: push   r15
    0x2d354d2: push   r14
    0x2d354d4: push   rbx
    0x2d354d5: sub    rsp,0x10
    0x2d354d9: mov    DWORD PTR [rsp+0x8],esi
    0x2d354dd: mov    rbx,rdi
    0x2d354e0: mov    DWORD PTR [rsp+0xc],edx
    0x2d354e4: add    rbx,0x18
    0x2d354e8: mov    rdi,rbx
    0x2d354eb: call   1f54220 <std::__1::__deque_base<std::__1::pair<int, int>, std::__1::allocator<std::__1::pair<int, int> > >::begin()@plt>
    0x2d354f0: mov    r14,rax
    0x2d354f3: mov    r15,rdx
    0x2d354f6: mov    rdi,rbx
    0x2d354f9: call   1e51460 <std::__1::__deque_base<std::__1::pair<int, int>, std::__1::allocator<std::__1::pair<int, int> > >::end()@plt>
    0x2d354fe: mov    rcx,rdx
    0x2d35501: lea    r8,[rsp+0x8]
    0x2d35506: mov    rdi,r14
    0x2d35509: mov    rsi,r15
    0x2d3550c: mov    rdx,rax
    0x2d3550f: call   2d356e0 <std::__1::__deque_iterator<std::__1::pair<int, int>, std::__1::pair<int, int>*, std::__1::pair<int, int>&, std::__1::pair<int, int>**, long, 512l> ASL::StdLib::Lower_bound::lower_bound<std::__1::__deque_iterator<std::__1::pair<int, int>, std::__1::pair<int, int>*, std::__1::pair<int, int>&, std::__1::pair<int, int>**, long, 512l>, int, GameCore::GameSummary::DataSet::SetValue(int, int)::$_3>(std::__1::__deque_iterator<std::__1::pair<int, int>, std::__1::pair<int, int>*, std::__1::pair<int, int>&, std::__1::pair<int, int>**, long, 512l>, std::__1::__deque_iterator<std::__1::pair<int, int>, std::__1::pair<int, int>*, std::__1::pair<int, int>&, std::__1::pair<int, int>**, long, 512l>, int const&, GameCore::GameSummary::DataSet::SetValue(int, int)::$_3)>
    0x2d35514: mov    r15,rax
    0x2d35517: mov    r14,rdx
    0x2d3551a: mov    rdi,rbx
    0x2d3551d: call   1e51460 <std::__1::__deque_base<std::__1::pair<int, int>, std::__1::allocator<std::__1::pair<int, int> > >::end()@plt>
    0x2d35522: cmp    r14,rdx
    0x2d35525: je     2d3553a
    0x2d35527: mov    eax,DWORD PTR [r14]
    0x2d3552a: cmp    eax,DWORD PTR [rsp+0x8]
    0x2d3552e: jne    2d3553a
    0x2d35530: mov    eax,DWORD PTR [rsp+0xc]
    0x2d35534: mov    DWORD PTR [r14+0x4],eax
    0x2d35538: jmp    2d35552
    0x2d3553a: lea    rcx,[rsp+0x8]
    0x2d3553f: lea    r8,[rsp+0xc]
    0x2d35544: mov    rdi,rbx
    0x2d35547: mov    rsi,r15
    0x2d3554a: mov    rdx,r14
    0x2d3554d: call   1dfeb20 <std::__1::__deque_iterator<std::__1::pair<int, int>, std::__1::pair<int, int>*, std::__1::pair<int, int>&, std::__1::pair<int, int>**, long, 512l> std::__1::deque<std::__1::pair<int, int>, std::__1::allocator<std::__1::pair<int, int> > >::emplace<int&, int&>(std::__1::__deque_iterator<std::__1::pair<int, int>, std::__1::pair<int, int> const*, std::__1::pair<int, int> const&, std::__1::pair<int, int> const* const*, long, 512l>, int&, int&)@plt>
    0x2d35552: add    rsp,0x10
    0x2d35556: pop    rbx
    0x2d35557: pop    r14
    0x2d35559: pop    r15
    0x2d3555b: ret
    */
    throw "TODO: reconstruct 0x2d354d0";
}
// XP2 pending 0x2d356f0
int GameCore::GameSummary::DataSet::AdjustValue(int x, int y_delta) {
    /* XP2 assembly
    0x2d356f0: push   r15
    0x2d356f2: push   r14
    0x2d356f4: push   r12
    0x2d356f6: push   rbx
    0x2d356f7: push   rax
    0x2d356f8: mov    DWORD PTR [rsp],esi
    0x2d356fb: mov    rbx,rdi
    0x2d356fe: mov    DWORD PTR [rsp+0x4],edx
    0x2d35702: add    rbx,0x18
    0x2d35706: mov    rdi,rbx
    0x2d35709: call   1f54220 <std::__1::__deque_base<std::__1::pair<int, int>, std::__1::allocator<std::__1::pair<int, int> > >::begin()@plt>
    0x2d3570e: mov    r14,rax
    0x2d35711: mov    r15,rdx
    0x2d35714: mov    rdi,rbx
    0x2d35717: call   1e51460 <std::__1::__deque_base<std::__1::pair<int, int>, std::__1::allocator<std::__1::pair<int, int> > >::end()@plt>
    0x2d3571c: mov    rcx,rdx
    0x2d3571f: mov    r8,rsp
    0x2d35722: mov    rdi,r14
    0x2d35725: mov    rsi,r15
    0x2d35728: mov    rdx,rax
    0x2d3572b: call   2d35790 <std::__1::__deque_iterator<std::__1::pair<int, int>, std::__1::pair<int, int>*, std::__1::pair<int, int>&, std::__1::pair<int, int>**, long, 512l> ASL::StdLib::Lower_bound::lower_bound<std::__1::__deque_iterator<std::__1::pair<int, int>, std::__1::pair<int, int>*, std::__1::pair<int, int>&, std::__1::pair<int, int>**, long, 512l>, int, GameCore::GameSummary::DataSet::AdjustValue(int, int)::$_4>(std::__1::__deque_iterator<std::__1::pair<int, int>, std::__1::pair<int, int>*, std::__1::pair<int, int>&, std::__1::pair<int, int>**, long, 512l>, std::__1::__deque_iterator<std::__1::pair<int, int>, std::__1::pair<int, int>*, std::__1::pair<int, int>&, std::__1::pair<int, int>**, long, 512l>, int const&, GameCore::GameSummary::DataSet::AdjustValue(int, int)::$_4)>
    0x2d35730: mov    r15,rax
    0x2d35733: mov    r14,rdx
    0x2d35736: mov    rdi,rbx
    0x2d35739: call   1e51460 <std::__1::__deque_base<std::__1::pair<int, int>, std::__1::allocator<std::__1::pair<int, int> > >::end()@plt>
    0x2d3573e: cmp    r14,rdx
    0x2d35741: je     2d3575c
    0x2d35743: mov    eax,DWORD PTR [r14]
    0x2d35746: cmp    eax,DWORD PTR [rsp]
    0x2d35749: jne    2d3575c
    0x2d3574b: mov    eax,DWORD PTR [rsp+0x4]
    0x2d3574f: mov    r12,r14
    0x2d35752: add    r12,0x4
    0x2d35756: add    DWORD PTR [r14+0x4],eax
    0x2d3575a: jmp    2d35775
    0x2d3575c: mov    rcx,rsp
    0x2d3575f: lea    r12,[rsp+0x4]
    0x2d35764: mov    rdi,rbx
    0x2d35767: mov    rsi,r15
    0x2d3576a: mov    rdx,r14
    0x2d3576d: mov    r8,r12
    0x2d35770: call   1dfeb20 <std::__1::__deque_iterator<std::__1::pair<int, int>, std::__1::pair<int, int>*, std::__1::pair<int, int>&, std::__1::pair<int, int>**, long, 512l> std::__1::deque<std::__1::pair<int, int>, std::__1::allocator<std::__1::pair<int, int> > >::emplace<int&, int&>(std::__1::__deque_iterator<std::__1::pair<int, int>, std::__1::pair<int, int> const*, std::__1::pair<int, int> const&, std::__1::pair<int, int> const* const*, long, 512l>, int&, int&)@plt>
    0x2d35775: mov    eax,DWORD PTR [r12]
    0x2d35779: add    rsp,0x8
    0x2d3577d: pop    rbx
    0x2d3577e: pop    r12
    0x2d35780: pop    r14
    0x2d35782: pop    r15
    0x2d35784: ret
    */
    throw "TODO: reconstruct 0x2d356f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameSummary::InternedString
// XP2 pending 0x2d35560
GameCore::GameSummary::InternedString::InternedString() {
    /* XP2 assembly
    0x2d35560: mov    QWORD PTR [rdi],0x0
    0x2d35567: ret
    */
    throw "TODO: reconstruct 0x2d35560";
}
// XP2 pending 0x2d35570
GameCore::GameSummary::InternedString::InternedString(const char * szString) {
    /* XP2 assembly
    0x2d35570: mov    QWORD PTR [rdi],0x0
    0x2d35577: test   rsi,rsi
    0x2d3557a: je     2d35584
    0x2d3557c: cmp    BYTE PTR [rsi],0x0
    0x2d3557f: je     2d35584
    0x2d35581: mov    QWORD PTR [rdi],rsi
    0x2d35584: ret
    */
    throw "TODO: reconstruct 0x2d35570";
}
// XP2 pending 0x2d35590
const char * GameCore::GameSummary::InternedString::c_str() const {
    /* XP2 assembly
    0x2d35590: mov    rax,QWORD PTR [rdi]
    0x2d35593: ret
    */
    throw "TODO: reconstruct 0x2d35590";
}
// XP2 pending 0x2d355a0
bool GameCore::GameSummary::InternedString::empty() const {
    /* XP2 assembly
    0x2d355a0: cmp    QWORD PTR [rdi],0x0
    0x2d355a4: sete   al
    0x2d355a7: ret
    */
    throw "TODO: reconstruct 0x2d355a0";
}
// XP2 pending 0x2d355b0
bool GameCore::GameSummary::InternedString::matches(const char * szOther) const {
    /* XP2 assembly
    0x2d355b0: push   rax
    0x2d355b1: test   rsi,rsi
    0x2d355b4: je     2d355dc
    0x2d355b6: mov    cl,BYTE PTR [rsi]
    0x2d355b8: cmp    cl,0x0
    0x2d355bb: sete   dl
    0x2d355be: mov    rdi,QWORD PTR [rdi]
    0x2d355c1: test   rdi,rdi
    0x2d355c4: sete   al
    0x2d355c7: and    al,dl
    0x2d355c9: cmp    cl,0x0
    0x2d355cc: je     2d355e3
    0x2d355ce: test   rdi,rdi
    0x2d355d1: je     2d355e3
    0x2d355d3: call   1e838c0 <Platform::strcmp(char const*, char const*)@plt>
    0x2d355d8: test   eax,eax
    0x2d355da: jmp    2d355e0
    0x2d355dc: cmp    QWORD PTR [rdi],0x0
    0x2d355e0: sete   al
    0x2d355e3: pop    rcx
    0x2d355e4: ret
    */
    throw "TODO: reconstruct 0x2d355b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameSummary::Object
// XP2 pending 0x2a280d0
GameCore::GameSummary::Object::Object(const GameCore::GameSummary::Object &) {
    /* XP2 assembly
    0x2a280d0: movups xmm0,XMMWORD PTR [rsi]
    0x2a280d3: movups xmm1,XMMWORD PTR [rsi+0x10]
    0x2a280d7: movups xmm2,XMMWORD PTR [rsi+0x20]
    0x2a280db: movups XMMWORD PTR [rdi+0x20],xmm2
    0x2a280df: movups XMMWORD PTR [rdi+0x10],xmm1
    0x2a280e3: movups XMMWORD PTR [rdi],xmm0
    0x2a280e6: add    rdi,0x30
    0x2a280ea: add    rsi,0x30
    0x2a280ee: jmp    1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    */
    throw "TODO: reconstruct 0x2a280d0";
}
// XP2 pending 0x2d37280
GameCore::GameSummary::Object::Object() {
    /* XP2 assembly
    0x2d37280: push   rbx
    0x2d37281: mov    rbx,rdi
    0x2d37284: lea    rdi,[rbx+0x8]
    0x2d37288: call   1f9c5c0 <GameCore::GameSummary::InternedString::InternedString()@plt>
    0x2d3728d: lea    rdi,[rbx+0x10]
    0x2d37291: call   1f9c5c0 <GameCore::GameSummary::InternedString::InternedString()@plt>
    0x2d37296: lea    rdi,[rbx+0x20]
    0x2d3729a: call   1f9c5c0 <GameCore::GameSummary::InternedString::InternedString()@plt>
    0x2d3729f: lea    rdi,[rbx+0x28]
    0x2d372a3: call   1f9c5c0 <GameCore::GameSummary::InternedString::InternedString()@plt>
    0x2d372a8: add    rbx,0x30
    0x2d372ac: mov    rdi,rbx
    0x2d372af: pop    rbx
    0x2d372b0: jmp    1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    */
    throw "TODO: reconstruct 0x2d37280";
}
// XP2 pending 0x2d384c0
GameCore::GameSummary::Object::Object(GameCore::GameSummary::Object &&) {
    /* XP2 assembly
    0x2d384c0: movups xmm0,XMMWORD PTR [rsi]
    0x2d384c3: movups xmm1,XMMWORD PTR [rsi+0x10]
    0x2d384c7: movups xmm2,XMMWORD PTR [rsi+0x20]
    0x2d384cb: movups XMMWORD PTR [rdi+0x20],xmm2
    0x2d384cf: movups XMMWORD PTR [rdi+0x10],xmm1
    0x2d384d3: movups XMMWORD PTR [rdi],xmm0
    0x2d384d6: add    rdi,0x30
    0x2d384da: add    rsi,0x30
    0x2d384de: jmp    1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    */
    throw "TODO: reconstruct 0x2d384c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameSummary::Repository
// XP2 pending 0x2d357a0
GameCore::GameSummary::Repository::Repository() {
    /* XP2 assembly
    0x2d357a0: push   rax
    0x2d357a1: mov    rax,QWORD PTR [rip+0xdd7fa8]        # 3b0d750 <vtable for GameCore::GameSummary::Repository+0x39028>
    0x2d357a8: add    rax,0x10
    0x2d357ac: mov    QWORD PTR [rdi],rax
    0x2d357af: mov    DWORD PTR [rdi+0x8],0x0
    0x2d357b6: xorps  xmm0,xmm0
    0x2d357b9: movups XMMWORD PTR [rdi+0xc0],xmm0
    0x2d357c0: movups XMMWORD PTR [rdi+0xb0],xmm0
    0x2d357c7: movups XMMWORD PTR [rdi+0xa0],xmm0
    0x2d357ce: movups XMMWORD PTR [rdi+0x90],xmm0
    0x2d357d5: movups XMMWORD PTR [rdi+0x80],xmm0
    0x2d357dc: movups XMMWORD PTR [rdi+0x70],xmm0
    0x2d357e0: movups XMMWORD PTR [rdi+0x60],xmm0
    0x2d357e4: movups XMMWORD PTR [rdi+0x50],xmm0
    0x2d357e8: movups XMMWORD PTR [rdi+0x40],xmm0
    0x2d357ec: movups XMMWORD PTR [rdi+0x30],xmm0
    0x2d357f0: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2d357f4: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2d357f8: lea    rdi,[rdi+0xd0]
    0x2d357ff: mov    rsi,rsp
    0x2d35802: call   1f5a970 <std::__1::__tree<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::less<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::allocator<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >::__tree(std::__1::less<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > const&)@plt>
    0x2d35807: pop    rax
    0x2d35808: ret
    */
    throw "TODO: reconstruct 0x2d357a0";
}
// XP2 pending 0x2a2bfe0
GameCore::GameSummary::Repository::~Repository() {
    /* XP2 assembly
    0x2a2bfe0: push   rbx
    0x2a2bfe1: mov    rbx,rdi
    0x2a2bfe4: mov    rax,QWORD PTR [rip+0x10e1765]        # 3b0d750 <vtable for GameCore::GameSummary::Repository+0x39028>
    0x2a2bfeb: add    rax,0x10
    0x2a2bfef: mov    QWORD PTR [rbx],rax
    0x2a2bff2: lea    rdi,[rbx+0xd0]
    0x2a2bff9: call   1edefb0 <std::__1::set<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::less<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::allocator<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >::~set()@plt>
    0x2a2bffe: lea    rdi,[rbx+0xa0]
    0x2a2c005: call   1e1ac30 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataSet>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataSet> > >::~__deque_base()@plt>
    0x2a2c00a: lea    rdi,[rbx+0x70]
    0x2a2c00e: call   1f1a2a0 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > >::~__deque_base()@plt>
    0x2a2c013: lea    rdi,[rbx+0x40]
    0x2a2c017: call   1e388c0 <std::__1::__deque_base<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> >::~__deque_base()@plt>
    0x2a2c01c: add    rbx,0x10
    0x2a2c020: mov    rdi,rbx
    0x2a2c023: pop    rbx
    0x2a2c024: jmp    1f741d0 <std::__1::__deque_base<GameCore::GameSummary::RulesetType, std::__1::allocator<GameCore::GameSummary::RulesetType> >::~__deque_base()@plt>
    */
    throw "TODO: reconstruct 0x2a2bfe0";
}
// XP2 pending 0x2a2c040
GameCore::GameSummary::Repository::~Repository() {
    /* XP2 assembly
    0x2a2c040: push   rbx
    0x2a2c041: mov    rbx,rdi
    0x2a2c044: call   1ee6460 <GameCore::GameSummary::Repository::~Repository()@plt>
    0x2a2c049: mov    rdi,rbx
    0x2a2c04c: pop    rbx
    0x2a2c04d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2a2c040";
}
// XP2 pending 0x2d35810
const std::__1::deque<GameCore::GameSummary::RulesetType, std::__1::allocator<GameCore::GameSummary::RulesetType> > & GameCore::GameSummary::Repository::GetRulesetTypes() const {
    /* XP2 assembly
    0x2d35810: lea    rax,[rdi+0x10]
    0x2d35814: ret
    */
    throw "TODO: reconstruct 0x2d35810";
}
// XP2 pending 0x2d35820
void GameCore::GameSummary::Repository::AddRulesetType(const char * szType, const char * szKind, const char * szName, const char * szIcon) {
    /* XP2 assembly
    0x2d35820: push   rbp
    0x2d35821: push   r15
    0x2d35823: push   r14
    0x2d35825: push   r13
    0x2d35827: push   r12
    0x2d35829: push   rbx
    0x2d3582a: sub    rsp,0x38
    0x2d3582e: mov    r15,rdx
    0x2d35831: mov    r14,rsi
    0x2d35834: mov    r12,rdi
    0x2d35837: mov    QWORD PTR [rsp+0x10],r14
    0x2d3583c: test   r14,r14
    0x2d3583f: je     2d35945
    0x2d35845: test   r15,r15
    0x2d35848: je     2d35945
    0x2d3584e: test   rcx,rcx
    0x2d35851: je     2d35945
    0x2d35857: mov    QWORD PTR [rsp],rcx
    0x2d3585b: mov    QWORD PTR [rsp+0x8],r8
    0x2d35860: lea    r13,[r12+0x10]
    0x2d35865: mov    rdi,r13
    0x2d35868: call   1fac480 <std::__1::__deque_base<GameCore::GameSummary::RulesetType, std::__1::allocator<GameCore::GameSummary::RulesetType> >::begin()@plt>
    0x2d3586d: mov    rbp,rax
    0x2d35870: mov    rbx,rdx
    0x2d35873: mov    rdi,r13
    0x2d35876: call   1e6ba60 <std::__1::__deque_base<GameCore::GameSummary::RulesetType, std::__1::allocator<GameCore::GameSummary::RulesetType> >::end()@plt>
    0x2d3587b: mov    rcx,rdx
    0x2d3587e: lea    r8,[rsp+0x10]
    0x2d35883: mov    rdi,rbp
    0x2d35886: mov    rsi,rbx
    0x2d35889: mov    rdx,rax
    0x2d3588c: call   2d35960 <std::__1::__deque_iterator<GameCore::GameSummary::RulesetType, GameCore::GameSummary::RulesetType*, GameCore::GameSummary::RulesetType&, GameCore::GameSummary::RulesetType**, long, 128l> ASL::StdLib::Lower_bound::lower_bound<std::__1::__deque_iterator<GameCore::GameSummary::RulesetType, GameCore::GameSummary::RulesetType*, GameCore::GameSummary::RulesetType&, GameCore::GameSummary::RulesetType**, long, 128l>, char const*, GameCore::GameSummary::Repository::AddRulesetType(char const*, char const*, char const*, char const*)::$_5>(std::__1::__deque_iterator<GameCore::GameSummary::RulesetType, GameCore::GameSummary::RulesetType*, GameCore::GameSummary::RulesetType&, GameCore::GameSummary::RulesetType**, long, 128l>, std::__1::__deque_iterator<GameCore::GameSummary::RulesetType, GameCore::GameSummary::RulesetType*, GameCore::GameSummary::RulesetType&, GameCore::GameSummary::RulesetType**, long, 128l>, char const* const&, GameCore::GameSummary::Repository::AddRulesetType(char const*, char const*, char const*, char const*)::$_5)>
    0x2d35891: mov    rbp,rax
    0x2d35894: mov    rbx,rdx
    0x2d35897: mov    rdi,r13
    0x2d3589a: call   1e6ba60 <std::__1::__deque_base<GameCore::GameSummary::RulesetType, std::__1::allocator<GameCore::GameSummary::RulesetType> >::end()@plt>
    0x2d3589f: cmp    rbx,rdx
    0x2d358a2: je     2d358e5
    0x2d358a4: mov    rdi,rbx
    0x2d358a7: mov    rsi,r14
    0x2d358aa: call   1e35320 <GameCore::GameSummary::InternedString::matches(char const*) const@plt>
    0x2d358af: test   al,al
    0x2d358b1: je     2d358e5
    0x2d358b3: mov    rdi,r12
    0x2d358b6: mov    rsi,r15
    0x2d358b9: call   1f94fb0 <GameCore::GameSummary::Repository::PoolString(char const*)@plt>
    0x2d358be: mov    QWORD PTR [rbx+0x8],rax
    0x2d358c2: mov    rdi,r12
    0x2d358c5: mov    rsi,QWORD PTR [rsp]
    0x2d358c9: call   1f94fb0 <GameCore::GameSummary::Repository::PoolString(char const*)@plt>
    0x2d358ce: mov    QWORD PTR [rbx+0x10],rax
    0x2d358d2: mov    rdi,r12
    0x2d358d5: mov    rsi,QWORD PTR [rsp+0x8]
    0x2d358da: call   1f94fb0 <GameCore::GameSummary::Repository::PoolString(char const*)@plt>
    0x2d358df: mov    QWORD PTR [rbx+0x18],rax
    0x2d358e3: jmp    2d35945
    0x2d358e5: lea    rdi,[rsp+0x18]
    0x2d358ea: call   1e15e30 <GameCore::GameSummary::RulesetType::RulesetType()@plt>
    0x2d358ef: mov    rdi,r12
    0x2d358f2: mov    rsi,r14
    0x2d358f5: call   1f94fb0 <GameCore::GameSummary::Repository::PoolString(char const*)@plt>
    0x2d358fa: mov    QWORD PTR [rsp+0x18],rax
    0x2d358ff: mov    rdi,r12
    0x2d35902: mov    rsi,r15
    0x2d35905: call   1f94fb0 <GameCore::GameSummary::Repository::PoolString(char const*)@plt>
    0x2d3590a: mov    QWORD PTR [rsp+0x20],rax
    0x2d3590f: mov    rdi,r12
    0x2d35912: mov    rsi,QWORD PTR [rsp]
    0x2d35916: call   1f94fb0 <GameCore::GameSummary::Repository::PoolString(char const*)@plt>
    0x2d3591b: mov    QWORD PTR [rsp+0x28],rax
    0x2d35920: mov    rdi,r12
    0x2d35923: mov    rsi,QWORD PTR [rsp+0x8]
    0x2d35928: call   1f94fb0 <GameCore::GameSummary::Repository::PoolString(char const*)@plt>
    0x2d3592d: mov    QWORD PTR [rsp+0x30],rax
    0x2d35932: mov    rdi,r13
    0x2d35935: mov    rsi,rbp
    0x2d35938: mov    rdx,rbx
    0x2d3593b: lea    rcx,[rsp+0x18]
    0x2d35940: call   1ecb2b0 <std::__1::__deque_iterator<GameCore::GameSummary::RulesetType, GameCore::GameSummary::RulesetType*, GameCore::GameSummary::RulesetType&, GameCore::GameSummary::RulesetType**, long, 128l> std::__1::deque<GameCore::GameSummary::RulesetType, std::__1::allocator<GameCore::GameSummary::RulesetType> >::emplace<GameCore::GameSummary::RulesetType>(std::__1::__deque_iterator<GameCore::GameSummary::RulesetType, GameCore::GameSummary::RulesetType const*, GameCore::GameSummary::RulesetType const&, GameCore::GameSummary::RulesetType const* const*, long, 128l>, GameCore::GameSummary::RulesetType&&)@plt>
    0x2d35945: add    rsp,0x38
    0x2d35949: pop    rbx
    0x2d3594a: pop    r12
    0x2d3594c: pop    r13
    0x2d3594e: pop    r14
    0x2d35950: pop    r15
    0x2d35952: pop    rbp
    0x2d35953: ret
    */
    throw "TODO: reconstruct 0x2d35820";
}
// XP2 pending 0x2d359d0
const std::__1::deque<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> > & GameCore::GameSummary::Repository::GetObjects() const {
    /* XP2 assembly
    0x2d359d0: lea    rax,[rdi+0x40]
    0x2d359d4: ret
    */
    throw "TODO: reconstruct 0x2d359d0";
}
// XP2 pending 0x2d359e0
int GameCore::GameSummary::Repository::CreateObject(const char * szType, GameCore::PlayerTypes eOwnerPlayer, const char * szName, GameCore::Player::ComponentID componentId, int plotIndex, const char * szExtraData, const char * szIcon) {
    /* XP2 assembly
    0x2d359e0: push   rbp
    0x2d359e1: push   r15
    0x2d359e3: push   r14
    0x2d359e5: push   r13
    0x2d359e7: push   r12
    0x2d359e9: push   rbx
    0x2d359ea: sub    rsp,0x38
    0x2d359ee: mov    r12d,r9d
    0x2d359f1: mov    r13,r8
    0x2d359f4: mov    rbp,rcx
    0x2d359f7: mov    r15d,edx
    0x2d359fa: mov    r14,rsi
    0x2d359fd: mov    rbx,rdi
    0x2d35a00: add    DWORD PTR [rbx+0x8],0x1
    0x2d35a04: mov    rdi,rsp
    0x2d35a07: call   1e5ddb0 <GameCore::GameSummary::Object::Object()@plt>
    0x2d35a0c: mov    eax,DWORD PTR [rbx+0x8]
    0x2d35a0f: mov    DWORD PTR [rsp],eax
    0x2d35a12: mov    DWORD PTR [rsp+0x4],r15d
    0x2d35a17: mov    rdi,rbx
    0x2d35a1a: mov    rsi,r14
    0x2d35a1d: call   1f94fb0 <GameCore::GameSummary::Repository::PoolString(char const*)@plt>
    0x2d35a22: mov    QWORD PTR [rsp+0x8],rax
    0x2d35a27: mov    rdi,rbx
    0x2d35a2a: mov    rsi,rbp
    0x2d35a2d: call   1f94fb0 <GameCore::GameSummary::Repository::PoolString(char const*)@plt>
    0x2d35a32: mov    QWORD PTR [rsp+0x10],rax
    0x2d35a37: lea    rdi,[rsp+0x30]
    0x2d35a3c: mov    rsi,r13
    0x2d35a3f: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x2d35a44: mov    DWORD PTR [rsp+0x18],r12d
    0x2d35a49: mov    rdi,rbx
    0x2d35a4c: mov    rsi,QWORD PTR [rsp+0x70]
    0x2d35a51: call   1f94fb0 <GameCore::GameSummary::Repository::PoolString(char const*)@plt>
    0x2d35a56: mov    QWORD PTR [rsp+0x20],rax
    0x2d35a5b: mov    rdi,rbx
    0x2d35a5e: mov    rsi,QWORD PTR [rsp+0x78]
    0x2d35a63: call   1f94fb0 <GameCore::GameSummary::Repository::PoolString(char const*)@plt>
    0x2d35a68: mov    QWORD PTR [rsp+0x28],rax
    0x2d35a6d: lea    rdi,[rbx+0x40]
    0x2d35a71: mov    rsi,rsp
    0x2d35a74: call   1e5e330 <std::__1::deque<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> >::push_back(GameCore::GameSummary::Object&&)@plt>
    0x2d35a79: mov    eax,DWORD PTR [rbx+0x8]
    0x2d35a7c: add    rsp,0x38
    0x2d35a80: pop    rbx
    0x2d35a81: pop    r12
    0x2d35a83: pop    r13
    0x2d35a85: pop    r14
    0x2d35a87: pop    r15
    0x2d35a89: pop    rbp
    0x2d35a8a: ret
    */
    throw "TODO: reconstruct 0x2d359e0";
}
// XP2 pending 0x2d35a90
int GameCore::GameSummary::Repository::FindObjectId(const char * szType, GameCore::PlayerTypes eOwnerPlayer, const char * szName, GameCore::Player::ComponentID componentId, int plotIndex, const char * szExtraData) {
    /* XP2 assembly
    0x2d35a90: push   r15
    0x2d35a92: push   r14
    0x2d35a94: push   r13
    0x2d35a96: push   r12
    0x2d35a98: push   rbx
    0x2d35a99: sub    rsp,0x40
    0x2d35a9d: mov    QWORD PTR [rsp+0x10],rsi
    0x2d35aa2: mov    DWORD PTR [rsp+0xc],edx
    0x2d35aa6: mov    r12,r8
    0x2d35aa9: mov    r14,rdi
    0x2d35aac: mov    DWORD PTR [rsp+0x8],r9d
    0x2d35ab1: add    r14,0x40
    0x2d35ab5: mov    rdi,r14
    0x2d35ab8: call   1fb0620 <std::__1::__deque_base<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> >::begin()@plt>
    0x2d35abd: mov    r15,rax
    0x2d35ac0: mov    rbx,rdx
    0x2d35ac3: mov    rdi,r14
    0x2d35ac6: call   1ea6d20 <std::__1::__deque_base<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> >::end()@plt>
    0x2d35acb: lea    rax,[rsp+0xc]
    0x2d35ad0: mov    QWORD PTR [rsp+0x18],rax
    0x2d35ad5: mov    QWORD PTR [rsp+0x20],r12
    0x2d35ada: lea    rax,[rsp+0x8]
    0x2d35adf: mov    QWORD PTR [rsp+0x28],rax
    0x2d35ae4: mov    r12,rdx
    0x2d35ae7: lea    rax,[rsp+0x10]
    0x2d35aec: mov    QWORD PTR [rsp+0x30],rax
    0x2d35af1: lea    rax,[rsp+0x70]
    0x2d35af6: mov    QWORD PTR [rsp+0x38],rax
    0x2d35afb: cmp    rbx,r12
    0x2d35afe: je     2d35b3e
    0x2d35b00: lea    r13,[rsp+0x18]
    0x2d35b05: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d35b10: mov    rdi,r13
    0x2d35b13: mov    rsi,rbx
    0x2d35b16: call   2d36f70 <GameCore::GameSummary::Repository::FindObjectId(char const*, GameCore::PlayerTypes, char const*, GameCore::Player::ComponentID, int, char const*)::$_6::operator()(GameCore::GameSummary::Object const&) const>
    0x2d35b1b: test   al,al
    0x2d35b1d: jne    2d35b3e
    0x2d35b1f: add    rbx,0x38
    0x2d35b23: mov    rax,rbx
    0x2d35b26: sub    rax,QWORD PTR [r15]
    0x2d35b29: cmp    rax,0xff8
    0x2d35b2f: jne    2d35b39
    0x2d35b31: mov    rbx,QWORD PTR [r15+0x8]
    0x2d35b35: add    r15,0x8
    0x2d35b39: cmp    r12,rbx
    0x2d35b3c: jne    2d35b10
    0x2d35b3e: mov    rdi,r14
    0x2d35b41: call   1ea6d20 <std::__1::__deque_base<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> >::end()@plt>
    0x2d35b46: cmp    rbx,rdx
    0x2d35b49: je     2d35b4f
    0x2d35b4b: mov    eax,DWORD PTR [rbx]
    0x2d35b4d: jmp    2d35b51
    0x2d35b4f: xor    eax,eax
    0x2d35b51: add    rsp,0x40
    0x2d35b55: pop    rbx
    0x2d35b56: pop    r12
    0x2d35b58: pop    r13
    0x2d35b5a: pop    r14
    0x2d35b5c: pop    r15
    0x2d35b5e: ret
    */
    throw "TODO: reconstruct 0x2d35a90";
}
// XP2 pending 0x2d35b60
int GameCore::GameSummary::Repository::FindFirstObjectId(const char * szType, GameCore::PlayerTypes eOwnerPlayer, GameCore::Player::ComponentID componentId, int plotIndex, const char * szExtraData) {
    /* XP2 assembly
    0x2d35b60: push   r15
    0x2d35b62: push   r14
    0x2d35b64: push   r13
    0x2d35b66: push   r12
    0x2d35b68: push   rbx
    0x2d35b69: sub    rsp,0x40
    0x2d35b6d: mov    QWORD PTR [rsp+0x10],rsi
    0x2d35b72: mov    DWORD PTR [rsp+0x4],edx
    0x2d35b76: mov    DWORD PTR [rsp],r8d
    0x2d35b7a: mov    r12,rcx
    0x2d35b7d: mov    r14,rdi
    0x2d35b80: mov    QWORD PTR [rsp+0x8],r9
    0x2d35b85: add    r14,0x40
    0x2d35b89: mov    rdi,r14
    0x2d35b8c: call   1fb0620 <std::__1::__deque_base<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> >::begin()@plt>
    0x2d35b91: mov    r15,rax
    0x2d35b94: mov    rbx,rdx
    0x2d35b97: mov    rdi,r14
    0x2d35b9a: call   1ea6d20 <std::__1::__deque_base<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> >::end()@plt>
    0x2d35b9f: lea    rax,[rsp+0x4]
    0x2d35ba4: mov    QWORD PTR [rsp+0x18],rax
    0x2d35ba9: mov    QWORD PTR [rsp+0x20],r12
    0x2d35bae: mov    rax,rsp
    0x2d35bb1: mov    QWORD PTR [rsp+0x28],rax
    0x2d35bb6: mov    r12,rdx
    0x2d35bb9: lea    rax,[rsp+0x10]
    0x2d35bbe: mov    QWORD PTR [rsp+0x30],rax
    0x2d35bc3: lea    rax,[rsp+0x8]
    0x2d35bc8: mov    QWORD PTR [rsp+0x38],rax
    0x2d35bcd: cmp    rbx,r12
    0x2d35bd0: je     2d35c0e
    0x2d35bd2: lea    r13,[rsp+0x18]
    0x2d35bd7: nop    WORD PTR [rax+rax*1+0x0]
    0x2d35be0: mov    rdi,r13
    0x2d35be3: mov    rsi,rbx
    0x2d35be6: call   2d36fe0 <GameCore::GameSummary::Repository::FindFirstObjectId(char const*, GameCore::PlayerTypes, GameCore::Player::ComponentID, int, char const*)::$_7::operator()(GameCore::GameSummary::Object const&) const>
    0x2d35beb: test   al,al
    0x2d35bed: jne    2d35c0e
    0x2d35bef: add    rbx,0x38
    0x2d35bf3: mov    rax,rbx
    0x2d35bf6: sub    rax,QWORD PTR [r15]
    0x2d35bf9: cmp    rax,0xff8
    0x2d35bff: jne    2d35c09
    0x2d35c01: mov    rbx,QWORD PTR [r15+0x8]
    0x2d35c05: add    r15,0x8
    0x2d35c09: cmp    r12,rbx
    0x2d35c0c: jne    2d35be0
    0x2d35c0e: mov    rdi,r14
    0x2d35c11: call   1ea6d20 <std::__1::__deque_base<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> >::end()@plt>
    0x2d35c16: cmp    rbx,rdx
    0x2d35c19: je     2d35c1f
    0x2d35c1b: mov    eax,DWORD PTR [rbx]
    0x2d35c1d: jmp    2d35c21
    0x2d35c1f: xor    eax,eax
    0x2d35c21: add    rsp,0x40
    0x2d35c25: pop    rbx
    0x2d35c26: pop    r12
    0x2d35c28: pop    r13
    0x2d35c2a: pop    r14
    0x2d35c2c: pop    r15
    0x2d35c2e: ret
    */
    throw "TODO: reconstruct 0x2d35b60";
}
// XP2 pending 0x2d35c30
int GameCore::GameSummary::Repository::FindFirstObjectId(const char * szType, GameCore::PlayerTypes eOwnerPlayer, GameCore::Player::ComponentID componentId, const char * szExtraData) {
    /* XP2 assembly
    0x2d35c30: push   r15
    0x2d35c32: push   r14
    0x2d35c34: push   r13
    0x2d35c36: push   r12
    0x2d35c38: push   rbx
    0x2d35c39: sub    rsp,0x40
    0x2d35c3d: mov    QWORD PTR [rsp+0x18],rsi
    0x2d35c42: mov    DWORD PTR [rsp+0xc],edx
    0x2d35c46: mov    r12,rcx
    0x2d35c49: mov    r14,rdi
    0x2d35c4c: mov    QWORD PTR [rsp+0x10],r8
    0x2d35c51: add    r14,0x40
    0x2d35c55: mov    rdi,r14
    0x2d35c58: call   1fb0620 <std::__1::__deque_base<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> >::begin()@plt>
    0x2d35c5d: mov    r15,rax
    0x2d35c60: mov    rbx,rdx
    0x2d35c63: mov    rdi,r14
    0x2d35c66: call   1ea6d20 <std::__1::__deque_base<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> >::end()@plt>
    0x2d35c6b: lea    rax,[rsp+0xc]
    0x2d35c70: mov    QWORD PTR [rsp+0x20],rax
    0x2d35c75: mov    QWORD PTR [rsp+0x28],r12
    0x2d35c7a: mov    r12,rdx
    0x2d35c7d: lea    rax,[rsp+0x18]
    0x2d35c82: mov    QWORD PTR [rsp+0x30],rax
    0x2d35c87: lea    rax,[rsp+0x10]
    0x2d35c8c: mov    QWORD PTR [rsp+0x38],rax
    0x2d35c91: cmp    rbx,r12
    0x2d35c94: je     2d35cce
    0x2d35c96: lea    r13,[rsp+0x20]
    0x2d35c9b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d35ca0: mov    rdi,r13
    0x2d35ca3: mov    rsi,rbx
    0x2d35ca6: call   2d37050 <GameCore::GameSummary::Repository::FindFirstObjectId(char const*, GameCore::PlayerTypes, GameCore::Player::ComponentID, char const*)::$_8::operator()(GameCore::GameSummary::Object const&) const>
    0x2d35cab: test   al,al
    0x2d35cad: jne    2d35cce
    0x2d35caf: add    rbx,0x38
    0x2d35cb3: mov    rax,rbx
    0x2d35cb6: sub    rax,QWORD PTR [r15]
    0x2d35cb9: cmp    rax,0xff8
    0x2d35cbf: jne    2d35cc9
    0x2d35cc1: mov    rbx,QWORD PTR [r15+0x8]
    0x2d35cc5: add    r15,0x8
    0x2d35cc9: cmp    r12,rbx
    0x2d35ccc: jne    2d35ca0
    0x2d35cce: mov    rdi,r14
    0x2d35cd1: call   1ea6d20 <std::__1::__deque_base<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> >::end()@plt>
    0x2d35cd6: cmp    rbx,rdx
    0x2d35cd9: je     2d35cdf
    0x2d35cdb: mov    eax,DWORD PTR [rbx]
    0x2d35cdd: jmp    2d35ce1
    0x2d35cdf: xor    eax,eax
    0x2d35ce1: add    rsp,0x40
    0x2d35ce5: pop    rbx
    0x2d35ce6: pop    r12
    0x2d35ce8: pop    r13
    0x2d35cea: pop    r14
    0x2d35cec: pop    r15
    0x2d35cee: ret
    */
    throw "TODO: reconstruct 0x2d35c30";
}
// XP2 pending 0x2d35cf0
GameCore::GameSummary::Object * GameCore::GameSummary::Repository::FindObject(int objectId) {
    /* XP2 assembly
    0x2d35cf0: push   r15
    0x2d35cf2: push   r14
    0x2d35cf4: push   r13
    0x2d35cf6: push   r12
    0x2d35cf8: push   rbx
    0x2d35cf9: sub    rsp,0x10
    0x2d35cfd: mov    r14,rdi
    0x2d35d00: mov    DWORD PTR [rsp+0x4],esi
    0x2d35d04: add    r14,0x40
    0x2d35d08: mov    rdi,r14
    0x2d35d0b: call   1fb0620 <std::__1::__deque_base<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> >::begin()@plt>
    0x2d35d10: mov    r15,rax
    0x2d35d13: mov    rbx,rdx
    0x2d35d16: mov    rdi,r14
    0x2d35d19: call   1ea6d20 <std::__1::__deque_base<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> >::end()@plt>
    0x2d35d1e: mov    r12,rdx
    0x2d35d21: lea    rax,[rsp+0x4]
    0x2d35d26: mov    QWORD PTR [rsp+0x8],rax
    0x2d35d2b: cmp    rbx,r12
    0x2d35d2e: je     2d35d6e
    0x2d35d30: lea    r13,[rsp+0x8]
    0x2d35d35: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d35d40: mov    rdi,r13
    0x2d35d43: mov    rsi,rbx
    0x2d35d46: call   2d370b0 <GameCore::GameSummary::Repository::FindObject(int)::$_9::operator()(GameCore::GameSummary::Object const&) const>
    0x2d35d4b: test   al,al
    0x2d35d4d: jne    2d35d6e
    0x2d35d4f: add    rbx,0x38
    0x2d35d53: mov    rax,rbx
    0x2d35d56: sub    rax,QWORD PTR [r15]
    0x2d35d59: cmp    rax,0xff8
    0x2d35d5f: jne    2d35d69
    0x2d35d61: mov    rbx,QWORD PTR [r15+0x8]
    0x2d35d65: add    r15,0x8
    0x2d35d69: cmp    r12,rbx
    0x2d35d6c: jne    2d35d40
    0x2d35d6e: mov    rdi,r14
    0x2d35d71: call   1ea6d20 <std::__1::__deque_base<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> >::end()@plt>
    0x2d35d76: xor    eax,eax
    0x2d35d78: cmp    rbx,rdx
    0x2d35d7b: cmovne rax,rbx
    0x2d35d7f: add    rsp,0x10
    0x2d35d83: pop    rbx
    0x2d35d84: pop    r12
    0x2d35d86: pop    r13
    0x2d35d88: pop    r14
    0x2d35d8a: pop    r15
    0x2d35d8c: ret
    */
    throw "TODO: reconstruct 0x2d35cf0";
}
// XP2 pending 0x2d35d90
const std::__1::deque<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > > & GameCore::GameSummary::Repository::GetDataPoints() const {
    /* XP2 assembly
    0x2d35d90: lea    rax,[rdi+0x70]
    0x2d35d94: ret
    */
    throw "TODO: reconstruct 0x2d35d90";
}
// XP2 pending 0x2d35da0
GameCore::GameSummary::DataPoint * GameCore::GameSummary::Repository::GetDataPoint(int lookupId) {
    /* XP2 assembly
    0x2d35da0: push   rbx
    0x2d35da1: test   esi,esi
    0x2d35da3: js     2d35df9
    0x2d35da5: movsxd rcx,esi
    0x2d35da8: cmp    QWORD PTR [rdi+0x98],rcx
    0x2d35daf: jbe    2d35dfd
    0x2d35db1: add    rcx,QWORD PTR [rdi+0x90]
    0x2d35db8: movabs rdx,0xc0c0c0c0c0c0c0c1
    0x2d35dc2: mov    rax,rcx
    0x2d35dc5: mul    rdx
    0x2d35dc8: mov    rax,QWORD PTR [rdi+0x78]
    0x2d35dcc: shr    rdx,0x6
    0x2d35dd0: imul   rsi,rdx,0x55
    0x2d35dd4: sub    rcx,rsi
    0x2d35dd7: lea    rbx,[rcx+rcx*2]
    0x2d35ddb: shl    rbx,0x4
    0x2d35ddf: add    rbx,QWORD PTR [rax+rdx*8]
    0x2d35de3: mov    rdi,rbx
    0x2d35de6: call   1f53b00 <GameCore::Optional<GameCore::GameSummary::DataPoint>::IsValid() const@plt>
    0x2d35deb: test   al,al
    0x2d35ded: je     2d35e01
    0x2d35def: mov    rdi,rbx
    0x2d35df2: call   1e10060 <GameCore::Optional<GameCore::GameSummary::DataPoint>::Get()@plt>
    0x2d35df7: pop    rbx
    0x2d35df8: ret
    0x2d35df9: xor    eax,eax
    0x2d35dfb: pop    rbx
    0x2d35dfc: ret
    0x2d35dfd: xor    eax,eax
    0x2d35dff: pop    rbx
    0x2d35e00: ret
    0x2d35e01: xor    eax,eax
    0x2d35e03: pop    rbx
    0x2d35e04: ret
    */
    throw "TODO: reconstruct 0x2d35da0";
}
// XP2 pending 0x2d35e10
GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint *> > GameCore::GameSummary::Repository::FindDataPoint(const char * szDataPoint, int objectId) {
    /* XP2 assembly
    0x2d35e10: push   rbp
    0x2d35e11: push   r15
    0x2d35e13: push   r14
    0x2d35e15: push   r13
    0x2d35e17: push   r12
    0x2d35e19: push   rbx
    0x2d35e1a: sub    rsp,0x28
    0x2d35e1e: mov    QWORD PTR [rsp+0x20],rdx
    0x2d35e23: mov    r12,rsi
    0x2d35e26: mov    r14,rdi
    0x2d35e29: mov    DWORD PTR [rsp+0x1c],ecx
    0x2d35e2d: add    r12,0x70
    0x2d35e31: mov    rdi,r12
    0x2d35e34: call   1f8b9a0 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > >::begin()@plt>
    0x2d35e39: mov    r15,rax
    0x2d35e3c: mov    rbx,rdx
    0x2d35e3f: mov    rdi,r12
    0x2d35e42: call   1e7fd30 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > >::end()@plt>
    0x2d35e47: mov    r13,rdx
    0x2d35e4a: lea    rax,[rsp+0x1c]
    0x2d35e4f: mov    QWORD PTR [rsp+0x8],rax
    0x2d35e54: lea    rax,[rsp+0x20]
    0x2d35e59: mov    QWORD PTR [rsp+0x10],rax
    0x2d35e5e: cmp    rbx,r13
    0x2d35e61: je     2d35e9e
    0x2d35e63: lea    rbp,[rsp+0x8]
    0x2d35e68: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d35e70: mov    rdi,rbp
    0x2d35e73: mov    rsi,rbx
    0x2d35e76: call   2d370c0 <GameCore::GameSummary::Repository::FindDataPoint(char const*, int)::$_10::operator()(GameCore::Optional<GameCore::GameSummary::DataPoint> const&) const>
    0x2d35e7b: test   al,al
    0x2d35e7d: jne    2d35e9e
    0x2d35e7f: add    rbx,0x30
    0x2d35e83: mov    rax,rbx
    0x2d35e86: sub    rax,QWORD PTR [r15]
    0x2d35e89: cmp    rax,0xff0
    0x2d35e8f: jne    2d35e99
    0x2d35e91: mov    rbx,QWORD PTR [r15+0x8]
    0x2d35e95: add    r15,0x8
    0x2d35e99: cmp    r13,rbx
    0x2d35e9c: jne    2d35e70
    0x2d35e9e: mov    rdi,r12
    0x2d35ea1: call   1e7fd30 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > >::end()@plt>
    0x2d35ea6: cmp    rbx,rdx
    0x2d35ea9: je     2d35efe
    0x2d35eab: mov    rdi,r12
    0x2d35eae: call   1f8b9a0 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > >::begin()@plt>
    0x2d35eb3: cmp    rbx,rdx
    0x2d35eb6: je     2d35f16
    0x2d35eb8: mov    rcx,r15
    0x2d35ebb: sub    rcx,rax
    0x2d35ebe: shr    rcx,0x3
    0x2d35ec2: mov    rsi,rbx
    0x2d35ec5: sub    rsi,QWORD PTR [r15]
    0x2d35ec8: imul   ecx,ecx,0x55
    0x2d35ecb: shr    rsi,0x4
    0x2d35ecf: imul   esi,esi,0xaaaaaaab
    0x2d35ed5: add    esi,ecx
    0x2d35ed7: sub    rdx,QWORD PTR [rax]
    0x2d35eda: movabs rcx,0xd555555555555555
    0x2d35ee4: mov    rax,rdx
    0x2d35ee7: imul   rcx
    0x2d35eea: mov    rbp,rdx
    0x2d35eed: mov    rax,rbp
    0x2d35ef0: shr    rax,0x3f
    0x2d35ef4: shr    rbp,0x3
    0x2d35ef8: add    ebp,eax
    0x2d35efa: add    ebp,esi
    0x2d35efc: jmp    2d35f18
    0x2d35efe: mov    QWORD PTR [rsp+0x8],0x0
    0x2d35f07: lea    rsi,[rsp+0x8]
    0x2d35f0c: mov    rdi,r14
    0x2d35f0f: call   1ec92a0 <GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint*> >::Optional(decltype(nullptr) const&)@plt>
    0x2d35f14: jmp    2d35f36
    0x2d35f16: xor    ebp,ebp
    0x2d35f18: mov    rdi,rbx
    0x2d35f1b: call   1e10060 <GameCore::Optional<GameCore::GameSummary::DataPoint>::Get()@plt>
    0x2d35f20: mov    DWORD PTR [rsp+0x8],ebp
    0x2d35f24: mov    QWORD PTR [rsp+0x10],rax
    0x2d35f29: lea    rsi,[rsp+0x8]
    0x2d35f2e: mov    rdi,r14
    0x2d35f31: call   1f29c50 <GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint*> >::Optional(std::__1::pair<int, GameCore::GameSummary::DataPoint*> const&)@plt>
    0x2d35f36: mov    rax,r14
    0x2d35f39: add    rsp,0x28
    0x2d35f3d: pop    rbx
    0x2d35f3e: pop    r12
    0x2d35f40: pop    r13
    0x2d35f42: pop    r14
    0x2d35f44: pop    r15
    0x2d35f46: pop    rbp
    0x2d35f47: ret
    */
    throw "TODO: reconstruct 0x2d35e10";
}
// XP2 pending 0x2d35f50
GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint *> > GameCore::GameSummary::Repository::FindDataPoint(const char * szDataPoint, int objectId, const char * szType) {
    /* XP2 assembly
    0x2d35f50: push   rbp
    0x2d35f51: push   r15
    0x2d35f53: push   r14
    0x2d35f55: push   r13
    0x2d35f57: push   r12
    0x2d35f59: push   rbx
    0x2d35f5a: sub    rsp,0x48
    0x2d35f5e: mov    QWORD PTR [rsp+0x28],rdx
    0x2d35f63: mov    DWORD PTR [rsp+0x4],ecx
    0x2d35f67: mov    r15,rsi
    0x2d35f6a: mov    r14,rdi
    0x2d35f6d: mov    QWORD PTR [rsp+0x20],r8
    0x2d35f72: xorps  xmm0,xmm0
    0x2d35f75: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2d35f7a: mov    QWORD PTR [rsp+0x40],0x0
    0x2d35f83: test   r8,r8
    0x2d35f86: je     2d35f95
    0x2d35f88: lea    rdi,[rsp+0x30]
    0x2d35f8d: mov    rsi,r8
    0x2d35f90: call   1e85e70 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::assign(char const*)@plt>
    0x2d35f95: add    r15,0x70
    0x2d35f99: mov    rdi,r15
    0x2d35f9c: call   1f8b9a0 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > >::begin()@plt>
    0x2d35fa1: mov    r12,rax
    0x2d35fa4: mov    rbx,rdx
    0x2d35fa7: mov    rdi,r15
    0x2d35faa: call   1e7fd30 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > >::end()@plt>
    0x2d35faf: lea    rax,[rsp+0x4]
    0x2d35fb4: mov    QWORD PTR [rsp+0x8],rax
    0x2d35fb9: mov    r13,rdx
    0x2d35fbc: lea    rax,[rsp+0x28]
    0x2d35fc1: mov    QWORD PTR [rsp+0x10],rax
    0x2d35fc6: lea    rax,[rsp+0x20]
    0x2d35fcb: mov    QWORD PTR [rsp+0x18],rax
    0x2d35fd0: cmp    rbx,r13
    0x2d35fd3: je     2d36010
    0x2d35fd5: lea    rbp,[rsp+0x8]
    0x2d35fda: nop    WORD PTR [rax+rax*1+0x0]
    0x2d35fe0: mov    rdi,rbp
    0x2d35fe3: mov    rsi,rbx
    0x2d35fe6: call   2d37110 <GameCore::GameSummary::Repository::FindDataPoint(char const*, int, char const*)::$_11::operator()(GameCore::Optional<GameCore::GameSummary::DataPoint> const&) const>
    0x2d35feb: test   al,al
    0x2d35fed: jne    2d36010
    0x2d35fef: add    rbx,0x30
    0x2d35ff3: mov    rax,rbx
    0x2d35ff6: sub    rax,QWORD PTR [r12]
    0x2d35ffa: cmp    rax,0xff0
    0x2d36000: jne    2d3600b
    0x2d36002: mov    rbx,QWORD PTR [r12+0x8]
    0x2d36007: add    r12,0x8
    0x2d3600b: cmp    r13,rbx
    0x2d3600e: jne    2d35fe0
    0x2d36010: mov    rdi,r15
    0x2d36013: call   1e7fd30 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > >::end()@plt>
    0x2d36018: cmp    rbx,rdx
    0x2d3601b: je     2d36071
    0x2d3601d: mov    rdi,r15
    0x2d36020: call   1f8b9a0 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > >::begin()@plt>
    0x2d36025: cmp    rbx,rdx
    0x2d36028: je     2d36089
    0x2d3602a: mov    rcx,r12
    0x2d3602d: sub    rcx,rax
    0x2d36030: shr    rcx,0x3
    0x2d36034: mov    rsi,rbx
    0x2d36037: sub    rsi,QWORD PTR [r12]
    0x2d3603b: imul   ecx,ecx,0x55
    0x2d3603e: shr    rsi,0x4
    0x2d36042: imul   esi,esi,0xaaaaaaab
    0x2d36048: add    esi,ecx
    0x2d3604a: sub    rdx,QWORD PTR [rax]
    0x2d3604d: movabs rcx,0xd555555555555555
    0x2d36057: mov    rax,rdx
    0x2d3605a: imul   rcx
    0x2d3605d: mov    rbp,rdx
    0x2d36060: mov    rax,rbp
    0x2d36063: shr    rax,0x3f
    0x2d36067: shr    rbp,0x3
    0x2d3606b: add    ebp,eax
    0x2d3606d: add    ebp,esi
    0x2d3606f: jmp    2d3608b
    0x2d36071: mov    QWORD PTR [rsp+0x8],0x0
    0x2d3607a: lea    rsi,[rsp+0x8]
    0x2d3607f: mov    rdi,r14
    0x2d36082: call   1ec92a0 <GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint*> >::Optional(decltype(nullptr) const&)@plt>
    0x2d36087: jmp    2d360a9
    0x2d36089: xor    ebp,ebp
    0x2d3608b: mov    rdi,rbx
    0x2d3608e: call   1e10060 <GameCore::Optional<GameCore::GameSummary::DataPoint>::Get()@plt>
    0x2d36093: mov    DWORD PTR [rsp+0x8],ebp
    0x2d36097: mov    QWORD PTR [rsp+0x10],rax
    0x2d3609c: lea    rsi,[rsp+0x8]
    0x2d360a1: mov    rdi,r14
    0x2d360a4: call   1f29c50 <GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint*> >::Optional(std::__1::pair<int, GameCore::GameSummary::DataPoint*> const&)@plt>
    0x2d360a9: lea    rdi,[rsp+0x30]
    0x2d360ae: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2d360b3: mov    rax,r14
    0x2d360b6: add    rsp,0x48
    0x2d360ba: pop    rbx
    0x2d360bb: pop    r12
    0x2d360bd: pop    r13
    0x2d360bf: pop    r14
    0x2d360c1: pop    r15
    0x2d360c3: pop    rbp
    0x2d360c4: ret
    0x2d360c5: jmp    2d360c9
    0x2d360c7: jmp    2d360c9
    0x2d360c9: mov    rbx,rax
    0x2d360cc: lea    rdi,[rsp+0x30]
    0x2d360d1: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2d360d6: mov    rdi,rbx
    0x2d360d9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d35f50";
}
// XP2 pending 0x2d360e0
std::__1::pair<int, GameCore::GameSummary::DataPoint *> GameCore::GameSummary::Repository::GetOrCreateDataPoint(const char * szDataPoint, int objectId) {
    /* XP2 assembly
    0x2d360e0: push   rbp
    0x2d360e1: push   r15
    0x2d360e3: push   r14
    0x2d360e5: push   rbx
    0x2d360e6: sub    rsp,0x78
    0x2d360ea: mov    r14d,edx
    0x2d360ed: mov    rbp,rsi
    0x2d360f0: mov    rbx,rdi
    0x2d360f3: lea    r15,[rsp+0x30]
    0x2d360f8: mov    rdi,r15
    0x2d360fb: mov    rsi,rbx
    0x2d360fe: mov    rdx,rbp
    0x2d36101: mov    ecx,r14d
    0x2d36104: call   1e52240 <GameCore::GameSummary::Repository::FindDataPoint(char const*, int)@plt>
    0x2d36109: mov    rdi,r15
    0x2d3610c: call   1f1ef20 <GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint*> >::IsValid() const@plt>
    0x2d36111: test   al,al
    0x2d36113: je     2d3612a
    0x2d36115: lea    rdi,[rsp+0x30]
    0x2d3611a: call   1f59d80 <GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint*> >::Get()@plt>
    0x2d3611f: mov    ebp,DWORD PTR [rax]
    0x2d36121: mov    rdx,QWORD PTR [rax+0x8]
    0x2d36125: jmp    2d361be
    0x2d3612a: lea    r15,[rsp+0x8]
    0x2d3612f: mov    rdi,r15
    0x2d36132: call   1f1e240 <GameCore::GameSummary::DataPoint::DataPoint()@plt>
    0x2d36137: mov    rdi,rbx
    0x2d3613a: mov    rsi,rbp
    0x2d3613d: call   1f94fb0 <GameCore::GameSummary::Repository::PoolString(char const*)@plt>
    0x2d36142: mov    QWORD PTR [rsp+0x8],rax
    0x2d36147: mov    DWORD PTR [rsp+0x10],r14d
    0x2d3614c: mov    DWORD PTR [rsp+0x14],0x0
    0x2d36154: lea    rbp,[rbx+0x70]
    0x2d36158: lea    r14,[rsp+0x48]
    0x2d3615d: mov    rdi,r14
    0x2d36160: mov    rsi,r15
    0x2d36163: call   1edf520 <GameCore::Optional<GameCore::GameSummary::DataPoint>::Optional(GameCore::GameSummary::DataPoint const&)@plt>
    0x2d36168: mov    rdi,rbp
    0x2d3616b: mov    rsi,r14
    0x2d3616e: call   1e15740 <std::__1::deque<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > >::push_back(GameCore::Optional<GameCore::GameSummary::DataPoint>&&)@plt>
    0x2d36173: mov    rax,QWORD PTR [rbx+0x98]
    0x2d3617a: lea    ebp,[rax-0x1]
    0x2d3617d: mov    rcx,QWORD PTR [rbx+0x90]
    0x2d36184: add    rcx,rax
    0x2d36187: add    rcx,0xffffffffffffffff
    0x2d3618b: movabs rdx,0xc0c0c0c0c0c0c0c1
    0x2d36195: mov    rax,rcx
    0x2d36198: mul    rdx
    0x2d3619b: mov    rax,QWORD PTR [rbx+0x78]
    0x2d3619f: shr    rdx,0x6
    0x2d361a3: imul   rsi,rdx,0x55
    0x2d361a7: sub    rcx,rsi
    0x2d361aa: lea    rdi,[rcx+rcx*2]
    0x2d361ae: shl    rdi,0x4
    0x2d361b2: add    rdi,QWORD PTR [rax+rdx*8]
    0x2d361b6: call   1e10060 <GameCore::Optional<GameCore::GameSummary::DataPoint>::Get()@plt>
    0x2d361bb: mov    rdx,rax
    0x2d361be: mov    eax,ebp
    0x2d361c0: add    rsp,0x78
    0x2d361c4: pop    rbx
    0x2d361c5: pop    r14
    0x2d361c7: pop    r15
    0x2d361c9: pop    rbp
    0x2d361ca: ret
    */
    throw "TODO: reconstruct 0x2d360e0";
}
// XP2 pending 0x2d361d0
std::__1::pair<int, GameCore::GameSummary::DataPoint *> GameCore::GameSummary::Repository::GetOrCreateDataPoint(const char * szDataPoint, int objectId, const char * szType) {
    /* XP2 assembly
    0x2d361d0: push   rbp
    0x2d361d1: push   r15
    0x2d361d3: push   r14
    0x2d361d5: push   r12
    0x2d361d7: push   rbx
    0x2d361d8: sub    rsp,0x70
    0x2d361dc: mov    r14,rcx
    0x2d361df: mov    r15d,edx
    0x2d361e2: mov    rbp,rsi
    0x2d361e5: mov    rbx,rdi
    0x2d361e8: lea    r12,[rsp+0x28]
    0x2d361ed: mov    rdi,r12
    0x2d361f0: mov    rsi,rbx
    0x2d361f3: mov    rdx,rbp
    0x2d361f6: mov    ecx,r15d
    0x2d361f9: mov    r8,r14
    0x2d361fc: call   1eb6ca0 <GameCore::GameSummary::Repository::FindDataPoint(char const*, int, char const*)@plt>
    0x2d36201: mov    rdi,r12
    0x2d36204: call   1f1ef20 <GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint*> >::IsValid() const@plt>
    0x2d36209: test   al,al
    0x2d3620b: je     2d36222
    0x2d3620d: lea    rdi,[rsp+0x28]
    0x2d36212: call   1f59d80 <GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint*> >::Get()@plt>
    0x2d36217: mov    ebp,DWORD PTR [rax]
    0x2d36219: mov    rdx,QWORD PTR [rax+0x8]
    0x2d3621d: jmp    2d362c3
    0x2d36222: mov    r12,rsp
    0x2d36225: mov    rdi,r12
    0x2d36228: call   1f1e240 <GameCore::GameSummary::DataPoint::DataPoint()@plt>
    0x2d3622d: mov    rdi,rbx
    0x2d36230: mov    rsi,rbp
    0x2d36233: call   1f94fb0 <GameCore::GameSummary::Repository::PoolString(char const*)@plt>
    0x2d36238: mov    QWORD PTR [rsp],rax
    0x2d3623c: mov    DWORD PTR [rsp+0x8],r15d
    0x2d36241: mov    DWORD PTR [rsp+0xc],0x0
    0x2d36249: mov    rdi,rbx
    0x2d3624c: mov    rsi,r14
    0x2d3624f: call   1f94fb0 <GameCore::GameSummary::Repository::PoolString(char const*)@plt>
    0x2d36254: mov    QWORD PTR [rsp+0x20],rax
    0x2d36259: lea    rbp,[rbx+0x70]
    0x2d3625d: lea    r14,[rsp+0x40]
    0x2d36262: mov    rdi,r14
    0x2d36265: mov    rsi,r12
    0x2d36268: call   1edf520 <GameCore::Optional<GameCore::GameSummary::DataPoint>::Optional(GameCore::GameSummary::DataPoint const&)@plt>
    0x2d3626d: mov    rdi,rbp
    0x2d36270: mov    rsi,r14
    0x2d36273: call   1e15740 <std::__1::deque<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > >::push_back(GameCore::Optional<GameCore::GameSummary::DataPoint>&&)@plt>
    0x2d36278: mov    rax,QWORD PTR [rbx+0x98]
    0x2d3627f: lea    ebp,[rax-0x1]
    0x2d36282: mov    rcx,QWORD PTR [rbx+0x90]
    0x2d36289: add    rcx,rax
    0x2d3628c: add    rcx,0xffffffffffffffff
    0x2d36290: movabs rdx,0xc0c0c0c0c0c0c0c1
    0x2d3629a: mov    rax,rcx
    0x2d3629d: mul    rdx
    0x2d362a0: mov    rax,QWORD PTR [rbx+0x78]
    0x2d362a4: shr    rdx,0x6
    0x2d362a8: imul   rsi,rdx,0x55
    0x2d362ac: sub    rcx,rsi
    0x2d362af: lea    rdi,[rcx+rcx*2]
    0x2d362b3: shl    rdi,0x4
    0x2d362b7: add    rdi,QWORD PTR [rax+rdx*8]
    0x2d362bb: call   1e10060 <GameCore::Optional<GameCore::GameSummary::DataPoint>::Get()@plt>
    0x2d362c0: mov    rdx,rax
    0x2d362c3: mov    eax,ebp
    0x2d362c5: add    rsp,0x70
    0x2d362c9: pop    rbx
    0x2d362ca: pop    r12
    0x2d362cc: pop    r14
    0x2d362ce: pop    r15
    0x2d362d0: pop    rbp
    0x2d362d1: ret
    */
    throw "TODO: reconstruct 0x2d361d0";
}
// XP2 pending 0x2d362e0
void GameCore::GameSummary::Repository::SetDataPoint(const char * szDataPoint, int objectId, const char * szType, int value) {
    /* XP2 assembly
    0x2d362e0: push   rax
    0x2d362e1: mov    DWORD PTR [rsp+0x4],r8d
    0x2d362e6: call   1f40e70 <GameCore::GameSummary::Repository::GetOrCreateDataPoint(char const*, int, char const*)@plt>
    0x2d362eb: lea    rdi,[rdx+0x10]
    0x2d362ef: lea    rsi,[rsp+0x4]
    0x2d362f4: call   1e43350 <GameCore::Optional<int>::operator=(int const&)@plt>
    0x2d362f9: pop    rax
    0x2d362fa: ret
    */
    throw "TODO: reconstruct 0x2d362e0";
}
// XP2 pending 0x2d36300
void GameCore::GameSummary::Repository::SetDataPoint(const char * szDataPoint, int objectId, int value) {
    /* XP2 assembly
    0x2d36300: push   rax
    0x2d36301: mov    DWORD PTR [rsp+0x4],ecx
    0x2d36305: xor    ecx,ecx
    0x2d36307: call   1f40e70 <GameCore::GameSummary::Repository::GetOrCreateDataPoint(char const*, int, char const*)@plt>
    0x2d3630c: lea    rdi,[rdx+0x10]
    0x2d36310: lea    rsi,[rsp+0x4]
    0x2d36315: call   1e43350 <GameCore::Optional<int>::operator=(int const&)@plt>
    0x2d3631a: pop    rax
    0x2d3631b: ret
    */
    throw "TODO: reconstruct 0x2d36300";
}
// XP2 pending 0x2d36320
void GameCore::GameSummary::Repository::SetDataPoint(const char * szDataPoint, const char * szType, int value) {
    /* XP2 assembly
    0x2d36320: push   rax
    0x2d36321: mov    rax,rdx
    0x2d36324: mov    DWORD PTR [rsp+0x4],ecx
    0x2d36328: xor    edx,edx
    0x2d3632a: mov    rcx,rax
    0x2d3632d: call   1f40e70 <GameCore::GameSummary::Repository::GetOrCreateDataPoint(char const*, int, char const*)@plt>
    0x2d36332: lea    rdi,[rdx+0x10]
    0x2d36336: lea    rsi,[rsp+0x4]
    0x2d3633b: call   1e43350 <GameCore::Optional<int>::operator=(int const&)@plt>
    0x2d36340: pop    rax
    0x2d36341: ret
    */
    throw "TODO: reconstruct 0x2d36320";
}
// XP2 pending 0x2d36350
void GameCore::GameSummary::Repository::SetDataPoint(const char * szDataPoint, int value) {
    /* XP2 assembly
    0x2d36350: push   rax
    0x2d36351: mov    DWORD PTR [rsp+0x4],edx
    0x2d36355: xor    edx,edx
    0x2d36357: call   1e40ed0 <GameCore::GameSummary::Repository::GetOrCreateDataPoint(char const*, int)@plt>
    0x2d3635c: lea    rdi,[rdx+0x10]
    0x2d36360: lea    rsi,[rsp+0x4]
    0x2d36365: call   1e43350 <GameCore::Optional<int>::operator=(int const&)@plt>
    0x2d3636a: pop    rax
    0x2d3636b: ret
    */
    throw "TODO: reconstruct 0x2d36350";
}
// XP2 pending 0x2d36370
void GameCore::GameSummary::Repository::SetDataPoint(const char * szDataPoint, int objectId, const char * szType, const char * szValue) {
    /* XP2 assembly
    0x2d36370: push   r15
    0x2d36372: push   r14
    0x2d36374: push   rbx
    0x2d36375: mov    r14,r8
    0x2d36378: mov    rbx,rdi
    0x2d3637b: call   1f40e70 <GameCore::GameSummary::Repository::GetOrCreateDataPoint(char const*, int, char const*)@plt>
    0x2d36380: mov    r15,rdx
    0x2d36383: mov    rdi,rbx
    0x2d36386: mov    rsi,r14
    0x2d36389: call   1f94fb0 <GameCore::GameSummary::Repository::PoolString(char const*)@plt>
    0x2d3638e: mov    QWORD PTR [r15+0x18],rax
    0x2d36392: pop    rbx
    0x2d36393: pop    r14
    0x2d36395: pop    r15
    0x2d36397: ret
    */
    throw "TODO: reconstruct 0x2d36370";
}
// XP2 pending 0x2d363a0
void GameCore::GameSummary::Repository::SetDataPoint(const char * szDataPoint, int objectId, const char * szValue) {
    /* XP2 assembly
    0x2d363a0: push   r15
    0x2d363a2: push   r14
    0x2d363a4: push   rbx
    0x2d363a5: mov    r14,rcx
    0x2d363a8: mov    rbx,rdi
    0x2d363ab: call   1e40ed0 <GameCore::GameSummary::Repository::GetOrCreateDataPoint(char const*, int)@plt>
    0x2d363b0: mov    r15,rdx
    0x2d363b3: mov    rdi,rbx
    0x2d363b6: mov    rsi,r14
    0x2d363b9: call   1f94fb0 <GameCore::GameSummary::Repository::PoolString(char const*)@plt>
    0x2d363be: mov    QWORD PTR [r15+0x18],rax
    0x2d363c2: pop    rbx
    0x2d363c3: pop    r14
    0x2d363c5: pop    r15
    0x2d363c7: ret
    */
    throw "TODO: reconstruct 0x2d363a0";
}
// XP2 pending 0x2d363d0
void GameCore::GameSummary::Repository::SetDataPoint(const char * szDataPoint, const char * szType, const char * szValue) {
    /* XP2 assembly
    0x2d363d0: push   r15
    0x2d363d2: push   r14
    0x2d363d4: push   rbx
    0x2d363d5: mov    r14,rcx
    0x2d363d8: mov    rax,rdx
    0x2d363db: mov    rbx,rdi
    0x2d363de: xor    edx,edx
    0x2d363e0: mov    rcx,rax
    0x2d363e3: call   1f40e70 <GameCore::GameSummary::Repository::GetOrCreateDataPoint(char const*, int, char const*)@plt>
    0x2d363e8: mov    r15,rdx
    0x2d363eb: mov    rdi,rbx
    0x2d363ee: mov    rsi,r14
    0x2d363f1: call   1f94fb0 <GameCore::GameSummary::Repository::PoolString(char const*)@plt>
    0x2d363f6: mov    QWORD PTR [r15+0x18],rax
    0x2d363fa: pop    rbx
    0x2d363fb: pop    r14
    0x2d363fd: pop    r15
    0x2d363ff: ret
    */
    throw "TODO: reconstruct 0x2d363d0";
}
// XP2 pending 0x2d36400
void GameCore::GameSummary::Repository::SetDataPoint(const char * szDataPoint, const char * szValue) {
    /* XP2 assembly
    0x2d36400: push   r15
    0x2d36402: push   r14
    0x2d36404: push   rbx
    0x2d36405: mov    r14,rdx
    0x2d36408: mov    rbx,rdi
    0x2d3640b: xor    edx,edx
    0x2d3640d: call   1e40ed0 <GameCore::GameSummary::Repository::GetOrCreateDataPoint(char const*, int)@plt>
    0x2d36412: mov    r15,rdx
    0x2d36415: mov    rdi,rbx
    0x2d36418: mov    rsi,r14
    0x2d3641b: call   1f94fb0 <GameCore::GameSummary::Repository::PoolString(char const*)@plt>
    0x2d36420: mov    QWORD PTR [r15+0x18],rax
    0x2d36424: pop    rbx
    0x2d36425: pop    r14
    0x2d36427: pop    r15
    0x2d36429: ret
    */
    throw "TODO: reconstruct 0x2d36400";
}
// XP2 pending 0x2d36430
const std::__1::deque<GameCore::Optional<GameCore::GameSummary::DataSet>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataSet> > > & GameCore::GameSummary::Repository::GetDataSets() const {
    /* XP2 assembly
    0x2d36430: lea    rax,[rdi+0xa0]
    0x2d36437: ret
    */
    throw "TODO: reconstruct 0x2d36430";
}
// XP2 pending 0x2d36440
GameCore::GameSummary::DataSet * GameCore::GameSummary::Repository::GetDataSet(int lookupId) {
    /* XP2 assembly
    0x2d36440: push   rbx
    0x2d36441: test   esi,esi
    0x2d36443: js     2d3649c
    0x2d36445: movsxd rcx,esi
    0x2d36448: cmp    QWORD PTR [rdi+0xc8],rcx
    0x2d3644f: jbe    2d364a0
    0x2d36451: add    rcx,QWORD PTR [rdi+0xc0]
    0x2d36458: movabs rdx,0xa0a0a0a0a0a0a0a1
    0x2d36462: mov    rax,rcx
    0x2d36465: mul    rdx
    0x2d36468: mov    rax,QWORD PTR [rdi+0xa8]
    0x2d3646f: shr    rdx,0x5
    0x2d36473: imul   rsi,rdx,0x33
    0x2d36477: sub    rcx,rsi
    0x2d3647a: lea    rbx,[rcx+rcx*4]
    0x2d3647e: shl    rbx,0x4
    0x2d36482: add    rbx,QWORD PTR [rax+rdx*8]
    0x2d36486: mov    rdi,rbx
    0x2d36489: call   1ebab70 <GameCore::Optional<GameCore::GameSummary::DataSet>::IsValid() const@plt>
    0x2d3648e: test   al,al
    0x2d36490: je     2d364a4
    0x2d36492: mov    rdi,rbx
    0x2d36495: call   1e36ff0 <GameCore::Optional<GameCore::GameSummary::DataSet>::Get()@plt>
    0x2d3649a: pop    rbx
    0x2d3649b: ret
    0x2d3649c: xor    eax,eax
    0x2d3649e: pop    rbx
    0x2d3649f: ret
    0x2d364a0: xor    eax,eax
    0x2d364a2: pop    rbx
    0x2d364a3: ret
    0x2d364a4: xor    eax,eax
    0x2d364a6: pop    rbx
    0x2d364a7: ret
    */
    throw "TODO: reconstruct 0x2d36440";
}
// XP2 pending 0x2d364b0
GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataSet *> > GameCore::GameSummary::Repository::FindDataSet(const char * szDataSet, int objectId, const char * szType) {
    /* XP2 assembly
    0x2d364b0: push   rbp
    0x2d364b1: push   r15
    0x2d364b3: push   r14
    0x2d364b5: push   r13
    0x2d364b7: push   r12
    0x2d364b9: push   rbx
    0x2d364ba: sub    rsp,0x38
    0x2d364be: mov    QWORD PTR [rsp+0x30],rdx
    0x2d364c3: mov    DWORD PTR [rsp+0xc],ecx
    0x2d364c7: mov    r12,rsi
    0x2d364ca: mov    r14,rdi
    0x2d364cd: mov    QWORD PTR [rsp+0x28],r8
    0x2d364d2: add    r12,0xa0
    0x2d364d9: mov    rdi,r12
    0x2d364dc: call   1ea90e0 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataSet>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataSet> > >::begin()@plt>
    0x2d364e1: mov    r15,rax
    0x2d364e4: mov    rbx,rdx
    0x2d364e7: mov    rdi,r12
    0x2d364ea: call   1ee0840 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataSet>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataSet> > >::end()@plt>
    0x2d364ef: lea    rax,[rsp+0xc]
    0x2d364f4: mov    QWORD PTR [rsp+0x10],rax
    0x2d364f9: mov    r13,rdx
    0x2d364fc: lea    rax,[rsp+0x30]
    0x2d36501: mov    QWORD PTR [rsp+0x18],rax
    0x2d36506: lea    rax,[rsp+0x28]
    0x2d3650b: mov    QWORD PTR [rsp+0x20],rax
    0x2d36510: cmp    rbx,r13
    0x2d36513: je     2d3654e
    0x2d36515: lea    rbp,[rsp+0x10]
    0x2d3651a: nop    WORD PTR [rax+rax*1+0x0]
    0x2d36520: mov    rdi,rbp
    0x2d36523: mov    rsi,rbx
    0x2d36526: call   2d37180 <GameCore::GameSummary::Repository::FindDataSet(char const*, int, char const*)::$_12::operator()(GameCore::Optional<GameCore::GameSummary::DataSet> const&) const>
    0x2d3652b: test   al,al
    0x2d3652d: jne    2d3654e
    0x2d3652f: add    rbx,0x50
    0x2d36533: mov    rax,rbx
    0x2d36536: sub    rax,QWORD PTR [r15]
    0x2d36539: cmp    rax,0xff0
    0x2d3653f: jne    2d36549
    0x2d36541: mov    rbx,QWORD PTR [r15+0x8]
    0x2d36545: add    r15,0x8
    0x2d36549: cmp    r13,rbx
    0x2d3654c: jne    2d36520
    0x2d3654e: mov    rdi,r12
    0x2d36551: call   1ee0840 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataSet>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataSet> > >::end()@plt>
    0x2d36556: cmp    rbx,rdx
    0x2d36559: je     2d365ae
    0x2d3655b: mov    rdi,r12
    0x2d3655e: call   1ea90e0 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataSet>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataSet> > >::begin()@plt>
    0x2d36563: cmp    rbx,rdx
    0x2d36566: je     2d365c6
    0x2d36568: mov    rcx,r15
    0x2d3656b: sub    rcx,rax
    0x2d3656e: shr    rcx,0x3
    0x2d36572: mov    rsi,rbx
    0x2d36575: sub    rsi,QWORD PTR [r15]
    0x2d36578: imul   ecx,ecx,0x33
    0x2d3657b: shr    rsi,0x4
    0x2d3657f: imul   esi,esi,0xcccccccd
    0x2d36585: add    esi,ecx
    0x2d36587: sub    rdx,QWORD PTR [rax]
    0x2d3658a: movabs rcx,0x9999999999999999
    0x2d36594: mov    rax,rdx
    0x2d36597: imul   rcx
    0x2d3659a: mov    rbp,rdx
    0x2d3659d: mov    rax,rbp
    0x2d365a0: shr    rax,0x3f
    0x2d365a4: shr    rbp,0x5
    0x2d365a8: add    ebp,eax
    0x2d365aa: add    ebp,esi
    0x2d365ac: jmp    2d365c8
    0x2d365ae: mov    QWORD PTR [rsp+0x10],0x0
    0x2d365b7: lea    rsi,[rsp+0x10]
    0x2d365bc: mov    rdi,r14
    0x2d365bf: call   1e4e6c0 <GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataSet*> >::Optional(decltype(nullptr) const&)@plt>
    0x2d365c4: jmp    2d365e6
    0x2d365c6: xor    ebp,ebp
    0x2d365c8: mov    rdi,rbx
    0x2d365cb: call   1e36ff0 <GameCore::Optional<GameCore::GameSummary::DataSet>::Get()@plt>
    0x2d365d0: mov    DWORD PTR [rsp+0x10],ebp
    0x2d365d4: mov    QWORD PTR [rsp+0x18],rax
    0x2d365d9: lea    rsi,[rsp+0x10]
    0x2d365de: mov    rdi,r14
    0x2d365e1: call   1ed79a0 <GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataSet*> >::Optional(std::__1::pair<int, GameCore::GameSummary::DataSet*> const&)@plt>
    0x2d365e6: mov    rax,r14
    0x2d365e9: add    rsp,0x38
    0x2d365ed: pop    rbx
    0x2d365ee: pop    r12
    0x2d365f0: pop    r13
    0x2d365f2: pop    r14
    0x2d365f4: pop    r15
    0x2d365f6: pop    rbp
    0x2d365f7: ret
    */
    throw "TODO: reconstruct 0x2d364b0";
}
// XP2 pending 0x2d36600
std::__1::pair<int, GameCore::GameSummary::DataSet *> GameCore::GameSummary::Repository::GetOrCreateDataSet(const char * szDataSet, int objectId, const char * szType) {
    /* XP2 assembly
    0x2d36600: push   rbp
    0x2d36601: push   r15
    0x2d36603: push   r14
    0x2d36605: push   r12
    0x2d36607: push   rbx
    0x2d36608: sub    rsp,0xb0
    0x2d3660f: mov    r14,rcx
    0x2d36612: mov    r15d,edx
    0x2d36615: mov    rbp,rsi
    0x2d36618: mov    rbx,rdi
    0x2d3661b: lea    r12,[rsp+0x48]
    0x2d36620: mov    rdi,r12
    0x2d36623: mov    rsi,rbx
    0x2d36626: mov    rdx,rbp
    0x2d36629: mov    ecx,r15d
    0x2d3662c: mov    r8,r14
    0x2d3662f: call   1e00360 <GameCore::GameSummary::Repository::FindDataSet(char const*, int, char const*)@plt>
    0x2d36634: mov    rdi,r12
    0x2d36637: call   1e5e550 <GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataSet*> >::IsValid() const@plt>
    0x2d3663c: test   al,al
    0x2d3663e: je     2d36655
    0x2d36640: lea    rdi,[rsp+0x48]
    0x2d36645: call   1f59080 <GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataSet*> >::Get()@plt>
    0x2d3664a: mov    ebp,DWORD PTR [rax]
    0x2d3664c: mov    rbx,QWORD PTR [rax+0x8]
    0x2d36650: jmp    2d366ff
    0x2d36655: mov    rdi,rsp
    0x2d36658: call   1f50b70 <GameCore::GameSummary::DataSet::DataSet()@plt>
    0x2d3665d: mov    rdi,rbx
    0x2d36660: mov    rsi,rbp
    0x2d36663: call   1f94fb0 <GameCore::GameSummary::Repository::PoolString(char const*)@plt>
    0x2d36668: mov    QWORD PTR [rsp],rax
    0x2d3666c: mov    DWORD PTR [rsp+0x8],r15d
    0x2d36671: mov    rdi,rbx
    0x2d36674: mov    rsi,r14
    0x2d36677: call   1f94fb0 <GameCore::GameSummary::Repository::PoolString(char const*)@plt>
    0x2d3667c: mov    QWORD PTR [rsp+0x10],rax
    0x2d36681: lea    rdi,[rsp+0x60]
    0x2d36686: mov    rsi,rsp
    0x2d36689: call   1e8ccf0 <GameCore::Optional<GameCore::GameSummary::DataSet>::Optional(GameCore::GameSummary::DataSet const&)@plt>
    0x2d3668e: lea    rdi,[rbx+0xa0]
    0x2d36695: lea    rsi,[rsp+0x60]
    0x2d3669a: call   1f3d560 <std::__1::deque<GameCore::Optional<GameCore::GameSummary::DataSet>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataSet> > >::push_back(GameCore::Optional<GameCore::GameSummary::DataSet>&&)@plt>
    0x2d3669f: lea    rdi,[rsp+0x60]
    0x2d366a4: call   1e60770 <GameCore::Optional<GameCore::GameSummary::DataSet>::~Optional()@plt>
    0x2d366a9: mov    rax,QWORD PTR [rbx+0xc8]
    0x2d366b0: lea    ebp,[rax-0x1]
    0x2d366b3: mov    rcx,QWORD PTR [rbx+0xc0]
    0x2d366ba: add    rcx,rax
    0x2d366bd: add    rcx,0xffffffffffffffff
    0x2d366c1: movabs rdx,0xa0a0a0a0a0a0a0a1
    0x2d366cb: mov    rax,rcx
    0x2d366ce: mul    rdx
    0x2d366d1: mov    rax,QWORD PTR [rbx+0xa8]
    0x2d366d8: shr    rdx,0x5
    0x2d366dc: imul   rsi,rdx,0x33
    0x2d366e0: sub    rcx,rsi
    0x2d366e3: lea    rdi,[rcx+rcx*4]
    0x2d366e7: shl    rdi,0x4
    0x2d366eb: add    rdi,QWORD PTR [rax+rdx*8]
    0x2d366ef: call   1e36ff0 <GameCore::Optional<GameCore::GameSummary::DataSet>::Get()@plt>
    0x2d366f4: mov    rbx,rax
    0x2d366f7: mov    rdi,rsp
    0x2d366fa: call   1f1bc70 <GameCore::GameSummary::DataSet::~DataSet()@plt>
    0x2d366ff: mov    eax,ebp
    0x2d36701: mov    rdx,rbx
    0x2d36704: add    rsp,0xb0
    0x2d3670b: pop    rbx
    0x2d3670c: pop    r12
    0x2d3670e: pop    r14
    0x2d36710: pop    r15
    0x2d36712: pop    rbp
    0x2d36713: ret
    0x2d36714: mov    rbx,rax
    0x2d36717: lea    rdi,[rsp+0x60]
    0x2d3671c: call   1e60770 <GameCore::Optional<GameCore::GameSummary::DataSet>::~Optional()@plt>
    0x2d36721: jmp    2d3672a
    0x2d36723: jmp    2d36727
    0x2d36725: jmp    2d36727
    0x2d36727: mov    rbx,rax
    0x2d3672a: mov    rdi,rsp
    0x2d3672d: call   1f1bc70 <GameCore::GameSummary::DataSet::~DataSet()@plt>
    0x2d36732: mov    rdi,rbx
    0x2d36735: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d36600";
}
// XP2 pending 0x2d36740
bool GameCore::GameSummary::Repository::GetDataSetValue(int lookupId, int x, int & y) {
    /* XP2 assembly
    0x2d36740: push   rbp
    0x2d36741: push   rbx
    0x2d36742: push   rax
    0x2d36743: mov    rbx,rcx
    0x2d36746: mov    ebp,edx
    0x2d36748: call   1fa2070 <GameCore::GameSummary::Repository::GetDataSet(int)@plt>
    0x2d3674d: test   rax,rax
    0x2d36750: je     2d36765
    0x2d36752: mov    rdi,rax
    0x2d36755: mov    esi,ebp
    0x2d36757: mov    rdx,rbx
    0x2d3675a: add    rsp,0x8
    0x2d3675e: pop    rbx
    0x2d3675f: pop    rbp
    0x2d36760: jmp    1f072c0 <GameCore::GameSummary::DataSet::GetValue(int, int&) const@plt>
    0x2d36765: xor    eax,eax
    0x2d36767: add    rsp,0x8
    0x2d3676b: pop    rbx
    0x2d3676c: pop    rbp
    0x2d3676d: ret
    */
    throw "TODO: reconstruct 0x2d36740";
}
// XP2 pending 0x2d36770
bool GameCore::GameSummary::Repository::SetDataSetValue(int lookupId, int x, int y) {
    /* XP2 assembly
    0x2d36770: push   rbp
    0x2d36771: push   rbx
    0x2d36772: push   rax
    0x2d36773: mov    ebx,ecx
    0x2d36775: mov    ebp,edx
    0x2d36777: call   1fa2070 <GameCore::GameSummary::Repository::GetDataSet(int)@plt>
    0x2d3677c: test   rax,rax
    0x2d3677f: je     2d36791
    0x2d36781: mov    rdi,rax
    0x2d36784: mov    esi,ebp
    0x2d36786: mov    edx,ebx
    0x2d36788: call   1f770b0 <GameCore::GameSummary::DataSet::SetValue(int, int)@plt>
    0x2d3678d: mov    al,0x1
    0x2d3678f: jmp    2d36793
    0x2d36791: xor    eax,eax
    0x2d36793: add    rsp,0x8
    0x2d36797: pop    rbx
    0x2d36798: pop    rbp
    0x2d36799: ret
    */
    throw "TODO: reconstruct 0x2d36770";
}
// XP2 pending 0x2d367a0
bool GameCore::GameSummary::Repository::AdjustDataSetValue(int lookupId, int x, int y_delta) {
    /* XP2 assembly
    0x2d367a0: push   rbp
    0x2d367a1: push   rbx
    0x2d367a2: push   rax
    0x2d367a3: mov    ebx,ecx
    0x2d367a5: mov    ebp,edx
    0x2d367a7: call   1fa2070 <GameCore::GameSummary::Repository::GetDataSet(int)@plt>
    0x2d367ac: test   rax,rax
    0x2d367af: je     2d367c1
    0x2d367b1: mov    rdi,rax
    0x2d367b4: mov    esi,ebp
    0x2d367b6: mov    edx,ebx
    0x2d367b8: call   1e9eb90 <GameCore::GameSummary::DataSet::AdjustValue(int, int)@plt>
    0x2d367bd: mov    al,0x1
    0x2d367bf: jmp    2d367c3
    0x2d367c1: xor    eax,eax
    0x2d367c3: add    rsp,0x8
    0x2d367c7: pop    rbx
    0x2d367c8: pop    rbp
    0x2d367c9: ret
    */
    throw "TODO: reconstruct 0x2d367a0";
}
// XP2 pending 0x2d367d0
bool GameCore::GameSummary::Repository::AdjustDataSetValue(int lookupId, int x, int y_delta, int & y) {
    /* XP2 assembly
    0x2d367d0: push   rbp
    0x2d367d1: push   r14
    0x2d367d3: push   rbx
    0x2d367d4: mov    r14,r8
    0x2d367d7: mov    ebp,ecx
    0x2d367d9: mov    ebx,edx
    0x2d367db: call   1fa2070 <GameCore::GameSummary::Repository::GetDataSet(int)@plt>
    0x2d367e0: test   rax,rax
    0x2d367e3: je     2d367f8
    0x2d367e5: mov    rdi,rax
    0x2d367e8: mov    esi,ebx
    0x2d367ea: mov    edx,ebp
    0x2d367ec: call   1e9eb90 <GameCore::GameSummary::DataSet::AdjustValue(int, int)@plt>
    0x2d367f1: mov    DWORD PTR [r14],eax
    0x2d367f4: mov    al,0x1
    0x2d367f6: jmp    2d367fa
    0x2d367f8: xor    eax,eax
    0x2d367fa: pop    rbx
    0x2d367fb: pop    r14
    0x2d367fd: pop    rbp
    0x2d367fe: ret
    */
    throw "TODO: reconstruct 0x2d367d0";
}
// XP2 pending 0x2d36800
bool GameCore::GameSummary::Repository::SetDataSetValue(const char * szDataSet, int objectId, int x, int y) {
    /* XP2 assembly
    0x2d36800: push   rbp
    0x2d36801: push   rbx
    0x2d36802: push   rax
    0x2d36803: mov    ebx,r8d
    0x2d36806: mov    ebp,ecx
    0x2d36808: xor    ecx,ecx
    0x2d3680a: call   1f09780 <GameCore::GameSummary::Repository::GetOrCreateDataSet(char const*, int, char const*)@plt>
    0x2d3680f: mov    rdi,rdx
    0x2d36812: mov    esi,ebp
    0x2d36814: mov    edx,ebx
    0x2d36816: call   1f770b0 <GameCore::GameSummary::DataSet::SetValue(int, int)@plt>
    0x2d3681b: mov    al,0x1
    0x2d3681d: add    rsp,0x8
    0x2d36821: pop    rbx
    0x2d36822: pop    rbp
    0x2d36823: ret
    */
    throw "TODO: reconstruct 0x2d36800";
}
// XP2 pending 0x2d36830
bool GameCore::GameSummary::Repository::AdjustDataSetValue(const char * szDataSet, int objectId, int x, int y_delta) {
    /* XP2 assembly
    0x2d36830: push   rbp
    0x2d36831: push   rbx
    0x2d36832: push   rax
    0x2d36833: mov    ebx,r8d
    0x2d36836: mov    ebp,ecx
    0x2d36838: xor    ecx,ecx
    0x2d3683a: call   1f09780 <GameCore::GameSummary::Repository::GetOrCreateDataSet(char const*, int, char const*)@plt>
    0x2d3683f: mov    rdi,rdx
    0x2d36842: mov    esi,ebp
    0x2d36844: mov    edx,ebx
    0x2d36846: call   1e9eb90 <GameCore::GameSummary::DataSet::AdjustValue(int, int)@plt>
    0x2d3684b: mov    al,0x1
    0x2d3684d: add    rsp,0x8
    0x2d36851: pop    rbx
    0x2d36852: pop    rbp
    0x2d36853: ret
    */
    throw "TODO: reconstruct 0x2d36830";
}
// XP2 pending 0x2d36860
bool GameCore::GameSummary::Repository::AdjustDataSetValue(const char * szDataSet, int objectId, int x, int y_delta, int & y) {
    /* XP2 assembly
    0x2d36860: push   rbp
    0x2d36861: push   r14
    0x2d36863: push   rbx
    0x2d36864: mov    r14,r9
    0x2d36867: mov    ebp,r8d
    0x2d3686a: mov    ebx,ecx
    0x2d3686c: xor    ecx,ecx
    0x2d3686e: call   1f09780 <GameCore::GameSummary::Repository::GetOrCreateDataSet(char const*, int, char const*)@plt>
    0x2d36873: mov    rdi,rdx
    0x2d36876: mov    esi,ebx
    0x2d36878: mov    edx,ebp
    0x2d3687a: call   1e9eb90 <GameCore::GameSummary::DataSet::AdjustValue(int, int)@plt>
    0x2d3687f: mov    DWORD PTR [r14],eax
    0x2d36882: mov    al,0x1
    0x2d36884: pop    rbx
    0x2d36885: pop    r14
    0x2d36887: pop    rbp
    0x2d36888: ret
    */
    throw "TODO: reconstruct 0x2d36860";
}
// XP2 pending 0x2d36890
bool GameCore::GameSummary::Repository::SetDataSetValue(const char * szDataSet, int objectId, const char * szType, int x, int y) {
    /* XP2 assembly
    0x2d36890: push   rbp
    0x2d36891: push   rbx
    0x2d36892: push   rax
    0x2d36893: mov    ebx,r9d
    0x2d36896: mov    ebp,r8d
    0x2d36899: call   1f09780 <GameCore::GameSummary::Repository::GetOrCreateDataSet(char const*, int, char const*)@plt>
    0x2d3689e: mov    rdi,rdx
    0x2d368a1: mov    esi,ebp
    0x2d368a3: mov    edx,ebx
    0x2d368a5: call   1f770b0 <GameCore::GameSummary::DataSet::SetValue(int, int)@plt>
    0x2d368aa: mov    al,0x1
    0x2d368ac: add    rsp,0x8
    0x2d368b0: pop    rbx
    0x2d368b1: pop    rbp
    0x2d368b2: ret
    */
    throw "TODO: reconstruct 0x2d36890";
}
// XP2 pending 0x2d368c0
bool GameCore::GameSummary::Repository::AdjustDataSetValue(const char * szDataSet, int objectId, const char * szType, int x, int y_delta) {
    /* XP2 assembly
    0x2d368c0: push   rbp
    0x2d368c1: push   rbx
    0x2d368c2: push   rax
    0x2d368c3: mov    ebx,r9d
    0x2d368c6: mov    ebp,r8d
    0x2d368c9: call   1f09780 <GameCore::GameSummary::Repository::GetOrCreateDataSet(char const*, int, char const*)@plt>
    0x2d368ce: mov    rdi,rdx
    0x2d368d1: mov    esi,ebp
    0x2d368d3: mov    edx,ebx
    0x2d368d5: call   1e9eb90 <GameCore::GameSummary::DataSet::AdjustValue(int, int)@plt>
    0x2d368da: mov    al,0x1
    0x2d368dc: add    rsp,0x8
    0x2d368e0: pop    rbx
    0x2d368e1: pop    rbp
    0x2d368e2: ret
    */
    throw "TODO: reconstruct 0x2d368c0";
}
// XP2 pending 0x2d368f0
bool GameCore::GameSummary::Repository::AdjustDataSetValue(const char * szDataSet, int objectId, const char * szType, int x, int y_delta, int & y) {
    /* XP2 assembly
    0x2d368f0: push   rbp
    0x2d368f1: push   r14
    0x2d368f3: push   rbx
    0x2d368f4: mov    ebx,r9d
    0x2d368f7: mov    ebp,r8d
    0x2d368fa: mov    r14,QWORD PTR [rsp+0x20]
    0x2d368ff: call   1f09780 <GameCore::GameSummary::Repository::GetOrCreateDataSet(char const*, int, char const*)@plt>
    0x2d36904: mov    rdi,rdx
    0x2d36907: mov    esi,ebp
    0x2d36909: mov    edx,ebx
    0x2d3690b: call   1e9eb90 <GameCore::GameSummary::DataSet::AdjustValue(int, int)@plt>
    0x2d36910: mov    DWORD PTR [r14],eax
    0x2d36913: mov    al,0x1
    0x2d36915: pop    rbx
    0x2d36916: pop    r14
    0x2d36918: pop    rbp
    0x2d36919: ret
    */
    throw "TODO: reconstruct 0x2d368f0";
}
// XP2 pending 0x2d36920
bool GameCore::GameSummary::Repository::SetDataSetValue(const char * szDataSet, const char * szType, int x, int y) {
    /* XP2 assembly
    0x2d36920: push   rbp
    0x2d36921: push   rbx
    0x2d36922: push   rax
    0x2d36923: mov    ebx,r8d
    0x2d36926: mov    ebp,ecx
    0x2d36928: mov    rax,rdx
    0x2d3692b: xor    edx,edx
    0x2d3692d: mov    rcx,rax
    0x2d36930: call   1f09780 <GameCore::GameSummary::Repository::GetOrCreateDataSet(char const*, int, char const*)@plt>
    0x2d36935: mov    rdi,rdx
    0x2d36938: mov    esi,ebp
    0x2d3693a: mov    edx,ebx
    0x2d3693c: call   1f770b0 <GameCore::GameSummary::DataSet::SetValue(int, int)@plt>
    0x2d36941: mov    al,0x1
    0x2d36943: add    rsp,0x8
    0x2d36947: pop    rbx
    0x2d36948: pop    rbp
    0x2d36949: ret
    */
    throw "TODO: reconstruct 0x2d36920";
}
// XP2 pending 0x2d36950
bool GameCore::GameSummary::Repository::AdjustDataSetValue(const char * szDataSet, const char * szType, int x, int y_delta) {
    /* XP2 assembly
    0x2d36950: push   rbp
    0x2d36951: push   rbx
    0x2d36952: push   rax
    0x2d36953: mov    ebx,r8d
    0x2d36956: mov    ebp,ecx
    0x2d36958: mov    rax,rdx
    0x2d3695b: xor    edx,edx
    0x2d3695d: mov    rcx,rax
    0x2d36960: call   1f09780 <GameCore::GameSummary::Repository::GetOrCreateDataSet(char const*, int, char const*)@plt>
    0x2d36965: mov    rdi,rdx
    0x2d36968: mov    esi,ebp
    0x2d3696a: mov    edx,ebx
    0x2d3696c: call   1e9eb90 <GameCore::GameSummary::DataSet::AdjustValue(int, int)@plt>
    0x2d36971: mov    al,0x1
    0x2d36973: add    rsp,0x8
    0x2d36977: pop    rbx
    0x2d36978: pop    rbp
    0x2d36979: ret
    */
    throw "TODO: reconstruct 0x2d36950";
}
// XP2 pending 0x2d36980
bool GameCore::GameSummary::Repository::AdjustDataSetValue(const char * szDataSet, const char * szType, int x, int y_delta, int & y) {
    /* XP2 assembly
    0x2d36980: push   rbp
    0x2d36981: push   r14
    0x2d36983: push   rbx
    0x2d36984: mov    r14,r9
    0x2d36987: mov    ebp,r8d
    0x2d3698a: mov    ebx,ecx
    0x2d3698c: mov    rax,rdx
    0x2d3698f: xor    edx,edx
    0x2d36991: mov    rcx,rax
    0x2d36994: call   1f09780 <GameCore::GameSummary::Repository::GetOrCreateDataSet(char const*, int, char const*)@plt>
    0x2d36999: mov    rdi,rdx
    0x2d3699c: mov    esi,ebx
    0x2d3699e: mov    edx,ebp
    0x2d369a0: call   1e9eb90 <GameCore::GameSummary::DataSet::AdjustValue(int, int)@plt>
    0x2d369a5: mov    DWORD PTR [r14],eax
    0x2d369a8: mov    al,0x1
    0x2d369aa: pop    rbx
    0x2d369ab: pop    r14
    0x2d369ad: pop    rbp
    0x2d369ae: ret
    */
    throw "TODO: reconstruct 0x2d36980";
}
// XP2 pending 0x2d35970
GameCore::GameSummary::InternedString GameCore::GameSummary::Repository::PoolString(const char * szString) {
    /* XP2 assembly
    0x2d35970: sub    rsp,0x18
    0x2d35974: mov    QWORD PTR [rsp+0x8],rsi
    0x2d35979: test   rsi,rsi
    0x2d3597c: je     2d359a7
    0x2d3597e: cmp    BYTE PTR [rsi],0x0
    0x2d35981: je     2d359a7
    0x2d35983: add    rdi,0xd0
    0x2d3598a: lea    rsi,[rsp+0x8]
    0x2d3598f: call   1eec970 <std::__1::pair<std::__1::__tree_iterator<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::__tree_node<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, void*>*, long>, bool> std::__1::__tree<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::less<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::allocator<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >::__emplace_unique_impl<char const*&>(char const*&)@plt>
    0x2d35994: mov    rsi,rax
    0x2d35997: test   BYTE PTR [rsi+0x20],0x1
    0x2d3599b: jne    2d359ab
    0x2d3599d: add    rsi,0x20
    0x2d359a1: add    rsi,0x1
    0x2d359a5: jmp    2d359af
    0x2d359a7: xor    esi,esi
    0x2d359a9: jmp    2d359af
    0x2d359ab: mov    rsi,QWORD PTR [rsi+0x30]
    0x2d359af: lea    rdi,[rsp+0x10]
    0x2d359b4: call   1f8bce0 <GameCore::GameSummary::InternedString::InternedString(char const*)@plt>
    0x2d359b9: mov    rax,QWORD PTR [rsp+0x10]
    0x2d359be: add    rsp,0x18
    0x2d359c2: ret
    */
    throw "TODO: reconstruct 0x2d35970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameSummary::RulesetType
// XP2 pending 0x2d371f0
GameCore::GameSummary::RulesetType::RulesetType() {
    /* XP2 assembly
    0x2d371f0: push   rbx
    0x2d371f1: mov    rbx,rdi
    0x2d371f4: call   1f9c5c0 <GameCore::GameSummary::InternedString::InternedString()@plt>
    0x2d371f9: lea    rdi,[rbx+0x8]
    0x2d371fd: call   1f9c5c0 <GameCore::GameSummary::InternedString::InternedString()@plt>
    0x2d37202: lea    rdi,[rbx+0x10]
    0x2d37206: call   1f9c5c0 <GameCore::GameSummary::InternedString::InternedString()@plt>
    0x2d3720b: add    rbx,0x18
    0x2d3720f: mov    rdi,rbx
    0x2d37212: pop    rbx
    0x2d37213: jmp    1f9c5c0 <GameCore::GameSummary::InternedString::InternedString()@plt>
    */
    throw "TODO: reconstruct 0x2d371f0";
}
#endif // XP2 scaffold
