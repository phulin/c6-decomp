
#if 0 // XP2 scaffold
// GameCore::Shared::GameSummaryRepository
// XP2 pending 0x2a25a20
GameCore::Shared::GameSummaryRepository::GameSummaryRepository() {
    /* XP2 assembly
    0x2a25a20: mov    rax,QWORD PTR [rip+0x10f1661]        # 3b17088 <vtable for GameCore::Shared::GameSummaryRepository+0x43220>
    0x2a25a27: add    rax,0x10
    0x2a25a2b: mov    QWORD PTR [rdi],rax
    0x2a25a2e: xorps  xmm0,xmm0
    0x2a25a31: movups XMMWORD PTR [rdi+0x38],xmm0
    0x2a25a35: movups XMMWORD PTR [rdi+0x28],xmm0
    0x2a25a39: movups XMMWORD PTR [rdi+0x18],xmm0
    0x2a25a3d: movups XMMWORD PTR [rdi+0x8],xmm0
    0x2a25a41: mov    QWORD PTR [rdi+0x48],0x0
    0x2a25a49: ret
    */
    throw "TODO: reconstruct 0x2a25a20";
}
// XP2 pending 0x2a25ef0
GameCore::Shared::GameSummaryRepository::~GameSummaryRepository() {
    /* XP2 assembly
    0x2a25ef0: push   rbx
    0x2a25ef1: mov    rbx,rdi
    0x2a25ef4: mov    rax,QWORD PTR [rip+0x10f118d]        # 3b17088 <vtable for GameCore::Shared::GameSummaryRepository+0x43220>
    0x2a25efb: add    rax,0x10
    0x2a25eff: mov    QWORD PTR [rbx],rax
    0x2a25f02: lea    rdi,[rbx+0x38]
    0x2a25f06: call   1f50140 <std::__1::__vector_base<std::__1::tuple<unsigned int, unsigned int, GameCore::Shared::GameSummaryRepository::PlotState>, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, GameCore::Shared::GameSummaryRepository::PlotState> > >::~__vector_base()@plt>
    0x2a25f0b: lea    rdi,[rbx+0x20]
    0x2a25f0f: call   1f72a50 <std::__1::__vector_base<GameCore::Shared::GameSummaryRepository::Moment, std::__1::allocator<GameCore::Shared::GameSummaryRepository::Moment> >::~__vector_base()@plt>
    0x2a25f14: add    rbx,0x8
    0x2a25f18: mov    rdi,rbx
    0x2a25f1b: pop    rbx
    0x2a25f1c: jmp    1e07550 <std::__1::__vector_base<std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType>, std::__1::vector<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > > >, std::__1::allocator<std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType>, std::__1::vector<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > > > > >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2a25ef0";
}
// XP2 pending 0x2a25f30
GameCore::Shared::GameSummaryRepository::~GameSummaryRepository() {
    /* XP2 assembly
    0x2a25f30: push   rbx
    0x2a25f31: mov    rbx,rdi
    0x2a25f34: call   1e09740 <GameCore::Shared::GameSummaryRepository::~GameSummaryRepository()@plt>
    0x2a25f39: mov    rdi,rbx
    0x2a25f3c: pop    rbx
    0x2a25f3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2a25f30";
}
// XP2 pending 0x2d3b5c0
uint GameCore::Shared::GameSummaryRepository::AddDataSet(const char * szName, const char * szLocName, const char * szLocDescription, bool visible, GameCore::Shared::GameSummaryRepository::CollectionType dataCollectionType) {
    /* XP2 assembly
    0x2d3b5c0: push   rbp
    0x2d3b5c1: push   r15
    0x2d3b5c3: push   r14
    0x2d3b5c5: push   r13
    0x2d3b5c7: push   r12
    0x2d3b5c9: push   rbx
    0x2d3b5ca: sub    rsp,0xa8
    0x2d3b5d1: mov    r12d,r8d
    0x2d3b5d4: mov    r13,rcx
    0x2d3b5d7: mov    rbx,rdx
    0x2d3b5da: mov    r14,rsi
    0x2d3b5dd: mov    r15,rdi
    0x2d3b5e0: xor    ebp,ebp
    0x2d3b5e2: test   r14,r14
    0x2d3b5e5: je     2d3b6fe
    0x2d3b5eb: cmp    BYTE PTR [r14],0x0
    0x2d3b5ef: je     2d3b6fe
    0x2d3b5f5: mov    ebp,r9d
    0x2d3b5f8: xorps  xmm0,xmm0
    0x2d3b5fb: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x2d3b600: mov    QWORD PTR [rsp+0x50],0x0
    0x2d3b609: mov    rdi,r14
    0x2d3b60c: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2d3b611: lea    rdi,[rsp+0x40]
    0x2d3b616: mov    rsi,r14
    0x2d3b619: mov    rdx,rax
    0x2d3b61c: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2d3b621: xorps  xmm0,xmm0
    0x2d3b624: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2d3b629: mov    QWORD PTR [rsp+0x30],0x0
    0x2d3b632: mov    rdi,rbx
    0x2d3b635: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2d3b63a: lea    rdi,[rsp+0x20]
    0x2d3b63f: mov    rsi,rbx
    0x2d3b642: mov    rdx,rax
    0x2d3b645: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2d3b64a: xorps  xmm0,xmm0
    0x2d3b64d: movaps XMMWORD PTR [rsp],xmm0
    0x2d3b651: mov    QWORD PTR [rsp+0x10],0x0
    0x2d3b65a: mov    rdi,r13
    0x2d3b65d: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2d3b662: mov    rdi,rsp
    0x2d3b665: mov    rsi,r13
    0x2d3b668: mov    rdx,rax
    0x2d3b66b: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2d3b670: lea    rdi,[rsp+0x90]
    0x2d3b678: lea    rsi,[rsp+0x40]
    0x2d3b67d: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x2d3b682: lea    rdi,[rsp+0x78]
    0x2d3b687: lea    rsi,[rsp+0x20]
    0x2d3b68c: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x2d3b691: lea    rdi,[rsp+0x60]
    0x2d3b696: mov    rsi,rsp
    0x2d3b699: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x2d3b69e: movzx  r8d,r12b
    0x2d3b6a2: lea    rsi,[rsp+0x90]
    0x2d3b6aa: lea    rdx,[rsp+0x78]
    0x2d3b6af: lea    rcx,[rsp+0x60]
    0x2d3b6b4: mov    rdi,r15
    0x2d3b6b7: mov    r9d,ebp
    0x2d3b6ba: call   1e427a0 <GameCore::Shared::GameSummaryRepository::AddDataSet(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType)@plt>
    0x2d3b6bf: mov    ebp,eax
    0x2d3b6c1: lea    rdi,[rsp+0x60]
    0x2d3b6c6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2d3b6cb: lea    rdi,[rsp+0x78]
    0x2d3b6d0: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2d3b6d5: lea    rdi,[rsp+0x90]
    0x2d3b6dd: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2d3b6e2: mov    rdi,rsp
    0x2d3b6e5: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2d3b6ea: lea    rdi,[rsp+0x20]
    0x2d3b6ef: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2d3b6f4: lea    rdi,[rsp+0x40]
    0x2d3b6f9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2d3b6fe: mov    eax,ebp
    0x2d3b700: add    rsp,0xa8
    0x2d3b707: pop    rbx
    0x2d3b708: pop    r12
    0x2d3b70a: pop    r13
    0x2d3b70c: pop    r14
    0x2d3b70e: pop    r15
    0x2d3b710: pop    rbp
    0x2d3b711: ret
    0x2d3b712: mov    rbx,rax
    0x2d3b715: lea    rdi,[rsp+0x60]
    0x2d3b71a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2d3b71f: jmp    2d3b724
    0x2d3b721: mov    rbx,rax
    0x2d3b724: lea    rdi,[rsp+0x78]
    0x2d3b729: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2d3b72e: jmp    2d3b733
    0x2d3b730: mov    rbx,rax
    0x2d3b733: lea    rdi,[rsp+0x90]
    0x2d3b73b: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2d3b740: jmp    2d3b745
    0x2d3b742: mov    rbx,rax
    0x2d3b745: mov    rdi,rsp
    0x2d3b748: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2d3b74d: jmp    2d3b752
    0x2d3b74f: mov    rbx,rax
    0x2d3b752: lea    rdi,[rsp+0x20]
    0x2d3b757: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2d3b75c: lea    rdi,[rsp+0x40]
    0x2d3b761: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2d3b766: mov    rdi,rbx
    0x2d3b769: call   1f76d40 <_Unwind_Resume@plt>
    0x2d3b76e: mov    rbx,rax
    0x2d3b771: jmp    2d3b75c
    */
    throw "TODO: reconstruct 0x2d3b5c0";
}
// XP2 pending 0x2d3b780
uint GameCore::Shared::GameSummaryRepository::AddDataSet(std::__1::string name, std::__1::string locName, std::__1::string locDescription, bool visible, GameCore::Shared::GameSummaryRepository::CollectionType dataCollectionType) {
    /* XP2 assembly
    0x2d3b780: push   rbp
    0x2d3b781: push   r15
    0x2d3b783: push   r14
    0x2d3b785: push   r13
    0x2d3b787: push   r12
    0x2d3b789: push   rbx
    0x2d3b78a: sub    rsp,0x78
    0x2d3b78e: mov    DWORD PTR [rsp+0xc],r9d
    0x2d3b793: mov    DWORD PTR [rsp+0x8],r8d
    0x2d3b798: mov    QWORD PTR [rsp+0x38],rcx
    0x2d3b79d: mov    QWORD PTR [rsp+0x30],rdx
    0x2d3b7a2: mov    r14,rsi
    0x2d3b7a5: mov    r13,rdi
    0x2d3b7a8: mov    r15,QWORD PTR [r13+0x8]
    0x2d3b7ac: mov    rbx,QWORD PTR [r13+0x10]
    0x2d3b7b0: mov    QWORD PTR [rsp+0x40],r14
    0x2d3b7b5: cmp    r15,rbx
    0x2d3b7b8: je     2d3b7d8
    0x2d3b7ba: lea    rbp,[rsp+0x40]
    0x2d3b7bf: nop
    0x2d3b7c0: mov    rdi,rbp
    0x2d3b7c3: mov    rsi,r15
    0x2d3b7c6: call   2d3c950 <GameCore::Shared::GameSummaryRepository::AddDataSet(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType)::$_0::operator()(std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType>, std::__1::vector<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > > >&) const>
    0x2d3b7cb: test   al,al
    0x2d3b7cd: jne    2d3b7d8
    0x2d3b7cf: add    r15,0x68
    0x2d3b7d3: cmp    rbx,r15
    0x2d3b7d6: jne    2d3b7c0
    0x2d3b7d8: lea    r12,[r13+0x8]
    0x2d3b7dc: cmp    r15,QWORD PTR [r13+0x10]
    0x2d3b7e0: je     2d3b7f6
    0x2d3b7e2: sub    r15,QWORD PTR [r12]
    0x2d3b7e6: shr    r15,0x3
    0x2d3b7ea: imul   ebx,r15d,0xc4ec4ec5
    0x2d3b7f1: jmp    2d3b8d9
    0x2d3b7f6: lea    rdi,[rsp+0x40]
    0x2d3b7fb: mov    rsi,QWORD PTR [rsp+0x30]
    0x2d3b800: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x2d3b805: lea    rdi,[rsp+0x58]
    0x2d3b80a: mov    rsi,QWORD PTR [rsp+0x38]
    0x2d3b80f: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x2d3b814: mov    eax,DWORD PTR [rsp+0x8]
    0x2d3b818: mov    BYTE PTR [rsp+0x70],al
    0x2d3b81c: mov    eax,DWORD PTR [rsp+0xc]
    0x2d3b820: mov    DWORD PTR [rsp+0x74],eax
    0x2d3b824: xorps  xmm1,xmm1
    0x2d3b827: movaps XMMWORD PTR [rsp+0x10],xmm1
    0x2d3b82c: mov    QWORD PTR [rsp+0x20],0x0
    0x2d3b835: mov    rbx,QWORD PTR [r13+0x10]
    0x2d3b839: cmp    rbx,QWORD PTR [r13+0x18]
    0x2d3b83d: jae    2d3b89b
    0x2d3b83f: mov    rax,QWORD PTR [r14+0x10]
    0x2d3b843: mov    QWORD PTR [rbx+0x10],rax
    0x2d3b847: movups xmm0,XMMWORD PTR [r14]
    0x2d3b84b: movups XMMWORD PTR [rbx],xmm0
    0x2d3b84e: movups XMMWORD PTR [r14],xmm1
    0x2d3b852: mov    QWORD PTR [r14+0x10],0x0
    0x2d3b85a: lea    rdi,[rbx+0x18]
    0x2d3b85e: lea    rsi,[rsp+0x40]
    0x2d3b863: call   1f920f0 <std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType>::tuple(std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType>&&)@plt>
    0x2d3b868: mov    rax,QWORD PTR [rsp+0x10]
    0x2d3b86d: mov    QWORD PTR [rbx+0x50],rax
    0x2d3b871: mov    rax,QWORD PTR [rsp+0x18]
    0x2d3b876: mov    QWORD PTR [rbx+0x58],rax
    0x2d3b87a: mov    rax,QWORD PTR [rsp+0x20]
    0x2d3b87f: mov    QWORD PTR [rbx+0x60],rax
    0x2d3b883: xorps  xmm0,xmm0
    0x2d3b886: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2d3b88b: mov    QWORD PTR [rsp+0x20],0x0
    0x2d3b894: add    QWORD PTR [r13+0x10],0x68
    0x2d3b899: jmp    2d3b8b0
    0x2d3b89b: lea    rdx,[rsp+0x40]
    0x2d3b8a0: lea    rcx,[rsp+0x10]
    0x2d3b8a5: mov    rdi,r12
    0x2d3b8a8: mov    rsi,r14
    0x2d3b8ab: call   1f1bee0 <void std::__1::vector<std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType>, std::__1::vector<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > > >, std::__1::allocator<std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType>, std::__1::vector<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > > > > >::__emplace_back_slow_path<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType>, std::__1::vector<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > > >(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType>&&, std::__1::vector<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > >&&)@plt>
    0x2d3b8b0: lea    rdi,[rsp+0x10]
    0x2d3b8b5: call   1f49730 <std::__1::__vector_base<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > >::~__vector_base()@plt>
    0x2d3b8ba: mov    rax,QWORD PTR [r13+0x10]
    0x2d3b8be: sub    rax,QWORD PTR [r13+0x8]
    0x2d3b8c2: shr    rax,0x3
    0x2d3b8c6: imul   ebx,eax,0xc4ec4ec5
    0x2d3b8cc: add    ebx,0xffffffff
    0x2d3b8cf: lea    rdi,[rsp+0x40]
    0x2d3b8d4: call   1e8b530 <std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType>::~tuple()@plt>
    0x2d3b8d9: mov    eax,ebx
    0x2d3b8db: add    rsp,0x78
    0x2d3b8df: pop    rbx
    0x2d3b8e0: pop    r12
    0x2d3b8e2: pop    r13
    0x2d3b8e4: pop    r14
    0x2d3b8e6: pop    r15
    0x2d3b8e8: pop    rbp
    0x2d3b8e9: ret
    0x2d3b8ea: mov    rbx,rax
    0x2d3b8ed: lea    rdi,[rsp+0x10]
    0x2d3b8f2: call   1f49730 <std::__1::__vector_base<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > >::~__vector_base()@plt>
    0x2d3b8f7: lea    rdi,[rsp+0x40]
    0x2d3b8fc: call   1e8b530 <std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType>::~tuple()@plt>
    0x2d3b901: mov    rdi,rbx
    0x2d3b904: call   1f76d40 <_Unwind_Resume@plt>
    0x2d3b909: mov    rbx,rax
    0x2d3b90c: lea    rdi,[rsp+0x40]
    0x2d3b911: call   1e64330 <std::__1::__tuple_leaf<0ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2d3b916: mov    rdi,rbx
    0x2d3b919: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d3b780";
}
// XP2 pending 0x2d3b920
bool GameCore::Shared::GameSummaryRepository::UpdateDataSetDisplayInfo(uint index, std::__1::string locName) {
    /* XP2 assembly
    0x2d3b920: push   rbp
    0x2d3b921: push   r15
    0x2d3b923: push   r14
    0x2d3b925: push   r12
    0x2d3b927: push   rbx
    0x2d3b928: sub    rsp,0x80
    0x2d3b92f: mov    r14,rdx
    0x2d3b932: mov    ebp,esi
    0x2d3b934: mov    rbx,rdi
    0x2d3b937: mov    eax,ebp
    0x2d3b939: mov    rcx,QWORD PTR [rbx+0x10]
    0x2d3b93d: sub    rcx,QWORD PTR [rbx+0x8]
    0x2d3b941: sar    rcx,0x3
    0x2d3b945: movabs rdx,0x4ec4ec4ec4ec4ec5
    0x2d3b94f: imul   rdx,rcx
    0x2d3b953: cmp    rdx,rax
    0x2d3b956: jbe    2d3b9ec
    0x2d3b95c: mov    rcx,QWORD PTR [rbx+0x8]
    0x2d3b960: imul   rax,rax,0x68
    0x2d3b964: lea    rsi,[rcx+rax*1]
    0x2d3b968: add    rsi,0x18
    0x2d3b96c: lea    rdi,[rsp+0x48]
    0x2d3b971: call   1e68730 <std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType>::tuple(std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> const&)@plt>
    0x2d3b976: lea    rsi,[rsp+0x60]
    0x2d3b97b: lea    rdi,[rsp+0x30]
    0x2d3b980: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x2d3b985: mov    r12b,BYTE PTR [rsp+0x78]
    0x2d3b98a: mov    r15d,DWORD PTR [rsp+0x7c]
    0x2d3b98f: lea    rdi,[rsp+0x18]
    0x2d3b994: mov    rsi,r14
    0x2d3b997: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x2d3b99c: mov    rdi,rsp
    0x2d3b99f: lea    rsi,[rsp+0x30]
    0x2d3b9a4: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x2d3b9a9: movzx  r8d,r12b
    0x2d3b9ad: lea    rdx,[rsp+0x18]
    0x2d3b9b2: mov    rcx,rsp
    0x2d3b9b5: mov    rdi,rbx
    0x2d3b9b8: mov    esi,ebp
    0x2d3b9ba: mov    r9d,r15d
    0x2d3b9bd: call   1fa5630 <GameCore::Shared::GameSummaryRepository::UpdateDataSetDisplayInfo(unsigned int, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType)@plt>
    0x2d3b9c2: mov    ebx,eax
    0x2d3b9c4: mov    rdi,rsp
    0x2d3b9c7: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2d3b9cc: lea    rdi,[rsp+0x18]
    0x2d3b9d1: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2d3b9d6: lea    rdi,[rsp+0x30]
    0x2d3b9db: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2d3b9e0: lea    rdi,[rsp+0x48]
    0x2d3b9e5: call   1e8b530 <std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType>::~tuple()@plt>
    0x2d3b9ea: jmp    2d3b9ee
    0x2d3b9ec: xor    ebx,ebx
    0x2d3b9ee: mov    eax,ebx
    0x2d3b9f0: add    rsp,0x80
    0x2d3b9f7: pop    rbx
    0x2d3b9f8: pop    r12
    0x2d3b9fa: pop    r14
    0x2d3b9fc: pop    r15
    0x2d3b9fe: pop    rbp
    0x2d3b9ff: ret
    0x2d3ba00: mov    rbx,rax
    0x2d3ba03: mov    rdi,rsp
    0x2d3ba06: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2d3ba0b: jmp    2d3ba10
    0x2d3ba0d: mov    rbx,rax
    0x2d3ba10: lea    rdi,[rsp+0x18]
    0x2d3ba15: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2d3ba1a: jmp    2d3ba1f
    0x2d3ba1c: mov    rbx,rax
    0x2d3ba1f: lea    rdi,[rsp+0x30]
    0x2d3ba24: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2d3ba29: jmp    2d3ba2e
    0x2d3ba2b: mov    rbx,rax
    0x2d3ba2e: lea    rdi,[rsp+0x48]
    0x2d3ba33: call   1e8b530 <std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType>::~tuple()@plt>
    0x2d3ba38: mov    rdi,rbx
    0x2d3ba3b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d3b920";
}
// XP2 pending 0x2d3bb20
bool GameCore::Shared::GameSummaryRepository::UpdateDataSetDisplayInfo(uint index, std::__1::string locName, std::__1::string locDescription) {
    /* XP2 assembly
    0x2d3bb20: push   rbp
    0x2d3bb21: push   r15
    0x2d3bb23: push   r14
    0x2d3bb25: push   r13
    0x2d3bb27: push   r12
    0x2d3bb29: push   rbx
    0x2d3bb2a: sub    rsp,0x68
    0x2d3bb2e: mov    r14,rcx
    0x2d3bb31: mov    r12,rdx
    0x2d3bb34: mov    ebp,esi
    0x2d3bb36: mov    rbx,rdi
    0x2d3bb39: mov    eax,ebp
    0x2d3bb3b: mov    rcx,QWORD PTR [rbx+0x10]
    0x2d3bb3f: sub    rcx,QWORD PTR [rbx+0x8]
    0x2d3bb43: sar    rcx,0x3
    0x2d3bb47: movabs rdx,0x4ec4ec4ec4ec4ec5
    0x2d3bb51: imul   rdx,rcx
    0x2d3bb55: cmp    rdx,rax
    0x2d3bb58: jbe    2d3bbcf
    0x2d3bb5a: mov    rcx,QWORD PTR [rbx+0x8]
    0x2d3bb5e: imul   rax,rax,0x68
    0x2d3bb62: lea    rsi,[rcx+rax*1]
    0x2d3bb66: add    rsi,0x18
    0x2d3bb6a: lea    rdi,[rsp+0x30]
    0x2d3bb6f: call   1e68730 <std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType>::tuple(std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> const&)@plt>
    0x2d3bb74: mov    r13b,BYTE PTR [rsp+0x60]
    0x2d3bb79: mov    r15d,DWORD PTR [rsp+0x64]
    0x2d3bb7e: lea    rdi,[rsp+0x18]
    0x2d3bb83: mov    rsi,r12
    0x2d3bb86: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x2d3bb8b: mov    rdi,rsp
    0x2d3bb8e: mov    rsi,r14
    0x2d3bb91: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x2d3bb96: movzx  r8d,r13b
    0x2d3bb9a: lea    rdx,[rsp+0x18]
    0x2d3bb9f: mov    rcx,rsp
    0x2d3bba2: mov    rdi,rbx
    0x2d3bba5: mov    esi,ebp
    0x2d3bba7: mov    r9d,r15d
    0x2d3bbaa: call   1fa5630 <GameCore::Shared::GameSummaryRepository::UpdateDataSetDisplayInfo(unsigned int, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType)@plt>
    0x2d3bbaf: mov    ebx,eax
    0x2d3bbb1: mov    rdi,rsp
    0x2d3bbb4: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2d3bbb9: lea    rdi,[rsp+0x18]
    0x2d3bbbe: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2d3bbc3: lea    rdi,[rsp+0x30]
    0x2d3bbc8: call   1e8b530 <std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType>::~tuple()@plt>
    0x2d3bbcd: jmp    2d3bbd1
    0x2d3bbcf: xor    ebx,ebx
    0x2d3bbd1: mov    eax,ebx
    0x2d3bbd3: add    rsp,0x68
    0x2d3bbd7: pop    rbx
    0x2d3bbd8: pop    r12
    0x2d3bbda: pop    r13
    0x2d3bbdc: pop    r14
    0x2d3bbde: pop    r15
    0x2d3bbe0: pop    rbp
    0x2d3bbe1: ret
    0x2d3bbe2: mov    rbx,rax
    0x2d3bbe5: mov    rdi,rsp
    0x2d3bbe8: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2d3bbed: jmp    2d3bbf2
    0x2d3bbef: mov    rbx,rax
    0x2d3bbf2: lea    rdi,[rsp+0x18]
    0x2d3bbf7: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2d3bbfc: jmp    2d3bc01
    0x2d3bbfe: mov    rbx,rax
    0x2d3bc01: lea    rdi,[rsp+0x30]
    0x2d3bc06: call   1e8b530 <std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType>::~tuple()@plt>
    0x2d3bc0b: mov    rdi,rbx
    0x2d3bc0e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d3bb20";
}
// XP2 pending 0x2d3ba40
bool GameCore::Shared::GameSummaryRepository::UpdateDataSetDisplayInfo(uint index, std::__1::string locName, std::__1::string locDescription, bool visible, GameCore::Shared::GameSummaryRepository::CollectionType dataCollectionType) {
    /* XP2 assembly
    0x2d3ba40: push   rbp
    0x2d3ba41: push   r15
    0x2d3ba43: push   r14
    0x2d3ba45: push   r13
    0x2d3ba47: push   r12
    0x2d3ba49: push   rbx
    0x2d3ba4a: sub    rsp,0x38
    0x2d3ba4e: mov    r14d,r9d
    0x2d3ba51: mov    r12d,r8d
    0x2d3ba54: mov    r13,rcx
    0x2d3ba57: mov    rbx,rdi
    0x2d3ba5a: mov    ebp,esi
    0x2d3ba5c: mov    rax,QWORD PTR [rbx+0x10]
    0x2d3ba60: sub    rax,QWORD PTR [rbx+0x8]
    0x2d3ba64: sar    rax,0x3
    0x2d3ba68: movabs rcx,0x4ec4ec4ec4ec4ec5
    0x2d3ba72: imul   rcx,rax
    0x2d3ba76: cmp    rcx,rbp
    0x2d3ba79: jbe    2d3bae4
    0x2d3ba7b: mov    rdi,rsp
    0x2d3ba7e: mov    rsi,rdx
    0x2d3ba81: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x2d3ba86: lea    r15,[rsp+0x18]
    0x2d3ba8b: mov    rdi,r15
    0x2d3ba8e: mov    rsi,r13
    0x2d3ba91: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x2d3ba96: mov    BYTE PTR [rsp+0x30],r12b
    0x2d3ba9b: mov    DWORD PTR [rsp+0x34],r14d
    0x2d3baa0: mov    rbx,QWORD PTR [rbx+0x8]
    0x2d3baa4: imul   rbp,rbp,0x68
    0x2d3baa8: lea    rdi,[rbx+rbp*1]
    0x2d3baac: add    rdi,0x18
    0x2d3bab0: mov    rsi,rsp
    0x2d3bab3: call   1f368f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::operator=(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x2d3bab8: lea    rdi,[rbx+rbp*1]
    0x2d3babc: add    rdi,0x30
    0x2d3bac0: mov    rsi,r15
    0x2d3bac3: call   1f368f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::operator=(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x2d3bac8: mov    al,BYTE PTR [rsp+0x30]
    0x2d3bacc: mov    BYTE PTR [rbx+rbp*1+0x48],al
    0x2d3bad0: mov    eax,DWORD PTR [rsp+0x34]
    0x2d3bad4: mov    DWORD PTR [rbx+rbp*1+0x4c],eax
    0x2d3bad8: mov    rdi,rsp
    0x2d3badb: call   1e8b530 <std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType>::~tuple()@plt>
    0x2d3bae0: mov    al,0x1
    0x2d3bae2: jmp    2d3bae6
    0x2d3bae4: xor    eax,eax
    0x2d3bae6: add    rsp,0x38
    0x2d3baea: pop    rbx
    0x2d3baeb: pop    r12
    0x2d3baed: pop    r13
    0x2d3baef: pop    r14
    0x2d3baf1: pop    r15
    0x2d3baf3: pop    rbp
    0x2d3baf4: ret
    0x2d3baf5: mov    rbx,rax
    0x2d3baf8: mov    rdi,rsp
    0x2d3bafb: call   1e64330 <std::__1::__tuple_leaf<0ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2d3bb00: mov    rdi,rbx
    0x2d3bb03: call   1f76d40 <_Unwind_Resume@plt>
    0x2d3bb08: mov    rbx,rax
    0x2d3bb0b: mov    rdi,rsp
    0x2d3bb0e: call   1e8b530 <std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType>::~tuple()@plt>
    0x2d3bb13: mov    rdi,rbx
    0x2d3bb16: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d3ba40";
}
// XP2 pending 0x2d3bc20
bool GameCore::Shared::GameSummaryRepository::DeleteDataSet(uint index) {
    /* XP2 assembly
    0x2d3bc20: push   rbp
    0x2d3bc21: push   r15
    0x2d3bc23: push   r14
    0x2d3bc25: push   r13
    0x2d3bc27: push   r12
    0x2d3bc29: push   rbx
    0x2d3bc2a: push   rax
    0x2d3bc2b: mov    r14,rdi
    0x2d3bc2e: mov    eax,esi
    0x2d3bc30: mov    rcx,QWORD PTR [r14+0x10]
    0x2d3bc34: sub    rcx,QWORD PTR [r14+0x8]
    0x2d3bc38: sar    rcx,0x3
    0x2d3bc3c: movabs rdx,0x4ec4ec4ec4ec4ec5
    0x2d3bc46: imul   rdx,rcx
    0x2d3bc4a: cmp    rdx,rax
    0x2d3bc4d: jbe    2d3be4a
    0x2d3bc53: imul   rax,rax,0x68
    0x2d3bc57: mov    rcx,QWORD PTR [r14+0x8]
    0x2d3bc5b: mov    r13,QWORD PTR [r14+0x10]
    0x2d3bc5f: lea    r15,[rcx+rax*1]
    0x2d3bc63: add    rax,rcx
    0x2d3bc66: add    rax,0x68
    0x2d3bc6a: cmp    rax,r13
    0x2d3bc6d: je     2d3be16
    0x2d3bc73: add    r13,0xffffffffffffff98
    0x2d3bc77: lea    rbx,[rsp+0x7]
    0x2d3bc7c: nop    DWORD PTR [rax+0x0]
    0x2d3bc80: test   BYTE PTR [r15],0x1
    0x2d3bc84: jne    2d3bca0
    0x2d3bc86: lea    rdi,[r15+0x1]
    0x2d3bc8a: mov    BYTE PTR [rsp+0x6],0x0
    0x2d3bc8f: lea    rsi,[rsp+0x6]
    0x2d3bc94: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x2d3bc99: mov    BYTE PTR [r15],0x0
    0x2d3bc9d: jmp    2d3bcb9
    0x2d3bc9f: nop
    0x2d3bca0: mov    rdi,QWORD PTR [r15+0x10]
    0x2d3bca4: mov    BYTE PTR [rsp+0x7],0x0
    0x2d3bca9: mov    rsi,rbx
    0x2d3bcac: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x2d3bcb1: mov    QWORD PTR [r15+0x8],0x0
    0x2d3bcb9: xor    esi,esi
    0x2d3bcbb: mov    rdi,r15
    0x2d3bcbe: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x2d3bcc3: mov    rax,QWORD PTR [r15+0x78]
    0x2d3bcc7: mov    QWORD PTR [r15+0x10],rax
    0x2d3bccb: movups xmm0,XMMWORD PTR [r15+0x68]
    0x2d3bcd0: movups XMMWORD PTR [r15],xmm0
    0x2d3bcd4: xorps  xmm0,xmm0
    0x2d3bcd7: movups XMMWORD PTR [r15+0x68],xmm0
    0x2d3bcdc: mov    QWORD PTR [r15+0x78],0x0
    0x2d3bce4: lea    r12,[r15+0x18]
    0x2d3bce8: test   BYTE PTR [r15+0x18],0x1
    0x2d3bced: jne    2d3bd10
    0x2d3bcef: lea    rdi,[r15+0x19]
    0x2d3bcf3: mov    BYTE PTR [rsp+0x4],0x0
    0x2d3bcf8: lea    rsi,[rsp+0x4]
    0x2d3bcfd: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x2d3bd02: mov    BYTE PTR [r15+0x18],0x0
    0x2d3bd07: jmp    2d3bd2b
    0x2d3bd09: nop    DWORD PTR [rax+0x0]
    0x2d3bd10: mov    rdi,QWORD PTR [r15+0x28]
    0x2d3bd14: mov    BYTE PTR [rsp+0x5],0x0
    0x2d3bd19: lea    rsi,[rsp+0x5]
    0x2d3bd1e: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x2d3bd23: mov    QWORD PTR [r15+0x20],0x0
    0x2d3bd2b: xor    esi,esi
    0x2d3bd2d: mov    rdi,r12
    0x2d3bd30: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x2d3bd35: mov    rax,QWORD PTR [r15+0x90]
    0x2d3bd3c: mov    QWORD PTR [r12+0x10],rax
    0x2d3bd41: movups xmm0,XMMWORD PTR [r15+0x80]
    0x2d3bd49: movups XMMWORD PTR [r12],xmm0
    0x2d3bd4e: xorps  xmm0,xmm0
    0x2d3bd51: movups XMMWORD PTR [r15+0x80],xmm0
    0x2d3bd59: mov    QWORD PTR [r15+0x90],0x0
    0x2d3bd64: lea    rbp,[r15+0x30]
    0x2d3bd68: test   BYTE PTR [r15+0x30],0x1
    0x2d3bd6d: jne    2d3bd90
    0x2d3bd6f: lea    rdi,[r15+0x31]
    0x2d3bd73: mov    BYTE PTR [rsp+0x2],0x0
    0x2d3bd78: lea    rsi,[rsp+0x2]
    0x2d3bd7d: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x2d3bd82: mov    BYTE PTR [r15+0x30],0x0
    0x2d3bd87: jmp    2d3bdab
    0x2d3bd89: nop    DWORD PTR [rax+0x0]
    0x2d3bd90: mov    rdi,QWORD PTR [r15+0x40]
    0x2d3bd94: mov    BYTE PTR [rsp+0x3],0x0
    0x2d3bd99: lea    rsi,[rsp+0x3]
    0x2d3bd9e: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x2d3bda3: mov    QWORD PTR [r15+0x38],0x0
    0x2d3bdab: xor    esi,esi
    0x2d3bdad: mov    rdi,rbp
    0x2d3bdb0: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x2d3bdb5: mov    rax,QWORD PTR [r15+0xa8]
    0x2d3bdbc: mov    QWORD PTR [rbp+0x10],rax
    0x2d3bdc0: movups xmm0,XMMWORD PTR [r15+0x98]
    0x2d3bdc8: movups XMMWORD PTR [rbp+0x0],xmm0
    0x2d3bdcc: xorps  xmm0,xmm0
    0x2d3bdcf: movups XMMWORD PTR [r15+0x98],xmm0
    0x2d3bdd7: mov    QWORD PTR [r15+0xa8],0x0
    0x2d3bde2: movzx  eax,BYTE PTR [r15+0xb0]
    0x2d3bdea: mov    BYTE PTR [r15+0x48],al
    0x2d3bdee: mov    eax,DWORD PTR [r15+0xb4]
    0x2d3bdf5: mov    DWORD PTR [r15+0x4c],eax
    0x2d3bdf9: lea    rsi,[r15+0xb8]
    0x2d3be00: lea    rdi,[r15+0x50]
    0x2d3be04: call   1eccc40 <std::__1::vector<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > >::__move_assign(std::__1::vector<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > >&, std::__1::integral_constant<bool, true>)@plt>
    0x2d3be09: add    r15,0x68
    0x2d3be0d: cmp    r13,r15
    0x2d3be10: jne    2d3bc80
    0x2d3be16: mov    rbp,QWORD PTR [r14+0x10]
    0x2d3be1a: cmp    rbp,r15
    0x2d3be1d: je     2d3be42
    0x2d3be1f: mov    rbx,r15
    0x2d3be22: sub    rbx,rbp
    0x2d3be25: add    rbp,0xffffffffffffff98
    0x2d3be29: nop    DWORD PTR [rax+0x0]
    0x2d3be30: mov    rdi,rbp
    0x2d3be33: call   1e67920 <std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType>, std::__1::vector<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > > >::~tuple()@plt>
    0x2d3be38: add    rbp,0xffffffffffffff98
    0x2d3be3c: add    rbx,0x68
    0x2d3be40: jne    2d3be30
    0x2d3be42: mov    QWORD PTR [r14+0x10],r15
    0x2d3be46: mov    al,0x1
    0x2d3be48: jmp    2d3be4c
    0x2d3be4a: xor    eax,eax
    0x2d3be4c: add    rsp,0x8
    0x2d3be50: pop    rbx
    0x2d3be51: pop    r12
    0x2d3be53: pop    r13
    0x2d3be55: pop    r14
    0x2d3be57: pop    r15
    0x2d3be59: pop    rbp
    0x2d3be5a: ret
    0x2d3be5b: mov    rdi,rax
    0x2d3be5e: call   1fcd1f0 <__clang_call_terminate>
    0x2d3be63: mov    rdi,rax
    0x2d3be66: call   1fcd1f0 <__clang_call_terminate>
    0x2d3be6b: mov    rdi,rax
    0x2d3be6e: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2d3bc20";
}
// XP2 pending 0x2d3be80
uint GameCore::Shared::GameSummaryRepository::GetDataSetCount() const {
    /* XP2 assembly
    0x2d3be80: mov    rax,QWORD PTR [rdi+0x10]
    0x2d3be84: sub    rax,QWORD PTR [rdi+0x8]
    0x2d3be88: shr    rax,0x3
    0x2d3be8c: imul   eax,eax,0xc4ec4ec5
    0x2d3be92: ret
    */
    throw "TODO: reconstruct 0x2d3be80";
}
// XP2 pending 0x2d3bea0
bool GameCore::Shared::GameSummaryRepository::ResetDataSet(uint index) {
    /* XP2 assembly
    0x2d3bea0: push   r14
    0x2d3bea2: push   rbx
    0x2d3bea3: push   rax
    0x2d3bea4: mov    eax,esi
    0x2d3bea6: mov    rcx,QWORD PTR [rdi+0x10]
    0x2d3beaa: sub    rcx,QWORD PTR [rdi+0x8]
    0x2d3beae: sar    rcx,0x3
    0x2d3beb2: movabs rdx,0x4ec4ec4ec4ec4ec5
    0x2d3bebc: imul   rdx,rcx
    0x2d3bec0: cmp    rdx,rax
    0x2d3bec3: jbe    2d3bef3
    0x2d3bec5: mov    r14,QWORD PTR [rdi+0x8]
    0x2d3bec9: imul   rbx,rax,0x68
    0x2d3becd: lea    rdi,[r14+rbx*1]
    0x2d3bed1: add    rdi,0x50
    0x2d3bed5: mov    rsi,QWORD PTR [r14+rbx*1+0x50]
    0x2d3beda: mov    rdx,QWORD PTR [r14+rbx*1+0x58]
    0x2d3bedf: call   1f30180 <std::__1::vector<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > >::erase(std::__1::__wrap_iter<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > const*>, std::__1::__wrap_iter<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > const*>)@plt>
    0x2d3bee4: mov    rax,QWORD PTR [r14+rbx*1+0x58]
    0x2d3bee9: cmp    rax,QWORD PTR [r14+rbx*1+0x50]
    0x2d3beee: sete   al
    0x2d3bef1: jmp    2d3bef5
    0x2d3bef3: xor    eax,eax
    0x2d3bef5: add    rsp,0x8
    0x2d3bef9: pop    rbx
    0x2d3befa: pop    r14
    0x2d3befc: ret
    */
    throw "TODO: reconstruct 0x2d3bea0";
}
// XP2 pending 0x2d3bf00
bool GameCore::Shared::GameSummaryRepository::ClearDataSets() {
    /* XP2 assembly
    0x2d3bf00: push   rbx
    0x2d3bf01: mov    rbx,rdi
    0x2d3bf04: lea    rdi,[rbx+0x8]
    0x2d3bf08: mov    rsi,QWORD PTR [rbx+0x8]
    0x2d3bf0c: mov    rdx,QWORD PTR [rbx+0x10]
    0x2d3bf10: call   1f7eb00 <std::__1::vector<std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType>, std::__1::vector<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > > >, std::__1::allocator<std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType>, std::__1::vector<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > > > > >::erase(std::__1::__wrap_iter<std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType>, std::__1::vector<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > > > const*>, std::__1::__wrap_iter<std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType>, std::__1::vector<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > > > const*>)@plt>
    0x2d3bf15: mov    rax,QWORD PTR [rbx+0x10]
    0x2d3bf19: cmp    rax,QWORD PTR [rbx+0x8]
    0x2d3bf1d: sete   al
    0x2d3bf20: pop    rbx
    0x2d3bf21: ret
    */
    throw "TODO: reconstruct 0x2d3bf00";
}
// XP2 pending 0x2d3bf30
const char * GameCore::Shared::GameSummaryRepository::GetDataSetName(uint index) const {
    /* XP2 assembly
    0x2d3bf30: mov    ecx,esi
    0x2d3bf32: mov    rax,QWORD PTR [rdi+0x10]
    0x2d3bf36: sub    rax,QWORD PTR [rdi+0x8]
    0x2d3bf3a: sar    rax,0x3
    0x2d3bf3e: movabs rdx,0x4ec4ec4ec4ec4ec5
    0x2d3bf48: imul   rdx,rax
    0x2d3bf4c: cmp    rdx,rcx
    0x2d3bf4f: jbe    2d3bf67
    0x2d3bf51: mov    rax,QWORD PTR [rdi+0x8]
    0x2d3bf55: imul   rcx,rcx,0x68
    0x2d3bf59: test   BYTE PTR [rax+rcx*1],0x1
    0x2d3bf5d: jne    2d3bf6a
    0x2d3bf5f: add    rax,rcx
    0x2d3bf62: add    rax,0x1
    0x2d3bf66: ret
    0x2d3bf67: xor    eax,eax
    0x2d3bf69: ret
    0x2d3bf6a: mov    rax,QWORD PTR [rax+rcx*1+0x10]
    0x2d3bf6f: ret
    */
    throw "TODO: reconstruct 0x2d3bf30";
}
// XP2 pending 0x2d3bf70
const char * GameCore::Shared::GameSummaryRepository::GetDataSetDisplayName(uint index) const {
    /* XP2 assembly
    0x2d3bf70: mov    eax,esi
    0x2d3bf72: mov    rcx,QWORD PTR [rdi+0x10]
    0x2d3bf76: sub    rcx,QWORD PTR [rdi+0x8]
    0x2d3bf7a: sar    rcx,0x3
    0x2d3bf7e: movabs rdx,0x4ec4ec4ec4ec4ec5
    0x2d3bf88: imul   rdx,rcx
    0x2d3bf8c: cmp    rdx,rax
    0x2d3bf8f: jbe    2d3bfac
    0x2d3bf91: mov    rcx,QWORD PTR [rdi+0x8]
    0x2d3bf95: imul   rax,rax,0x68
    0x2d3bf99: test   BYTE PTR [rcx+rax*1+0x18],0x1
    0x2d3bf9e: jne    2d3bfaf
    0x2d3bfa0: add    rax,rcx
    0x2d3bfa3: add    rax,0x18
    0x2d3bfa7: add    rax,0x1
    0x2d3bfab: ret
    0x2d3bfac: xor    eax,eax
    0x2d3bfae: ret
    0x2d3bfaf: mov    rax,QWORD PTR [rcx+rax*1+0x28]
    0x2d3bfb4: ret
    */
    throw "TODO: reconstruct 0x2d3bf70";
}
// XP2 pending 0x2d3bfc0
const char * GameCore::Shared::GameSummaryRepository::GetDataSetDisplayDescription(uint index) const {
    /* XP2 assembly
    0x2d3bfc0: mov    eax,esi
    0x2d3bfc2: mov    rcx,QWORD PTR [rdi+0x10]
    0x2d3bfc6: sub    rcx,QWORD PTR [rdi+0x8]
    0x2d3bfca: sar    rcx,0x3
    0x2d3bfce: movabs rdx,0x4ec4ec4ec4ec4ec5
    0x2d3bfd8: imul   rdx,rcx
    0x2d3bfdc: cmp    rdx,rax
    0x2d3bfdf: jbe    2d3bffc
    0x2d3bfe1: mov    rcx,QWORD PTR [rdi+0x8]
    0x2d3bfe5: imul   rax,rax,0x68
    0x2d3bfe9: test   BYTE PTR [rcx+rax*1+0x30],0x1
    0x2d3bfee: jne    2d3bfff
    0x2d3bff0: add    rax,rcx
    0x2d3bff3: add    rax,0x30
    0x2d3bff7: add    rax,0x1
    0x2d3bffb: ret
    0x2d3bffc: xor    eax,eax
    0x2d3bffe: ret
    0x2d3bfff: mov    rax,QWORD PTR [rcx+rax*1+0x40]
    0x2d3c004: ret
    */
    throw "TODO: reconstruct 0x2d3bfc0";
}
// XP2 pending 0x2d3c010
bool GameCore::Shared::GameSummaryRepository::GetDataSetVisible(uint index) const {
    /* XP2 assembly
    0x2d3c010: mov    eax,esi
    0x2d3c012: mov    rcx,QWORD PTR [rdi+0x10]
    0x2d3c016: sub    rcx,QWORD PTR [rdi+0x8]
    0x2d3c01a: sar    rcx,0x3
    0x2d3c01e: movabs rdx,0x4ec4ec4ec4ec4ec5
    0x2d3c028: imul   rdx,rcx
    0x2d3c02c: cmp    rdx,rax
    0x2d3c02f: jbe    2d3c042
    0x2d3c031: mov    rcx,QWORD PTR [rdi+0x8]
    0x2d3c035: imul   rax,rax,0x68
    0x2d3c039: cmp    BYTE PTR [rcx+rax*1+0x48],0x0
    0x2d3c03e: setne  al
    0x2d3c041: ret
    0x2d3c042: xor    eax,eax
    0x2d3c044: ret
    */
    throw "TODO: reconstruct 0x2d3c010";
}
// XP2 pending 0x2d3c050
GameCore::Shared::GameSummaryRepository::DataSet GameCore::Shared::GameSummaryRepository::GetDataSetValues(uint index) const {
    /* XP2 assembly
    0x2d3c050: push   rbx
    0x2d3c051: mov    rbx,rdi
    0x2d3c054: mov    eax,edx
    0x2d3c056: mov    rcx,QWORD PTR [rsi+0x10]
    0x2d3c05a: sub    rcx,QWORD PTR [rsi+0x8]
    0x2d3c05e: sar    rcx,0x3
    0x2d3c062: movabs rdx,0x4ec4ec4ec4ec4ec5
    0x2d3c06c: imul   rdx,rcx
    0x2d3c070: cmp    rdx,rax
    0x2d3c073: jbe    2d3c08f
    0x2d3c075: mov    rcx,QWORD PTR [rsi+0x8]
    0x2d3c079: imul   rax,rax,0x68
    0x2d3c07d: lea    rsi,[rcx+rax*1]
    0x2d3c081: add    rsi,0x50
    0x2d3c085: mov    rdi,rbx
    0x2d3c088: call   1ec2c80 <std::__1::vector<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > >::vector(std::__1::vector<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > > const&)@plt>
    0x2d3c08d: jmp    2d3c09d
    0x2d3c08f: xorps  xmm0,xmm0
    0x2d3c092: movups XMMWORD PTR [rbx],xmm0
    0x2d3c095: mov    QWORD PTR [rbx+0x10],0x0
    0x2d3c09d: mov    rax,rbx
    0x2d3c0a0: pop    rbx
    0x2d3c0a1: ret
    */
    throw "TODO: reconstruct 0x2d3c050";
}
// XP2 pending 0x2d3c0b0
bool GameCore::Shared::GameSummaryRepository::HasDataSetValues(uint index) const {
    /* XP2 assembly
    0x2d3c0b0: mov    eax,esi
    0x2d3c0b2: mov    rcx,QWORD PTR [rdi+0x10]
    0x2d3c0b6: sub    rcx,QWORD PTR [rdi+0x8]
    0x2d3c0ba: sar    rcx,0x3
    0x2d3c0be: movabs rdx,0x4ec4ec4ec4ec4ec5
    0x2d3c0c8: imul   rdx,rcx
    0x2d3c0cc: cmp    rdx,rax
    0x2d3c0cf: jbe    2d3c0e7
    0x2d3c0d1: mov    rcx,QWORD PTR [rdi+0x8]
    0x2d3c0d5: imul   rax,rax,0x68
    0x2d3c0d9: mov    rdx,QWORD PTR [rcx+rax*1+0x58]
    0x2d3c0de: cmp    rdx,QWORD PTR [rcx+rax*1+0x50]
    0x2d3c0e3: setne  al
    0x2d3c0e6: ret
    0x2d3c0e7: xor    eax,eax
    0x2d3c0e9: ret
    */
    throw "TODO: reconstruct 0x2d3c0b0";
}
// XP2 pending 0x2d3c0f0
GameCore::Shared::GameSummaryRepository::DataSet GameCore::Shared::GameSummaryRepository::CoalesceDataSet(uint index, uint initialTurn, uint finalTurn) const {
    /* XP2 assembly
    0x2d3c0f0: push   rbp
    0x2d3c0f1: push   r15
    0x2d3c0f3: push   r14
    0x2d3c0f5: push   r13
    0x2d3c0f7: push   r12
    0x2d3c0f9: push   rbx
    0x2d3c0fa: sub    rsp,0xc8
    0x2d3c101: mov    DWORD PTR [rsp+0x28],r8d
    0x2d3c106: mov    r14d,ecx
    0x2d3c109: mov    rbp,rsi
    0x2d3c10c: mov    rbx,rdi
    0x2d3c10f: mov    r12d,edx
    0x2d3c112: mov    rax,QWORD PTR [rbp+0x10]
    0x2d3c116: sub    rax,QWORD PTR [rbp+0x8]
    0x2d3c11a: sar    rax,0x3
    0x2d3c11e: movabs rcx,0x4ec4ec4ec4ec4ec5
    0x2d3c128: imul   rcx,rax
    0x2d3c12c: cmp    rcx,r12
    0x2d3c12f: jbe    2d3c415
    0x2d3c135: lea    rdi,[rsp+0x48]
    0x2d3c13a: lea    rsi,[rsp+0x90]
    0x2d3c142: call   1f63ae0 <std::__1::__tree<std::__1::__value_type<unsigned int, std::__1::pair<unsigned int, FixedPointT<8u> > >, std::__1::__map_value_compare<unsigned int, std::__1::__value_type<unsigned int, std::__1::pair<unsigned int, FixedPointT<8u> > >, std::__1::less<unsigned int>, true>, std::__1::allocator<std::__1::__value_type<unsigned int, std::__1::pair<unsigned int, FixedPointT<8u> > > > >::__tree(std::__1::__map_value_compare<unsigned int, std::__1::__value_type<unsigned int, std::__1::pair<unsigned int, FixedPointT<8u> > >, std::__1::less<unsigned int>, true> const&)@plt>
    0x2d3c147: xorps  xmm0,xmm0
    0x2d3c14a: movups XMMWORD PTR [rbx],xmm0
    0x2d3c14d: mov    r15,rbx
    0x2d3c150: mov    QWORD PTR [rbx+0x10],0x0
    0x2d3c158: mov    rax,QWORD PTR [rbp+0x8]
    0x2d3c15c: imul   rbx,r12,0x68
    0x2d3c160: lea    rsi,[rax+rbx*1]
    0x2d3c164: add    rsi,0x18
    0x2d3c168: lea    rdi,[rsp+0x90]
    0x2d3c170: call   1e68730 <std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType>::tuple(std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> const&)@plt>
    0x2d3c175: mov    rax,QWORD PTR [rbp+0x8]
    0x2d3c179: lea    rsi,[rax+rbx*1]
    0x2d3c17d: add    rsi,0x50
    0x2d3c181: lea    rdi,[rsp+0x78]
    0x2d3c186: call   1ec2c80 <std::__1::vector<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > >::vector(std::__1::vector<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > > const&)@plt>
    0x2d3c18b: mov    rbp,QWORD PTR [rsp+0x78]
    0x2d3c190: mov    rax,QWORD PTR [rsp+0x80]
    0x2d3c198: mov    QWORD PTR [rsp+0x60],rax
    0x2d3c19d: cmp    rbp,rax
    0x2d3c1a0: mov    rbx,r15
    0x2d3c1a3: je     2d3c30c
    0x2d3c1a9: mov    eax,DWORD PTR [rsp+0xc4]
    0x2d3c1b0: mov    DWORD PTR [rsp+0x2c],eax
    0x2d3c1b4: mov    eax,r14d
    0x2d3c1b7: mov    QWORD PTR [rsp+0x68],rax
    0x2d3c1bc: lea    r14,[rsp+0x18]
    0x2d3c1c1: lea    r12,[rsp+0x38]
    0x2d3c1c6: mov    rdi,r14
    0x2d3c1c9: mov    rsi,rbp
    0x2d3c1cc: call   1f92a40 <std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >::tuple(std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > const&)@plt>
    0x2d3c1d1: mov    r15d,DWORD PTR [rsp+0x18]
    0x2d3c1d6: mov    r13d,DWORD PTR [rsp+0x1c]
    0x2d3c1db: mov    DWORD PTR [rsp+0x8],r15d
    0x2d3c1e0: mov    rax,QWORD PTR [rsp+0x68]
    0x2d3c1e5: mov    QWORD PTR [rsp+0xc],rax
    0x2d3c1ea: mov    rax,QWORD PTR [rsp+0x8]
    0x2d3c1ef: mov    ecx,DWORD PTR [rsp+0x10]
    0x2d3c1f3: mov    QWORD PTR [rsp+0x38],rax
    0x2d3c1f8: mov    DWORD PTR [rsp+0x40],ecx
    0x2d3c1fc: lea    rdi,[rsp+0x48]
    0x2d3c201: mov    rsi,r12
    0x2d3c204: mov    rdx,r12
    0x2d3c207: call   1e4bbc0 <std::__1::pair<std::__1::__tree_iterator<std::__1::__value_type<unsigned int, std::__1::pair<unsigned int, FixedPointT<8u> > >, std::__1::__tree_node<std::__1::__value_type<unsigned int, std::__1::pair<unsigned int, FixedPointT<8u> > >, void*>*, long>, bool> std::__1::__tree<std::__1::__value_type<unsigned int, std::__1::pair<unsigned int, FixedPointT<8u> > >, std::__1::__map_value_compare<unsigned int, std::__1::__value_type<unsigned int, std::__1::pair<unsigned int, FixedPointT<8u> > >, std::__1::less<unsigned int>, true>, std::__1::allocator<std::__1::__value_type<unsigned int, std::__1::pair<unsigned int, FixedPointT<8u> > > > >::__emplace_unique_key_args<unsigned int, std::__1::pair<unsigned int, std::__1::pair<unsigned int, int> > >(unsigned int const&, std::__1::pair<unsigned int, std::__1::pair<unsigned int, int> >&&)@plt>
    0x2d3c20c: mov    rdi,r12
    0x2d3c20f: mov    QWORD PTR [rsp+0x30],rbp
    0x2d3c214: mov    ebp,DWORD PTR [rax+0x20]
    0x2d3c217: mov    QWORD PTR [rsp+0x70],rax
    0x2d3c21c: mov    r14,rax
    0x2d3c21f: add    r14,0x24
    0x2d3c223: mov    r12,rdi
    0x2d3c226: mov    rsi,r14
    0x2d3c229: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2d3c22e: jmp    2d3c235
    0x2d3c230: add    QWORD PTR [rbx+0x8],0xc
    0x2d3c235: add    ebp,0x1
    0x2d3c238: cmp    ebp,r13d
    0x2d3c23b: jae    2d3c280
    0x2d3c23d: mov    DWORD PTR [rsp+0x8],r15d
    0x2d3c242: mov    DWORD PTR [rsp+0xc],ebp
    0x2d3c246: lea    rdi,[rsp+0x10]
    0x2d3c24b: mov    rsi,r12
    0x2d3c24e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2d3c253: mov    rdi,QWORD PTR [rbx+0x8]
    0x2d3c257: cmp    rdi,QWORD PTR [rbx+0x10]
    0x2d3c25b: jae    2d3c270
    0x2d3c25d: lea    rsi,[rsp+0x8]
    0x2d3c262: call   1ee0a90 <std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >::tuple(std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >&&)@plt>
    0x2d3c267: jmp    2d3c230
    0x2d3c269: nop    DWORD PTR [rax+0x0]
    0x2d3c270: mov    rdi,rbx
    0x2d3c273: lea    rsi,[rsp+0x8]
    0x2d3c278: call   1ef4210 <void std::__1::vector<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > >::__emplace_back_slow_path<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > >(std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >&&)@plt>
    0x2d3c27d: jmp    2d3c235
    0x2d3c27f: nop
    0x2d3c280: mov    rax,QWORD PTR [rsp+0x70]
    0x2d3c285: mov    DWORD PTR [rax+0x20],r13d
    0x2d3c289: cmp    DWORD PTR [rsp+0x2c],0x2
    0x2d3c28e: jne    2d3c2a0
    0x2d3c290: mov    rdi,r14
    0x2d3c293: lea    rsi,[rsp+0x20]
    0x2d3c298: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2d3c29d: jmp    2d3c2ad
    0x2d3c29f: nop
    0x2d3c2a0: mov    rdi,r14
    0x2d3c2a3: lea    rsi,[rsp+0x20]
    0x2d3c2a8: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2d3c2ad: mov    rbp,QWORD PTR [rsp+0x30]
    0x2d3c2b2: mov    DWORD PTR [rsp+0x8],r15d
    0x2d3c2b7: mov    DWORD PTR [rsp+0xc],r13d
    0x2d3c2bc: lea    rdi,[rsp+0x10]
    0x2d3c2c1: mov    rsi,r14
    0x2d3c2c4: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2d3c2c9: lea    r14,[rsp+0x18]
    0x2d3c2ce: mov    rdi,QWORD PTR [rbx+0x8]
    0x2d3c2d2: cmp    rdi,QWORD PTR [rbx+0x10]
    0x2d3c2d6: jae    2d3c2f0
    0x2d3c2d8: lea    rsi,[rsp+0x8]
    0x2d3c2dd: call   1ee0a90 <std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >::tuple(std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >&&)@plt>
    0x2d3c2e2: add    QWORD PTR [rbx+0x8],0xc
    0x2d3c2e7: jmp    2d3c2fd
    0x2d3c2e9: nop    DWORD PTR [rax+0x0]
    0x2d3c2f0: mov    rdi,rbx
    0x2d3c2f3: lea    rsi,[rsp+0x8]
    0x2d3c2f8: call   1ef4210 <void std::__1::vector<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > >::__emplace_back_slow_path<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > >(std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >&&)@plt>
    0x2d3c2fd: add    rbp,0xc
    0x2d3c301: cmp    rbp,QWORD PTR [rsp+0x60]
    0x2d3c306: jne    2d3c1c6
    0x2d3c30c: mov    r12,QWORD PTR [rsp+0x48]
    0x2d3c311: lea    rax,[rsp+0x50]
    0x2d3c316: cmp    r12,rax
    0x2d3c319: je     2d3c3f2
    0x2d3c31f: lea    rbp,[rsp+0x8]
    0x2d3c324: lea    r13,[rsp+0x38]
    0x2d3c329: lea    rsi,[r12+0x1c]
    0x2d3c32e: mov    rdi,rbp
    0x2d3c331: call   1e04000 <std::__1::pair<unsigned int const, std::__1::pair<unsigned int, FixedPointT<8u> > >::pair(std::__1::pair<unsigned int const, std::__1::pair<unsigned int, FixedPointT<8u> > > const&)@plt>
    0x2d3c336: mov    r14d,DWORD PTR [rsp+0x8]
    0x2d3c33b: mov    r15d,DWORD PTR [rsp+0xc]
    0x2d3c340: mov    rdi,r13
    0x2d3c343: lea    rsi,[rsp+0x10]
    0x2d3c348: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2d3c34d: jmp    2d3c355
    0x2d3c34f: nop
    0x2d3c350: add    QWORD PTR [rbx+0x8],0xc
    0x2d3c355: add    r15d,0x1
    0x2d3c359: cmp    r15d,DWORD PTR [rsp+0x28]
    0x2d3c35e: jae    2d3c39f
    0x2d3c360: mov    DWORD PTR [rsp+0x18],r14d
    0x2d3c365: mov    DWORD PTR [rsp+0x1c],r15d
    0x2d3c36a: lea    rdi,[rsp+0x20]
    0x2d3c36f: mov    rsi,r13
    0x2d3c372: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2d3c377: mov    rdi,QWORD PTR [rbx+0x8]
    0x2d3c37b: cmp    rdi,QWORD PTR [rbx+0x10]
    0x2d3c37f: jae    2d3c390
    0x2d3c381: lea    rsi,[rsp+0x18]
    0x2d3c386: call   1ee0a90 <std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >::tuple(std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >&&)@plt>
    0x2d3c38b: jmp    2d3c350
    0x2d3c38d: nop    DWORD PTR [rax]
    0x2d3c390: mov    rdi,rbx
    0x2d3c393: lea    rsi,[rsp+0x18]
    0x2d3c398: call   1ef4210 <void std::__1::vector<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > >::__emplace_back_slow_path<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > >(std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >&&)@plt>
    0x2d3c39d: jmp    2d3c355
    0x2d3c39f: mov    rax,QWORD PTR [r12+0x8]
    0x2d3c3a4: test   rax,rax
    0x2d3c3a7: je     2d3c3bd
    0x2d3c3a9: nop    DWORD PTR [rax+0x0]
    0x2d3c3b0: mov    rcx,rax
    0x2d3c3b3: mov    rax,QWORD PTR [rcx]
    0x2d3c3b6: test   rax,rax
    0x2d3c3b9: jne    2d3c3b0
    0x2d3c3bb: jmp    2d3c3e1
    0x2d3c3bd: mov    rcx,QWORD PTR [r12+0x10]
    0x2d3c3c2: cmp    QWORD PTR [rcx],r12
    0x2d3c3c5: je     2d3c3e1
    0x2d3c3c7: add    r12,0x10
    0x2d3c3cb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d3c3d0: mov    rax,QWORD PTR [r12]
    0x2d3c3d4: mov    rcx,QWORD PTR [rax+0x10]
    0x2d3c3d8: cmp    QWORD PTR [rcx],rax
    0x2d3c3db: lea    r12,[rax+0x10]
    0x2d3c3df: jne    2d3c3d0
    0x2d3c3e1: mov    r12,rcx
    0x2d3c3e4: lea    rax,[rsp+0x50]
    0x2d3c3e9: cmp    rcx,rax
    0x2d3c3ec: jne    2d3c329
    0x2d3c3f2: lea    rdi,[rsp+0x78]
    0x2d3c3f7: call   1f49730 <std::__1::__vector_base<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > >::~__vector_base()@plt>
    0x2d3c3fc: lea    rdi,[rsp+0x90]
    0x2d3c404: call   1e8b530 <std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType>::~tuple()@plt>
    0x2d3c409: lea    rdi,[rsp+0x48]
    0x2d3c40e: call   1f0dd20 <std::__1::map<unsigned int, std::__1::pair<unsigned int, FixedPointT<8u> >, std::__1::less<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, std::__1::pair<unsigned int, FixedPointT<8u> > > > >::~map()@plt>
    0x2d3c413: jmp    2d3c423
    0x2d3c415: xorps  xmm0,xmm0
    0x2d3c418: movups XMMWORD PTR [rbx],xmm0
    0x2d3c41b: mov    QWORD PTR [rbx+0x10],0x0
    0x2d3c423: mov    rax,rbx
    0x2d3c426: add    rsp,0xc8
    0x2d3c42d: pop    rbx
    0x2d3c42e: pop    r12
    0x2d3c430: pop    r13
    0x2d3c432: pop    r14
    0x2d3c434: pop    r15
    0x2d3c436: pop    rbp
    0x2d3c437: ret
    0x2d3c438: mov    rbp,rax
    0x2d3c43b: mov    rbx,r15
    0x2d3c43e: jmp    2d3c463
    0x2d3c440: mov    rbp,rax
    0x2d3c443: mov    rbx,r15
    0x2d3c446: jmp    2d3c470
    0x2d3c448: jmp    2d3c456
    0x2d3c44a: jmp    2d3c456
    0x2d3c44c: jmp    2d3c456
    0x2d3c44e: jmp    2d3c456
    0x2d3c450: jmp    2d3c456
    0x2d3c452: jmp    2d3c456
    0x2d3c454: jmp    2d3c456
    0x2d3c456: mov    rbp,rax
    0x2d3c459: lea    rdi,[rsp+0x78]
    0x2d3c45e: call   1f49730 <std::__1::__vector_base<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > >::~__vector_base()@plt>
    0x2d3c463: lea    rdi,[rsp+0x90]
    0x2d3c46b: call   1e8b530 <std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType>::~tuple()@plt>
    0x2d3c470: mov    rdi,rbx
    0x2d3c473: call   1f49730 <std::__1::__vector_base<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > >::~__vector_base()@plt>
    0x2d3c478: lea    rdi,[rsp+0x48]
    0x2d3c47d: call   1f0dd20 <std::__1::map<unsigned int, std::__1::pair<unsigned int, FixedPointT<8u> >, std::__1::less<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, std::__1::pair<unsigned int, FixedPointT<8u> > > > >::~map()@plt>
    0x2d3c482: mov    rdi,rbp
    0x2d3c485: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d3c0f0";
}
// XP2 pending 0x2d3c490
bool GameCore::Shared::GameSummaryRepository::GetDataSetValue(uint index, uint player, uint turn, GameCore::FixedPoint & value) const {
    /* XP2 assembly
    0x2d3c490: push   rbp
    0x2d3c491: push   r15
    0x2d3c493: push   r14
    0x2d3c495: push   r13
    0x2d3c497: push   r12
    0x2d3c499: push   rbx
    0x2d3c49a: push   rax
    0x2d3c49b: mov    r14,r8
    0x2d3c49e: mov    r15d,ecx
    0x2d3c4a1: mov    r12d,edx
    0x2d3c4a4: mov    eax,esi
    0x2d3c4a6: mov    rcx,QWORD PTR [rdi+0x10]
    0x2d3c4aa: sub    rcx,QWORD PTR [rdi+0x8]
    0x2d3c4ae: sar    rcx,0x3
    0x2d3c4b2: movabs rdx,0x4ec4ec4ec4ec4ec5
    0x2d3c4bc: imul   rdx,rcx
    0x2d3c4c0: cmp    rdx,rax
    0x2d3c4c3: jbe    2d3c529
    0x2d3c4c5: mov    rdx,QWORD PTR [rdi+0x8]
    0x2d3c4c9: imul   rax,rax,0x68
    0x2d3c4cd: mov    rbp,QWORD PTR [rdx+rax*1+0x58]
    0x2d3c4d2: xor    ecx,ecx
    0x2d3c4d4: cmp    rbp,QWORD PTR [rdx+rax*1+0x50]
    0x2d3c4d9: je     2d3c52d
    0x2d3c4db: lea    r13,[rdx+rax*1]
    0x2d3c4df: add    r13,0x50
    0x2d3c4e3: add    rbp,0xfffffffffffffffc
    0x2d3c4e7: xor    eax,eax
    0x2d3c4e9: nop    DWORD PTR [rax+0x0]
    0x2d3c4f0: cmp    DWORD PTR [rbp-0x8],r12d
    0x2d3c4f4: jne    2d3c516
    0x2d3c4f6: mov    ebx,DWORD PTR [rbp-0x4]
    0x2d3c4f9: cmp    ebx,r15d
    0x2d3c4fc: je     2d3c540
    0x2d3c4fe: cmp    ebx,ecx
    0x2d3c500: jbe    2d3c516
    0x2d3c502: cmp    ebx,r15d
    0x2d3c505: jae    2d3c516
    0x2d3c507: mov    rdi,r14
    0x2d3c50a: mov    rsi,rbp
    0x2d3c50d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2d3c512: mov    al,0x1
    0x2d3c514: mov    ecx,ebx
    0x2d3c516: lea    rdx,[rbp-0xc]
    0x2d3c51a: add    rbp,0xfffffffffffffff8
    0x2d3c51e: cmp    rbp,QWORD PTR [r13+0x0]
    0x2d3c522: mov    rbp,rdx
    0x2d3c525: jne    2d3c4f0
    0x2d3c527: jmp    2d3c52f
    0x2d3c529: xor    eax,eax
    0x2d3c52b: jmp    2d3c531
    0x2d3c52d: xor    eax,eax
    0x2d3c52f: and    al,0x1
    0x2d3c531: add    rsp,0x8
    0x2d3c535: pop    rbx
    0x2d3c536: pop    r12
    0x2d3c538: pop    r13
    0x2d3c53a: pop    r14
    0x2d3c53c: pop    r15
    0x2d3c53e: pop    rbp
    0x2d3c53f: ret
    0x2d3c540: mov    rdi,r14
    0x2d3c543: mov    rsi,rbp
    0x2d3c546: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2d3c54b: mov    al,0x1
    0x2d3c54d: jmp    2d3c531
    */
    throw "TODO: reconstruct 0x2d3c490";
}
// XP2 pending 0x2d3c550
bool GameCore::Shared::GameSummaryRepository::SetDataSetValue(uint index, uint player, uint turn, GameCore::FixedPoint value) {
    /* XP2 assembly
    0x2d3c550: push   rbx
    0x2d3c551: sub    rsp,0x10
    0x2d3c555: mov    DWORD PTR [rsp+0xc],edx
    0x2d3c559: mov    DWORD PTR [rsp+0x8],ecx
    0x2d3c55d: mov    eax,esi
    0x2d3c55f: mov    rcx,QWORD PTR [rdi+0x10]
    0x2d3c563: sub    rcx,QWORD PTR [rdi+0x8]
    0x2d3c567: sar    rcx,0x3
    0x2d3c56b: movabs rsi,0x4ec4ec4ec4ec4ec5
    0x2d3c575: imul   rsi,rcx
    0x2d3c579: cmp    rsi,rax
    0x2d3c57c: jbe    2d3c5b5
    0x2d3c57e: mov    rcx,QWORD PTR [rdi+0x8]
    0x2d3c582: imul   rax,rax,0x68
    0x2d3c586: mov    rdi,QWORD PTR [rcx+rax*1+0x58]
    0x2d3c58b: cmp    rdi,QWORD PTR [rcx+rax*1+0x60]
    0x2d3c590: jae    2d3c5b9
    0x2d3c592: lea    rbx,[rcx+rax*1]
    0x2d3c596: add    rbx,0x58
    0x2d3c59a: mov    DWORD PTR [rdi],edx
    0x2d3c59c: mov    eax,DWORD PTR [rsp+0x8]
    0x2d3c5a0: mov    DWORD PTR [rdi+0x4],eax
    0x2d3c5a3: add    rdi,0x8
    0x2d3c5a7: mov    rsi,r8
    0x2d3c5aa: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2d3c5af: add    QWORD PTR [rbx],0xc
    0x2d3c5b3: jmp    2d3c5d3
    0x2d3c5b5: xor    eax,eax
    0x2d3c5b7: jmp    2d3c5d5
    0x2d3c5b9: lea    rdi,[rcx+rax*1]
    0x2d3c5bd: add    rdi,0x50
    0x2d3c5c1: lea    rsi,[rsp+0xc]
    0x2d3c5c6: lea    rdx,[rsp+0x8]
    0x2d3c5cb: mov    rcx,r8
    0x2d3c5ce: call   1e7bdd0 <void std::__1::vector<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > >::__emplace_back_slow_path<unsigned int&, unsigned int&, FixedPointT<8u>&>(unsigned int&, unsigned int&, FixedPointT<8u>&)@plt>
    0x2d3c5d3: mov    al,0x1
    0x2d3c5d5: add    rsp,0x10
    0x2d3c5d9: pop    rbx
    0x2d3c5da: ret
    */
    throw "TODO: reconstruct 0x2d3c550";
}
// XP2 pending 0x2d3c5e0
bool GameCore::Shared::GameSummaryRepository::AddValueToDataSet(uint index, uint player, uint turn, GameCore::FixedPoint value) {
    /* XP2 assembly
    0x2d3c5e0: push   rbx
    0x2d3c5e1: sub    rsp,0x10
    0x2d3c5e5: mov    DWORD PTR [rsp+0xc],edx
    0x2d3c5e9: mov    DWORD PTR [rsp+0x8],ecx
    0x2d3c5ed: mov    eax,esi
    0x2d3c5ef: mov    rcx,QWORD PTR [rdi+0x10]
    0x2d3c5f3: sub    rcx,QWORD PTR [rdi+0x8]
    0x2d3c5f7: sar    rcx,0x3
    0x2d3c5fb: movabs rdx,0x4ec4ec4ec4ec4ec5
    0x2d3c605: imul   rdx,rcx
    0x2d3c609: cmp    rdx,rax
    0x2d3c60c: jbe    2d3c688
    0x2d3c60e: mov    rcx,QWORD PTR [rdi+0x8]
    0x2d3c612: imul   rax,rax,0x68
    0x2d3c616: lea    rdi,[rcx+rax*1]
    0x2d3c61a: add    rdi,0x50
    0x2d3c61e: mov    rsi,QWORD PTR [rcx+rax*1+0x58]
    0x2d3c623: cmp    rsi,QWORD PTR [rcx+rax*1+0x50]
    0x2d3c628: je     2d3c675
    0x2d3c62a: mov    r11d,DWORD PTR [rsp+0xc]
    0x2d3c62f: mov    r10d,DWORD PTR [rsp+0x8]
    0x2d3c634: lea    rax,[rsi-0x4]
    0x2d3c638: xor    r9d,r9d
    0x2d3c63b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d3c640: cmp    DWORD PTR [rax-0x8],r11d
    0x2d3c644: jne    2d3c665
    0x2d3c646: mov    edx,DWORD PTR [rax-0x4]
    0x2d3c649: cmp    edx,r10d
    0x2d3c64c: je     2d3c690
    0x2d3c64e: cmp    edx,r9d
    0x2d3c651: seta   cl
    0x2d3c654: cmp    edx,r10d
    0x2d3c657: setb   bl
    0x2d3c65a: test   cl,bl
    0x2d3c65c: je     2d3c665
    0x2d3c65e: lea    rsi,[rax+0x4]
    0x2d3c662: mov    r9d,edx
    0x2d3c665: lea    rcx,[rax-0xc]
    0x2d3c669: add    rax,0xfffffffffffffff8
    0x2d3c66d: cmp    rax,QWORD PTR [rdi]
    0x2d3c670: mov    rax,rcx
    0x2d3c673: jne    2d3c640
    0x2d3c675: lea    rdx,[rsp+0xc]
    0x2d3c67a: lea    rcx,[rsp+0x8]
    0x2d3c67f: call   1e17b70 <std::__1::__wrap_iter<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >*> std::__1::vector<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > >::emplace<unsigned int&, unsigned int&, FixedPointT<8u>&>(std::__1::__wrap_iter<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > const*>, unsigned int&, unsigned int&, FixedPointT<8u>&)@plt>
    0x2d3c684: mov    al,0x1
    0x2d3c686: jmp    2d3c68a
    0x2d3c688: xor    eax,eax
    0x2d3c68a: add    rsp,0x10
    0x2d3c68e: pop    rbx
    0x2d3c68f: ret
    0x2d3c690: mov    rdi,rax
    0x2d3c693: mov    rsi,r8
    0x2d3c696: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2d3c69b: jmp    2d3c684
    */
    throw "TODO: reconstruct 0x2d3c5e0";
}
// XP2 pending 0x2d3c6a0
GameCore::FixedPoint GameCore::Shared::GameSummaryRepository::SumTurnDataForPlayer(uint index, uint player, uint turn) const {
    /* XP2 assembly
    0x2d3c6a0: push   rbp
    0x2d3c6a1: push   r15
    0x2d3c6a3: push   r14
    0x2d3c6a5: push   r13
    0x2d3c6a7: push   r12
    0x2d3c6a9: push   rbx
    0x2d3c6aa: push   rax
    0x2d3c6ab: mov    r13d,r8d
    0x2d3c6ae: mov    r12d,ecx
    0x2d3c6b1: mov    ebx,edx
    0x2d3c6b3: mov    r15,rsi
    0x2d3c6b6: mov    r14,rdi
    0x2d3c6b9: xor    esi,esi
    0x2d3c6bb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2d3c6c0: mov    eax,ebx
    0x2d3c6c2: mov    rcx,QWORD PTR [r15+0x10]
    0x2d3c6c6: sub    rcx,QWORD PTR [r15+0x8]
    0x2d3c6ca: sar    rcx,0x3
    0x2d3c6ce: movabs rdx,0x4ec4ec4ec4ec4ec5
    0x2d3c6d8: imul   rdx,rcx
    0x2d3c6dc: cmp    rdx,rax
    0x2d3c6df: jbe    2d3c721
    0x2d3c6e1: mov    rcx,QWORD PTR [r15+0x8]
    0x2d3c6e5: imul   rax,rax,0x68
    0x2d3c6e9: mov    rbx,QWORD PTR [rcx+rax*1+0x50]
    0x2d3c6ee: cmp    rbx,QWORD PTR [rcx+rax*1+0x58]
    0x2d3c6f3: je     2d3c721
    0x2d3c6f5: lea    rbp,[rcx+rax*1]
    0x2d3c6f9: add    rbp,0x58
    0x2d3c6fd: nop    DWORD PTR [rax]
    0x2d3c700: cmp    DWORD PTR [rbx],r12d
    0x2d3c703: jne    2d3c717
    0x2d3c705: cmp    DWORD PTR [rbx+0x4],r13d
    0x2d3c709: ja     2d3c717
    0x2d3c70b: lea    rsi,[rbx+0x8]
    0x2d3c70f: mov    rdi,r14
    0x2d3c712: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2d3c717: add    rbx,0xc
    0x2d3c71b: cmp    rbx,QWORD PTR [rbp+0x0]
    0x2d3c71f: jne    2d3c700
    0x2d3c721: mov    rax,r14
    0x2d3c724: add    rsp,0x8
    0x2d3c728: pop    rbx
    0x2d3c729: pop    r12
    0x2d3c72b: pop    r13
    0x2d3c72d: pop    r14
    0x2d3c72f: pop    r15
    0x2d3c731: pop    rbp
    0x2d3c732: ret
    */
    throw "TODO: reconstruct 0x2d3c6a0";
}
// XP2 pending 0x2d3c740
bool GameCore::Shared::GameSummaryRepository::AddMoment(GameCore::Shared::GameSummaryRepository::Moment kMoment) {
    /* XP2 assembly
    0x2d3c740: push   rbx
    0x2d3c741: mov    rbx,rdi
    0x2d3c744: mov    rdi,QWORD PTR [rbx+0x28]
    0x2d3c748: cmp    rdi,QWORD PTR [rbx+0x30]
    0x2d3c74c: jae    2d3c75d
    0x2d3c74e: call   1e79a80 <GameCore::Shared::GameSummaryRepository::Moment::Moment(GameCore::Shared::GameSummaryRepository::Moment&&)@plt>
    0x2d3c753: add    QWORD PTR [rbx+0x28],0x98
    0x2d3c75b: jmp    2d3c769
    0x2d3c75d: add    rbx,0x20
    0x2d3c761: mov    rdi,rbx
    0x2d3c764: call   1e9c770 <void std::__1::vector<GameCore::Shared::GameSummaryRepository::Moment, std::__1::allocator<GameCore::Shared::GameSummaryRepository::Moment> >::__emplace_back_slow_path<GameCore::Shared::GameSummaryRepository::Moment>(GameCore::Shared::GameSummaryRepository::Moment&&)@plt>
    0x2d3c769: mov    al,0x1
    0x2d3c76b: pop    rbx
    0x2d3c76c: ret
    */
    throw "TODO: reconstruct 0x2d3c740";
}
// XP2 pending 0x2d3c770
bool GameCore::Shared::GameSummaryRepository::ClearMoments() {
    /* XP2 assembly
    0x2d3c770: push   r15
    0x2d3c772: push   r14
    0x2d3c774: push   r12
    0x2d3c776: push   rbx
    0x2d3c777: push   rax
    0x2d3c778: mov    r14,rdi
    0x2d3c77b: mov    r15,QWORD PTR [r14+0x20]
    0x2d3c77f: mov    rbx,QWORD PTR [r14+0x28]
    0x2d3c783: cmp    rbx,r15
    0x2d3c786: je     2d3c7b8
    0x2d3c788: mov    r12,r15
    0x2d3c78b: sub    r12,rbx
    0x2d3c78e: add    rbx,0xffffffffffffff68
    0x2d3c795: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d3c7a0: mov    rdi,rbx
    0x2d3c7a3: call   1f0ea00 <GameCore::Shared::GameSummaryRepository::Moment::~Moment()@plt>
    0x2d3c7a8: add    rbx,0xffffffffffffff68
    0x2d3c7af: add    r12,0x98
    0x2d3c7b6: jne    2d3c7a0
    0x2d3c7b8: mov    QWORD PTR [r14+0x28],r15
    0x2d3c7bc: mov    al,0x1
    0x2d3c7be: add    rsp,0x8
    0x2d3c7c2: pop    rbx
    0x2d3c7c3: pop    r12
    0x2d3c7c5: pop    r14
    0x2d3c7c7: pop    r15
    0x2d3c7c9: ret
    */
    throw "TODO: reconstruct 0x2d3c770";
}
// XP2 pending 0x2d3c7d0
uint GameCore::Shared::GameSummaryRepository::GetMomentCount() const {
    /* XP2 assembly
    0x2d3c7d0: mov    rax,QWORD PTR [rdi+0x28]
    0x2d3c7d4: sub    rax,QWORD PTR [rdi+0x20]
    0x2d3c7d8: shr    rax,0x3
    0x2d3c7dc: imul   eax,eax,0x286bca1b
    0x2d3c7e2: ret
    */
    throw "TODO: reconstruct 0x2d3c7d0";
}
// XP2 pending 0x2d3c7f0
bool GameCore::Shared::GameSummaryRepository::GetMoment(uint index, GameCore::Shared::GameSummaryRepository::Moment & message) const {
    /* XP2 assembly
    0x2d3c7f0: push   rax
    0x2d3c7f1: mov    eax,esi
    0x2d3c7f3: mov    rcx,QWORD PTR [rdi+0x28]
    0x2d3c7f7: sub    rcx,QWORD PTR [rdi+0x20]
    0x2d3c7fb: sar    rcx,0x3
    0x2d3c7ff: movabs rsi,0x86bca1af286bca1b
    0x2d3c809: imul   rsi,rcx
    0x2d3c80d: cmp    rsi,rax
    0x2d3c810: jbe    2d3c829
    0x2d3c812: imul   rsi,rax,0x98
    0x2d3c819: add    rsi,QWORD PTR [rdi+0x20]
    0x2d3c81d: mov    rdi,rdx
    0x2d3c820: call   1f04230 <GameCore::Shared::GameSummaryRepository::Moment::operator=(GameCore::Shared::GameSummaryRepository::Moment const&)@plt>
    0x2d3c825: mov    al,0x1
    0x2d3c827: jmp    2d3c82b
    0x2d3c829: xor    eax,eax
    0x2d3c82b: pop    rcx
    0x2d3c82c: ret
    */
    throw "TODO: reconstruct 0x2d3c7f0";
}
// XP2 pending 0x2d3c830
bool GameCore::Shared::GameSummaryRepository::GetPlotState(uint turn, uint plotIndex, GameCore::Shared::GameSummaryRepository::PlotState & state) const {
    /* XP2 assembly
    0x2d3c830: mov    r8,QWORD PTR [rdi+0x40]
    0x2d3c834: xor    r9d,r9d
    0x2d3c837: cmp    r8,QWORD PTR [rdi+0x38]
    0x2d3c83b: je     2d3c883
    0x2d3c83d: xor    eax,eax
    0x2d3c83f: nop
    0x2d3c840: cmp    DWORD PTR [r8-0x18],edx
    0x2d3c844: jne    2d3c877
    0x2d3c846: mov    r10d,DWORD PTR [r8-0x1c]
    0x2d3c84a: cmp    r10d,esi
    0x2d3c84d: je     2d3c888
    0x2d3c84f: cmp    r10d,r9d
    0x2d3c852: jbe    2d3c877
    0x2d3c854: cmp    r10d,esi
    0x2d3c857: jae    2d3c877
    0x2d3c859: movzx  eax,BYTE PTR [r8-0x2]
    0x2d3c85e: mov    BYTE PTR [rcx+0x12],al
    0x2d3c861: movzx  eax,WORD PTR [r8-0x4]
    0x2d3c866: mov    WORD PTR [rcx+0x10],ax
    0x2d3c86a: movups xmm0,XMMWORD PTR [r8-0x14]
    0x2d3c86f: movups XMMWORD PTR [rcx],xmm0
    0x2d3c872: mov    al,0x1
    0x2d3c874: mov    r9d,r10d
    0x2d3c877: add    r8,0xffffffffffffffe4
    0x2d3c87b: cmp    r8,QWORD PTR [rdi+0x38]
    0x2d3c87f: jne    2d3c840
    0x2d3c881: jmp    2d3c885
    0x2d3c883: xor    eax,eax
    0x2d3c885: and    al,0x1
    0x2d3c887: ret
    0x2d3c888: mov    al,BYTE PTR [r8-0x2]
    0x2d3c88c: mov    BYTE PTR [rcx+0x12],al
    0x2d3c88f: movzx  eax,WORD PTR [r8-0x4]
    0x2d3c894: mov    WORD PTR [rcx+0x10],ax
    0x2d3c898: movups xmm0,XMMWORD PTR [r8-0x14]
    0x2d3c89d: movups XMMWORD PTR [rcx],xmm0
    0x2d3c8a0: mov    al,0x1
    0x2d3c8a2: ret
    */
    throw "TODO: reconstruct 0x2d3c830";
}
// XP2 pending 0x2d3c8b0
bool GameCore::Shared::GameSummaryRepository::SetPlotState(uint turn, uint plotIndex, GameCore::Shared::GameSummaryRepository::PlotState state) {
    /* XP2 assembly
    0x2d3c8b0: push   r15
    0x2d3c8b2: push   r14
    0x2d3c8b4: push   rbx
    0x2d3c8b5: sub    rsp,0x20
    0x2d3c8b9: mov    rbx,rdi
    0x2d3c8bc: lea    r14,[rsp+0x40]
    0x2d3c8c1: mov    DWORD PTR [rsp+0x4],esi
    0x2d3c8c5: mov    DWORD PTR [rsp],edx
    0x2d3c8c8: lea    r15,[rsp+0x8]
    0x2d3c8cd: mov    rdi,r15
    0x2d3c8d0: call   1fa67c0 <GameCore::Shared::GameSummaryRepository::PlotState::PlotState()@plt>
    0x2d3c8d5: mov    esi,DWORD PTR [rsp+0x4]
    0x2d3c8d9: mov    edx,DWORD PTR [rsp]
    0x2d3c8dc: mov    rdi,rbx
    0x2d3c8df: mov    rcx,r15
    0x2d3c8e2: call   1ef1870 <GameCore::Shared::GameSummaryRepository::GetPlotState(unsigned int, unsigned int, GameCore::Shared::GameSummaryRepository::PlotState&) const@plt>
    0x2d3c8e7: test   al,al
    0x2d3c8e9: je     2d3c8fc
    0x2d3c8eb: lea    rdi,[rsp+0x8]
    0x2d3c8f0: mov    rsi,r14
    0x2d3c8f3: call   1e30590 <GameCore::Shared::GameSummaryRepository::PlotState::operator==(GameCore::Shared::GameSummaryRepository::PlotState const&) const@plt>
    0x2d3c8f8: test   al,al
    0x2d3c8fa: jne    2d3c93f
    0x2d3c8fc: mov    rax,QWORD PTR [rbx+0x40]
    0x2d3c900: cmp    rax,QWORD PTR [rbx+0x48]
    0x2d3c904: jae    2d3c928
    0x2d3c906: mov    ecx,DWORD PTR [rsp+0x4]
    0x2d3c90a: mov    DWORD PTR [rax],ecx
    0x2d3c90c: mov    ecx,DWORD PTR [rsp]
    0x2d3c90f: mov    DWORD PTR [rax+0x4],ecx
    0x2d3c912: mov    ecx,DWORD PTR [r14+0x10]
    0x2d3c916: mov    DWORD PTR [rax+0x18],ecx
    0x2d3c919: movups xmm0,XMMWORD PTR [r14]
    0x2d3c91d: movups XMMWORD PTR [rax+0x8],xmm0
    0x2d3c921: add    QWORD PTR [rbx+0x40],0x1c
    0x2d3c926: jmp    2d3c93f
    0x2d3c928: add    rbx,0x38
    0x2d3c92c: lea    rsi,[rsp+0x4]
    0x2d3c931: mov    rdx,rsp
    0x2d3c934: mov    rdi,rbx
    0x2d3c937: mov    rcx,r14
    0x2d3c93a: call   1eada60 <void std::__1::vector<std::__1::tuple<unsigned int, unsigned int, GameCore::Shared::GameSummaryRepository::PlotState>, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, GameCore::Shared::GameSummaryRepository::PlotState> > >::__emplace_back_slow_path<unsigned int&, unsigned int&, GameCore::Shared::GameSummaryRepository::PlotState>(unsigned int&, unsigned int&, GameCore::Shared::GameSummaryRepository::PlotState&&)@plt>
    0x2d3c93f: mov    al,0x1
    0x2d3c941: add    rsp,0x20
    0x2d3c945: pop    rbx
    0x2d3c946: pop    r14
    0x2d3c948: pop    r15
    0x2d3c94a: ret
    */
    throw "TODO: reconstruct 0x2d3c8b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Shared::GameSummaryRepository::Moment
// XP2 pending 0x2a26050
GameCore::Shared::GameSummaryRepository::Moment::~Moment() {
    /* XP2 assembly
    0x2a26050: add    rdi,0x8
    0x2a26054: jmp    1e2f960 <Localization::String::~String()@plt>
    */
    throw "TODO: reconstruct 0x2a26050";
}
// XP2 pending 0x2d3d130
GameCore::Shared::GameSummaryRepository::Moment & GameCore::Shared::GameSummaryRepository::Moment::operator=(const GameCore::Shared::GameSummaryRepository::Moment &) {
    /* XP2 assembly
    0x2d3d130: push   r14
    0x2d3d132: push   rbx
    0x2d3d133: push   rax
    0x2d3d134: mov    r14,rsi
    0x2d3d137: mov    rbx,rdi
    0x2d3d13a: mov    rax,QWORD PTR [r14]
    0x2d3d13d: mov    QWORD PTR [rbx],rax
    0x2d3d140: lea    rdi,[rbx+0x8]
    0x2d3d144: lea    rsi,[r14+0x8]
    0x2d3d148: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2d3d14d: movups xmm0,XMMWORD PTR [r14+0x88]
    0x2d3d155: movups XMMWORD PTR [rbx+0x88],xmm0
    0x2d3d15c: mov    rax,rbx
    0x2d3d15f: add    rsp,0x8
    0x2d3d163: pop    rbx
    0x2d3d164: pop    r14
    0x2d3d166: ret
    */
    throw "TODO: reconstruct 0x2d3d130";
}
// XP2 pending 0x2d3da40
GameCore::Shared::GameSummaryRepository::Moment::Moment(const GameCore::Shared::GameSummaryRepository::Moment &) {
    /* XP2 assembly
    0x2d3da40: push   r14
    0x2d3da42: push   rbx
    0x2d3da43: push   rax
    0x2d3da44: mov    rbx,rsi
    0x2d3da47: mov    r14,rdi
    0x2d3da4a: mov    rax,QWORD PTR [rbx]
    0x2d3da4d: mov    QWORD PTR [r14],rax
    0x2d3da50: lea    rdi,[r14+0x8]
    0x2d3da54: lea    rsi,[rbx+0x8]
    0x2d3da58: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2d3da5d: movups xmm0,XMMWORD PTR [rbx+0x88]
    0x2d3da64: movups XMMWORD PTR [r14+0x88],xmm0
    0x2d3da6c: add    rsp,0x8
    0x2d3da70: pop    rbx
    0x2d3da71: pop    r14
    0x2d3da73: ret
    */
    throw "TODO: reconstruct 0x2d3da40";
}
// XP2 pending 0x2d3db60
GameCore::Shared::GameSummaryRepository::Moment::Moment(GameCore::Shared::GameSummaryRepository::Moment &&) {
    /* XP2 assembly
    0x2d3db60: push   r14
    0x2d3db62: push   rbx
    0x2d3db63: push   rax
    0x2d3db64: mov    rbx,rsi
    0x2d3db67: mov    r14,rdi
    0x2d3db6a: mov    rax,QWORD PTR [rbx]
    0x2d3db6d: mov    QWORD PTR [r14],rax
    0x2d3db70: lea    rdi,[r14+0x8]
    0x2d3db74: lea    rsi,[rbx+0x8]
    0x2d3db78: call   1f16c20 <Localization::String::String(Localization::String&&)@plt>
    0x2d3db7d: movups xmm0,XMMWORD PTR [rbx+0x88]
    0x2d3db84: movups XMMWORD PTR [r14+0x88],xmm0
    0x2d3db8c: add    rsp,0x8
    0x2d3db90: pop    rbx
    0x2d3db91: pop    r14
    0x2d3db93: ret
    */
    throw "TODO: reconstruct 0x2d3db60";
}
// XP2 pending 0x2d3b3f0
GameCore::Shared::GameSummaryRepository::Moment::Moment() {
    /* XP2 assembly
    0x2d3b3f0: push   rbx
    0x2d3b3f1: mov    rbx,rdi
    0x2d3b3f4: mov    QWORD PTR [rbx],0x0
    0x2d3b3fb: lea    rdi,[rbx+0x8]
    0x2d3b3ff: call   1eeb740 <Localization::String::String()@plt>
    0x2d3b404: pcmpeqd xmm0,xmm0
    0x2d3b408: movdqu XMMWORD PTR [rbx+0x88],xmm0
    0x2d3b410: pop    rbx
    0x2d3b411: ret
    */
    throw "TODO: reconstruct 0x2d3b3f0";
}
// XP2 pending 0x2d3b420
bool GameCore::Shared::GameSummaryRepository::Moment::operator==(const GameCore::Shared::GameSummaryRepository::Moment & rhs) const {
    /* XP2 assembly
    0x2d3b420: mov    eax,DWORD PTR [rdi]
    0x2d3b422: cmp    eax,DWORD PTR [rsi]
    0x2d3b424: jne    2d3b47a
    0x2d3b426: mov    eax,DWORD PTR [rdi+0x4]
    0x2d3b429: cmp    eax,DWORD PTR [rsi+0x4]
    0x2d3b42c: jne    2d3b47d
    0x2d3b42e: movzx  eax,WORD PTR [rdi+0x88]
    0x2d3b435: cmp    ax,WORD PTR [rsi+0x88]
    0x2d3b43c: jne    2d3b480
    0x2d3b43e: movzx  eax,WORD PTR [rdi+0x8a]
    0x2d3b445: cmp    ax,WORD PTR [rsi+0x8a]
    0x2d3b44c: jne    2d3b483
    0x2d3b44e: mov    eax,DWORD PTR [rdi+0x8c]
    0x2d3b454: cmp    eax,DWORD PTR [rsi+0x8c]
    0x2d3b45a: jne    2d3b486
    0x2d3b45c: mov    eax,DWORD PTR [rdi+0x90]
    0x2d3b462: cmp    eax,DWORD PTR [rsi+0x90]
    0x2d3b468: jne    2d3b489
    0x2d3b46a: mov    eax,DWORD PTR [rdi+0x94]
    0x2d3b470: cmp    eax,DWORD PTR [rsi+0x94]
    0x2d3b476: sete   al
    0x2d3b479: ret
    0x2d3b47a: xor    eax,eax
    0x2d3b47c: ret
    0x2d3b47d: xor    eax,eax
    0x2d3b47f: ret
    0x2d3b480: xor    eax,eax
    0x2d3b482: ret
    0x2d3b483: xor    eax,eax
    0x2d3b485: ret
    0x2d3b486: xor    eax,eax
    0x2d3b488: ret
    0x2d3b489: xor    eax,eax
    0x2d3b48b: ret
    */
    throw "TODO: reconstruct 0x2d3b420";
}
// XP2 pending 0x2d3b490
bool GameCore::Shared::GameSummaryRepository::Moment::operator<(const GameCore::Shared::GameSummaryRepository::Moment & rhs) const {
    /* XP2 assembly
    0x2d3b490: mov    eax,DWORD PTR [rdi]
    0x2d3b492: cmp    eax,DWORD PTR [rsi]
    0x2d3b494: jae    2d3b4ea
    0x2d3b496: mov    eax,DWORD PTR [rdi+0x4]
    0x2d3b499: cmp    eax,DWORD PTR [rsi+0x4]
    0x2d3b49c: jae    2d3b4ed
    0x2d3b49e: movzx  eax,WORD PTR [rdi+0x88]
    0x2d3b4a5: cmp    ax,WORD PTR [rsi+0x88]
    0x2d3b4ac: jae    2d3b4f0
    0x2d3b4ae: movzx  eax,WORD PTR [rdi+0x8a]
    0x2d3b4b5: cmp    ax,WORD PTR [rsi+0x8a]
    0x2d3b4bc: jae    2d3b4f3
    0x2d3b4be: mov    eax,DWORD PTR [rdi+0x8c]
    0x2d3b4c4: cmp    eax,DWORD PTR [rsi+0x8c]
    0x2d3b4ca: jae    2d3b4f6
    0x2d3b4cc: mov    eax,DWORD PTR [rdi+0x90]
    0x2d3b4d2: cmp    eax,DWORD PTR [rsi+0x90]
    0x2d3b4d8: jge    2d3b4f9
    0x2d3b4da: mov    eax,DWORD PTR [rdi+0x94]
    0x2d3b4e0: cmp    eax,DWORD PTR [rsi+0x94]
    0x2d3b4e6: setl   al
    0x2d3b4e9: ret
    0x2d3b4ea: xor    eax,eax
    0x2d3b4ec: ret
    0x2d3b4ed: xor    eax,eax
    0x2d3b4ef: ret
    0x2d3b4f0: xor    eax,eax
    0x2d3b4f2: ret
    0x2d3b4f3: xor    eax,eax
    0x2d3b4f5: ret
    0x2d3b4f6: xor    eax,eax
    0x2d3b4f8: ret
    0x2d3b4f9: xor    eax,eax
    0x2d3b4fb: ret
    */
    throw "TODO: reconstruct 0x2d3b490";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Shared::GameSummaryRepository::PlotState
// XP2 pending 0x2d3b500
GameCore::Shared::GameSummaryRepository::PlotState::PlotState() {
    /* XP2 assembly
    0x2d3b500: xorps  xmm0,xmm0
    0x2d3b503: movups XMMWORD PTR [rdi],xmm0
    0x2d3b506: mov    WORD PTR [rdi+0x10],0xffff
    0x2d3b50c: mov    BYTE PTR [rdi+0x12],0x0
    0x2d3b510: ret
    */
    throw "TODO: reconstruct 0x2d3b500";
}
// XP2 pending 0x2d3b520
bool GameCore::Shared::GameSummaryRepository::PlotState::operator==(const GameCore::Shared::GameSummaryRepository::PlotState & rhs) const {
    /* XP2 assembly
    0x2d3b520: mov    eax,DWORD PTR [rdi]
    0x2d3b522: cmp    eax,DWORD PTR [rsi]
    0x2d3b524: jne    2d3b552
    0x2d3b526: mov    eax,DWORD PTR [rdi+0x4]
    0x2d3b529: cmp    eax,DWORD PTR [rsi+0x4]
    0x2d3b52c: jne    2d3b555
    0x2d3b52e: mov    eax,DWORD PTR [rdi+0x8]
    0x2d3b531: cmp    eax,DWORD PTR [rsi+0x8]
    0x2d3b534: jne    2d3b558
    0x2d3b536: mov    eax,DWORD PTR [rdi+0xc]
    0x2d3b539: cmp    eax,DWORD PTR [rsi+0xc]
    0x2d3b53c: jne    2d3b55b
    0x2d3b53e: movzx  eax,WORD PTR [rdi+0x10]
    0x2d3b542: cmp    ax,WORD PTR [rsi+0x10]
    0x2d3b546: jne    2d3b55e
    0x2d3b548: mov    al,BYTE PTR [rdi+0x12]
    0x2d3b54b: cmp    al,BYTE PTR [rsi+0x12]
    0x2d3b54e: sete   al
    0x2d3b551: ret
    0x2d3b552: xor    eax,eax
    0x2d3b554: ret
    0x2d3b555: xor    eax,eax
    0x2d3b557: ret
    0x2d3b558: xor    eax,eax
    0x2d3b55a: ret
    0x2d3b55b: xor    eax,eax
    0x2d3b55d: ret
    0x2d3b55e: xor    eax,eax
    0x2d3b560: ret
    */
    throw "TODO: reconstruct 0x2d3b520";
}
// XP2 pending 0x2d3b570
bool GameCore::Shared::GameSummaryRepository::PlotState::operator<(const GameCore::Shared::GameSummaryRepository::PlotState & rhs) const {
    /* XP2 assembly
    0x2d3b570: mov    eax,DWORD PTR [rdi]
    0x2d3b572: cmp    eax,DWORD PTR [rsi]
    0x2d3b574: jae    2d3b5a2
    0x2d3b576: mov    eax,DWORD PTR [rdi+0x4]
    0x2d3b579: cmp    eax,DWORD PTR [rsi+0x4]
    0x2d3b57c: jae    2d3b5a5
    0x2d3b57e: mov    eax,DWORD PTR [rdi+0x8]
    0x2d3b581: cmp    eax,DWORD PTR [rsi+0x8]
    0x2d3b584: jae    2d3b5a8
    0x2d3b586: mov    eax,DWORD PTR [rdi+0xc]
    0x2d3b589: cmp    eax,DWORD PTR [rsi+0xc]
    0x2d3b58c: jae    2d3b5ab
    0x2d3b58e: movzx  eax,WORD PTR [rdi+0x10]
    0x2d3b592: cmp    ax,WORD PTR [rsi+0x10]
    0x2d3b596: jae    2d3b5ae
    0x2d3b598: mov    al,BYTE PTR [rdi+0x12]
    0x2d3b59b: cmp    al,BYTE PTR [rsi+0x12]
    0x2d3b59e: setb   al
    0x2d3b5a1: ret
    0x2d3b5a2: xor    eax,eax
    0x2d3b5a4: ret
    0x2d3b5a5: xor    eax,eax
    0x2d3b5a7: ret
    0x2d3b5a8: xor    eax,eax
    0x2d3b5aa: ret
    0x2d3b5ab: xor    eax,eax
    0x2d3b5ad: ret
    0x2d3b5ae: xor    eax,eax
    0x2d3b5b0: ret
    */
    throw "TODO: reconstruct 0x2d3b570";
}
#endif // XP2 scaffold
