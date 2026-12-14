#include "xp2/GameCore/GameSummary/DataSet.hpp"

namespace xp2::GameCore::GameSummary {

// XP2 pending 0x2a266a0
DataSet::~DataSet() {
    /* XP2 assembly
    0x2a266a0: add    rdi,0x18
    0x2a266a4: jmp    1e47050 <std::__1::__deque_base<std::__1::pair<int, int>, std::__1::allocator<std::__1::pair<int, int> > >::~__deque_base()@plt>
    */
    xp2::unimplemented(0x2a266a0);
}

// XP2 pending 0x2a2ad80
DataSet::DataSet(const GameCore::GameSummary::DataSet &) {
    /* XP2 assembly
    0x2a2ad80: mov    rax,QWORD PTR [rsi+0x10]
    0x2a2ad84: mov    QWORD PTR [rdi+0x10],rax
    0x2a2ad88: movups xmm0,XMMWORD PTR [rsi]
    0x2a2ad8b: movups XMMWORD PTR [rdi],xmm0
    0x2a2ad8e: add    rdi,0x18
    0x2a2ad92: add    rsi,0x18
    0x2a2ad96: jmp    1f43140 <std::__1::deque<std::__1::pair<int, int>, std::__1::allocator<std::__1::pair<int, int> > >::deque(std::__1::deque<std::__1::pair<int, int>, std::__1::allocator<std::__1::pair<int, int> > > const&)@plt>
    */
    xp2::unimplemented(0x2a2ad80);
}

// XP2 pending 0x2d354d0
void DataSet::SetValue(int x, int y) {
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
    xp2::unimplemented(0x2d354d0);
}

// XP2 pending 0x2d35650
bool DataSet::GetValue(int x, int & y) const {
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
    xp2::unimplemented(0x2d35650);
}

// XP2 pending 0x2d356f0
int DataSet::AdjustValue(int x, int y_delta) {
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
    xp2::unimplemented(0x2d356f0);
}

// XP2 pending 0x2d373d0
DataSet::DataSet() {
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
    xp2::unimplemented(0x2d373d0);
}

// XP2 pending 0x2d38c40
GameCore::GameSummary::DataSet & DataSet::operator=(GameCore::GameSummary::DataSet &&) {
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
    xp2::unimplemented(0x2d38c40);
}

} // namespace xp2::GameCore::GameSummary
