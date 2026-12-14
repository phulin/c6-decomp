#include "xp2/GameCore/Map/Landmass/Container.hpp"

namespace xp2::GameCore::Map::Landmass {

// XP2 pending 0x2a48f50
Container::~Container() {
    /* XP2 assembly
    0x2a48f50: add    rdi,0x8
    0x2a48f54: jmp    1e07a20 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::~RecycledIDContainer()@plt>
    */
    xp2::unimplemented(0x2a48f50);
}

// XP2 pending 0x2ceebd0
int Container::GetCountOfSize(int iPlotCount, bool bMustBeLand) const {
    /* XP2 assembly
    0x2ceebd0: push   rbp
    0x2ceebd1: push   r15
    0x2ceebd3: push   r14
    0x2ceebd5: push   r13
    0x2ceebd7: push   r12
    0x2ceebd9: push   rbx
    0x2ceebda: sub    rsp,0x38
    0x2ceebde: mov    r14d,edx
    0x2ceebe1: mov    r15d,esi
    0x2ceebe4: mov    rbx,rdi
    0x2ceebe7: add    rbx,0x8
    0x2ceebeb: mov    rdi,rbx
    0x2ceebee: call   1e8d510 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::begin() const@plt>
    0x2ceebf3: mov    QWORD PTR [rsp+0x10],rax
    0x2ceebf8: mov    rdi,rbx
    0x2ceebfb: call   1ede430 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::end() const@plt>
    0x2ceec00: mov    QWORD PTR [rsp+0x8],rax
    0x2ceec05: lea    rdi,[rsp+0x10]
    0x2ceec0a: lea    rsi,[rsp+0x8]
    0x2ceec0f: call   1f6c020 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2ceec14: xor    r12d,r12d
    0x2ceec17: test   al,al
    0x2ceec19: je     2ceec84
    0x2ceec1b: xor    r12d,r12d
    0x2ceec1e: lea    rbp,[rsp+0x10]
    0x2ceec23: lea    rbx,[rsp+0x18]
    0x2ceec28: lea    r13,[rsp+0x8]
    0x2ceec2d: nop    DWORD PTR [rax]
    0x2ceec30: mov    rdi,rbp
    0x2ceec33: call   1f3b9f0 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2ceec38: mov    rdi,rbx
    0x2ceec3b: mov    rsi,rax
    0x2ceec3e: call   1eda880 <GameCore::Map::Landmass::Instance::Instance(GameCore::Map::Landmass::Instance const&)@plt>
    0x2ceec43: mov    rdi,rbx
    0x2ceec46: call   1f5bc30 <GameCore::Map::Landmass::Instance::GetPlotCount() const@plt>
    0x2ceec4b: cmp    eax,r15d
    0x2ceec4e: jl     2ceec65
    0x2ceec50: test   r14b,r14b
    0x2ceec53: je     2ceec61
    0x2ceec55: mov    rdi,rbx
    0x2ceec58: call   1f9a660 <GameCore::Map::Landmass::Instance::IsWater() const@plt>
    0x2ceec5d: test   al,al
    0x2ceec5f: jne    2ceec65
    0x2ceec61: add    r12d,0x1
    0x2ceec65: mov    rdi,rbx
    0x2ceec68: call   1e16390 <GameCore::Map::Landmass::Instance::~Instance()@plt>
    0x2ceec6d: mov    rdi,rbp
    0x2ceec70: call   1fa4c60 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2ceec75: mov    rdi,rbp
    0x2ceec78: mov    rsi,r13
    0x2ceec7b: call   1f6c020 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2ceec80: test   al,al
    0x2ceec82: jne    2ceec30
    0x2ceec84: mov    eax,r12d
    0x2ceec87: add    rsp,0x38
    0x2ceec8b: pop    rbx
    0x2ceec8c: pop    r12
    0x2ceec8e: pop    r13
    0x2ceec90: pop    r14
    0x2ceec92: pop    r15
    0x2ceec94: pop    rbp
    0x2ceec95: ret
    0x2ceec96: mov    rbx,rax
    0x2ceec99: lea    rdi,[rsp+0x18]
    0x2ceec9e: call   1e16390 <GameCore::Map::Landmass::Instance::~Instance()@plt>
    0x2ceeca3: mov    rdi,rbx
    0x2ceeca6: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ceebd0);
}

// XP2 pending 0x2ceecb0
int Container::GetSizeNthSmallest(int n, bool bMustBeLand) const {
    /* XP2 assembly
    0x2ceecb0: push   rbp
    0x2ceecb1: push   r15
    0x2ceecb3: push   r14
    0x2ceecb5: push   r13
    0x2ceecb7: push   r12
    0x2ceecb9: push   rbx
    0x2ceecba: sub    rsp,0x38
    0x2ceecbe: mov    r14d,edx
    0x2ceecc1: mov    r15d,esi
    0x2ceecc4: mov    rbx,rdi
    0x2ceecc7: add    rbx,0x8
    0x2ceeccb: mov    rdi,rbx
    0x2ceecce: call   1f6a690 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::Size() const@plt>
    0x2ceecd3: mov    ebp,0xffffffff
    0x2ceecd8: cmp    eax,r15d
    0x2ceecdb: jl     2ceedce
    0x2ceece1: lea    rdi,[rsp+0x18]
    0x2ceece6: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2ceeceb: mov    rdi,rbx
    0x2ceecee: call   1e8d510 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::begin() const@plt>
    0x2ceecf3: mov    DWORD PTR [rsp],r15d
    0x2ceecf7: mov    QWORD PTR [rsp+0x10],rax
    0x2ceecfc: mov    rdi,rbx
    0x2ceecff: call   1ede430 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::end() const@plt>
    0x2ceed04: mov    QWORD PTR [rsp+0x8],rax
    0x2ceed09: lea    rdi,[rsp+0x10]
    0x2ceed0e: lea    rsi,[rsp+0x8]
    0x2ceed13: call   1f6c020 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2ceed18: test   al,al
    0x2ceed1a: je     2ceed7a
    0x2ceed1c: lea    rbx,[rsp+0x10]
    0x2ceed21: lea    r15,[rsp+0x8]
    0x2ceed26: lea    r12,[rsp+0x18]
    0x2ceed2b: lea    r13,[rsp+0x4]
    0x2ceed30: mov    rdi,rbx
    0x2ceed33: call   1f3b9f0 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2ceed38: mov    rbp,rax
    0x2ceed3b: test   r14b,r14b
    0x2ceed3e: je     2ceed4c
    0x2ceed40: mov    rdi,rbp
    0x2ceed43: call   1f9a660 <GameCore::Map::Landmass::Instance::IsWater() const@plt>
    0x2ceed48: test   al,al
    0x2ceed4a: jne    2ceed63
    0x2ceed4c: mov    rdi,rbp
    0x2ceed4f: call   1f5bc30 <GameCore::Map::Landmass::Instance::GetPlotCount() const@plt>
    0x2ceed54: mov    DWORD PTR [rsp+0x4],eax
    0x2ceed58: mov    rdi,r12
    0x2ceed5b: mov    rsi,r13
    0x2ceed5e: call   1f50de0 <eastl::vector<int, eastl::allocator>::push_back(int&&)@plt>
    0x2ceed63: mov    rdi,rbx
    0x2ceed66: call   1fa4c60 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2ceed6b: mov    rdi,rbx
    0x2ceed6e: mov    rsi,r15
    0x2ceed71: call   1f6c020 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2ceed76: test   al,al
    0x2ceed78: jne    2ceed30
    0x2ceed7a: lea    rdi,[rsp+0x18]
    0x2ceed7f: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2ceed84: mov    ebp,0xffffffff
    0x2ceed89: mov    ebx,DWORD PTR [rsp]
    0x2ceed8c: cmp    eax,ebx
    0x2ceed8e: jl     2ceedc4
    0x2ceed90: lea    r14,[rsp+0x18]
    0x2ceed95: mov    rdi,r14
    0x2ceed98: call   1ed2ec0 <eastl::vector<int, eastl::allocator>::begin()@plt>
    0x2ceed9d: mov    rbp,rax
    0x2ceeda0: mov    rdi,r14
    0x2ceeda3: call   1f22de0 <eastl::vector<int, eastl::allocator>::end()@plt>
    0x2ceeda8: mov    rdi,rbp
    0x2ceedab: mov    rsi,rax
    0x2ceedae: call   2ceee00 <void ASL::StdLib::Sort::sort<int*, GameCore::Map::Landmass::Container::GetSizeNthSmallest(int, bool) const::$_0>(int*, int*, GameCore::Map::Landmass::Container::GetSizeNthSmallest(int, bool) const::$_0)>
    0x2ceedb3: add    ebx,0xffffffff
    0x2ceedb6: lea    rdi,[rsp+0x18]
    0x2ceedbb: mov    esi,ebx
    0x2ceedbd: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2ceedc2: mov    ebp,DWORD PTR [rax]
    0x2ceedc4: lea    rdi,[rsp+0x18]
    0x2ceedc9: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2ceedce: mov    eax,ebp
    0x2ceedd0: add    rsp,0x38
    0x2ceedd4: pop    rbx
    0x2ceedd5: pop    r12
    0x2ceedd7: pop    r13
    0x2ceedd9: pop    r14
    0x2ceeddb: pop    r15
    0x2ceeddd: pop    rbp
    0x2ceedde: ret
    0x2ceeddf: jmp    2ceede7
    0x2ceede1: jmp    2ceede7
    0x2ceede3: jmp    2ceede7
    0x2ceede5: jmp    2ceede7
    0x2ceede7: mov    rbx,rax
    0x2ceedea: lea    rdi,[rsp+0x18]
    0x2ceedef: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2ceedf4: mov    rdi,rbx
    0x2ceedf7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ceecb0);
}

// XP2 pending 0x2ceee70
const GameCore::Map::Landmass::Instance * Container::First(int * pIterIdx, bool bRev) const {
    /* XP2 assembly
    0x2ceee70: add    rdi,0x8
    0x2ceee74: test   edx,edx
    0x2ceee76: je     2ceee7d
    0x2ceee78: jmp    1e55fa0 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::EndIndex(int*) const@plt>
    0x2ceee7d: jmp    1eecf30 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::BeginIndex(int*) const@plt>
    */
    xp2::unimplemented(0x2ceee70);
}

// XP2 pending 0x2ceee90
GameCore::Map::Landmass::Instance * Container::First(int * pIterIdx, bool bRev) {
    /* XP2 assembly
    0x2ceee90: add    rdi,0x8
    0x2ceee94: test   edx,edx
    0x2ceee96: je     2ceee9d
    0x2ceee98: jmp    1e608f0 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::EndIndex(int*)@plt>
    0x2ceee9d: jmp    1e0c770 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::BeginIndex(int*)@plt>
    */
    xp2::unimplemented(0x2ceee90);
}

// XP2 pending 0x2ceeeb0
const GameCore::Map::Landmass::Instance * Container::Next(int * pIterIdx, bool bRev) const {
    /* XP2 assembly
    0x2ceeeb0: add    rdi,0x8
    0x2ceeeb4: test   edx,edx
    0x2ceeeb6: je     2ceeebd
    0x2ceeeb8: jmp    1fb75c0 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::PrevIndex(int*) const@plt>
    0x2ceeebd: jmp    1f2ac10 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::NextIndex(int*) const@plt>
    */
    xp2::unimplemented(0x2ceeeb0);
}

// XP2 pending 0x2ceeed0
GameCore::Map::Landmass::Instance * Container::Next(int * pIterIdx, bool bRev) {
    /* XP2 assembly
    0x2ceeed0: add    rdi,0x8
    0x2ceeed4: test   edx,edx
    0x2ceeed6: je     2ceeedd
    0x2ceeed8: jmp    1e4d160 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::PrevIndex(int*)@plt>
    0x2ceeedd: jmp    1effed0 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::NextIndex(int*)@plt>
    */
    xp2::unimplemented(0x2ceeed0);
}

} // namespace xp2::GameCore::Map::Landmass
