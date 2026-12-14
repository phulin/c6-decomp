#include "xp2/GameCore/Diplomacy/Action/SetDenounced.hpp"

namespace xp2::GameCore::Diplomacy::Action {

// XP2 pending 0x290f010
void SetDenounced::ToVariants(xp2::Type<"Data::TypedVariantMap"> & kMap) const {
    /* XP2 assembly
    0x290f010: push   r14
    0x290f012: push   rbx
    0x290f013: push   rax
    0x290f014: mov    rbx,rsi
    0x290f017: mov    r14,rdi
    0x290f01a: call   1e718b0 <GameCore::Diplomacy::Action::Instance::ToVariants(Data::TypedVariantMap&) const@plt>
    0x290f01f: mov    rax,QWORD PTR [rbx]
    0x290f022: mov    rax,QWORD PTR [rax+0x88]
    0x290f029: movzx  edx,BYTE PTR [r14+0x28]
    0x290f02e: mov    esi,0xa653b30
    0x290f033: mov    rdi,rbx
    0x290f036: add    rsp,0x8
    0x290f03a: pop    rbx
    0x290f03b: pop    r14
    0x290f03d: jmp    rax
    */
    xp2::unimplemented(0x290f010);
}

// XP2 pending 0x290f040
void SetDenounced::FromVariants(const xp2::Type<"Data::TypedVariantMap"> & kMap) {
    /* XP2 assembly
    0x290f040: push   r14
    0x290f042: push   rbx
    0x290f043: push   rax
    0x290f044: mov    rbx,rsi
    0x290f047: mov    r14,rdi
    0x290f04a: call   1e02290 <GameCore::Diplomacy::Action::Instance::FromVariants(Data::TypedVariantMap const&)@plt>
    0x290f04f: mov    rax,QWORD PTR [rbx]
    0x290f052: mov    esi,0xa653b30
    0x290f057: mov    rdi,rbx
    0x290f05a: call   QWORD PTR [rax+0x60]
    0x290f05d: test   rax,rax
    0x290f060: je     290f06e
    0x290f062: mov    rdi,rax
    0x290f065: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x290f06a: mov    BYTE PTR [r14+0x28],al
    0x290f06e: add    rsp,0x8
    0x290f072: pop    rbx
    0x290f073: pop    r14
    0x290f075: ret
    */
    xp2::unimplemented(0x290f040);
}

// XP2 pending 0x290f390
SetDenounced::~SetDenounced() {
    /* XP2 assembly
    0x290f390: push   rbx
    0x290f391: mov    rbx,rdi
    0x290f394: call   1e37bc0 <GameCore::Diplomacy::Action::Instance::~Instance()@plt>
    0x290f399: mov    rdi,rbx
    0x290f39c: pop    rbx
    0x290f39d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x290f390);
}

} // namespace xp2::GameCore::Diplomacy::Action
