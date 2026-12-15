#include "GameCore/Rules/Economic/Instance.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Rules::Economic {

// XP2 pending 0x2be2e30
void Instance::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2be2e30: lea    rax,[rdi+0x8]
    0x2be2e34: mov    rdi,rsi
    0x2be2e37: mov    rsi,rax
    0x2be2e3a: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    ::xp2::unimplemented(0x2be2e30);
}

// XP2 pending 0x2be2e40
void Instance::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2be2e40: ret
    */
    ::xp2::unimplemented(0x2be2e40);
}

} // namespace GameCore::Rules::Economic
