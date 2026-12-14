# XP2 eastl::move_backward_impl

Original specialization sites, retained for comparison with the shared template.

## `GameCore::City::Manager::Transfer(GameCore::City::Instance*, GameCore::PlayerTypes, GameCore::CityTransferTypes)::ImprovementEntry* eastl::move_backward_impl<false, std::__1::random_access_iterator_tag>::do_move<GameCore::City::Manager::Transfer(GameCore::City::Instance*, GameCore::PlayerTypes, GameCore::CityTransferTypes)::ImprovementEntry*, GameCore::City::Manager::Transfer(GameCore::City::Instance*, GameCore::PlayerTypes, GameCore::CityTransferTypes)::ImprovementEntry*>(GameCore::City::Manager::Transfer(GameCore::City::Instance*, GameCore::PlayerTypes, GameCore::CityTransferTypes)::ImprovementEntry*, GameCore::City::Manager::Transfer(GameCore::City::Instance*, GameCore::PlayerTypes, GameCore::CityTransferTypes)::ImprovementEntry*, GameCore::City::Manager::Transfer(GameCore::City::Instance*, GameCore::PlayerTypes, GameCore::CityTransferTypes)::ImprovementEntry*)`

`src/GameCore/City/Transfer.cpp`

~~~cpp
// Linux XP2 RVA 0x28bcbf0
void ImprovementEntry::MoveBackward(ImprovementEntry* first, ImprovementEntry* last, ImprovementEntry* end) {
    while (first != last) *--end = std::move(*--last);
}
~~~

## `GameCore::Game::NationalParks::GetPossibleParks(GameCore::PlayerTypes) const::PotentialPark* eastl::move_backward_impl<false, std::__1::random_access_iterator_tag>::do_move<GameCore::Game::NationalParks::GetPossibleParks(GameCore::PlayerTypes) const::PotentialPark*, GameCore::Game::NationalParks::GetPossibleParks(GameCore::PlayerTypes) const::PotentialPark*>(GameCore::Game::NationalParks::GetPossibleParks(GameCore::PlayerTypes) const::PotentialPark*, GameCore::Game::NationalParks::GetPossibleParks(GameCore::PlayerTypes) const::PotentialPark*, GameCore::Game::NationalParks::GetPossibleParks(GameCore::PlayerTypes) const::PotentialPark*)`

`src/GameCore/Unit/RockBand.cpp`

~~~cpp
// Linux XP2 RVA 0x2a076d0
void ParkCandidates::MoveBackwardImpl(Entry* first, Entry* last, Entry* end) {
    while (last != first) *--end = *--last;
}
~~~

## `GameCore::Player::Culture::CanFillAllPolicySlots() const::PolicySlotFillInfo* eastl::move_backward_impl<false, std::__1::random_access_iterator_tag>::do_move<GameCore::Player::Culture::CanFillAllPolicySlots() const::PolicySlotFillInfo*, GameCore::Player::Culture::CanFillAllPolicySlots() const::PolicySlotFillInfo*>(GameCore::Player::Culture::CanFillAllPolicySlots() const::PolicySlotFillInfo*, GameCore::Player::Culture::CanFillAllPolicySlots() const::PolicySlotFillInfo*, GameCore::Player::Culture::CanFillAllPolicySlots() const::PolicySlotFillInfo*)`

`src/GameCore/Player/Culture/Policies.cpp`

~~~cpp
// Linux XP2 RVA 0x2a7d3f0
void MoveBackwardImpl(Fill* first, Fill* last, Fill* end) {
    while (last != first) *--end = *--last;
}
~~~

