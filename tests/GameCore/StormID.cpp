#include "GameCore/StormID.hpp"

#include <stdexcept>
#include <utility>

void storm_ids() {
    using GameCore::StormID;
    static_assert(sizeof(StormID) == 8);
    StormID empty;
    StormID storm(0x80000001u);
    if (empty.GetBits() != 0xffffffff0052ffffULL || storm.GetBits() != 0x800000010052ffffULL)
        throw std::runtime_error("storm IDs retain unowned component type and full object index");
    storm.SetOwner(GameCore::PlayerTypes(7));
    storm.SetType(StormID::GAME);
    StormID copy(storm), moved(std::move(storm));
    if (copy != moved || moved != storm || copy.GetBits() != 0x8000000100040007ULL)
        throw std::runtime_error("storm ID construction copies all fields and leaves source intact");
    StormID assigned, transferred;
    if (&(assigned = copy) != &assigned || &(transferred = std::move(assigned)) != &transferred ||
        assigned != copy || transferred != copy)
        throw std::runtime_error("storm ID assignment copies component fields and returns destination");
}
