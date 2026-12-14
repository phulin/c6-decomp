#include "xp2/GameCore/Map/UnitContainer.hpp"

namespace xp2::GameCore::Map {

// XP2 pending 0x2a4e240
UnitContainer::~UnitContainer() {
    /* XP2 assembly
    0x2a4e240: push   rbx
    0x2a4e241: mov    rbx,rdi
    0x2a4e244: call   1e929f0 <GameCore::Map::UnitContainer::DestroyLayers()@plt>
    0x2a4e249: lea    rdi,[rbx+0x88]
    0x2a4e250: call   1e65390 <Types::CustomBlockAllocator<Types::DefaultBlockAllocatorElement<GameCore::Map::ComponentIDFixedVector>, 4096, Platform::StaticHeapAllocator<51, 0>, 8>::~CustomBlockAllocator()@plt>
    0x2a4e255: lea    rdi,[rbx+0x70]
    0x2a4e259: call   1eefbb0 <Types::Vector<GameCore::Map::SparseComponentIDGridEntry, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2a4e25e: add    rbx,0x8
    0x2a4e262: mov    rdi,rbx
    0x2a4e265: pop    rbx
    0x2a4e266: jmp    1e33e30 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2a4e240);
}

// XP2 pending 0x2a4e2d0
UnitContainer::UnitContainer(const GameCore::Map::UnitContainer & rhs) {
    /* XP2 assembly
    0x2a4e2d0: push   r15
    0x2a4e2d2: push   r14
    0x2a4e2d4: push   r13
    0x2a4e2d6: push   r12
    0x2a4e2d8: push   rbx
    0x2a4e2d9: mov    r12,rsi
    0x2a4e2dc: mov    rbx,rdi
    0x2a4e2df: mov    QWORD PTR [rbx],0x0
    0x2a4e2e6: lea    r14,[rbx+0x8]
    0x2a4e2ea: mov    rdi,r14
    0x2a4e2ed: call   1e4af10 <GameCore::Map::ComponentIDFixedVector::ComponentIDFixedVector()@plt>
    0x2a4e2f2: lea    r15,[rbx+0x70]
    0x2a4e2f6: mov    rdi,r15
    0x2a4e2f9: call   1e358e0 <Types::Vector<GameCore::Map::SparseComponentIDGridEntry, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2a4e2fe: lea    r13,[rbx+0x88]
    0x2a4e305: mov    rdi,r13
    0x2a4e308: call   1ee0c30 <Types::BlockAllocator<GameCore::Map::ComponentIDFixedVector, 4096, Platform::StaticHeapAllocator<51, 0>, 8>::BlockAllocator(Platform::StaticHeapAllocator<51, 0>)@plt>
    0x2a4e30d: mov    rdi,rbx
    0x2a4e310: mov    rsi,r12
    0x2a4e313: call   1e95620 <GameCore::Map::UnitContainer::operator=(GameCore::Map::UnitContainer const&)@plt>
    0x2a4e318: pop    rbx
    0x2a4e319: pop    r12
    0x2a4e31b: pop    r13
    0x2a4e31d: pop    r14
    0x2a4e31f: pop    r15
    0x2a4e321: ret
    0x2a4e322: mov    rbx,rax
    0x2a4e325: mov    rdi,r13
    0x2a4e328: call   1e65390 <Types::CustomBlockAllocator<Types::DefaultBlockAllocatorElement<GameCore::Map::ComponentIDFixedVector>, 4096, Platform::StaticHeapAllocator<51, 0>, 8>::~CustomBlockAllocator()@plt>
    0x2a4e32d: jmp    2a4e332
    0x2a4e32f: mov    rbx,rax
    0x2a4e332: mov    rdi,r15
    0x2a4e335: call   1eefbb0 <Types::Vector<GameCore::Map::SparseComponentIDGridEntry, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2a4e33a: jmp    2a4e33f
    0x2a4e33c: mov    rbx,rax
    0x2a4e33f: mov    rdi,r14
    0x2a4e342: call   1e33e30 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::~Vector()@plt>
    0x2a4e347: mov    rdi,rbx
    0x2a4e34a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a4e2d0);
}

// XP2 pending 0x2a4e350
GameCore::Map::UnitContainer & UnitContainer::operator=(const GameCore::Map::UnitContainer & rhs) {
    /* XP2 assembly
    0x2a4e350: push   rbp
    0x2a4e351: push   r15
    0x2a4e353: push   r14
    0x2a4e355: push   r13
    0x2a4e357: push   r12
    0x2a4e359: push   rbx
    0x2a4e35a: sub    rsp,0x28
    0x2a4e35e: mov    rbx,rsi
    0x2a4e361: mov    QWORD PTR [rsp+0x8],rdi
    0x2a4e366: cmp    rdi,rbx
    0x2a4e369: je     2a4e464
    0x2a4e36f: mov    rbp,QWORD PTR [rsp+0x8]
    0x2a4e374: mov    rdi,rbp
    0x2a4e377: call   1e929f0 <GameCore::Map::UnitContainer::DestroyLayers()@plt>
    0x2a4e37c: mov    eax,DWORD PTR [rbx]
    0x2a4e37e: mov    DWORD PTR [rbp+0x0],eax
    0x2a4e381: mov    eax,DWORD PTR [rbx+0x4]
    0x2a4e384: mov    DWORD PTR [rbp+0x4],eax
    0x2a4e387: add    rbx,0x70
    0x2a4e38b: mov    rdi,rbx
    0x2a4e38e: call   1fb3d80 <Types::Vector<GameCore::Map::SparseComponentIDGridEntry, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2a4e393: mov    rbp,rax
    0x2a4e396: mov    rdi,rbx
    0x2a4e399: call   1e2b770 <Types::Vector<GameCore::Map::SparseComponentIDGridEntry, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2a4e39e: mov    QWORD PTR [rsp+0x20],rax
    0x2a4e3a3: cmp    rbp,rax
    0x2a4e3a6: je     2a4e464
    0x2a4e3ac: nop    DWORD PTR [rax+0x0]
    0x2a4e3b0: mov    QWORD PTR [rsp+0x10],rbp
    0x2a4e3b5: mov    rdi,rbp
    0x2a4e3b8: call   1f2f170 <GameCore::Map::SparseComponentIDGridEntry::GetID() const@plt>
    0x2a4e3bd: mov    rdi,QWORD PTR [rsp+0x8]
    0x2a4e3c2: mov    esi,eax
    0x2a4e3c4: call   1fb1000 <GameCore::Map::UnitContainer::AddLayer(unsigned int)@plt>
    0x2a4e3c9: mov    rbx,rax
    0x2a4e3cc: test   rbx,rbx
    0x2a4e3cf: je     2a4e450
    0x2a4e3d1: mov    rdi,QWORD PTR [rsp+0x10]
    0x2a4e3d6: call   1f9f4e0 <GameCore::Map::SparseComponentIDGridEntry::GetGrid() const@plt>
    0x2a4e3db: mov    QWORD PTR [rsp+0x18],rax
    0x2a4e3e0: test   rax,rax
    0x2a4e3e3: je     2a4e450
    0x2a4e3e5: mov    rdi,QWORD PTR [rsp+0x18]
    0x2a4e3ea: call   1f49450 <GameCore::Map::SparseComponentIDGrid::GetGridSize() const@plt>
    0x2a4e3ef: mov    r13d,eax
    0x2a4e3f2: test   r13d,r13d
    0x2a4e3f5: je     2a4e450
    0x2a4e3f7: xor    r15d,r15d
    0x2a4e3fa: nop    WORD PTR [rax+rax*1+0x0]
    0x2a4e400: mov    rdi,QWORD PTR [rsp+0x18]
    0x2a4e405: mov    esi,r15d
    0x2a4e408: call   1eb2b90 <GameCore::Map::SparseComponentIDGrid::Get(unsigned int) const@plt>
    0x2a4e40d: mov    rbp,rax
    0x2a4e410: test   rbp,rbp
    0x2a4e413: je     2a4e447
    0x2a4e415: mov    rdi,rbp
    0x2a4e418: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2a4e41d: mov    r14,rax
    0x2a4e420: mov    rdi,rbp
    0x2a4e423: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2a4e428: mov    r12,rax
    0x2a4e42b: cmp    r14,r12
    0x2a4e42e: je     2a4e447
    0x2a4e430: mov    rdi,rbx
    0x2a4e433: mov    rsi,r14
    0x2a4e436: mov    edx,r15d
    0x2a4e439: call   1ed0b50 <GameCore::Map::SparseComponentIDGrid::Add(GameCore::Player::ComponentID const&, unsigned int)@plt>
    0x2a4e43e: add    r14,0x8
    0x2a4e442: cmp    r12,r14
    0x2a4e445: jne    2a4e430
    0x2a4e447: add    r15d,0x1
    0x2a4e44b: cmp    r15d,r13d
    0x2a4e44e: jne    2a4e400
    0x2a4e450: mov    rbp,QWORD PTR [rsp+0x10]
    0x2a4e455: add    rbp,0x10
    0x2a4e459: cmp    rbp,QWORD PTR [rsp+0x20]
    0x2a4e45e: jne    2a4e3b0
    0x2a4e464: mov    rax,QWORD PTR [rsp+0x8]
    0x2a4e469: add    rsp,0x28
    0x2a4e46d: pop    rbx
    0x2a4e46e: pop    r12
    0x2a4e470: pop    r13
    0x2a4e472: pop    r14
    0x2a4e474: pop    r15
    0x2a4e476: pop    rbp
    0x2a4e477: ret
    */
    xp2::unimplemented(0x2a4e350);
}

// XP2 pending 0x2a4ebe0
xp2::Type<"AutoVariableString"> UnitContainer::toString() const {
    /* XP2 assembly
    0x2a4ebe0: push   rbx
    0x2a4ebe1: mov    rbx,rdi
    0x2a4ebe4: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a4ebe9: mov    rax,rbx
    0x2a4ebec: pop    rbx
    0x2a4ebed: ret
    */
    xp2::unimplemented(0x2a4ebe0);
}

} // namespace xp2::GameCore::Map
