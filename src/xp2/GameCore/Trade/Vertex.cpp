#include "xp2/GameCore/Trade/Vertex.hpp"

namespace xp2::GameCore::Trade {

// XP2 pending 0x2bf7f10
void Vertex::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2bf7f10: push   r14
    0x2bf7f12: push   rbx
    0x2bf7f13: push   rax
    0x2bf7f14: mov    rbx,rsi
    0x2bf7f17: mov    r14,rdi
    0x2bf7f1a: mov    DWORD PTR [rsp+0x4],0x1
    0x2bf7f22: lea    rsi,[rsp+0x4]
    0x2bf7f27: mov    rdi,rbx
    0x2bf7f2a: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2bf7f2f: movsx  eax,WORD PTR [r14]
    0x2bf7f33: mov    DWORD PTR [rsp],eax
    0x2bf7f36: mov    rsi,rsp
    0x2bf7f39: mov    rdi,rbx
    0x2bf7f3c: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2bf7f41: lea    rsi,[r14+0x4]
    0x2bf7f45: mov    rdi,rbx
    0x2bf7f48: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2bf7f4d: lea    rsi,[r14+0x8]
    0x2bf7f51: mov    rdi,rbx
    0x2bf7f54: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2bf7f59: add    rsp,0x8
    0x2bf7f5d: pop    rbx
    0x2bf7f5e: pop    r14
    0x2bf7f60: ret
    */
    xp2::unimplemented(0x2bf7f10);
}

// XP2 pending 0x2bf7f90
void Vertex::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2bf7f90: push   r14
    0x2bf7f92: push   rbx
    0x2bf7f93: push   rax
    0x2bf7f94: mov    rbx,rsi
    0x2bf7f97: mov    r14,rdi
    0x2bf7f9a: lea    rsi,[rsp+0x4]
    0x2bf7f9f: mov    rdi,rbx
    0x2bf7fa2: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2bf7fa7: mov    rsi,rsp
    0x2bf7faa: mov    rdi,rbx
    0x2bf7fad: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2bf7fb2: movzx  eax,WORD PTR [rsp]
    0x2bf7fb6: mov    WORD PTR [r14],ax
    0x2bf7fba: lea    rsi,[r14+0x4]
    0x2bf7fbe: mov    rdi,rbx
    0x2bf7fc1: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2bf7fc6: lea    rsi,[r14+0x8]
    0x2bf7fca: mov    rdi,rbx
    0x2bf7fcd: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2bf7fd2: add    rsp,0x8
    0x2bf7fd6: pop    rbx
    0x2bf7fd7: pop    r14
    0x2bf7fd9: ret
    */
    xp2::unimplemented(0x2bf7f90);
}

// XP2 pending 0x2bf8580
xp2::Type<"AutoVariableString"> Vertex::toString() const {
    /* XP2 assembly
    0x2bf8580: push   r14
    0x2bf8582: push   rbx
    0x2bf8583: push   rax
    0x2bf8584: mov    rbx,rsi
    0x2bf8587: mov    r14,rdi
    0x2bf858a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2bf858f: mov    esi,0x100
    0x2bf8594: mov    rdi,r14
    0x2bf8597: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2bf859c: movsx  edx,WORD PTR [rbx]
    0x2bf859f: mov    ecx,DWORD PTR [rbx+0x4]
    0x2bf85a2: mov    r8d,DWORD PTR [rbx+0x8]
    0x2bf85a6: lea    rsi,[rip+0x37690b]        # 2f6eeb8 <typeinfo name for GameCore::Trade::PathfinderCachingJob+0x28>
    0x2bf85ad: xor    eax,eax
    0x2bf85af: mov    rdi,r14
    0x2bf85b2: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2bf85b7: mov    rax,r14
    0x2bf85ba: add    rsp,0x8
    0x2bf85be: pop    rbx
    0x2bf85bf: pop    r14
    0x2bf85c1: ret
    0x2bf85c2: mov    rbx,rax
    0x2bf85c5: mov    rdi,r14
    0x2bf85c8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2bf85cd: mov    rdi,rbx
    0x2bf85d0: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2bf8580);
}

} // namespace xp2::GameCore::Trade
