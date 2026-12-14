#include "xp2/GameCore/InitializeOnUse.hpp"

namespace xp2::GameCore {

// XP2 pending 0x2c0d730
InitializeOnUse<xp2::Type<"int">>::InitializeOnUse(xp2::Type<"GameCore::InitializeOnUse<int>::IntitializerFunction"> func) {
    /* XP2 assembly
    0x2c0d730: push   rbx
    0x2c0d731: mov    rbx,rdi
    0x2c0d734: call   1e533c0 <std::__1::function<int ()>::function(std::__1::function<int ()> const&)@plt>
    0x2c0d739: mov    BYTE PTR [rbx+0x34],0x0
    0x2c0d73d: pop    rbx
    0x2c0d73e: ret
    */
    xp2::unimplemented(0x2c0d730);
}

// XP2 pending 0x2c0d740
const int & InitializeOnUse<xp2::Type<"int">>::Get() const {
    /* XP2 assembly
    0x2c0d740: push   rbx
    0x2c0d741: mov    rbx,rdi
    0x2c0d744: cmp    BYTE PTR [rbx+0x34],0x0
    0x2c0d748: jne    2c0d760
    0x2c0d74a: cmp    QWORD PTR [rbx+0x20],0x0
    0x2c0d74f: je     2c0d760
    0x2c0d751: mov    BYTE PTR [rbx+0x34],0x1
    0x2c0d755: mov    rdi,rbx
    0x2c0d758: call   1fb1ba0 <std::__1::function<int ()>::operator()() const@plt>
    0x2c0d75d: mov    DWORD PTR [rbx+0x30],eax
    0x2c0d760: add    rbx,0x30
    0x2c0d764: mov    rax,rbx
    0x2c0d767: pop    rbx
    0x2c0d768: ret
    */
    xp2::unimplemented(0x2c0d740);
}

// XP2 pending 0x2c0d7a0
InitializeOnUse<xp2::Type<"int">>::~InitializeOnUse() {
    /* XP2 assembly
    0x2c0d7a0: jmp    1ea3450 <std::__1::function<int ()>::~function()@plt>
    */
    xp2::unimplemented(0x2c0d7a0);
}

} // namespace xp2::GameCore
