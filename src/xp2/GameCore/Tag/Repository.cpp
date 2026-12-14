#include "xp2/GameCore/Tag/Repository.hpp"

namespace xp2::GameCore::Tag {

// XP2 pending 0x290dfa0
Repository::~Repository() {
    /* XP2 assembly
    0x290dfa0: push   rbx
    0x290dfa1: mov    rbx,rdi
    0x290dfa4: lea    rdi,[rbx+0x78]
    0x290dfa8: call   1e96750 <std::__1::__vector_base<std::__1::tuple<unsigned int, unsigned int>, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int> > >::~__vector_base()@plt>
    0x290dfad: lea    rdi,[rbx+0x60]
    0x290dfb1: call   1e96750 <std::__1::__vector_base<std::__1::tuple<unsigned int, unsigned int>, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int> > >::~__vector_base()@plt>
    0x290dfb6: lea    rdi,[rbx+0x48]
    0x290dfba: call   1e72400 <std::__1::__vector_base<std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, unsigned int>, std::__1::allocator<std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, unsigned int> > >::~__vector_base()@plt>
    0x290dfbf: lea    rdi,[rbx+0x30]
    0x290dfc3: call   1e97120 <std::__1::__vector_base<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::allocator<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >::~__vector_base()@plt>
    0x290dfc8: lea    rdi,[rbx+0x18]
    0x290dfcc: call   1e96750 <std::__1::__vector_base<std::__1::tuple<unsigned int, unsigned int>, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int> > >::~__vector_base()@plt>
    0x290dfd1: mov    rdi,rbx
    0x290dfd4: pop    rbx
    0x290dfd5: jmp    1f316b0 <std::__1::__vector_base<std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, unsigned int, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::allocator<std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, unsigned int, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > > >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x290dfa0);
}

// XP2 pending 0x2d52e00
xp2::Type<"std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >"> Repository::GetTaggedTypes(xp2::Type<"GameCore::Tag::Repository::TagLookupId"> tagId) const {
    /* XP2 assembly
    0x2d52e00: push   r15
    0x2d52e02: push   r14
    0x2d52e04: push   r12
    0x2d52e06: push   rbx
    0x2d52e07: push   rax
    0x2d52e08: mov    r14,rsi
    0x2d52e0b: mov    r15,rdi
    0x2d52e0e: xorps  xmm0,xmm0
    0x2d52e11: movups XMMWORD PTR [r15],xmm0
    0x2d52e15: mov    QWORD PTR [r15+0x10],0x0
    0x2d52e1d: mov    rdi,r14
    0x2d52e20: mov    esi,edx
    0x2d52e22: call   1e46760 <GameCore::Tag::Repository::GetTagTypeRange(unsigned int) const@plt>
    0x2d52e27: mov    rbx,rax
    0x2d52e2a: mov    r12,rdx
    0x2d52e2d: mov    rsi,r12
    0x2d52e30: sub    rsi,rbx
    0x2d52e33: sar    rsi,0x3
    0x2d52e37: mov    rdi,r15
    0x2d52e3a: call   1eb3a50 <std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >::reserve(unsigned long)@plt>
    0x2d52e3f: cmp    rbx,r12
    0x2d52e42: je     2d52e91
    0x2d52e44: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d52e50: mov    eax,DWORD PTR [rbx+0x4]
    0x2d52e53: mov    rcx,QWORD PTR [r14]
    0x2d52e56: imul   rax,rax,0x38
    0x2d52e5a: lea    rsi,[rcx+rax*1]
    0x2d52e5e: add    rsi,0x18
    0x2d52e62: mov    rax,QWORD PTR [r15+0x8]
    0x2d52e66: cmp    rax,QWORD PTR [r15+0x10]
    0x2d52e6a: jae    2d52e80
    0x2d52e6c: mov    ecx,DWORD PTR [rsi]
    0x2d52e6e: mov    DWORD PTR [rax],ecx
    0x2d52e70: add    QWORD PTR [r15+0x8],0x4
    0x2d52e75: jmp    2d52e88
    0x2d52e77: nop    WORD PTR [rax+rax*1+0x0]
    0x2d52e80: mov    rdi,r15
    0x2d52e83: call   1e56b80 <void std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >::__emplace_back_slow_path<unsigned int const&>(unsigned int const&)@plt>
    0x2d52e88: add    rbx,0x8
    0x2d52e8c: cmp    r12,rbx
    0x2d52e8f: jne    2d52e50
    0x2d52e91: mov    rax,r15
    0x2d52e94: add    rsp,0x8
    0x2d52e98: pop    rbx
    0x2d52e99: pop    r12
    0x2d52e9b: pop    r14
    0x2d52e9d: pop    r15
    0x2d52e9f: ret
    0x2d52ea0: jmp    2d52ea2
    0x2d52ea2: mov    rbx,rax
    0x2d52ea5: mov    rdi,r15
    0x2d52ea8: call   1ecc800 <std::__1::__vector_base<unsigned int, std::__1::allocator<unsigned int> >::~__vector_base()@plt>
    0x2d52ead: mov    rdi,rbx
    0x2d52eb0: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d52e00);
}

// XP2 pending 0x2d52ec0
xp2::Type<"std::__1::tuple<std::__1::__wrap_iter<const std::__1::tuple<unsigned int, unsigned int> *>, std::__1::__wrap_iter<const std::__1::tuple<unsigned int, unsigned int> *> >"> Repository::GetTagTypeRange(xp2::Type<"GameCore::Tag::Repository::ContainerIndex"> tag_index) const {
    /* XP2 assembly
    0x2d52ec0: push   r15
    0x2d52ec2: push   r14
    0x2d52ec4: push   rbx
    0x2d52ec5: sub    rsp,0x10
    0x2d52ec9: mov    DWORD PTR [rsp+0xc],esi
    0x2d52ecd: mov    rax,QWORD PTR [rdi+0x78]
    0x2d52ed1: mov    r15,QWORD PTR [rdi+0x80]
    0x2d52ed8: lea    r14,[rsp+0xc]
    0x2d52edd: mov    rdi,rax
    0x2d52ee0: mov    rsi,r15
    0x2d52ee3: mov    rdx,r14
    0x2d52ee6: call   2d53770 <std::__1::__wrap_iter<std::__1::tuple<unsigned int, unsigned int> const*> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<std::__1::tuple<unsigned int, unsigned int> const*>, unsigned int, GameCore::Tag::Repository::GetTagTypeRange(unsigned int) const::$_8>(std::__1::__wrap_iter<std::__1::tuple<unsigned int, unsigned int> const*>, std::__1::__wrap_iter<std::__1::tuple<unsigned int, unsigned int> const*>, unsigned int const&, GameCore::Tag::Repository::GetTagTypeRange(unsigned int) const::$_8)>
    0x2d52eeb: mov    rbx,rax
    0x2d52eee: mov    rdi,rbx
    0x2d52ef1: mov    rsi,r15
    0x2d52ef4: mov    rdx,r14
    0x2d52ef7: call   2d53cc0 <std::__1::__wrap_iter<std::__1::tuple<unsigned int, unsigned int> const*> std::__1::__upper_bound<GameCore::Tag::Repository::GetTagTypeRange(unsigned int) const::$_9&, std::__1::__wrap_iter<std::__1::tuple<unsigned int, unsigned int> const*>, unsigned int>(std::__1::__wrap_iter<std::__1::tuple<unsigned int, unsigned int> const*>, std::__1::__wrap_iter<std::__1::tuple<unsigned int, unsigned int> const*>, unsigned int const&, GameCore::Tag::Repository::GetTagTypeRange(unsigned int) const::$_9&)>
    0x2d52efc: mov    rcx,rax
    0x2d52eff: mov    rax,rbx
    0x2d52f02: mov    rdx,rcx
    0x2d52f05: add    rsp,0x10
    0x2d52f09: pop    rbx
    0x2d52f0a: pop    r14
    0x2d52f0c: pop    r15
    0x2d52f0e: ret
    */
    xp2::unimplemented(0x2d52ec0);
}

// XP2 pending 0x2d52f10
xp2::Type<"std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >"> Repository::GetTaggedTypes(const char * szTagName) const {
    /* XP2 assembly
    0x2d52f10: push   r14
    0x2d52f12: push   rbx
    0x2d52f13: push   rax
    0x2d52f14: mov    r14,rsi
    0x2d52f17: mov    rbx,rdi
    0x2d52f1a: mov    DWORD PTR [rsp+0x4],0x0
    0x2d52f22: lea    rax,[rsp+0x4]
    0x2d52f27: mov    rdi,r14
    0x2d52f2a: mov    rsi,rdx
    0x2d52f2d: mov    rdx,rax
    0x2d52f30: call   1f6d5c0 <GameCore::Tag::Repository::GetTagLookupId(char const*, unsigned int&) const@plt>
    0x2d52f35: test   al,al
    0x2d52f37: je     2d52f4a
    0x2d52f39: mov    edx,DWORD PTR [rsp+0x4]
    0x2d52f3d: mov    rdi,rbx
    0x2d52f40: mov    rsi,r14
    0x2d52f43: call   1efbea0 <GameCore::Tag::Repository::GetTaggedTypes(unsigned int) const@plt>
    0x2d52f48: jmp    2d52f58
    0x2d52f4a: xorps  xmm0,xmm0
    0x2d52f4d: movups XMMWORD PTR [rbx],xmm0
    0x2d52f50: mov    QWORD PTR [rbx+0x10],0x0
    0x2d52f58: mov    rax,rbx
    0x2d52f5b: add    rsp,0x8
    0x2d52f5f: pop    rbx
    0x2d52f60: pop    r14
    0x2d52f62: ret
    */
    xp2::unimplemented(0x2d52f10);
}

// XP2 pending 0x2d52f80
xp2::Type<"std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >"> Repository::GetTaggedTypesByKind(xp2::Type<"GameCore::Tag::Repository::TagLookupId"> tagId, const char * szKindName) const {
    /* XP2 assembly
    0x2d52f80: push   rbp
    0x2d52f81: push   r15
    0x2d52f83: push   r14
    0x2d52f85: push   r13
    0x2d52f87: push   r12
    0x2d52f89: push   rbx
    0x2d52f8a: push   rax
    0x2d52f8b: mov    r12,rcx
    0x2d52f8e: mov    r15,rsi
    0x2d52f91: mov    rbp,rdi
    0x2d52f94: xorps  xmm0,xmm0
    0x2d52f97: movups XMMWORD PTR [rbp+0x0],xmm0
    0x2d52f9b: mov    QWORD PTR [rbp+0x10],0x0
    0x2d52fa3: mov    rdi,r15
    0x2d52fa6: mov    esi,edx
    0x2d52fa8: mov    QWORD PTR [rsp],rbp
    0x2d52fac: call   1e46760 <GameCore::Tag::Repository::GetTagTypeRange(unsigned int) const@plt>
    0x2d52fb1: mov    rbx,rax
    0x2d52fb4: mov    r13,rdx
    0x2d52fb7: mov    rsi,r13
    0x2d52fba: sub    rsi,rbx
    0x2d52fbd: sar    rsi,0x3
    0x2d52fc1: mov    rdi,rbp
    0x2d52fc4: call   1eb3a50 <std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >::reserve(unsigned long)@plt>
    0x2d52fc9: cmp    rbx,r13
    0x2d52fcc: je     2d5307d
    0x2d52fd2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d52fe0: mov    eax,DWORD PTR [rbx+0x4]
    0x2d52fe3: mov    r14,QWORD PTR [r15]
    0x2d52fe6: imul   rbp,rax,0x38
    0x2d52fea: mov    rdi,r12
    0x2d52fed: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2d52ff2: movzx  ecx,BYTE PTR [r14+rbp*1+0x20]
    0x2d52ff8: test   cl,0x1
    0x2d52ffb: je     2d53010
    0x2d52ffd: mov    rcx,QWORD PTR [r14+rbp*1+0x28]
    0x2d53002: cmp    rax,rcx
    0x2d53005: je     2d5301a
    0x2d53007: jmp    2d53070
    0x2d53009: nop    DWORD PTR [rax+0x0]
    0x2d53010: shr    cl,1
    0x2d53012: movzx  ecx,cl
    0x2d53015: cmp    rax,rcx
    0x2d53018: jne    2d53070
    0x2d5301a: lea    rdi,[r14+rbp*1]
    0x2d5301e: add    rdi,0x20
    0x2d53022: xor    esi,esi
    0x2d53024: mov    rdx,0xffffffffffffffff
    0x2d5302b: mov    rcx,r12
    0x2d5302e: mov    r8,rax
    0x2d53031: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x2d53036: test   eax,eax
    0x2d53038: jne    2d53070
    0x2d5303a: mov    rax,QWORD PTR [r15]
    0x2d5303d: lea    rsi,[rax+rbp*1]
    0x2d53041: add    rsi,0x18
    0x2d53045: mov    rdi,QWORD PTR [rsp]
    0x2d53049: mov    rax,QWORD PTR [rdi+0x8]
    0x2d5304d: cmp    rax,QWORD PTR [rdi+0x10]
    0x2d53051: jae    2d5305e
    0x2d53053: mov    ecx,DWORD PTR [rsi]
    0x2d53055: mov    DWORD PTR [rax],ecx
    0x2d53057: add    QWORD PTR [rdi+0x8],0x4
    0x2d5305c: jmp    2d53070
    0x2d5305e: call   1e56b80 <void std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >::__emplace_back_slow_path<unsigned int const&>(unsigned int const&)@plt>
    0x2d53063: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d53070: add    rbx,0x8
    0x2d53074: cmp    r13,rbx
    0x2d53077: jne    2d52fe0
    0x2d5307d: mov    rax,QWORD PTR [rsp]
    0x2d53081: add    rsp,0x8
    0x2d53085: pop    rbx
    0x2d53086: pop    r12
    0x2d53088: pop    r13
    0x2d5308a: pop    r14
    0x2d5308c: pop    r15
    0x2d5308e: pop    rbp
    0x2d5308f: ret
    0x2d53090: jmp    2d53092
    0x2d53092: mov    rbx,rax
    0x2d53095: mov    rdi,QWORD PTR [rsp]
    0x2d53099: call   1ecc800 <std::__1::__vector_base<unsigned int, std::__1::allocator<unsigned int> >::~__vector_base()@plt>
    0x2d5309e: mov    rdi,rbx
    0x2d530a1: call   1f76d40 <_Unwind_Resume@plt>
    0x2d530a6: mov    rdi,rax
    0x2d530a9: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x2d52f80);
}

// XP2 pending 0x2d530b0
xp2::Type<"std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >"> Repository::GetTaggedTypesByKind(const char * szTagName, const char * szKindName) const {
    /* XP2 assembly
    0x2d530b0: push   r15
    0x2d530b2: push   r14
    0x2d530b4: push   rbx
    0x2d530b5: sub    rsp,0x10
    0x2d530b9: mov    r14,rcx
    0x2d530bc: mov    r15,rsi
    0x2d530bf: mov    rbx,rdi
    0x2d530c2: mov    DWORD PTR [rsp+0xc],0x0
    0x2d530ca: lea    rax,[rsp+0xc]
    0x2d530cf: mov    rdi,r15
    0x2d530d2: mov    rsi,rdx
    0x2d530d5: mov    rdx,rax
    0x2d530d8: call   1f6d5c0 <GameCore::Tag::Repository::GetTagLookupId(char const*, unsigned int&) const@plt>
    0x2d530dd: test   al,al
    0x2d530df: je     2d530f5
    0x2d530e1: mov    edx,DWORD PTR [rsp+0xc]
    0x2d530e5: mov    rdi,rbx
    0x2d530e8: mov    rsi,r15
    0x2d530eb: mov    rcx,r14
    0x2d530ee: call   1e84bc0 <GameCore::Tag::Repository::GetTaggedTypesByKind(unsigned int, char const*) const@plt>
    0x2d530f3: jmp    2d53103
    0x2d530f5: xorps  xmm0,xmm0
    0x2d530f8: movups XMMWORD PTR [rbx],xmm0
    0x2d530fb: mov    QWORD PTR [rbx+0x10],0x0
    0x2d53103: mov    rax,rbx
    0x2d53106: add    rsp,0x10
    0x2d5310a: pop    rbx
    0x2d5310b: pop    r14
    0x2d5310d: pop    r15
    0x2d5310f: ret
    */
    xp2::unimplemented(0x2d530b0);
}

// XP2 pending 0x2d53110
xp2::Type<"std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >"> Repository::GetTypeTags(xp2::Type<"GameCore::Tag::Repository::TypeHash"> typeHash) const {
    /* XP2 assembly
    0x2d53110: push   r15
    0x2d53112: push   r14
    0x2d53114: push   r12
    0x2d53116: push   rbx
    0x2d53117: push   rax
    0x2d53118: mov    rbx,rsi
    0x2d5311b: mov    r14,rdi
    0x2d5311e: xorps  xmm0,xmm0
    0x2d53121: movups XMMWORD PTR [r14],xmm0
    0x2d53125: mov    QWORD PTR [r14+0x10],0x0
    0x2d5312d: lea    rax,[rsp+0x4]
    0x2d53132: mov    rdi,rbx
    0x2d53135: mov    esi,edx
    0x2d53137: mov    rdx,rax
    0x2d5313a: call   1f97650 <GameCore::Tag::Repository::GetTypeIndex(unsigned int, unsigned int&) const@plt>
    0x2d5313f: test   al,al
    0x2d53141: je     2d531a4
    0x2d53143: mov    esi,DWORD PTR [rsp+0x4]
    0x2d53147: mov    rdi,rbx
    0x2d5314a: call   1ebef40 <GameCore::Tag::Repository::GetTypeTagRange(unsigned int) const@plt>
    0x2d5314f: mov    rbx,rax
    0x2d53152: mov    r15,rdx
    0x2d53155: mov    rsi,r15
    0x2d53158: sub    rsi,rbx
    0x2d5315b: sar    rsi,0x3
    0x2d5315f: mov    rdi,r14
    0x2d53162: call   1eb3a50 <std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >::reserve(unsigned long)@plt>
    0x2d53167: cmp    rbx,r15
    0x2d5316a: je     2d531a4
    0x2d5316c: mov    r12,rsp
    0x2d5316f: nop
    0x2d53170: mov    eax,DWORD PTR [rbx+0x4]
    0x2d53173: mov    DWORD PTR [rsp],eax
    0x2d53176: mov    rcx,QWORD PTR [r14+0x8]
    0x2d5317a: cmp    rcx,QWORD PTR [r14+0x10]
    0x2d5317e: jae    2d53190
    0x2d53180: mov    DWORD PTR [rcx],eax
    0x2d53182: add    QWORD PTR [r14+0x8],0x4
    0x2d53187: jmp    2d5319b
    0x2d53189: nop    DWORD PTR [rax+0x0]
    0x2d53190: mov    rdi,r14
    0x2d53193: mov    rsi,r12
    0x2d53196: call   1e5d1b0 <void std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >::__emplace_back_slow_path<unsigned int&>(unsigned int&)@plt>
    0x2d5319b: add    rbx,0x8
    0x2d5319f: cmp    r15,rbx
    0x2d531a2: jne    2d53170
    0x2d531a4: mov    rax,r14
    0x2d531a7: add    rsp,0x8
    0x2d531ab: pop    rbx
    0x2d531ac: pop    r12
    0x2d531ae: pop    r14
    0x2d531b0: pop    r15
    0x2d531b2: ret
    0x2d531b3: jmp    2d531b7
    0x2d531b5: jmp    2d531b7
    0x2d531b7: mov    rbx,rax
    0x2d531ba: mov    rdi,r14
    0x2d531bd: call   1ecc800 <std::__1::__vector_base<unsigned int, std::__1::allocator<unsigned int> >::~__vector_base()@plt>
    0x2d531c2: mov    rdi,rbx
    0x2d531c5: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d53110);
}

// XP2 pending 0x2d53280
xp2::Type<"std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >"> Repository::GetTypeTags(const char * szTypeName) const {
    /* XP2 assembly
    0x2d53280: push   r15
    0x2d53282: push   r14
    0x2d53284: push   r12
    0x2d53286: push   rbx
    0x2d53287: push   rax
    0x2d53288: mov    rbx,rsi
    0x2d5328b: mov    r14,rdi
    0x2d5328e: xorps  xmm0,xmm0
    0x2d53291: movups XMMWORD PTR [r14],xmm0
    0x2d53295: mov    QWORD PTR [r14+0x10],0x0
    0x2d5329d: mov    DWORD PTR [rsp],0x0
    0x2d532a4: mov    rax,rsp
    0x2d532a7: mov    rdi,rbx
    0x2d532aa: mov    rsi,rdx
    0x2d532ad: mov    rdx,rax
    0x2d532b0: call   1ef5c00 <GameCore::Tag::Repository::GetTypeIndex(char const*, unsigned int&) const@plt>
    0x2d532b5: test   al,al
    0x2d532b7: je     2d53324
    0x2d532b9: mov    esi,DWORD PTR [rsp]
    0x2d532bc: mov    rdi,rbx
    0x2d532bf: call   1ebef40 <GameCore::Tag::Repository::GetTypeTagRange(unsigned int) const@plt>
    0x2d532c4: mov    rbx,rax
    0x2d532c7: mov    r15,rdx
    0x2d532ca: mov    rsi,r15
    0x2d532cd: sub    rsi,rbx
    0x2d532d0: sar    rsi,0x3
    0x2d532d4: mov    rdi,r14
    0x2d532d7: call   1eb3a50 <std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >::reserve(unsigned long)@plt>
    0x2d532dc: cmp    rbx,r15
    0x2d532df: je     2d53324
    0x2d532e1: lea    r12,[rsp+0x4]
    0x2d532e6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2d532f0: mov    eax,DWORD PTR [rbx+0x4]
    0x2d532f3: mov    DWORD PTR [rsp+0x4],eax
    0x2d532f7: mov    rcx,QWORD PTR [r14+0x8]
    0x2d532fb: cmp    rcx,QWORD PTR [r14+0x10]
    0x2d532ff: jae    2d53310
    0x2d53301: mov    DWORD PTR [rcx],eax
    0x2d53303: add    QWORD PTR [r14+0x8],0x4
    0x2d53308: jmp    2d5331b
    0x2d5330a: nop    WORD PTR [rax+rax*1+0x0]
    0x2d53310: mov    rdi,r14
    0x2d53313: mov    rsi,r12
    0x2d53316: call   1e5d1b0 <void std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >::__emplace_back_slow_path<unsigned int&>(unsigned int&)@plt>
    0x2d5331b: add    rbx,0x8
    0x2d5331f: cmp    r15,rbx
    0x2d53322: jne    2d532f0
    0x2d53324: mov    rax,r14
    0x2d53327: add    rsp,0x8
    0x2d5332b: pop    rbx
    0x2d5332c: pop    r12
    0x2d5332e: pop    r14
    0x2d53330: pop    r15
    0x2d53332: ret
    0x2d53333: jmp    2d53337
    0x2d53335: jmp    2d53337
    0x2d53337: mov    rbx,rax
    0x2d5333a: mov    rdi,r14
    0x2d5333d: call   1ecc800 <std::__1::__vector_base<unsigned int, std::__1::allocator<unsigned int> >::~__vector_base()@plt>
    0x2d53342: mov    rdi,rbx
    0x2d53345: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d53280);
}

// XP2 pending 0x2d53350
const char * Repository::GetTagName(xp2::Type<"GameCore::Tag::Repository::TagLookupId"> tagId) const {
    /* XP2 assembly
    0x2d53350: mov    ecx,esi
    0x2d53352: mov    rax,QWORD PTR [rdi+0x50]
    0x2d53356: sub    rax,QWORD PTR [rdi+0x48]
    0x2d5335a: sar    rax,0x5
    0x2d5335e: cmp    rax,rcx
    0x2d53361: jbe    2d53379
    0x2d53363: mov    rax,QWORD PTR [rdi+0x48]
    0x2d53367: shl    rcx,0x5
    0x2d5336b: test   BYTE PTR [rax+rcx*1],0x1
    0x2d5336f: jne    2d5337c
    0x2d53371: add    rax,rcx
    0x2d53374: add    rax,0x1
    0x2d53378: ret
    0x2d53379: xor    eax,eax
    0x2d5337b: ret
    0x2d5337c: mov    rax,QWORD PTR [rax+rcx*1+0x10]
    0x2d53381: ret
    */
    xp2::unimplemented(0x2d53350);
}

// XP2 pending 0x2d53560
xp2::Type<"std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >"> Repository::GetVocabularyTags(const char * szVocabularyName) const {
    /* XP2 assembly
    0x2d53560: push   rbp
    0x2d53561: push   r15
    0x2d53563: push   r14
    0x2d53565: push   r12
    0x2d53567: push   rbx
    0x2d53568: sub    rsp,0x10
    0x2d5356c: mov    QWORD PTR [rsp+0x8],rdx
    0x2d53571: mov    r14,rdi
    0x2d53574: xorps  xmm0,xmm0
    0x2d53577: movups XMMWORD PTR [r14],xmm0
    0x2d5357b: mov    r12,rsi
    0x2d5357e: mov    QWORD PTR [r14+0x10],0x0
    0x2d53586: mov    rdi,QWORD PTR [r12+0x30]
    0x2d5358b: mov    rsi,QWORD PTR [r12+0x38]
    0x2d53590: lea    rdx,[rsp+0x8]
    0x2d53595: mov    rcx,rsp
    0x2d53598: call   1f302a0 <std::__1::pair<std::__1::__wrap_iter<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const*>, std::__1::__wrap_iter<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const*> > std::__1::__equal_range<std::__1::__less<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, char const*>&, std::__1::__wrap_iter<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const*>, char const*>(std::__1::__wrap_iter<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const*>, std::__1::__wrap_iter<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const*>, char const* const&, std::__1::__less<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, char const*>&)@plt>
    0x2d5359d: cmp    rax,rdx
    0x2d535a0: je     2d53646
    0x2d535a6: sub    rax,QWORD PTR [r12+0x30]
    0x2d535ab: shr    rax,0x3
    0x2d535af: imul   ebp,eax,0xaaaaaaab
    0x2d535b5: cmp    ebp,0xffffffff
    0x2d535b8: je     2d53646
    0x2d535be: mov    rax,QWORD PTR [r12+0x48]
    0x2d535c3: mov    rcx,QWORD PTR [r12+0x50]
    0x2d535c8: xor    esi,esi
    0x2d535ca: cmp    rax,rcx
    0x2d535cd: je     2d535e5
    0x2d535cf: nop
    0x2d535d0: xor    edx,edx
    0x2d535d2: cmp    DWORD PTR [rax+0x18],ebp
    0x2d535d5: sete   dl
    0x2d535d8: add    esi,edx
    0x2d535da: add    rax,0x20
    0x2d535de: cmp    rcx,rax
    0x2d535e1: jne    2d535d0
    0x2d535e3: mov    esi,esi
    0x2d535e5: mov    rdi,r14
    0x2d535e8: call   1eb3a50 <std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >::reserve(unsigned long)@plt>
    0x2d535ed: mov    rbx,QWORD PTR [r12+0x48]
    0x2d535f2: cmp    rbx,QWORD PTR [r12+0x50]
    0x2d535f7: je     2d53646
    0x2d535f9: lea    r15,[rsp+0x4]
    0x2d535fe: xchg   ax,ax
    0x2d53600: cmp    DWORD PTR [rbx+0x18],ebp
    0x2d53603: jne    2d5363b
    0x2d53605: mov    rax,rbx
    0x2d53608: sub    rax,QWORD PTR [r12+0x48]
    0x2d5360d: shr    rax,0x5
    0x2d53611: mov    DWORD PTR [rsp+0x4],eax
    0x2d53615: mov    rcx,QWORD PTR [r14+0x8]
    0x2d53619: cmp    rcx,QWORD PTR [r14+0x10]
    0x2d5361d: jae    2d53630
    0x2d5361f: mov    DWORD PTR [rcx],eax
    0x2d53621: add    QWORD PTR [r14+0x8],0x4
    0x2d53626: jmp    2d5363b
    0x2d53628: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d53630: mov    rdi,r14
    0x2d53633: mov    rsi,r15
    0x2d53636: call   1ecff90 <void std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >::__emplace_back_slow_path<unsigned int>(unsigned int&&)@plt>
    0x2d5363b: add    rbx,0x20
    0x2d5363f: cmp    rbx,QWORD PTR [r12+0x50]
    0x2d53644: jne    2d53600
    0x2d53646: mov    rax,r14
    0x2d53649: add    rsp,0x10
    0x2d5364d: pop    rbx
    0x2d5364e: pop    r12
    0x2d53650: pop    r14
    0x2d53652: pop    r15
    0x2d53654: pop    rbp
    0x2d53655: ret
    0x2d53656: jmp    2d5365a
    0x2d53658: jmp    2d5365a
    0x2d5365a: mov    rbx,rax
    0x2d5365d: mov    rdi,r14
    0x2d53660: call   1ecc800 <std::__1::__vector_base<unsigned int, std::__1::allocator<unsigned int> >::~__vector_base()@plt>
    0x2d53665: mov    rdi,rbx
    0x2d53668: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d53560);
}

// XP2 pending 0x2d53670
const char * Repository::GetTagVocabulary(xp2::Type<"GameCore::Tag::Repository::TagLookupId"> tagId) const {
    /* XP2 assembly
    0x2d53670: push   rbx
    0x2d53671: sub    rsp,0x20
    0x2d53675: mov    rbx,rdi
    0x2d53678: mov    esi,esi
    0x2d5367a: mov    rax,QWORD PTR [rbx+0x50]
    0x2d5367e: sub    rax,QWORD PTR [rbx+0x48]
    0x2d53682: sar    rax,0x5
    0x2d53686: cmp    rax,rsi
    0x2d53689: jbe    2d536c9
    0x2d5368b: shl    rsi,0x5
    0x2d5368f: add    rsi,QWORD PTR [rbx+0x48]
    0x2d53693: mov    rdi,rsp
    0x2d53696: call   1e31270 <std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, unsigned int>::tuple(std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, unsigned int> const&)@plt>
    0x2d5369b: mov    eax,DWORD PTR [rsp+0x18]
    0x2d5369f: mov    ecx,0xffffffff
    0x2d536a4: cmp    rax,rcx
    0x2d536a7: je     2d536c1
    0x2d536a9: mov    rcx,QWORD PTR [rbx+0x30]
    0x2d536ad: lea    rax,[rax+rax*2]
    0x2d536b1: test   BYTE PTR [rcx+rax*8],0x1
    0x2d536b5: jne    2d536cd
    0x2d536b7: lea    rbx,[rcx+rax*8]
    0x2d536bb: add    rbx,0x1
    0x2d536bf: jmp    2d536d2
    0x2d536c1: mov    rdi,rsp
    0x2d536c4: call   1f22d70 <std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, unsigned int>::~tuple()@plt>
    0x2d536c9: xor    ebx,ebx
    0x2d536cb: jmp    2d536da
    0x2d536cd: mov    rbx,QWORD PTR [rcx+rax*8+0x10]
    0x2d536d2: mov    rdi,rsp
    0x2d536d5: call   1f22d70 <std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, unsigned int>::~tuple()@plt>
    0x2d536da: mov    rax,rbx
    0x2d536dd: add    rsp,0x20
    0x2d536e1: pop    rbx
    0x2d536e2: ret
    */
    xp2::unimplemented(0x2d53670);
}

// XP2 pending 0x2d536f0
const char * Repository::GetTagVocabulary(const char * szTagName) const {
    /* XP2 assembly
    0x2d536f0: push   rbx
    0x2d536f1: sub    rsp,0x10
    0x2d536f5: mov    rbx,rdi
    0x2d536f8: mov    DWORD PTR [rsp+0xc],0x0
    0x2d53700: lea    rdx,[rsp+0xc]
    0x2d53705: call   1f6d5c0 <GameCore::Tag::Repository::GetTagLookupId(char const*, unsigned int&) const@plt>
    0x2d5370a: test   al,al
    0x2d5370c: je     2d5371c
    0x2d5370e: mov    esi,DWORD PTR [rsp+0xc]
    0x2d53712: mov    rdi,rbx
    0x2d53715: call   1ed4440 <GameCore::Tag::Repository::GetTagVocabulary(unsigned int) const@plt>
    0x2d5371a: jmp    2d5371e
    0x2d5371c: xor    eax,eax
    0x2d5371e: add    rsp,0x10
    0x2d53722: pop    rbx
    0x2d53723: ret
    */
    xp2::unimplemented(0x2d536f0);
}

} // namespace xp2::GameCore::Tag
