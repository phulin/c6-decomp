#include "xp2/GameCore/Unit/Operations/Request.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x213c5b0
Request::Request(GameCore::UnitOperationTypes eOperation) {
    /* XP2 assembly
    0x213c5b0: push   rbx
    0x213c5b1: mov    rbx,rdi
    0x213c5b4: call   1ef2aa0 <GameCore::Unit::Operations::Operation::Operation(GameCore::UnitOperationTypes)@plt>
    0x213c5b9: mov    WORD PTR [rbx+0x1c],0x0
    0x213c5bf: pop    rbx
    0x213c5c0: ret
    */
    xp2::unimplemented(0x213c5b0);
}

// XP2 pending 0x213cad0
Request::Request() {
    /* XP2 assembly
    0x213cad0: push   rbx
    0x213cad1: mov    rbx,rdi
    0x213cad4: call   1e99980 <GameCore::Unit::Operations::Operation::Operation()@plt>
    0x213cad9: mov    WORD PTR [rbx+0x1c],0x0
    0x213cadf: pop    rbx
    0x213cae0: ret
    */
    xp2::unimplemented(0x213cad0);
}

// XP2 pending 0x213d620
GameCore::Unit::Operations::Request & Request::operator=(const GameCore::Unit::Operations::Request &) {
    /* XP2 assembly
    0x213d620: push   r14
    0x213d622: push   rbx
    0x213d623: push   rax
    0x213d624: mov    r14,rsi
    0x213d627: mov    rbx,rdi
    0x213d62a: call   1f153d0 <GameCore::Unit::Operations::Operation::operator=(GameCore::Unit::Operations::Operation const&)@plt>
    0x213d62f: movzx  eax,WORD PTR [r14+0x1c]
    0x213d634: mov    WORD PTR [rbx+0x1c],ax
    0x213d638: mov    rax,rbx
    0x213d63b: add    rsp,0x8
    0x213d63f: pop    rbx
    0x213d640: pop    r14
    0x213d642: ret
    */
    xp2::unimplemented(0x213d620);
}

// XP2 pending 0x2140330
Request::Request(GameCore::Unit::Operations::Request &&) {
    /* XP2 assembly
    0x2140330: push   r14
    0x2140332: push   rbx
    0x2140333: push   rax
    0x2140334: mov    rbx,rsi
    0x2140337: mov    r14,rdi
    0x214033a: call   1e5a990 <GameCore::Unit::Operations::Operation::Operation(GameCore::Unit::Operations::Operation&&)@plt>
    0x214033f: movzx  eax,WORD PTR [rbx+0x1c]
    0x2140343: mov    WORD PTR [r14+0x1c],ax
    0x2140348: add    rsp,0x8
    0x214034c: pop    rbx
    0x214034d: pop    r14
    0x214034f: ret
    */
    xp2::unimplemented(0x2140330);
}

// XP2 pending 0x21403d0
Request::Request(const GameCore::Unit::Operations::Request &) {
    /* XP2 assembly
    0x21403d0: push   r14
    0x21403d2: push   rbx
    0x21403d3: push   rax
    0x21403d4: mov    rbx,rsi
    0x21403d7: mov    r14,rdi
    0x21403da: call   1eb11e0 <GameCore::Unit::Operations::Operation::Operation(GameCore::Unit::Operations::Operation const&)@plt>
    0x21403df: movzx  eax,WORD PTR [rbx+0x1c]
    0x21403e3: mov    WORD PTR [r14+0x1c],ax
    0x21403e8: add    rsp,0x8
    0x21403ec: pop    rbx
    0x21403ed: pop    r14
    0x21403ef: ret
    */
    xp2::unimplemented(0x21403d0);
}

// XP2 pending 0x21a3a30
GameCore::Unit::Operations::Request & Request::operator=(GameCore::Unit::Operations::Request &&) {
    /* XP2 assembly
    0x21a3a30: push   r14
    0x21a3a32: push   rbx
    0x21a3a33: push   rax
    0x21a3a34: mov    r14,rsi
    0x21a3a37: mov    rbx,rdi
    0x21a3a3a: call   1e5a040 <GameCore::Unit::Operations::Operation::operator=(GameCore::Unit::Operations::Operation&&)@plt>
    0x21a3a3f: movzx  eax,WORD PTR [r14+0x1c]
    0x21a3a44: mov    WORD PTR [rbx+0x1c],ax
    0x21a3a48: mov    rax,rbx
    0x21a3a4b: add    rsp,0x8
    0x21a3a4f: pop    rbx
    0x21a3a50: pop    r14
    0x21a3a52: ret
    */
    xp2::unimplemented(0x21a3a30);
}

// XP2 pending 0x2d28d10
xp2::Type<"AutoVariableString"> Request::toString() const {
    /* XP2 assembly
    0x2d28d10: push   r14
    0x2d28d12: push   rbx
    0x2d28d13: push   rax
    0x2d28d14: mov    r14,rsi
    0x2d28d17: mov    rbx,rdi
    0x2d28d1a: call   1e07d60 <GameCore::Unit::Operations::Operation::toString() const@plt>
    0x2d28d1f: mov    rdi,rbx
    0x2d28d22: call   1e50eb0 <eastl::basic_string<char, eastl::allocator>::size() const@plt>
    0x2d28d27: lea    esi,[rax+0x40]
    0x2d28d2a: mov    rdi,rbx
    0x2d28d2d: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2d28d32: movzx  edx,BYTE PTR [r14+0x1c]
    0x2d28d37: movzx  ecx,BYTE PTR [r14+0x1d]
    0x2d28d3c: lea    rsi,[rip+0x25cac9]        # 2f8580c <typeinfo name for GameCore::Messages::UnitCommand+0x5c>
    0x2d28d43: xor    eax,eax
    0x2d28d45: mov    rdi,rbx
    0x2d28d48: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2d28d4d: mov    rax,rbx
    0x2d28d50: add    rsp,0x8
    0x2d28d54: pop    rbx
    0x2d28d55: pop    r14
    0x2d28d57: ret
    0x2d28d58: mov    r14,rax
    0x2d28d5b: mov    rdi,rbx
    0x2d28d5e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2d28d63: mov    rdi,r14
    0x2d28d66: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d28d10);
}

} // namespace xp2::GameCore::Unit::Operations
