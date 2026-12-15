#include "GameCore/Unit/Operations/Request.hpp"

#include "GameCore/Unit/Operations/SkipTurn.hpp"

namespace GameCore::Unit::Operations {

Request::Request(const Simulation::SkipTurn::Request& order)
    : Operation(UnitOperationTypes{order.runtime_id}), bAppend(order.append), bFromUser(order.from_user) {
    eDirective = UnitOperationDirective{order.directive};
    pkParameters = order.parameters;
    iFlags = order.flags;
}

Simulation::SkipTurn::Request Request::queueRequest() const {
    return {{int(eOperation), int(eDirective), pkParameters, iFlags}, bAppend, bFromUser};
}

// Linux XP2 RVA 0x213c5b0
Request::Request(GameCore::UnitOperationTypes eOperation) : Operation(eOperation) {}

// Linux XP2 RVA 0x213cad0
Request::Request() = default;

// Linux XP2 RVA 0x213d620
GameCore::Unit::Operations::Request & Request::operator=(const GameCore::Unit::Operations::Request &) = default;

// Linux XP2 RVA 0x2140330
Request::Request(GameCore::Unit::Operations::Request &&) = default;

// Linux XP2 RVA 0x21403d0
Request::Request(const GameCore::Unit::Operations::Request &) = default;

// Linux XP2 RVA 0x21a3a30
GameCore::Unit::Operations::Request & Request::operator=(GameCore::Unit::Operations::Request &&) = default;

// XP2 pending 0x2d28d10
AutoVariableString Request::toString() const {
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

UnitOperationTypes Request::type() const { return eOperation; }

} // namespace GameCore::Unit::Operations
