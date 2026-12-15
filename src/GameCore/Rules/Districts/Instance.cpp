#include "GameCore/Rules/Districts/Instance.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Rules::Districts {

// XP2 pending 0x2be2c80
void Instance::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2be2c80: lea    rax,[rdi+0x8]
    0x2be2c84: mov    rdi,rsi
    0x2be2c87: mov    rsi,rax
    0x2be2c8a: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    ::xp2::unimplemented(0x2be2c80);
}

// XP2 pending 0x2be2c90
void Instance::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2be2c90: ret
    */
    ::xp2::unimplemented(0x2be2c90);
}

} // namespace GameCore::Rules::Districts
