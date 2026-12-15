#include "GameCore/OneOffID.hpp"

#include <stdexcept>
#include <utility>

void one_off_ids() {
    using GameCore::OneOffID;
    OneOffID source(0x80000003u), assigned(0);
    if (source.GetBits() != 0x800000030058ffffULL)
        throw std::runtime_error("one-off component identity");
    source.SetType(OneOffID::GAME);
    const OneOffID copy(source), moved(std::move(source));
    if (copy != source || moved != source || &(assigned = std::move(source)) != &assigned || assigned != copy ||
        source != copy)
        throw std::runtime_error("one-off copies preserve type and source");
}
