#include "GameEffects/Effects/AttachModifierPlotUnitsEffect.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/TypeInfo.hpp"

#include "GameEffects/ObjectInterfaces.hpp"
#include "GameEffects/Objects/PlotUnits.hpp"

namespace GameEffects::Effects {
namespace mod = Simulation::Modifiers;

// Linux XP2 RVA 0x23ab240
const char* AttachModifierPlotUnitsEffect::GetTypeName() { return "EFFECT_ATTACH_PERMANENT_MODIFIER_TO_PLOT_UNITS"; }

// Linux XP2 RVA 0x23ab250
void AttachModifierPlotUnitsEffect::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("Attach Modifier");
    info.Description("Attach a modifier of the specified ID to units in the supplied plot.");
    info.Argument("ModifierId")
        .ArgumentType("text")
        .IsRequired();
}

// Linux XP2 RVA 0x259af80
AttachModifierPlotUnitsEffect::AttachModifierPlotUnitsEffect(Simulation::Modifiers::AttachmentBindings& data)
    : data_(data) {}

// Linux XP2 RVA 0x24369d0
// Linux XP2 RVA 0x2436a00
AttachModifierPlotUnitsEffect::~AttachModifierPlotUnitsEffect() = default;

// Linux XP2 RVA 0x23ab2a0
bool AttachModifierPlotUnitsEffect::Initialize(const mod::Definition& definition) {
    system_ = data_.system;
    m_ModifierId = GameEffects::ArgumentProcessor(definition, context).GetStringValue("ModifierId", "");
    m_Arguments = definition->GetArguments();
    std::erase_if(m_Arguments,
        // Linux XP2 RVA 0x240ecf0
        [](const GameEffects::ArgumentDefinition& argument) { return argument.name == "ModifierId"; });
    return system_ && !m_ModifierId.empty();
}

// Linux XP2 RVA 0x23ab480
bool AttachModifierPlotUnitsEffect::Apply(const mod::Object& object) {
    const auto* plot = object ? object->QueryInterface<GameEffects::IPlotInterface>() : nullptr;
    const auto* map = data_.grants.game.map;
    if (!plot || !system_ || !plot->GetPlotLocation().IsValid() || !map) return false;

    bool attached = false;
    const auto& occupants = data_.grants.occupants;
    for (int layer = 0; layer < occupants.GetLayerCount(); ++layer)
        attached |= AttachLayer(data_, *system_, plot->GetPlotLocation(), layer, m_ModifierId, m_Arguments);
    return attached;
}

// Linux XP2 RVA 0x23ab6d0
bool AttachModifierPlotUnitsEffect::Remove(const mod::Object&) { return false; }

// Linux XP2 RVA 0x23ab6e0
bool AttachModifierPlotUnitsEffect::SupportsRemove() const {
    return false;
}

} // namespace GameEffects::Effects
