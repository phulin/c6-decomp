#include "Types/Vector.inl"
#include "FixedPointT.inl"
#include "GameCore/Rules/Functions.hpp"

namespace GameCore::Rules {

// Linux XP2 RVA 0x2bf5810
void Add(GameCore::FixedPointBufferVector * paOut, const GameCore::FixedPointBufferVector & aAdd1, const GameCore::FixedPointBufferVector & aAdd2) {
    const std::size_t count = std::min(aAdd1.size(), aAdd2.size());
    if (count == 0 || !paOut) return;
    if (paOut->size() < count) paOut->resize(count);
    for (std::size_t i = 0; i < count; ++i) {
        (*paOut)[i] = aAdd1[i] + aAdd2[i];
    }
}

} // namespace GameCore::Rules

// Linux XP2 RVA 0x2bf5770
void GameCore::Rules::Add(FixedPointBufferVector* output, const FixedPointBufferVector& add) {
    const auto count = std::min(output->size(), add.size());
    if (!count) return;
    auto dst = output->begin();
    auto src = add.begin();
    for (uint i = 0; i < count; ++i) dst[i] = dst[i] + src[i];
}
