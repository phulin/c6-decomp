#include "xp2/GameCore/Exports/UnitRockBand.hpp"

namespace xp2::GameCore::Exports {

// XP2 pending 0x2c943d0
void UnitRockBand::operator delete(void * p) {
    /* XP2 assembly
    0x2c943d0: push   rax
    0x2c943d1: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c943d6: pop    rax
    0x2c943d7: ret
    0x2c943d8: mov    rdi,rax
    0x2c943db: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x2c943d0);
}

// XP2 pending 0x2c943e0
void* UnitRockBand::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c943e0: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    xp2::unimplemented(0x2c943e0);
}

// XP2 pending 0x2c943f0
UnitRockBand::UnitRockBand(GameCore::Unit::RockBand * pkRockBand) {
    /* XP2 assembly
    0x2c943f0: push   r14
    0x2c943f2: push   rbx
    0x2c943f3: push   rax
    0x2c943f4: mov    r14,rsi
    0x2c943f7: mov    rbx,rdi
    0x2c943fa: call   1ed7f30 <GameCore::Interfaces::IUnitRockBand1::IUnitRockBand1()@plt>
    0x2c943ff: mov    rax,QWORD PTR [rip+0xe7dbea]        # 3b11ff0 <vtable for GameCore::Exports::UnitRockBand+0x212e0>
    0x2c94406: add    rax,0x10
    0x2c9440a: mov    QWORD PTR [rbx],rax
    0x2c9440d: mov    QWORD PTR [rbx+0x8],r14
    0x2c94411: mov    DWORD PTR [rbx+0x10],0x1
    0x2c94418: add    rsp,0x8
    0x2c9441c: pop    rbx
    0x2c9441d: pop    r14
    0x2c9441f: ret
    */
    xp2::unimplemented(0x2c943f0);
}

// XP2 pending 0x2c94420
UnitRockBand::~UnitRockBand() {
    /* XP2 assembly
    0x2c94420: ret
    */
    xp2::unimplemented(0x2c94420);
}

// XP2 pending 0x2c94430
void * UnitRockBand::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c94430: push   r15
    0x2c94432: push   r14
    0x2c94434: push   rbx
    0x2c94435: mov    r15,rdx
    0x2c94438: mov    rbx,rsi
    0x2c9443b: mov    r14,rdi
    0x2c9443e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c94443: mov    rcx,rdx
    0x2c94446: mov    rdi,rbx
    0x2c94449: mov    rsi,r15
    0x2c9444c: mov    rdx,rax
    0x2c9444f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c94454: test   al,al
    0x2c94456: jne    2c94472
    0x2c94458: call   1f3ef20 <GameCore::Interfaces::IUnitRockBand1::GetInterfaceId()@plt>
    0x2c9445d: mov    rcx,rdx
    0x2c94460: mov    rdi,rbx
    0x2c94463: mov    rsi,r15
    0x2c94466: mov    rdx,rax
    0x2c94469: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c9446e: test   al,al
    0x2c94470: je     2c9447c
    0x2c94472: mov    rdi,r14
    0x2c94475: call   1e18580 <GameCore::Exports::UnitRockBand::IncrementReference()@plt>
    0x2c9447a: jmp    2c9447f
    0x2c9447c: xor    r14d,r14d
    0x2c9447f: mov    rax,r14
    0x2c94482: pop    rbx
    0x2c94483: pop    r14
    0x2c94485: pop    r15
    0x2c94487: ret
    */
    xp2::unimplemented(0x2c94430);
}

// XP2 pending 0x2c94490
void UnitRockBand::Destroy() {
    /* XP2 assembly
    0x2c94490: jmp    1e4a1c0 <GameCore::Exports::UnitRockBand::DecrementReference()@plt>
    */
    xp2::unimplemented(0x2c94490);
}

// XP2 pending 0x2c944a0
int UnitRockBand::GetRockBandLevel() const {
    /* XP2 assembly
    0x2c944a0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c944a4: jmp    1fb8a20 <GameCore::Unit::RockBand::GetLevel() const@plt>
    */
    xp2::unimplemented(0x2c944a0);
}

// XP2 pending 0x2c944b0
int UnitRockBand::GetAlbumSales() const {
    /* XP2 assembly
    0x2c944b0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c944b4: jmp    1fb89f8 <GameCore::Unit::RockBand::GetAlbumSales() const@plt>
    */
    xp2::unimplemented(0x2c944b0);
}

// XP2 pending 0x2c944c0
bool UnitRockBand::IsMaxLevel() const {
    /* XP2 assembly
    0x2c944c0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c944c4: jmp    1fb9438 <GameCore::Unit::RockBand::IsMaxLevel() const@plt>
    */
    xp2::unimplemented(0x2c944c0);
}

// XP2 pending 0x2c944d0
bool UnitRockBand::IsMaxPromotions() const {
    /* XP2 assembly
    0x2c944d0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c944d4: jmp    1fb8af8 <GameCore::Unit::RockBand::IsMaxPromotions() const@plt>
    */
    xp2::unimplemented(0x2c944d0);
}

// XP2 pending 0x2c944e0
void UnitRockBand::FillCache(GameCore::UnitRockBand::Reflection::Variants1 * pkBuffer) {
    /* XP2 assembly
    0x2c944e0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c944e4: jmp    1e2f770 <GameCore::Cache::Unit::RockBand::Fill(GameCore::Unit::RockBand const*, GameCore::UnitRockBand::Reflection::Variants1*)@plt>
    */
    xp2::unimplemented(0x2c944e0);
}

// XP2 pending 0x2c94530
unsigned int UnitRockBand::IncrementReference() {
    /* XP2 assembly
    0x2c94530: mov    eax,DWORD PTR [rdi+0x10]
    0x2c94533: add    eax,0x1
    0x2c94536: mov    DWORD PTR [rdi+0x10],eax
    0x2c94539: ret
    */
    xp2::unimplemented(0x2c94530);
}

// XP2 pending 0x2c94540
unsigned int UnitRockBand::DecrementReference() {
    /* XP2 assembly
    0x2c94540: mov    eax,DWORD PTR [rdi+0x10]
    0x2c94543: cmp    eax,0x1
    0x2c94546: jne    2c94555
    0x2c94548: push   rax
    0x2c94549: call   1e217c0 <GameCore::Exports::UnitRockBand::operator delete(void*)@plt>
    0x2c9454e: xor    eax,eax
    0x2c94550: add    rsp,0x8
    0x2c94554: ret
    0x2c94555: add    eax,0xffffffff
    0x2c94558: mov    DWORD PTR [rdi+0x10],eax
    0x2c9455b: ret
    */
    xp2::unimplemented(0x2c94540);
}

} // namespace xp2::GameCore::Exports
