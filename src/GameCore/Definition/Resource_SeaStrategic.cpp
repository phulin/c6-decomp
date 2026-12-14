#include "GameCore/Definition/Resource_SeaStrategic.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x226ccd0
Resource_SeaStrategic::Resource_SeaStrategic() = default;

// XP2 pending 0x226cd20
void Resource_SeaStrategic::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226cd20: mov    DWORD PTR [rdi+0x10],esi
    0x226cd23: ret
    */
    xp2::unimplemented(0x226cd20);
}

// XP2 pending 0x226cd30
void Resource_SeaStrategic::SetDuel(int32_t duel) {
    /* XP2 assembly
    0x226cd30: mov    DWORD PTR [rdi+0x18],esi
    0x226cd33: ret
    */
    xp2::unimplemented(0x226cd30);
}

// XP2 pending 0x226cd40
void Resource_SeaStrategic::SetHuge(const xp2::Type<"GameCore::Optional<int>"> & huge) {
    /* XP2 assembly
    0x226cd40: add    rdi,0x20
    0x226cd44: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    xp2::unimplemented(0x226cd40);
}

// XP2 pending 0x226cd50
void Resource_SeaStrategic::SetLarge(const xp2::Type<"GameCore::Optional<int>"> & large) {
    /* XP2 assembly
    0x226cd50: add    rdi,0x28
    0x226cd54: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    xp2::unimplemented(0x226cd50);
}

// XP2 pending 0x226cd60
void Resource_SeaStrategic::SetMapArgument(int32_t mapArgument) {
    /* XP2 assembly
    0x226cd60: mov    DWORD PTR [rdi+0x1c],esi
    0x226cd63: ret
    */
    xp2::unimplemented(0x226cd60);
}

// XP2 pending 0x226cd70
void Resource_SeaStrategic::SetSmall(const xp2::Type<"GameCore::Optional<int>"> & small_) {
    /* XP2 assembly
    0x226cd70: add    rdi,0x30
    0x226cd74: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    xp2::unimplemented(0x226cd70);
}

// XP2 pending 0x226cd80
void Resource_SeaStrategic::SetStandard(const xp2::Type<"GameCore::Optional<int>"> & standard) {
    /* XP2 assembly
    0x226cd80: add    rdi,0x38
    0x226cd84: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    xp2::unimplemented(0x226cd80);
}

// XP2 pending 0x226cd90
void Resource_SeaStrategic::SetTiny(const xp2::Type<"GameCore::Optional<int>"> & tiny) {
    /* XP2 assembly
    0x226cd90: add    rdi,0x40
    0x226cd94: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    xp2::unimplemented(0x226cd90);
}

// Linux XP2 RVA 0x227fec0
Resource_SeaStrategic::~Resource_SeaStrategic() = default;

// XP2 pending 0x22fedf0
void Resource_SeaStrategic::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22fedf0: mov    DWORD PTR [rdi+0x14],esi
    0x22fedf3: ret
    */
    xp2::unimplemented(0x22fedf0);
}

// XP2 pending 0x231df20
void Resource_SeaStrategic::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231df20: ret
    */
    xp2::unimplemented(0x231df20);
}

} // namespace GameCore::Definition
