#include "GameCore/Map/SparseComponentIDGrid.hpp"
#include "XP2/Types.hpp"
#include <ranges>

namespace GameCore::Map {

// XP2 pending 0x2a4db70
void SparseComponentIDGrid::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x2a4db70: push   rbp
    0x2a4db71: push   r15
    0x2a4db73: push   r14
    0x2a4db75: push   r13
    0x2a4db77: push   r12
    0x2a4db79: push   rbx
    0x2a4db7a: push   rax
    0x2a4db7b: mov    r12,rsi
    0x2a4db7e: mov    rbx,rdi
    0x2a4db81: lea    rsi,[rip+0x5089c4]        # 2f5654c <GameCore::Map::SparseComponentIDGrid_CurrentVersion>
    0x2a4db88: mov    rdi,r12
    0x2a4db8b: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2a4db90: lea    rsi,[rbx+0xc]
    0x2a4db94: mov    rdi,r12
    0x2a4db97: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2a4db9c: lea    rsi,[rbx+0x8]
    0x2a4dba0: mov    rdi,r12
    0x2a4dba3: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2a4dba8: mov    ebp,DWORD PTR [rbx+0x4]
    0x2a4dbab: imul   ebp,DWORD PTR [rbx]
    0x2a4dbae: mov    DWORD PTR [rsp],0x0
    0x2a4dbb5: test   ebp,ebp
    0x2a4dbb7: je     2a4dc3d
    0x2a4dbbd: mov    r14,QWORD PTR [rbx+0x10]
    0x2a4dbc1: lea    r15,[rsp+0x4]
    0x2a4dbc6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2a4dbd0: mov    r13,QWORD PTR [r14]
    0x2a4dbd3: test   r13,r13
    0x2a4dbd6: je     2a4dc2c
    0x2a4dbd8: mov    rdi,r12
    0x2a4dbdb: mov    rsi,rsp
    0x2a4dbde: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2a4dbe3: mov    rdi,r13
    0x2a4dbe6: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x2a4dbeb: mov    DWORD PTR [rsp+0x4],eax
    0x2a4dbef: mov    rdi,r12
    0x2a4dbf2: mov    rsi,r15
    0x2a4dbf5: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2a4dbfa: mov    rdi,r13
    0x2a4dbfd: call   1f49e40 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin()@plt>
    0x2a4dc02: mov    rbx,rax
    0x2a4dc05: jmp    2a4dc1f
    0x2a4dc07: nop    WORD PTR [rax+rax*1+0x0]
    0x2a4dc10: mov    rdi,r12
    0x2a4dc13: mov    rsi,rbx
    0x2a4dc16: call   1f446f0 <Serialization::operator<<(Serialization::OStream&, GameCore::Player::ComponentID const&)@plt>
    0x2a4dc1b: add    rbx,0x8
    0x2a4dc1f: mov    rdi,r13
    0x2a4dc22: call   1e29000 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end()@plt>
    0x2a4dc27: cmp    rbx,rax
    0x2a4dc2a: jne    2a4dc10
    0x2a4dc2c: add    r14,0x8
    0x2a4dc30: mov    eax,DWORD PTR [rsp]
    0x2a4dc33: add    eax,0x1
    0x2a4dc36: mov    DWORD PTR [rsp],eax
    0x2a4dc39: cmp    eax,ebp
    0x2a4dc3b: jb     2a4dbd0
    0x2a4dc3d: add    rsp,0x8
    0x2a4dc41: pop    rbx
    0x2a4dc42: pop    r12
    0x2a4dc44: pop    r13
    0x2a4dc46: pop    r14
    0x2a4dc48: pop    r15
    0x2a4dc4a: pop    rbp
    0x2a4dc4b: ret
    */
    xp2::unimplemented(0x2a4db70);
}

