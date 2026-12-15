#include "GameCore/Unit/Trade.hpp"

namespace GameCore::Unit {

// XP2 pending 0x2c3e040
void Trade::Destruct() {
    /* XP2 assembly
    0x2c3e040: jmp    1f88790 <GameCore::ParentPtr<GameCore::Unit::Instance>::~ParentPtr()@plt>
    */
    ::xp2::unimplemented(0x2c3e040);
}

// XP2 pending 0x2c48860
AutoVariableString Trade::toString() const {
    /* XP2 assembly
    0x2c48860: push   rbp
    0x2c48861: push   r15
    0x2c48863: push   r14
    0x2c48865: push   r12
    0x2c48867: push   rbx
    0x2c48868: mov    rbx,rsi
    0x2c4886b: mov    r14,rdi
    0x2c4886e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c48873: mov    esi,0x200
    0x2c48878: mov    rdi,r14
    0x2c4887b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c48880: lea    r15,[rbx+0x8]
    0x2c48884: mov    rdi,r15
    0x2c48887: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2c4888c: mov    r12d,eax
    0x2c4888f: mov    rdi,r15
    0x2c48892: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2c48897: mov    r15d,eax
    0x2c4889a: add    rbx,0x10
    0x2c4889e: mov    rdi,rbx
    0x2c488a1: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2c488a6: mov    ebp,eax
    0x2c488a8: mov    rdi,rbx
    0x2c488ab: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2c488b0: mov    ebx,eax
    0x2c488b2: lea    rsi,[rip+0x32adeb]        # 2f736a4 <Serialization::CurrentVersion+0x4>
    0x2c488b9: xor    eax,eax
    0x2c488bb: mov    rdi,r14
    0x2c488be: mov    edx,r12d
    0x2c488c1: mov    ecx,r15d
    0x2c488c4: mov    r8d,ebp
    0x2c488c7: mov    r9d,ebx
    0x2c488ca: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c488cf: mov    rax,r14
    0x2c488d2: pop    rbx
    0x2c488d3: pop    r12
    0x2c488d5: pop    r14
    0x2c488d7: pop    r15
    0x2c488d9: pop    rbp
    0x2c488da: ret
    0x2c488db: mov    rbx,rax
    0x2c488de: mov    rdi,r14
    0x2c488e1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c488e6: mov    rdi,rbx
    0x2c488e9: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2c48860);
}

Trade::Trade(Simulation::Trade::UnitID parent, Simulation::Trade::Int location, Simulation::Trade::CityID from, Simulation::Trade::CityID to)
    : Trade() {
    Initialize(parent);
    plot = location;
    origin = from;
    destination = to;
}

} // namespace GameCore::Unit
