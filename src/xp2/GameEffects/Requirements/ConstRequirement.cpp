#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x233a7c0
const xp2::Type<"std::__1::string"> & ConstRequirement::ToString() const {
    /* XP2 assembly
    0x233a7c0: push   rbp
    0x233a7c1: push   r15
    0x233a7c3: push   r14
    0x233a7c5: push   r13
    0x233a7c7: push   r12
    0x233a7c9: push   rbx
    0x233a7ca: sub    rsp,0x148
    0x233a7d1: mov    rbx,rdi
    0x233a7d4: mov    al,BYTE PTR [rbx+0x70]
    0x233a7d7: test   al,0x1
    0x233a7d9: jne    233a7e2
    0x233a7db: shr    al,1
    0x233a7dd: movzx  eax,al
    0x233a7e0: jmp    233a7e6
    0x233a7e2: mov    rax,QWORD PTR [rbx+0x78]
    0x233a7e6: lea    r14,[rbx+0x70]
    0x233a7ea: test   rax,rax
    0x233a7ed: jne    233a976
    0x233a7f3: lea    r12,[rsp+0xb0]
    0x233a7fb: mov    rbp,QWORD PTR [rip+0x17e2ab6]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x233a802: lea    r13,[rbp+0x40]
    0x233a806: mov    QWORD PTR [rsp+0x40],r13
    0x233a80b: lea    r15,[rsp+0x48]
    0x233a810: mov    rax,QWORD PTR [rip+0x17dda31]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x233a817: lea    rcx,[rax+0x18]
    0x233a81b: mov    QWORD PTR [rsp+0x30],rcx
    0x233a820: add    rax,0x40
    0x233a824: mov    QWORD PTR [rsp+0xb0],rax
    0x233a82c: mov    QWORD PTR [rsp+0x38],0x0
    0x233a835: mov    rdi,r12
    0x233a838: mov    rsi,r15
    0x233a83b: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x233a840: mov    QWORD PTR [rsp+0x138],0x0
    0x233a84c: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x233a851: mov    DWORD PTR [rsp+0x140],eax
    0x233a858: lea    rax,[rbp+0x18]
    0x233a85c: mov    QWORD PTR [rsp+0x30],rax
    0x233a861: add    rbp,0x68
    0x233a865: mov    QWORD PTR [rsp+0xb0],rbp
    0x233a86d: mov    QWORD PTR [rsp+0x40],r13
    0x233a872: mov    rdi,r15
    0x233a875: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x233a87a: mov    rax,QWORD PTR [rip+0x17d2457]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x233a881: add    rax,0x10
    0x233a885: mov    QWORD PTR [rsp+0x48],rax
    0x233a88a: xorps  xmm0,xmm0
    0x233a88d: movups XMMWORD PTR [rsp+0x98],xmm0
    0x233a895: movups XMMWORD PTR [rsp+0x88],xmm0
    0x233a89d: mov    DWORD PTR [rsp+0xa8],0x18
    0x233a8a8: mov    rax,QWORD PTR [rbx]
    0x233a8ab: mov    rdi,rbx
    0x233a8ae: call   QWORD PTR [rax+0x18]
    0x233a8b1: lea    rdi,[rsp+0x40]
    0x233a8b6: mov    esi,eax
    0x233a8b8: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x233a8bd: lea    rsi,[rip+0xc1733a]        # 2f51bfe <typeinfo name for CoreComponentContainer<GameCore::Game::Component::IInstance>+0x63e>
    0x233a8c4: mov    rdi,rax
    0x233a8c7: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x233a8cc: mov    r12,rax
    0x233a8cf: mov    rdi,rbx
    0x233a8d2: call   1e101a0 <GameEffects::Requirements::ConstRequirement::GetDefinition() const@plt>
    0x233a8d7: mov    rdi,QWORD PTR [rax]
    0x233a8da: mov    rax,QWORD PTR [rdi]
    0x233a8dd: call   QWORD PTR [rax+0x10]
    0x233a8e0: mov    rdi,r12
    0x233a8e3: mov    rsi,rax
    0x233a8e6: call   1f2c200 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <char, std::__1::char_traits<char>, std::__1::allocator<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233a8eb: lea    rdi,[rsp+0x10]
    0x233a8f0: mov    rsi,r15
    0x233a8f3: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x233a8f8: test   BYTE PTR [r14],0x1
    0x233a8fc: jne    233a917
    0x233a8fe: lea    rdi,[r14+0x1]
    0x233a902: mov    BYTE PTR [rsp+0xf],0x0
    0x233a907: lea    rsi,[rsp+0xf]
    0x233a90c: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x233a911: mov    BYTE PTR [r14],0x0
    0x233a915: jmp    233a935
    0x233a917: mov    rdi,QWORD PTR [rbx+0x80]
    0x233a91e: mov    BYTE PTR [rsp+0xf],0x0
    0x233a923: lea    rsi,[rsp+0xf]
    0x233a928: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x233a92d: mov    QWORD PTR [rbx+0x78],0x0
    0x233a935: xor    esi,esi
    0x233a937: mov    rdi,r14
    0x233a93a: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x233a93f: mov    rax,QWORD PTR [rsp+0x20]
    0x233a944: mov    QWORD PTR [r14+0x10],rax
    0x233a948: movaps xmm0,XMMWORD PTR [rsp+0x10]
    0x233a94d: movups XMMWORD PTR [r14],xmm0
    0x233a951: xorps  xmm0,xmm0
    0x233a954: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x233a959: mov    QWORD PTR [rsp+0x20],0x0
    0x233a962: lea    rdi,[rsp+0x10]
    0x233a967: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233a96c: lea    rdi,[rsp+0x30]
    0x233a971: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x233a976: mov    rax,r14
    0x233a979: add    rsp,0x148
    0x233a980: pop    rbx
    0x233a981: pop    r12
    0x233a983: pop    r13
    0x233a985: pop    r14
    0x233a987: pop    r15
    0x233a989: pop    rbp
    0x233a98a: ret
    0x233a98b: mov    rdi,rax
    0x233a98e: call   1fcd1f0 <__clang_call_terminate>
    0x233a993: jmp    233a9c2
    0x233a995: mov    rbx,rax
    0x233a998: mov    rsi,QWORD PTR [rip+0x17d4699]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x233a99f: add    rsi,0x8
    0x233a9a3: lea    rdi,[rsp+0x30]
    0x233a9a8: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x233a9ad: jmp    233a9b2
    0x233a9af: mov    rbx,rax
    0x233a9b2: mov    rdi,r12
    0x233a9b5: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x233a9ba: mov    rdi,rbx
    0x233a9bd: call   1f76d40 <_Unwind_Resume@plt>
    0x233a9c2: mov    rbx,rax
    0x233a9c5: lea    rdi,[rsp+0x30]
    0x233a9ca: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x233a9cf: mov    rdi,rbx
    0x233a9d2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x233a7c0);
}

// XP2 pending 0x233a9e0
void ConstRequirement::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x233a9e0: ret
    */
    xp2::unimplemented(0x233a9e0);
}

