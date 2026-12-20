#pragma once

#include <cstdint>

namespace GameCore::Trade { struct Vertex; }

namespace Types::Indexing {
struct uint64ToIndex {
    static std::uint32_t Hash(std::uint64_t value);
};
}

struct VertexToIndex {
    static std::uint32_t Hash(const GameCore::Trade::Vertex& vertex);
};
