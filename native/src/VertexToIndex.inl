#pragma once

#include "GameCore/Trade/Vertex.hpp"
#include "Types/Indexing/uint64ToIndex.inl"
#include "VertexToIndex.hpp"

// Linux XP2 RVA 0x2bfed20
inline uint32 VertexToIndex::Hash(const GameCore::Trade::Vertex& kVert) {
    return Types::Indexing::uint64ToIndex::Hash(kVert.GetHash());
}

// Linux XP2 RVA 0x2bfe2e0
inline std::size_t eastl::hash<GameCore::Trade::Vertex>::operator()(
    const GameCore::Trade::Vertex& kVert) const {
    return kVert.GetHash();
}
