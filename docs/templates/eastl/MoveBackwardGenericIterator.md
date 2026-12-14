# XP2 eastl::move_backward_generic_iterator

Original specialization sites, retained for comparison with the shared template.

## `GameCore::Game::NationalParks::GetPossibleParks(GameCore::PlayerTypes) const::PotentialPark* eastl::move_backward_generic_iterator<false, false>::do_move<GameCore::Game::NationalParks::GetPossibleParks(GameCore::PlayerTypes) const::PotentialPark*, GameCore::Game::NationalParks::GetPossibleParks(GameCore::PlayerTypes) const::PotentialPark*>(GameCore::Game::NationalParks::GetPossibleParks(GameCore::PlayerTypes) const::PotentialPark*, GameCore::Game::NationalParks::GetPossibleParks(GameCore::PlayerTypes) const::PotentialPark*, GameCore::Game::NationalParks::GetPossibleParks(GameCore::PlayerTypes) const::PotentialPark*)`

`src/GameCore/Unit/RockBand.cpp`

~~~cpp
// Linux XP2 RVA 0x2a076b0
void ParkCandidates::MoveBackwardGeneric(Entry* first, Entry* last, Entry* end) {
    MoveBackwardChooser(first, last, end);
}
~~~

## `GameCore::Player::Culture::CanFillAllPolicySlots() const::PolicySlotFillInfo* eastl::move_backward_generic_iterator<false, false>::do_move<GameCore::Player::Culture::CanFillAllPolicySlots() const::PolicySlotFillInfo*, GameCore::Player::Culture::CanFillAllPolicySlots() const::PolicySlotFillInfo*>(GameCore::Player::Culture::CanFillAllPolicySlots() const::PolicySlotFillInfo*, GameCore::Player::Culture::CanFillAllPolicySlots() const::PolicySlotFillInfo*, GameCore::Player::Culture::CanFillAllPolicySlots() const::PolicySlotFillInfo*)`

`src/GameCore/Player/Culture/Policies.cpp`

~~~cpp
// Linux XP2 RVA 0x2a7d3d0
void MoveBackwardGeneric(Fill* first, Fill* last, Fill* end) {
    MoveBackwardChooser(first, last, end);
}
~~~

## `GameCore::Rules::Economic::Instance::DoCultureBombAt(GameCore::PlotCoord, bool)::CultureBombRecord* eastl::move_backward_generic_iterator<false, false>::do_move<GameCore::Rules::Economic::Instance::DoCultureBombAt(GameCore::PlotCoord, bool)::CultureBombRecord*, GameCore::Rules::Economic::Instance::DoCultureBombAt(GameCore::PlotCoord, bool)::CultureBombRecord*>(GameCore::Rules::Economic::Instance::DoCultureBombAt(GameCore::PlotCoord, bool)::CultureBombRecord*, GameCore::Rules::Economic::Instance::DoCultureBombAt(GameCore::PlotCoord, bool)::CultureBombRecord*, GameCore::Rules::Economic::Instance::DoCultureBombAt(GameCore::PlotCoord, bool)::CultureBombRecord*)`

`src/GameCore/Map/Improvement/Builder.cpp`

~~~cpp
// Linux XP2 RVA 0x2be5650
CultureBombRecord* CultureBombRecord::MoveBackwardGeneric(
    CultureBombRecord* first, CultureBombRecord* last, CultureBombRecord* out) {
    return MoveBackwardChooser(first, last, out);
}
~~~

## `GameCore::Map::StartPositioner::PlaceOceanStartCivs(bool, int, eastl::vector<int, eastl::allocator>&)::FinalOceanCandidate* eastl::move_backward_generic_iterator<false, false>::do_move<GameCore::Map::StartPositioner::PlaceOceanStartCivs(bool, int, eastl::vector<int, eastl::allocator>&)::FinalOceanCandidate*, GameCore::Map::StartPositioner::PlaceOceanStartCivs(bool, int, eastl::vector<int, eastl::allocator>&)::FinalOceanCandidate*>(GameCore::Map::StartPositioner::PlaceOceanStartCivs(bool, int, eastl::vector<int, eastl::allocator>&)::FinalOceanCandidate*, GameCore::Map::StartPositioner::PlaceOceanStartCivs(bool, int, eastl::vector<int, eastl::allocator>&)::FinalOceanCandidate*, GameCore::Map::StartPositioner::PlaceOceanStartCivs(bool, int, eastl::vector<int, eastl::allocator>&)::FinalOceanCandidate*)`

`src/GameCore/Map/StartPositioner.cpp`

~~~cpp
// Linux XP2 RVA 0x2d10c20
OceanCandidate* OceanCandidate::MoveBackwardGeneric(
    OceanCandidate* first, OceanCandidate* last, OceanCandidate* out) {
    return MoveBackwardChooser(first, last, out);
}
~~~

## `GameCore::Map::Terrain::CoastalLowlandDataHandler::FloodCoast(GameCore::CoastalLowlandTypes, GameCore::RandomEventTypes)::BestPlotEntry* eastl::move_backward_generic_iterator<false, false>::do_move<GameCore::Map::Terrain::CoastalLowlandDataHandler::FloodCoast(GameCore::CoastalLowlandTypes, GameCore::RandomEventTypes)::BestPlotEntry*, GameCore::Map::Terrain::CoastalLowlandDataHandler::FloodCoast(GameCore::CoastalLowlandTypes, GameCore::RandomEventTypes)::BestPlotEntry*>(GameCore::Map::Terrain::CoastalLowlandDataHandler::FloodCoast(GameCore::CoastalLowlandTypes, GameCore::RandomEventTypes)::BestPlotEntry*, GameCore::Map::Terrain::CoastalLowlandDataHandler::FloodCoast(GameCore::CoastalLowlandTypes, GameCore::RandomEventTypes)::BestPlotEntry*, GameCore::Map::Terrain::CoastalLowlandDataHandler::FloodCoast(GameCore::CoastalLowlandTypes, GameCore::RandomEventTypes)::BestPlotEntry*)`

`src/GameCore/Game/Climate/Manager.cpp`

~~~cpp
// Linux XP2 RVA 0x2df1aa0
BestPlotEntry* BestPlotEntry::MoveBackwardGeneric(
    BestPlotEntry* first, BestPlotEntry* last, BestPlotEntry* out) {
    return MoveBackwardChooser(first, last, out);
}
~~~
