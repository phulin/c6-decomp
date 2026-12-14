// XP2 eastl::VectorBase
// Original specialization sites, retained for comparison with the shared template.

// eastl::VectorBase<GameCore::Game::NationalParks::GetPossibleParks(GameCore::PlayerTypes) const::PotentialPark, eastl::allocator>::GetNewCapacity(unsigned int)
// src/c6/culture_operations/culture_operations.cpp
// // Linux XP2 RVA 0x2a075e0
// Hash ParkCandidates::GetNewCapacity(Hash previous) {
//     return previous ? previous * 2 : 1;
// }

// eastl::VectorBase<GameCore::Player::Culture::CanFillAllPolicySlots() const::PolicySlotFillInfo, eastl::fixed_vector_allocator<16ul, 6ul, 4ul, 0ul, true, eastl::allocator> >::GetNewCapacity(unsigned int)
// src/c6/policies/policies.cpp
// // Linux XP2 RVA 0x2a7d300
// std::uint32_t SlotFillBuffer::GetNewCapacity(std::uint32_t current) {
//     return current ? 2u * current : 1u;
// }