// XP2 pending 0x2a4de10
void SparseComponentIDGrid::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2a4de10: push   rbp
    0x2a4de11: push   r15
    0x2a4de13: push   r14
    0x2a4de15: push   r13
    0x2a4de17: push   r12
    0x2a4de19: push   rbx
    0x2a4de1a: sub    rsp,0x18
    0x2a4de1e: mov    rbx,rsi
    0x2a4de21: mov    r14,rdi
    0x2a4de24: lea    rsi,[rsp+0x14]
    0x2a4de29: mov    rdi,rbx
    0x2a4de2c: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2a4de31: lea    r15,[r14+0xc]
    0x2a4de35: mov    rdi,rbx
    0x2a4de38: mov    rsi,r15
    0x2a4de3b: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2a4de40: lea    rsi,[r14+0x8]
    0x2a4de44: mov    rdi,rbx
    0x2a4de47: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2a4de4c: cmp    DWORD PTR [r14+0xc],0x0
    0x2a4de51: je     2a4dee9
    0x2a4de57: xor    r13d,r13d
    0x2a4de5a: nop    WORD PTR [rax+rax*1+0x0]
    0x2a4de60: mov    rdi,rbx
    0x2a4de63: lea    rsi,[rsp+0xc]
    0x2a4de68: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2a4de6d: mov    rdi,rbx
    0x2a4de70: lea    rsi,[rsp+0x10]
    0x2a4de75: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2a4de7a: mov    rax,QWORD PTR [r14+0x10]
    0x2a4de7e: mov    ecx,DWORD PTR [rsp+0xc]
    0x2a4de82: mov    rbp,QWORD PTR [rax+rcx*8]
    0x2a4de86: test   rbp,rbp
    0x2a4de89: jne    2a4dea3
    0x2a4de8b: mov    rdi,QWORD PTR [r14+0x18]
    0x2a4de8f: call   1ea2000 <Types::BlockAllocator<GameCore::Map::ComponentIDFixedVector, 4096, Platform::StaticHeapAllocator<51, 0>, 8>::Alloc()@plt>
    0x2a4de94: mov    rbp,rax
    0x2a4de97: mov    rax,QWORD PTR [r14+0x10]
    0x2a4de9b: mov    ecx,DWORD PTR [rsp+0xc]
    0x2a4de9f: mov    QWORD PTR [rax+rcx*8],rbp
    0x2a4dea3: mov    esi,DWORD PTR [rsp+0x10]
    0x2a4dea7: mov    rdi,rbp
    0x2a4deaa: call   1efc290 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::resize(unsigned long)@plt>
    0x2a4deaf: mov    rdi,rbp
    0x2a4deb2: call   1f49e40 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin()@plt>
    0x2a4deb7: mov    r12,rax
    0x2a4deba: jmp    2a4decf
    0x2a4debc: nop    DWORD PTR [rax+0x0]
    0x2a4dec0: mov    rdi,rbx
    0x2a4dec3: mov    rsi,r12
    0x2a4dec6: call   1fa2730 <Serialization::operator>>(Serialization::IStream&, GameCore::Player::ComponentID&)@plt>
    0x2a4decb: add    r12,0x8
    0x2a4decf: mov    rdi,rbp
    0x2a4ded2: call   1e29000 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end()@plt>
    0x2a4ded7: cmp    r12,rax
    0x2a4deda: jne    2a4dec0
    0x2a4dedc: add    r13d,0x1
    0x2a4dee0: cmp    r13d,DWORD PTR [r15]
    0x2a4dee3: jb     2a4de60
    0x2a4dee9: add    rsp,0x18
    0x2a4deed: pop    rbx
    0x2a4deee: pop    r12
    0x2a4def0: pop    r13
    0x2a4def2: pop    r14
    0x2a4def4: pop    r15
    0x2a4def6: pop    rbp
    0x2a4def7: ret
    */
    xp2::unimplemented(0x2a4de10);
}

// Linux XP2 RVA 0x2a4df00
SparseComponentIDGrid::SparseComponentIDGrid() = default;

// Linux XP2 RVA 0x2a4df10
SparseComponentIDGrid::SparseComponentIDGrid(unsigned width, unsigned height, ComponentIDFixedVectorAllocator* allocator)
    : m_uiWidth(width), m_uiHeight(height), m_uiMaxIndex(width * height),
      m_paEntries(m_uiMaxIndex ? new ComponentIDFixedVector*[m_uiMaxIndex]{} : nullptr), m_pkAllocator(allocator) {}

// Linux XP2 RVA 0x2a4df90
SparseComponentIDGrid::~SparseComponentIDGrid() { Destroy(); }

// Linux XP2 RVA 0x2a4ef70
unsigned SparseComponentIDGrid::GetWidth() const { return m_uiWidth; }

// Linux XP2 RVA 0x2a4ef80
unsigned SparseComponentIDGrid::GetHeight() const { return m_uiHeight; }

// Linux XP2 RVA 0x2a4ef50
unsigned SparseComponentIDGrid::GetGridSize() const { return m_uiMaxIndex; }

// Linux XP2 RVA 0x2a4ef60
unsigned SparseComponentIDGrid::GetAllocationCount() const { return m_uiNumAllocated; }

// Linux XP2 RVA 0x2a4e010
const ComponentIDFixedVector* SparseComponentIDGrid::Get(unsigned index) const {
    return index < m_uiMaxIndex && m_paEntries ? m_paEntries[index] : nullptr;
}

