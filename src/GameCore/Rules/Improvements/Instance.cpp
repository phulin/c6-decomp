#include "GameCore/Rules/Improvements/Instance.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Rules::Improvements {

// XP2 pending 0x2bea920
void Instance::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2bea920: lea    rax,[rdi+0x8]
    0x2bea924: mov    rdi,rsi
    0x2bea927: mov    rsi,rax
    0x2bea92a: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    ::xp2::unimplemented(0x2bea920);
}

// XP2 pending 0x2bea930
void Instance::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2bea930: ret
    */
    ::xp2::unimplemented(0x2bea930);
}

} // namespace GameCore::Rules::Improvements
