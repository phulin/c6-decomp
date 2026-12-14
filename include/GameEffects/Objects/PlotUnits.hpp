#pragma once

#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/Effects/Attachment.hpp"

namespace Simulation::Modifiers {

inline bool AttachLayer(const AttachmentBindings& data, GameEffects::ModifierSystem& system, PlotCoord location,
                        Id layer, const std::string& modifier, const ModifierArguments& arguments) {
    const auto& occupants = data.grants.occupants;
    bool attached = false;
    // Reacquire the list after each synchronous attachment. A modifier may change the layer.
    for (std::size_t index = 0;; ++index) {
        const auto& units = occupants.GetUnitsByIndex(location, layer);
        if (index >= units.size()) break;
        const auto owner = units[index].GetOwner();
        const auto id = units[index].GetID();
        if (owner == -1 || id == UINT32_MAX) continue;
        const auto player = data.grants.players.find(owner);
        if (player == data.grants.players.end()) continue;
        if (player->second.grants != &data.grants) continue;
        auto& roster = player->second.grants->players.at(owner);
        const auto* unit = roster.FindByID(id);
        if (!unit || unit->GetOwner() != owner || unit->GetID() != id) continue;
        auto object = data.unit_object(*unit);
        if (object) attached |= system.AttachModifier(object, modifier, arguments, true).code == 0;
    }
    return attached;
}

} // namespace Simulation::Modifiers