// Linux XP2 RVA 0x2a4e030
const ComponentIDFixedVector* SparseComponentIDGrid::Get(int x, int y) const {
    return Get(y * m_uiWidth + x);
}

// Linux XP2 RVA 0x2a4e040
bool SparseComponentIDGrid::Add(const GameCore::Player::ComponentID& id, unsigned index) {
    if (index >= m_uiMaxIndex || !m_paEntries) return false;
    auto*& cell = m_paEntries[index];
    if (!cell) {
        cell = m_pkAllocator->Alloc();
        ++m_uiNumAllocated;
    }
    if (!cell->Find(id)) cell->push_back(id);
    return true;
}

// Linux XP2 RVA 0x2a4e0b0
bool SparseComponentIDGrid::Add(const GameCore::Player::ComponentID& id, int x, int y) {
    return Add(id, y * m_uiWidth + x);
}

// Linux XP2 RVA 0x2a4e0c0
ComponentIDFixedVector* SparseComponentIDGrid::Add(int x, int y) {
    const unsigned index = y * m_uiWidth + x;
    if (index >= m_uiMaxIndex || !m_paEntries) return nullptr;
    auto*& cell = m_paEntries[index];
    // The raw-cell overload leaves m_uiNumAllocated unchanged.
    if (!cell) cell = m_pkAllocator->Alloc();
    return cell;
}

// Linux XP2 RVA 0x2a4e100
bool SparseComponentIDGrid::Remove(const GameCore::Player::ComponentID& id, int x, int y) {
    const unsigned index = y * m_uiWidth + x;
    if (index >= m_uiMaxIndex || !m_paEntries) return false;
    auto*& cell = m_paEntries[index];
    if (!cell || !cell->Remove(id)) return false;
    if (cell->empty()) {
        m_pkAllocator->Free(cell);
        cell = nullptr;
        --m_uiNumAllocated;
    }
    return true;
}

// Linux XP2 RVA 0x2a4e170
bool SparseComponentIDGrid::Contains(const GameCore::Player::ComponentID& id, int x, int y) const {
    const auto* cell = Get(x, y);
    return cell && cell->Find(id);
}

// Linux XP2 RVA 0x2a4e1a0
void SparseComponentIDGrid::Clear(int x, int y) {
    const unsigned index = y * m_uiWidth + x;
    if (index >= m_uiMaxIndex || !m_paEntries) return;
    auto*& cell = m_paEntries[index];
    if (cell) {
        m_pkAllocator->Free(cell);
        cell = nullptr;
    }
}

// Linux XP2 RVA 0x2a4ddc0
void SparseComponentIDGrid::Clear() {
    if (m_paEntries) {
        for (unsigned i = 0; i < m_uiWidth * m_uiHeight; ++i) {
            if (m_paEntries[i]) m_pkAllocator->Free(m_paEntries[i]);
            m_paEntries[i] = nullptr;
        }
    }
    m_uiNumAllocated = 0;
}

// Linux XP2 RVA 0x2a4dfa0
void SparseComponentIDGrid::Destroy() {
    if (!m_paEntries) return;
    Clear();
    for (unsigned i = 0; i < m_uiMaxIndex; ++i)
        if (m_paEntries[i]) m_pkAllocator->Free(m_paEntries[i]);
    delete[] m_paEntries;
    m_paEntries = nullptr;
}

} // namespace GameCore::Map

namespace Types {

using MapCellPool = GameCore::Map::ComponentIDFixedVectorAllocator;

MapCellPool::~BlockAllocator() {
    while (head) {
        auto* block = head;
        head = block->previous;
        std::destroy_at(block);
        storage.deallocate(block, 1);
    }
}

// Linux XP2 RVA 0x2a4ecc0
GameCore::Map::ComponentIDFixedVector* MapCellPool::Alloc() {
    if (!free) {
        auto* block = std::construct_at(storage.allocate(1));
        ++blocks;
        block->previous = head;
        head = block;
        for (auto& slot : std::views::reverse(block->cells)) {
            slot.next = free;
            free = &slot;
        }
    }
    auto* slot = free;
    free = slot->next;
    ++allocated;
    return std::construct_at(&slot->value);
}

// Linux XP2 RVA 0x2a4ec90
void MapCellPool::Free(Cell* cell) {
    auto* slot = reinterpret_cast<Slot*>(cell);
    std::destroy_at(cell);
    slot->next = free;
    free = slot;
    --allocated;
}

} // namespace Types
