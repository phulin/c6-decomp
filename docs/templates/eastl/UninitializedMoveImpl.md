# XP2 eastl::uninitialized_move_impl

Original specialization sites, retained for comparison with the shared template.

## `eastl::generic_iterator<GameCore::Game::NationalParks::GetPossibleParks(GameCore::PlayerTypes) const::PotentialPark*, void> eastl::uninitialized_move_impl<false, std::__1::random_access_iterator_tag>::do_move_start<eastl::generic_iterator<GameCore::Game::NationalParks::GetPossibleParks(GameCore::PlayerTypes) const::PotentialPark*, void>, eastl::generic_iterator<GameCore::Game::NationalParks::GetPossibleParks(GameCore::PlayerTypes) const::PotentialPark*, void> >(eastl::generic_iterator<GameCore::Game::NationalParks::GetPossibleParks(GameCore::PlayerTypes) const::PotentialPark*, void>, eastl::generic_iterator<GameCore::Game::NationalParks::GetPossibleParks(GameCore::PlayerTypes) const::PotentialPark*, void>, eastl::generic_iterator<GameCore::Game::NationalParks::GetPossibleParks(GameCore::PlayerTypes) const::PotentialPark*, void>)`

`src/GameCore/Unit/RockBand.cpp`

~~~cpp
// Linux XP2 RVA 0x2a07730
PotentialPark* ParkCandidates::UninitializedMoveImpl(const Entry* first, const Entry* last, Entry* out) {
    while (first != last) *out++ = *first++;
    return out;
}
~~~

## `eastl::generic_iterator<GameCore::Player::Culture::CanFillAllPolicySlots() const::PolicySlotFillInfo*, void> eastl::uninitialized_move_impl<false, std::__1::random_access_iterator_tag>::do_move_start<eastl::generic_iterator<GameCore::Player::Culture::CanFillAllPolicySlots() const::PolicySlotFillInfo*, void>, eastl::generic_iterator<GameCore::Player::Culture::CanFillAllPolicySlots() const::PolicySlotFillInfo*, void> >(eastl::generic_iterator<GameCore::Player::Culture::CanFillAllPolicySlots() const::PolicySlotFillInfo*, void>, eastl::generic_iterator<GameCore::Player::Culture::CanFillAllPolicySlots() const::PolicySlotFillInfo*, void>, eastl::generic_iterator<GameCore::Player::Culture::CanFillAllPolicySlots() const::PolicySlotFillInfo*, void>)`

`src/GameCore/Player/Culture/Policies.cpp`

~~~cpp
// Linux XP2 RVA 0x2a7d460
Fill* UninitializedMoveImpl(Fill* first, Fill* last, Fill* out) {
    while (first != last) {
        std::construct_at(out, *first);
        ++first;
        ++out;
    }
    return out;
}
~~~
