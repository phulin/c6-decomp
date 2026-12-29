#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Types/Types_SparseVector.parts/SparseVector.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.h"
#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include <cassert>

int main() {
    using namespace GameCore;
    const Player::ComponentID empty;
    const Player::CityID unset;
    assert(!empty.IsValid() && !unset.IsValid());
    assert(empty != unset);
    const Player::CityID owning(PlayerTypes{4}, 0x80000001u);
    const Player::ComponentID result(owning);
    assert(result.IsValid() && result.GetOwner() == PlayerTypes{4});
    assert(result.GetID() == 0x80000001u && result == owning);

    using Node = ::Types::SparseVectorNodePolicy<Player::CityID>;
    ::Types::SparseVector<Node, ::Types::LinearAlloc::Default<1, 0>> ids;
    assert(ids.Alloc() == 0);
    assert(ids.Alloc() == 1);
    ids.clear();
    assert(ids.Alloc() == 0);

    Map::ComponentIDFixedVector cell;
    cell.resize(2);
    cell[0] = result;
    cell[1] = Player::CityID(PlayerTypes{5}, 11);
    cell.resize(9);
    assert(cell.end() - cell.begin() == 9 && cell[0] == owning);
    assert(cell[1].GetID() == 11 && !cell[8].IsValid());
    cell.resize(1);
    assert(cell.size() == 1 && cell.Find(result) == cell.begin());

    Map::FeaturePlots features(nullptr);
    assert(features.Initialize());
    const auto first = features.AllocateLayout();
    const auto second = features.AllocateLayout();
    auto* layout = features.EditLayout(first);
    layout->Add(65534);
    layout->Add(7);
    features.EditLayout(second)->Add(13);
    assert(features.Initialize());
    const auto& members = features.GetLayoutIndex(first)->GetPlots();
    assert(members.size() == 2 && members[0] == 65534 && members[1] == 7);
    features.DeallocateLayout(first);
    assert(!features.GetLayoutIndex(first));
    assert(features.GetLayoutIndex(second)->GetPlots().front() == 13);
    const auto reused = features.AllocateLayout();
    assert(features.GetLayoutIndex(reused)->GetPlots().empty());
    features.Uninitialize();
    assert(!features.GetLayoutIndex(second));
}
