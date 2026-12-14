#include "GameCore/Definition/HeroClassUnitCommand.hpp"

namespace GameCore::Definition {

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

// Linux XP2 RVA 0x2239e10
HeroClassUnitCommand::HeroClassUnitCommand() = default;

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

// Linux XP2 RVA 0x227d280
// Linux XP2 RVA 0x227d2b0
HeroClassUnitCommand::~HeroClassUnitCommand() = default;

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

} // namespace GameCore::Definition