// XP2 pending 0x2430ba0
// XP2 pending 0x2436f40
ConstRequirement::~ConstRequirement() {
    /* XP2 assembly
    0x2430ba0: push   rbx
    0x2430ba1: mov    rbx,rdi
    0x2430ba4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2430ba9: mov    rdi,rbx
    0x2430bac: pop    rbx
    0x2430bad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    /* XP2 assembly
    0x2436f40: push   rbx
    0x2436f41: mov    rbx,rdi
    0x2436f44: mov    rax,QWORD PTR [rip+0x16d24d5]        # 3b09420 <vtable for GameEffects::Requirements::ConstRequirement+0xe0ac8>
    0x2436f4b: add    rax,0x10
    0x2436f4f: mov    QWORD PTR [rbx],rax
    0x2436f52: lea    rdi,[rbx+0x70]
    0x2436f56: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2436f5b: lea    rdi,[rbx+0x50]
    0x2436f5f: call   1f8a340 <GameCore::Message::SignalBase::ProtoSignal<void (GameEffects::IRequirement const*, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2436f64: lea    rdi,[rbx+0x40]
    0x2436f68: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2436f6d: lea    rdi,[rbx+0x30]
    0x2436f71: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2436f76: lea    rdi,[rbx+0x20]
    0x2436f7a: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x2436f7f: mov    rdi,rbx
    0x2436f82: pop    rbx
    0x2436f83: jmp    1f71260 <GameEffects::IRequirement::~IRequirement()@plt>
    */
    xp2::unimplemented(0x2430ba0);
}

} // namespace xp2::GameEffects::Requirements
