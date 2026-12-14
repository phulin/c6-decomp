#include "xp2/GameCore/Map/Region/RegionSplitter.hpp"

namespace xp2::GameCore::Map::Region {

// XP2 pending 0x2d07140
RegionSplitter::~RegionSplitter() {
    /* XP2 assembly
    0x2d07140: push   rbx
    0x2d07141: mov    rbx,rdi
    0x2d07144: sub    rdi,0xffffffffffffff80
    0x2d07148: call   1f3d500 <Types::DynamicArray<HEXVec_i, Platform::HeapAllocator<0, 0>, false>::~DynamicArray()@plt>
    0x2d0714d: lea    rdi,[rbx+0x58]
    0x2d07151: call   1fa0a90 <Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::~DynamicHexGrid()@plt>
    0x2d07156: lea    rdi,[rbx+0x30]
    0x2d0715a: call   1fa0a90 <Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::~DynamicHexGrid()@plt>
    0x2d0715f: add    rbx,0x8
    0x2d07163: mov    rdi,rbx
    0x2d07166: pop    rbx
    0x2d07167: jmp    1fa0a90 <Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::~DynamicHexGrid()@plt>
    */
    xp2::unimplemented(0x2d07140);
}

// XP2 pending 0x2d07cd0
RegionSplitter::ContinentData::ContinentData() {
    /* XP2 assembly
    0x2d07cd0: add    rdi,0x4
    0x2d07cd4: jmp    1ea41d0 <HEXVec_i::HEXVec_i()@plt>
    */
    xp2::unimplemented(0x2d07cd0);
}

// XP2 pending 0x2d08ab0
RegionSplitter::ContinentData::ContinentData(const RegionSplitter::ContinentData &) {
    /* XP2 assembly
    0x2d08ab0: mov    eax,DWORD PTR [rsi]
    0x2d08ab2: mov    DWORD PTR [rdi],eax
    0x2d08ab4: add    rdi,0x4
    0x2d08ab8: add    rsi,0x4
    0x2d08abc: jmp    1e6fd40 <HEXVec_i::HEXVec_i(HEXVec_i const&)@plt>
    */
    xp2::unimplemented(0x2d08ab0);
}

// XP2 pending 0x2d08b30
RegionSplitter::ContinentData::ContinentData(RegionSplitter::ContinentData &&) {
    /* XP2 assembly
    0x2d08b30: mov    eax,DWORD PTR [rsi]
    0x2d08b32: mov    DWORD PTR [rdi],eax
    0x2d08b34: add    rdi,0x4
    0x2d08b38: add    rsi,0x4
    0x2d08b3c: jmp    1e6fd40 <HEXVec_i::HEXVec_i(HEXVec_i const&)@plt>
    */
    xp2::unimplemented(0x2d08b30);
}

// XP2 pending 0x2d075e0
RegionSplitter::MarkData::MarkData() {
    /* XP2 assembly
    0x2d075e0: mov    BYTE PTR [rdi],0xfe
    0x2d075e3: ret
    */
    xp2::unimplemented(0x2d075e0);
}

// XP2 pending 0x2d090a0
RegionSplitter::MarkData::MarkData(uint8_t m) {
    /* XP2 assembly
    0x2d090a0: mov    BYTE PTR [rdi],sil
    0x2d090a3: ret
    */
    xp2::unimplemented(0x2d090a0);
}

} // namespace xp2::GameCore::Map::Region
