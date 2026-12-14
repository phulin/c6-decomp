// XP2 eastl::vector
// Original specialization sites, retained for comparison with the shared template.

// eastl::vector<GameCore::Game::NationalParks::GetPossibleParks(GameCore::PlayerTypes) const::PotentialPark, eastl::allocator>::push_back(GameCore::Game::NationalParks::GetPossibleParks(GameCore::PlayerTypes) const::PotentialPark const&)
// src/c6/culture_operations/culture_operations.cpp
// // Linux XP2 RVA 0x2a061c0
// void ParkCandidates::PushBack(const Entry& value) {
//     if (size < capacity) entries[size++] = value;
//     else DoInsertValue(size, value);
// }

// eastl::vector<GameCore::Game::NationalParks::GetPossibleParks(GameCore::PlayerTypes) const::PotentialPark, eastl::allocator>::DoInsertValue(GameCore::Game::NationalParks::GetPossibleParks(GameCore::PlayerTypes) const::PotentialPark*, GameCore::Game::NationalParks::GetPossibleParks(GameCore::PlayerTypes) const::PotentialPark const&)
// src/c6/culture_operations/culture_operations.cpp
// // Linux XP2 RVA 0x2a074e0
// void ParkCandidates::DoInsertValue(Hash index, const Entry& value) {
//     auto* first = entries.get();
//     if (size < capacity) {
//         // The in-place branch receives an interior insertion position.
//         if (index >= size) throw std::out_of_range("expected an interior park position");
//         const auto saved = value;
//         entries[size] = entries[size - 1];
//         MoveBackward(first + index, first + size - 1, first + size);
//         entries[index] = saved;
//     } else {
//         if (index > size) throw std::out_of_range("invalid park position");
//         const Hash next = GetNewCapacity(size);
//         if (next <= size) throw std::length_error("park capacity overflow");
//         auto expanded = std::make_unique_for_overwrite<Entry[]>(next);
//         auto* at = UninitializedMove(first, first + index, expanded.get());
//         *at = value;
//         UninitializedMove(first + index, first + size, at + 1);
//         entries = std::move(expanded);
//         capacity = next;
//     }
//     ++size;
// }

// eastl::vector<GameCore::Player::Culture::CanFillAllPolicySlots() const::PolicySlotFillInfo, eastl::fixed_vector_allocator<16ul, 6ul, 4ul, 0ul, true, eastl::allocator> >::push_back(GameCore::Player::Culture::CanFillAllPolicySlots() const::PolicySlotFillInfo const&)
// src/c6/policies/policies.cpp
// // Linux XP2 RVA 0x2a75790
// void SlotFillBuffer::PushBack(const Fill& value) {
//     if (size_ < capacity_) {
//         begin()[size_++] = value;
//     } else {
//         DoInsertValue(end(), value);
//     }
// }

// eastl::vector<GameCore::Player::Culture::CanFillAllPolicySlots() const::PolicySlotFillInfo, eastl::fixed_vector_allocator<16ul, 6ul, 4ul, 0ul, true, eastl::allocator> >::begin()
// src/c6/policies/policies.cpp
// // Linux XP2 RVA 0x2a757c0
// Fill* SlotFillBuffer::begin() {
//     return heap_ ? heap_.get() : local_.data();
// }

// eastl::vector<GameCore::Player::Culture::CanFillAllPolicySlots() const::PolicySlotFillInfo, eastl::fixed_vector_allocator<16ul, 6ul, 4ul, 0ul, true, eastl::allocator> >::end()
// src/c6/policies/policies.cpp
// // Linux XP2 RVA 0x2a757d0
// Fill* SlotFillBuffer::end() {
//     return begin() + size_;
// }

// eastl::vector<GameCore::Player::Culture::CanFillAllPolicySlots() const::PolicySlotFillInfo, eastl::fixed_vector_allocator<16ul, 6ul, 4ul, 0ul, true, eastl::allocator> >::DoInsertValue(GameCore::Player::Culture::CanFillAllPolicySlots() const::PolicySlotFillInfo*, GameCore::Player::Culture::CanFillAllPolicySlots() const::PolicySlotFillInfo const&)
// src/c6/policies/policies.cpp
// // Linux XP2 RVA 0x2a7d210
// void SlotFillBuffer::DoInsertValue(Fill* position, const Fill& value) {
//     auto* last = end();
//     if (size_ < capacity_) {
//         if (position == last) return PushBack(value);
//         // Mid-range insertion may refer to a record about to shift right.
//         auto* source = &value;
//         if (std::less_equal<const Fill*>{}(position, source) && std::less<const Fill*>{}(source, last))
//             ++source;
//         *last = last[-1];
//         MoveBackward(position, last - 1, last);
//         *position = *source;
//     } else {
//         const auto capacity = GetNewCapacity(size_);
//         if (capacity <= size_) throw std::length_error("too many policy slot types");
//         auto storage = std::make_unique_for_overwrite<Fill[]>(capacity);
//         auto* next = UninitializedMovePtr(begin(), position, storage.get());
//         *next = value;
//         UninitializedMovePtr(position, last, next + 1);
//         heap_ = std::move(storage);
//         capacity_ = capacity;
//     }
//     ++size_;
// }
