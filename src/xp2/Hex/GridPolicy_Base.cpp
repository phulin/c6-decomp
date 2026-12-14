#include "xp2/Hex/GridPolicy_Base.hpp"

namespace xp2::Hex {

// XP2 pending 0x2d074f0
GridPolicy_Base::GridPolicy_Base() {
    /* XP2 assembly
    0x2d074f0: jmp    1f7ecd0 <TFGXInt2<int>::TFGXInt2()@plt>
    */
    xp2::unimplemented(0x2d074f0);
}

// XP2 pending 0x2d08470
xp2::Type<"FGXInt2"> GridPolicy_Base::GetDims() const {
    /* XP2 assembly
    0x2d08470: mov    rax,QWORD PTR [rdi]
    0x2d08473: ret
    */
    xp2::unimplemented(0x2d08470);
}

// XP2 pending 0x2d08570
bool GridPolicy_Base::IsIndexValid(const xp2::Type<"FGXInt2"> & i2Index) const {
    /* XP2 assembly
    0x2d08570: mov    eax,DWORD PTR [rsi]
    0x2d08572: test   eax,eax
    0x2d08574: js     2d08588
    0x2d08576: cmp    eax,DWORD PTR [rdi]
    0x2d08578: jge    2d08588
    0x2d0857a: mov    eax,DWORD PTR [rsi+0x4]
    0x2d0857d: test   eax,eax
    0x2d0857f: js     2d08588
    0x2d08581: cmp    eax,DWORD PTR [rdi+0x4]
    0x2d08584: setl   al
    0x2d08587: ret
    0x2d08588: xor    eax,eax
    0x2d0858a: ret
    */
    xp2::unimplemented(0x2d08570);
}

} // namespace xp2::Hex
