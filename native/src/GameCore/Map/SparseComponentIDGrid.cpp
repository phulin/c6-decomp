#include "Types/BlockAllocator.inl"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Serialization/FieldStreams.inl"
#include "Types/Vector.inl"
#include "GameCore/Map/SparseComponentIDGrid.hpp"
#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Platform/Memory.hpp"
#include <cstring>

namespace GameCore::Map {
static const int SparseComponentIDGrid_CurrentVersion = 1;
}

// Linux XP2 RVA 0x2a4ef50
uint GameCore::Map::SparseComponentIDGrid::GetGridSize() const {
    return m_uiMaxIndex;
}

// Linux XP2 RVA 0x2a4ef60
uint GameCore::Map::SparseComponentIDGrid::GetAllocationCount() const {
    return m_uiNumAllocated;
}

// Linux XP2 RVA 0x2a4ef70
uint GameCore::Map::SparseComponentIDGrid::GetWidth() const {
    return m_uiWidth;
}

// Linux XP2 RVA 0x2a4ef80
uint GameCore::Map::SparseComponentIDGrid::GetHeight() const {
    return m_uiHeight;
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2a4ddc0
void SparseComponentIDGrid::Clear() {
    auto remaining = m_uiWidth * m_uiHeight;
    if (remaining != 0) {
        auto** entry = m_paEntries;
        do {
            auto* cell = *entry;
            if (cell) {
                m_pkAllocator->Free(cell);
                *entry = nullptr;
            }
            ++entry;
        } while (--remaining != 0);
    }
    m_uiNumAllocated = 0;
}

// Linux XP2 RVA 0x2a4df90
SparseComponentIDGrid::~SparseComponentIDGrid() { Destroy(); }

// Linux XP2 RVA 0x2a4dfa0
void SparseComponentIDGrid::Destroy() {
    if (!m_paEntries) return;
    Clear();
    auto** entry = m_paEntries;
    unsigned i = m_uiMaxIndex;
    while (i) {
        --i;
        if (*entry) m_pkAllocator->Free(*entry);
        ++entry;
    }
    delete[] m_paEntries;
    m_paEntries = nullptr;
}

// Linux XP2 RVA 0x2a4e010
const GameCore::Map::ComponentIDFixedVector * SparseComponentIDGrid::Get(uint index) const {
    if (index < m_uiMaxIndex && m_paEntries[index]) return m_paEntries[index];
    return nullptr;
}

// Linux XP2 RVA 0x2a4e030
const GameCore::Map::ComponentIDFixedVector * SparseComponentIDGrid::Get(int x, int y) const {
    return Get(y * m_uiWidth + x);
}

// Linux XP2 RVA 0x2a4e040
bool SparseComponentIDGrid::Add(const GameCore::Player::ComponentID & id, uint index) {
    if (index >= m_uiMaxIndex) return false;
    auto* cell = m_paEntries[index];
    if (!cell) {
        cell = m_pkAllocator->Alloc();
        m_paEntries[index] = cell;
        ++m_uiNumAllocated;
    }
    if (!cell->Find(id)) cell->push_back(id);
    return true;
}

// Linux XP2 RVA 0x2a4e0b0
bool SparseComponentIDGrid::Add(const GameCore::Player::ComponentID & id, int x, int y) {
    return Add(id, y * m_uiWidth + x);
}

// Linux XP2 RVA 0x2a4e0c0
GameCore::Map::ComponentIDFixedVector * SparseComponentIDGrid::Add(int x, int y) {
    const unsigned index = y * m_uiWidth + x;
    if (index >= m_uiMaxIndex) return nullptr;
    auto* cell = m_paEntries[index];
    // The raw-cell overload leaves m_uiNumAllocated unchanged.
    if (!cell) {
        cell = m_pkAllocator->Alloc();
        m_paEntries[index] = cell;
    }
    return cell;
}

// Linux XP2 RVA 0x2a4e100
bool SparseComponentIDGrid::Remove(const GameCore::Player::ComponentID & id, int x, int y) {
    const unsigned index = y * m_uiWidth + x;
    if (index >= m_uiMaxIndex) return false;
    auto* cell = m_paEntries[index];
    if (!cell || !cell->Remove(id)) return false;
    if (cell->size() == 0) {
        m_pkAllocator->Free(cell);
        m_paEntries[index] = nullptr;
        --m_uiNumAllocated;
    }
    return true;
}

// Linux XP2 RVA 0x2a4e170
bool SparseComponentIDGrid::Contains(const GameCore::Player::ComponentID & id, int x, int y) const {
    const unsigned index = y * m_uiWidth + x;
    if (index >= m_uiMaxIndex) return false;
    const auto* cell = m_paEntries[index];
    return cell && cell->Find(id);
}

// Linux XP2 RVA 0x2a4e1a0
void SparseComponentIDGrid::Clear(int x, int y) {
    const unsigned index = y * m_uiWidth + x;
    if (index >= m_uiMaxIndex) return;
    auto* cell = m_paEntries[index];
    if (cell) {
        m_pkAllocator->Free(cell);
        m_paEntries[index] = nullptr;
    }
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2a4df00
SparseComponentIDGrid::SparseComponentIDGrid()
    : m_uiWidth(0), m_uiHeight(0), m_uiMaxIndex(0), m_uiNumAllocated(0),
      m_paEntries(nullptr), m_pkAllocator(nullptr) {}

// Linux XP2 RVA 0x2a4df10
SparseComponentIDGrid::SparseComponentIDGrid(
    uint uiWidth, uint uiHeight, ComponentIDFixedVectorAllocator* pkAllocator) {
    m_uiWidth = uiWidth;
    m_uiHeight = uiHeight;
    m_uiMaxIndex = uiHeight * uiWidth;
    m_uiNumAllocated = 0;
    if (m_uiMaxIndex) {
        m_paEntries = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Map_UnitContainer.cpp",
            95, 51, 0) ComponentIDFixedVector*[m_uiMaxIndex];
        std::memset(m_paEntries, 0, m_uiMaxIndex * sizeof(*m_paEntries));
    } else {
        m_paEntries = nullptr;
    }
    m_pkAllocator = pkAllocator;
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2a4db70
void SparseComponentIDGrid::Write(Serialization::OStream& stream) const {
    stream << SparseComponentIDGrid_CurrentVersion;
    stream << m_uiNumAllocated;
    stream << m_uiMaxIndex;
    const uint count = m_uiWidth * m_uiHeight;
    uint i = 0;
    if (count) {
        auto** entry = m_paEntries;
        for (; i < count; ++entry, ++i) {
            auto* cell = *entry;
            if (!cell) continue;
            stream << i;
            stream << static_cast<uint>(cell->size());
            for (auto it = cell->begin(); it != cell->end(); ++it) stream << *it;
        }
    }
}

// Linux XP2 RVA 0x2a4de10
void SparseComponentIDGrid::Read(Serialization::IStream& stream) {
    int version;
    stream >> version;
    stream >> m_uiNumAllocated;
    stream >> m_uiMaxIndex;
    for (uint i = 0; i < m_uiNumAllocated; ++i) {
        uint index, size;
        stream >> index;
        stream >> size;
        auto* cell = m_paEntries[index];
        if (!cell) {
            cell = m_pkAllocator->Alloc();
            m_paEntries[index] = cell;
        }
        cell->resize(size);
        for (auto it = cell->begin(); it != cell->end(); ++it) stream >> *it;
    }
}

} // namespace GameCore::Map
