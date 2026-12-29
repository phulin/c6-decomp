#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/Types/Types_HashTable.parts/uint64ToIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

// Linux XP2 RVA 0x2bfed20
inline uint32 VertexToIndex::Hash(const GameCore::Trade::Vertex& kVert) {
    return Types::Indexing::uint64ToIndex::Hash(kVert.GetHash());
}

// Linux XP2 RVA 0x2bfe2e0
inline std::size_t eastl::hash<GameCore::Trade::Vertex>::operator()(
    const GameCore::Trade::Vertex& kVert) const {
    return kVert.GetHash();
}
