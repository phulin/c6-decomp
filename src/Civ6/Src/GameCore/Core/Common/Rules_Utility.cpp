#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Rules/Functions.hpp"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"

namespace GameCore::Rules {

// Linux XP2 RVA 0x2bf5810
void Add(GameCore::FixedPointBufferVector * paOut, const GameCore::FixedPointBufferVector & aAdd1, const GameCore::FixedPointBufferVector & aAdd2) {
    const auto count = aAdd1.size() < aAdd2.size() ? aAdd1.size() : aAdd2.size();
    if (count == 0) return;
    if (paOut->size() < count) paOut->resize(count);
    auto pAdd1 = aAdd1.begin();
    auto pAdd2 = aAdd2.begin();
    auto pOut = paOut->begin();
    for (auto remaining = count; remaining; --remaining) {
        *pOut = *pAdd1 + *pAdd2;
        ++pOut;
        ++pAdd1;
        ++pAdd2;
    }
}

} // namespace GameCore::Rules

// Linux XP2 RVA 0x2bf5770
void GameCore::Rules::Add(FixedPointBufferVector* output, const FixedPointBufferVector& add) {
    const auto count = output->size() < add.size() ? output->size() : add.size();
    if (count == 0) return;
    auto dst = output->begin();
    auto src = add.begin();
    for (auto remaining = count; remaining; --remaining) {
        *dst = *dst + *src;
        ++dst;
        ++src;
    }
}
