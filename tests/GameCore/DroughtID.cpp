#include "GameCore/DroughtID.hpp"

#include <stdexcept>
#include <utility>

void drought_ids() {
    using GameCore::DroughtID;
    DroughtID empty, source(0x80000002u);
    if (!empty.IsInvalid() || empty.GetBits() != 0xffffffff0053ffffULL)
        throw std::runtime_error("default DroughtID");
    source.SetType(DroughtID::GAME);
    const DroughtID copy(source), moved(std::move(source));
    DroughtID assigned;
    if (copy != moved || copy != source || &(empty = copy) != &empty || empty != source ||
        &(assigned = std::move(empty)) != &assigned || assigned != source || empty != source)
        throw std::runtime_error("DroughtID copies preserve type and source");
}
