#include "GameCore/NationalParkID.hpp"

#include <stdexcept>
#include <utility>

void national_park_ids() {
    using GameCore::NationalParkID;
    NationalParkID empty, source(GameCore::PlayerTypes(2), 0x80000002u);
    if (!empty.IsInvalid() || empty.GetBits() != 0xffffffff0048ffffULL)
        throw std::runtime_error("default NationalParkID");
    source.SetType(NationalParkID::GAME);
    const NationalParkID copy(source), moved(std::move(source));
    NationalParkID assigned;
    if (copy != moved || copy != source || &(empty = copy) != &empty || empty != source ||
        &(assigned = std::move(empty)) != &assigned || assigned != source || empty != source)
        throw std::runtime_error("NationalParkID copies preserve type and source");
}
