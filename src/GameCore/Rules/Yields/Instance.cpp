#include "GameCore/Rules/Yields/Instance.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Rules::Yields {

// XP2 pending 0x2bf5a60
void Instance::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2bf5a60: lea    rax,[rdi+0x8]
    0x2bf5a64: mov    rdi,rsi
    0x2bf5a67: mov    rsi,rax
    0x2bf5a6a: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    ::xp2::unimplemented(0x2bf5a60);
}

// XP2 pending 0x2bf5a70
void Instance::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2bf5a70: ret
    */
    ::xp2::unimplemented(0x2bf5a70);
}

} // namespace GameCore::Rules::Yields
