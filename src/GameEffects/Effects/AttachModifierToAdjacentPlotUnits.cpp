#include "GameEffects/Effects/AttachModifierToAdjacentPlotUnits.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/TypeInfo.hpp"

#include "GameEffects/ObjectInterfaces.hpp"
#include "GameEffects/Objects/PlotUnits.hpp"

namespace GameEffects::Effects {
namespace mod = Simulation::Modifiers;

// Linux XP2 RVA 0x23aad10
const char* AttachModifierToAdjacentPlotUnits::GetTypeName() { return "EFFECT_ATTACH_PERMANENT_MODIFIER_TO_ADJACENT_PLOT_UNITS"; }

// Linux XP2 RVA 0x23aad20
void AttachModifierToAdjacentPlotUnits::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("Attach Modifier to Adjacent Plots");
    info.Description("Attach a permanent modifier of the specified ID to the units around the provided plot.");
    info.Argument("ModifierId")
        .ArgumentType("text")
        .IsRequired();
}

// Linux XP2 RVA 0x259a9d0
AttachModifierToAdjacentPlotUnits::AttachModifierToAdjacentPlotUnits(Simulation::Modifiers::AttachmentBindings& data)
    : data_(data) {}

// Linux XP2 RVA 0x2436980
// Linux XP2 RVA 0x24369b0
AttachModifierToAdjacentPlotUnits::~AttachModifierToAdjacentPlotUnits() = default;

// Linux XP2 RVA 0x23aad70
bool AttachModifierToAdjacentPlotUnits::Initialize(const mod::Definition& definition) {
    system_ = data_.system;
    m_ModifierId = GameEffects::ArgumentProcessor(definition, context).GetStringValue("ModifierId", "");
    m_Arguments = definition->GetArguments();
    std::erase_if(m_Arguments,
        // Linux XP2 RVA 0x240ec90
        [](const GameEffects::ArgumentDefinition& argument) { return argument.name == "ModifierId"; });
    return system_ && !m_ModifierId.empty();
}

// Linux XP2 RVA 0x23aaf50
bool AttachModifierToAdjacentPlotUnits::Apply(const mod::Object& object) {
    const auto* plot = object ? object->QueryInterface<GameEffects::IPlotInterface>() : nullptr;
    const auto* map = data_.grants.game.map;
    if (!plot || !system_ || !plot->GetPlotLocation().IsValid() || !map) return false;

    bool attached = false;
    const auto& occupants = data_.grants.occupants;
    for (int direction = 0; direction < 6; ++direction) {
        const auto* adjacent = map->GetAdjacentPlot(plot->GetPlotLocation(), direction);
        if (!adjacent) continue;
        for (int layer = 0; layer < occupants.GetLayerCount(); ++layer)
            attached |= AttachLayer(data_, *system_, adjacent->GetLocation(), layer, m_ModifierId, m_Arguments);
    }
    return attached;
}

// Linux XP2 RVA 0x23ab220
bool AttachModifierToAdjacentPlotUnits::Remove(const mod::Object&) { return false; }

// Linux XP2 RVA 0x23ab230
bool AttachModifierToAdjacentPlotUnits::SupportsRemove() const {
    return false;
}

} // namespace GameEffects::Effects
