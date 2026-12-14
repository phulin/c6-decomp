#pragma once

#include "c6/culture_operations/culture_operations.hpp"

#include <memory>
#include <span>

namespace c6::culture_operations {

// XP2 instantiates these move paths specifically for the two-word park entry.
class ParkCandidates {
    using Entry = PotentialPark;
    std::unique_ptr<Entry[]> entries;
    Hash size = 0, capacity = 0;

public:
    [[nodiscard]] std::span<Entry> Values() { return {entries.get(), size}; }
    static void MoveBackward(Entry* first, Entry* last, Entry* end);
    static void MoveBackwardGeneric(Entry* first, Entry* last, Entry* end);
    static void MoveBackwardChooser(Entry* first, Entry* last, Entry* end);
    static void MoveBackwardImpl(Entry* first, Entry* last, Entry* end);
    static Entry* UninitializedMove(const Entry* first, const Entry* last, Entry* out);
    static Entry* UninitializedMoveStart(const Entry* first, const Entry* last, Entry* out);
    static Entry* UninitializedMoveImpl(const Entry* first, const Entry* last, Entry* out);
    static Hash GetNewCapacity(Hash previous);
    void DoInsertValue(Hash index, const Entry&);
    void PushBack(const Entry&);
};

} // namespace c6::culture_operations
