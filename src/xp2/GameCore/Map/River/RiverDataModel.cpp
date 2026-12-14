#include "xp2/GameCore/Map/River/RiverDataModel.hpp"

namespace xp2::GameCore::Map::River {

// XP2 pending 0x2de4d20
// XP2 pending 0x2de4dd0
RiverDataModel::~RiverDataModel() {
    /* XP2 assembly
    0x2de4d20: push   rbx
    0x2de4d21: mov    rbx,rdi
    0x2de4d24: mov    rax,QWORD PTR [rip+0xd2878d]        # 3b0d4b8 <vtable for GameCore::Map::River::RiverDataModel+0x8248>
    0x2de4d2b: add    rax,0x10
    0x2de4d2f: mov    QWORD PTR [rbx],rax
    0x2de4d32: call   1f8f000 <GameCore::Map::River::RiverDataModel::ClearRivers()@plt>
    0x2de4d37: lea    rdi,[rbx+0xa0]
    0x2de4d3e: call   1e15ce0 <FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::River::RiverDataModel>::~FAutoVariable()@plt>
    0x2de4d43: lea    rdi,[rbx+0x40]
    0x2de4d47: call   1e15ce0 <FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::River::RiverDataModel>::~FAutoVariable()@plt>
    0x2de4d4c: lea    rdi,[rbx+0x28]
    0x2de4d50: call   1e60d30 <FAutoVariable<int, GameCore::Map::River::RiverDataModel>::~FAutoVariable()@plt>
    0x2de4d55: lea    rdi,[rbx+0x8]
    0x2de4d59: call   1f29f70 <eastl::vector<GameCore::Map::River::Instance*, eastl::allocator>::~vector()@plt>
    0x2de4d5e: mov    rdi,rbx
    0x2de4d61: pop    rbx
    0x2de4d62: jmp    1f46860 <GameCore::Map::River::IRiverDataModel::~IRiverDataModel()@plt>
    */
    /* XP2 assembly
    0x2de4dd0: push   rbx
    0x2de4dd1: mov    rbx,rdi
    0x2de4dd4: call   1f48190 <GameCore::Map::River::RiverDataModel::~RiverDataModel()@plt>
    0x2de4dd9: mov    rdi,rbx
    0x2de4ddc: pop    rbx
    0x2de4ddd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2de4d20);
}

} // namespace xp2::GameCore::Map::River
