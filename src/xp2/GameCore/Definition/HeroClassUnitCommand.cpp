#include "xp2/GameCore/Definition/HeroClassUnitCommand.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fee90
void HeroClassUnitCommand::SetHeroClassType(const char * heroClassType) {
    /* XP2 assembly
    0x21fee90: push   r14
    0x21fee92: push   rbx
    0x21fee93: push   rax
    0x21fee94: mov    rbx,rsi
    0x21fee97: mov    r14,rdi
    0x21fee9a: lea    rdi,[r14+0x20]
    0x21fee9e: test   rbx,rbx
    0x21feea1: je     21feeb5
    0x21feea3: mov    rsi,rbx
    0x21feea6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21feeab: mov    rdi,rbx
    0x21feeae: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21feeb3: jmp    21feebc
    0x21feeb5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21feeba: xor    eax,eax
    0x21feebc: mov    DWORD PTR [r14+0x18],eax
    0x21feec0: add    rsp,0x8
    0x21feec4: pop    rbx
    0x21feec5: pop    r14
    0x21feec7: ret
    */
    xp2::unimplemented(0x21fee90);
}

// XP2 pending 0x21feed0
void HeroClassUnitCommand::SetUnitCommandType(const char * unitCommandType) {
    /* XP2 assembly
    0x21feed0: push   r14
    0x21feed2: push   rbx
    0x21feed3: push   rax
    0x21feed4: mov    rbx,rsi
    0x21feed7: mov    r14,rdi
    0x21feeda: lea    rdi,[r14+0x28]
    0x21feede: test   rbx,rbx
    0x21feee1: je     21feef5
    0x21feee3: mov    rsi,rbx
    0x21feee6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21feeeb: mov    rdi,rbx
    0x21feeee: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21feef3: jmp    21feefc
    0x21feef5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21feefa: xor    eax,eax
    0x21feefc: mov    DWORD PTR [r14+0x1c],eax
    0x21fef00: add    rsp,0x8
    0x21fef04: pop    rbx
    0x21fef05: pop    r14
    0x21fef07: ret
    */
    xp2::unimplemented(0x21feed0);
}

// XP2 pending 0x2239e10
HeroClassUnitCommand::HeroClassUnitCommand() {
    /* XP2 assembly
    0x2239e10: push   r15
    0x2239e12: push   r14
    0x2239e14: push   rbx
    0x2239e15: mov    rbx,rdi
    0x2239e18: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2239e1d: mov    rax,QWORD PTR [rip+0x18df104]        # 3b18f28 <vtable for GameCore::Definition::HeroClassUnitCommand+0xf3580>
    0x2239e24: add    rax,0x10
    0x2239e28: mov    QWORD PTR [rbx],rax
    0x2239e2b: lea    r14,[rbx+0x20]
    0x2239e2f: mov    rdi,r14
    0x2239e32: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2239e37: lea    rdi,[rbx+0x28]
    0x2239e3b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2239e40: add    rbx,0x30
    0x2239e44: mov    rdi,rbx
    0x2239e47: pop    rbx
    0x2239e48: pop    r14
    0x2239e4a: pop    r15
    0x2239e4c: jmp    1ea2c90 <GameCore::Optional<bool>::Optional()@plt>
    0x2239e51: mov    r15,rax
    0x2239e54: mov    rdi,r14
    0x2239e57: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2239e5c: jmp    2239e61
    0x2239e5e: mov    r15,rax
    0x2239e61: mov    rdi,rbx
    0x2239e64: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2239e69: mov    rdi,r15
    0x2239e6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2239e10);
}

// XP2 pending 0x2239e80
void HeroClassUnitCommand::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2239e80: mov    DWORD PTR [rdi+0x10],esi
    0x2239e83: ret
    */
    xp2::unimplemented(0x2239e80);
}