## `GameCore::Rules::Economic::Instance::DoCultureBombAt(GameCore::PlotCoord, bool)::CultureBombRecord* eastl::move_backward_impl<false, std::__1::random_access_iterator_tag>::do_move<GameCore::Rules::Economic::Instance::DoCultureBombAt(GameCore::PlotCoord, bool)::CultureBombRecord*, GameCore::Rules::Economic::Instance::DoCultureBombAt(GameCore::PlotCoord, bool)::CultureBombRecord*>(GameCore::Rules::Economic::Instance::DoCultureBombAt(GameCore::PlotCoord, bool)::CultureBombRecord*, GameCore::Rules::Economic::Instance::DoCultureBombAt(GameCore::PlotCoord, bool)::CultureBombRecord*, GameCore::Rules::Economic::Instance::DoCultureBombAt(GameCore::PlotCoord, bool)::CultureBombRecord*)`

`src/GameCore/Map/Improvement/Builder.cpp`

~~~cpp
// Linux XP2 RVA 0x2be5670
CultureBombRecord* CultureBombRecord::MoveBackwardImpl(
    CultureBombRecord* first, CultureBombRecord* last, CultureBombRecord* out) {
    return std::move_backward(first, last, out);
}
~~~

## `GameCore::Map::StartPositioner::PlaceOceanStartCivs(bool, int, eastl::vector<int, eastl::allocator>&)::FinalOceanCandidate* eastl::move_backward_impl<false, std::__1::random_access_iterator_tag>::do_move<GameCore::Map::StartPositioner::PlaceOceanStartCivs(bool, int, eastl::vector<int, eastl::allocator>&)::FinalOceanCandidate*, GameCore::Map::StartPositioner::PlaceOceanStartCivs(bool, int, eastl::vector<int, eastl::allocator>&)::FinalOceanCandidate*>(GameCore::Map::StartPositioner::PlaceOceanStartCivs(bool, int, eastl::vector<int, eastl::allocator>&)::FinalOceanCandidate*, GameCore::Map::StartPositioner::PlaceOceanStartCivs(bool, int, eastl::vector<int, eastl::allocator>&)::FinalOceanCandidate*, GameCore::Map::StartPositioner::PlaceOceanStartCivs(bool, int, eastl::vector<int, eastl::allocator>&)::FinalOceanCandidate*)`

`src/GameCore/Map/StartPositioner.cpp`

~~~cpp
// Linux XP2 RVA 0x2d10c40
OceanCandidate* OceanCandidate::MoveBackwardImpl(
    OceanCandidate* first, OceanCandidate* last, OceanCandidate* out) {
    return std::move_backward(first, last, out);
}
~~~

## `GameCore::Map::Terrain::CoastalLowlandDataHandler::FloodCoast(GameCore::CoastalLowlandTypes, GameCore::RandomEventTypes)::BestPlotEntry* eastl::move_backward_impl<false, std::__1::random_access_iterator_tag>::do_move<GameCore::Map::Terrain::CoastalLowlandDataHandler::FloodCoast(GameCore::CoastalLowlandTypes, GameCore::RandomEventTypes)::BestPlotEntry*, GameCore::Map::Terrain::CoastalLowlandDataHandler::FloodCoast(GameCore::CoastalLowlandTypes, GameCore::RandomEventTypes)::BestPlotEntry*>(GameCore::Map::Terrain::CoastalLowlandDataHandler::FloodCoast(GameCore::CoastalLowlandTypes, GameCore::RandomEventTypes)::BestPlotEntry*, GameCore::Map::Terrain::CoastalLowlandDataHandler::FloodCoast(GameCore::CoastalLowlandTypes, GameCore::RandomEventTypes)::BestPlotEntry*, GameCore::Map::Terrain::CoastalLowlandDataHandler::FloodCoast(GameCore::CoastalLowlandTypes, GameCore::RandomEventTypes)::BestPlotEntry*)`

`src/GameCore/Game/Climate/Manager.cpp`

~~~cpp
// Linux XP2 RVA 0x2df1ac0
BestPlotEntry* BestPlotEntry::MoveBackwardImpl(
    BestPlotEntry* first, BestPlotEntry* last, BestPlotEntry* out) {
    return std::move_backward(first, last, out);
}
~~~
