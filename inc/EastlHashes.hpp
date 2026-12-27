#pragma once

#include <EASTL/functional.h>
#include <cstddef>

namespace GameCore::Trade { struct Vertex; }

namespace eastl {
// XP2 functional.h:770 declares the primary hash call operator for
// TeamTypes and GossipTypes (DIEs 0x783dc and 0x7a59bf9). The public
// 3.05.02 header only forward declares the primary template.
template<class T>
struct hash {
    std::size_t operator()(const T&) const;
};

// XP2 Trade_Graph.h:193, DIE 0x980d8cd.
template<>
struct hash<GameCore::Trade::Vertex> {
    std::size_t operator()(const GameCore::Trade::Vertex&) const;
};
}