// XP2 pending 0x2239e90
void HeroClassUnitCommand::SetIsPassive(const xp2::Type<"GameCore::Optional<bool>"> & passive) {
    /* XP2 assembly
    0x2239e90: add    rdi,0x30
    0x2239e94: jmp    1eedc50 <GameCore::Optional<bool>::operator=(GameCore::Optional<bool> const&)@plt>
    */
    xp2::unimplemented(0x2239e90);
}

// XP2 pending 0x227d280
// XP2 pending 0x227d2b0
HeroClassUnitCommand::~HeroClassUnitCommand() {
    /* XP2 assembly
    0x227d280: push   rbx
    0x227d281: mov    rbx,rdi
    0x227d284: mov    rax,QWORD PTR [rip+0x189bc9d]        # 3b18f28 <vtable for GameCore::Definition::HeroClassUnitCommand+0xf3580>
    0x227d28b: add    rax,0x10
    0x227d28f: mov    QWORD PTR [rbx],rax
    0x227d292: lea    rdi,[rbx+0x28]
    0x227d296: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d29b: lea    rdi,[rbx+0x20]
    0x227d29f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d2a4: mov    rdi,rbx
    0x227d2a7: pop    rbx
    0x227d2a8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227d2b0: push   rbx
    0x227d2b1: mov    rbx,rdi
    0x227d2b4: call   1e5dec0 <GameCore::Definition::HeroClassUnitCommand::~HeroClassUnitCommand()@plt>
    0x227d2b9: mov    rdi,rbx
    0x227d2bc: pop    rbx
    0x227d2bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227d280);
}

// XP2 pending 0x2296bb0
int32_t HeroClassUnitCommand::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2296bb0: mov    eax,DWORD PTR [rdi+0x10]
    0x2296bb3: ret
    */
    xp2::unimplemented(0x2296bb0);
}

// XP2 pending 0x2296bd0
void HeroClassUnitCommand::SetHeroClassReference(const GameCore::Definition::HeroClass * heroClassReference) {
    /* XP2 assembly
    0x2296bd0: mov    QWORD PTR [rdi+0x38],rsi
    0x2296bd4: ret
    */
    xp2::unimplemented(0x2296bd0);
}

// XP2 pending 0x2296c60
void HeroClassUnitCommand::SetUnitCommandReference(const GameCore::Definition::UnitCommand * unitCommandReference) {
    /* XP2 assembly
    0x2296c60: mov    QWORD PTR [rdi+0x40],rsi
    0x2296c64: ret
    */
    xp2::unimplemented(0x2296c60);
}

// XP2 pending 0x22dd580
void HeroClassUnitCommand::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22dd580: mov    DWORD PTR [rdi+0x14],esi
    0x22dd583: ret
    */
    xp2::unimplemented(0x22dd580);
}

// XP2 pending 0x231ca20
void HeroClassUnitCommand::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ca20: ret
    */
    xp2::unimplemented(0x231ca20);
}

// XP2 pending 0x265b330
uint32_t HeroClassUnitCommand::GetUnitCommandTypeHash() const {
    /* XP2 assembly
    0x265b330: mov    eax,DWORD PTR [rdi+0x1c]
    0x265b333: ret
    */
    xp2::unimplemented(0x265b330);
}

// XP2 pending 0x265b340
const GameCore::Definition::HeroClass * HeroClassUnitCommand::GetHeroClassReference() const {
    /* XP2 assembly
    0x265b340: mov    rax,QWORD PTR [rdi+0x38]
    0x265b344: ret
    */
    xp2::unimplemented(0x265b340);
}

// XP2 pending 0x265b350
xp2::Type<"GameCore::Optional<bool>"> HeroClassUnitCommand::IsPassive() const {
    /* XP2 assembly
    0x265b350: push   rbx
    0x265b351: mov    rbx,rdi
    0x265b354: add    rsi,0x30
    0x265b358: call   1f8b2c0 <GameCore::Optional<bool>::Optional(GameCore::Optional<bool> const&)@plt>
    0x265b35d: mov    rax,rbx
    0x265b360: pop    rbx
    0x265b361: ret
    */
    xp2::unimplemented(0x265b350);
}

} // namespace xp2::GameCore::Definition
