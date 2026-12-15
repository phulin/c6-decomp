#include "GameCore/Rules/Units/Instance.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Rules::Units {

// XP2 pending 0x2bf4010
void Instance::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2bf4010: lea    rax,[rdi+0x8]
    0x2bf4014: mov    rdi,rsi
    0x2bf4017: mov    rsi,rax
    0x2bf401a: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    ::xp2::unimplemented(0x2bf4010);
}

// XP2 pending 0x2bf4020
void Instance::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2bf4020: ret
    */
    ::xp2::unimplemented(0x2bf4020);
}

} // namespace GameCore::Rules::Units
