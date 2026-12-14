#include "xp2/GameCore/Cache/Map/Terrain/CoastalLowlandDataHandler.hpp"

namespace xp2::GameCore::Cache::Map::Terrain {

// XP2 pending 0x2817210
CoastalLowlandDataHandler::CoastalLowlandDataHandler(xp2::Type<"GameCore::Cache::Map::Terrain::CoastalLowlandDataHandler::ParentType"> * pkParent) {
    /* XP2 assembly
    0x2817210: jmp    1f73520 <GameCore::Map::Terrain::CoastalLowlandDataModel::CoastalLowlandDataModel(GameCore::Map::IInstance*)@plt>
    */
    xp2::unimplemented(0x2817210);
}

// XP2 pending 0x2817220
void CoastalLowlandDataHandler::Update(const GameCore::Map::Terrain::CoastalLowlandDataModel & kSource) {
    /* XP2 assembly
    0x2817220: add    rdi,0x28
    0x2817224: add    rsi,0x38
    0x2817228: jmp    1e80080 <void CopyAssignment<eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>, FAutoVariable<eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>, GameCore::Map::Terrain::CoastalLowlandDataModel> >(FAutoVariable<eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>, GameCore::Map::Terrain::CoastalLowlandDataModel>&, eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator> const&)@plt>
    */
    xp2::unimplemented(0x2817220);
}

// XP2 pending 0x2817230
void CoastalLowlandDataHandler::Update(const GameCore::Cache::Map::Terrain::CoastalLowland & kSource) {
    /* XP2 assembly
    0x2817230: push   r15
    0x2817232: push   r14
    0x2817234: push   rbx
    0x2817235: mov    r14,rsi
    0x2817238: add    rdi,0x28
    0x281723c: call   1f21560 <FAutoVariable<eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>, GameCore::Map::Terrain::CoastalLowlandDataModel>::edit()@plt>
    0x2817241: mov    r15,rax
    0x2817244: mov    rdi,r15
    0x2817247: call   1f55b50 <eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>::begin()@plt>
    0x281724c: mov    rbx,rax
    0x281724f: mov    rdi,r15
    0x2817252: call   1f77c20 <eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>::end()@plt>
    0x2817257: cmp    rbx,rax
    0x281725a: je     2817280
    0x281725c: mov    ecx,DWORD PTR [r14+0x4]
    0x2817260: cmp    DWORD PTR [rbx+0x4],ecx
    0x2817263: je     2817270
    0x2817265: add    rbx,0x20
    0x2817269: cmp    rax,rbx
    0x281726c: jne    2817260
    0x281726e: jmp    2817280
    0x2817270: movups xmm0,XMMWORD PTR [r14]
    0x2817274: movups xmm1,XMMWORD PTR [r14+0x10]
    0x2817279: movups XMMWORD PTR [rbx+0x10],xmm1
    0x281727d: movups XMMWORD PTR [rbx],xmm0
    0x2817280: pop    rbx
    0x2817281: pop    r14
    0x2817283: pop    r15
    0x2817285: ret
    */
    xp2::unimplemented(0x2817230);
}

// XP2 pending 0x2817290
void CoastalLowlandDataHandler::Add(const GameCore::Cache::Map::Terrain::CoastalLowland & kSource) {
    /* XP2 assembly
    0x2817290: push   rbx
    0x2817291: mov    rbx,rsi
    0x2817294: add    rdi,0x28
    0x2817298: call   1f21560 <FAutoVariable<eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>, GameCore::Map::Terrain::CoastalLowlandDataModel>::edit()@plt>
    0x281729d: mov    rdi,rax
    0x28172a0: mov    rsi,rbx
    0x28172a3: pop    rbx
    0x28172a4: jmp    1e524b0 <eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>::push_back(GameCore::Map::Terrain::CoastalLowland const&)@plt>
    */
    xp2::unimplemented(0x2817290);
}

// XP2 pending 0x28172b0
void CoastalLowlandDataHandler::Remove(int iPlotIndex) {
    /* XP2 assembly
    0x28172b0: push   rbp
    0x28172b1: push   r14
    0x28172b3: push   rbx
    0x28172b4: mov    r14d,esi
    0x28172b7: add    rdi,0x28
    0x28172bb: call   1f21560 <FAutoVariable<eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>, GameCore::Map::Terrain::CoastalLowlandDataModel>::edit()@plt>
    0x28172c0: mov    rbx,rax
    0x28172c3: mov    rdi,rbx
    0x28172c6: call   1f55b50 <eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>::begin()@plt>
    0x28172cb: mov    rbp,rax
    0x28172ce: jmp    28172d4
    0x28172d0: add    rbp,0x20
    0x28172d4: mov    rdi,rbx
    0x28172d7: call   1f77c20 <eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>::end()@plt>
    0x28172dc: cmp    rbp,rax
    0x28172df: je     28172f6
    0x28172e1: cmp    DWORD PTR [rbp+0x4],r14d
    0x28172e5: jne    28172d0
    0x28172e7: mov    rdi,rbx
    0x28172ea: mov    rsi,rbp
    0x28172ed: pop    rbx
    0x28172ee: pop    r14
    0x28172f0: pop    rbp
    0x28172f1: jmp    1f39330 <eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>::erase(GameCore::Map::Terrain::CoastalLowland*)@plt>
    0x28172f6: pop    rbx
    0x28172f7: pop    r14
    0x28172f9: pop    rbp
    0x28172fa: ret
    */
    xp2::unimplemented(0x28172b0);
}

} // namespace xp2::GameCore::Cache::Map::Terrain
