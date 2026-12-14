#include "xp2/GameCore/Map/Terrain/CoastalLowlandDataModel.hpp"

namespace xp2::GameCore::Map::Terrain {

// XP2 pending 0x2817900
CoastalLowlandDataModel::~CoastalLowlandDataModel() {
    /* XP2 assembly
    0x2817900: push   rbx
    0x2817901: mov    rbx,rdi
    0x2817904: lea    rdi,[rbx+0x28]
    0x2817908: call   1ebc0a0 <FAutoVariable<eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>, GameCore::Map::Terrain::CoastalLowlandDataModel>::~FAutoVariable()@plt>
    0x281790d: mov    rdi,rbx
    0x2817910: pop    rbx
    0x2817911: jmp    1ee1000 <eastl::vector<GameCore::BuildingTypes, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x2817900);
}

// XP2 pending 0x2dedbd0
CoastalLowlandDataModel::CoastalLowlandDataModel(xp2::Type<"GameCore::Map::Terrain::CoastalLowlandDataModel::ParentType"> * pkParent) {
    /* XP2 assembly
    0x2dedbd0: push   r15
    0x2dedbd2: push   r14
    0x2dedbd4: push   rbx
    0x2dedbd5: mov    r14,rsi
    0x2dedbd8: mov    rbx,rdi
    0x2dedbdb: call   1f12a00 <eastl::vector<GameCore::BuildingTypes, eastl::allocator>::vector()@plt>
    0x2dedbe0: mov    QWORD PTR [rbx+0x20],r14
    0x2dedbe4: lea    r14,[rbx+0x28]
    0x2dedbe8: mov    rdi,r14
    0x2dedbeb: call   1efbdc0 <FAutoVariable<eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>, GameCore::Map::Terrain::CoastalLowlandDataModel>::FAutoVariable()@plt>
    0x2dedbf0: mov    rdi,rbx
    0x2dedbf3: call   1eef6a0 <GameCore::Map::Terrain::CoastalLowlandDataModel::Initialize()@plt>
    0x2dedbf8: pop    rbx
    0x2dedbf9: pop    r14
    0x2dedbfb: pop    r15
    0x2dedbfd: ret
    0x2dedbfe: mov    r15,rax
    0x2dedc01: mov    rdi,r14
    0x2dedc04: call   1ebc0a0 <FAutoVariable<eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>, GameCore::Map::Terrain::CoastalLowlandDataModel>::~FAutoVariable()@plt>
    0x2dedc09: jmp    2dedc0e
    0x2dedc0b: mov    r15,rax
    0x2dedc0e: mov    rdi,rbx
    0x2dedc11: call   1ee1000 <eastl::vector<GameCore::BuildingTypes, eastl::allocator>::~vector()@plt>
    0x2dedc16: mov    rdi,r15
    0x2dedc19: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dedbd0);
}

} // namespace xp2::GameCore::Map::Terrain
