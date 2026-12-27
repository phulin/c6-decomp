#pragma once

#include "Libraries.hpp"

namespace GameCore::Trade { struct Vertex; }

#include "uint32.hpp"

struct VertexToIndex {
    // XP2 declaration 0x2bfed20
    static uint32 Hash(const GameCore::Trade::Vertex & kVert);
};
