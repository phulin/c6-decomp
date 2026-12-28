#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/Effects/AttachModifierPlotUnitsEffect.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/AttachModifierResult.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ModifierSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AttachModifierPlotUnitsEffect.cpp.h"

#include <algorithm>

// Linux XP2 RVA 0x23ab6e0
bool GameEffects::Effects::AttachModifierPlotUnitsEffect::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ab240
const char * AttachModifierPlotUnitsEffect::GetTypeName() { return "EFFECT_ATTACH_PERMANENT_MODIFIER_TO_PLOT_UNITS"; }

// Linux XP2 RVA 0x23ab250
void AttachModifierPlotUnitsEffect::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("Attach Modifier");
    info.Description("Attach a modifier of the specified ID to units in the supplied plot.");
    info.Argument("ModifierId")
        .ArgumentType(::GameEffects::ArgumentTypes::TEXT)
        .IsRequired();
}

// Linux XP2 RVA 0x23ab2a0
bool AttachModifierPlotUnitsEffect::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_pGameEffects = &parameters.GameEffects;
    m_ModifierId = args.GetStringValue("ModifierId", "");
    m_Arguments = parameters.Definition->GetArguments();
    const auto end = std::remove_if(m_Arguments.begin(), m_Arguments.end(),
        // Linux XP2 RVA 0x240ecf0
        [](const GameEffects::ArgumentDefinition & argument) { return argument.Name == "ModifierId"; });
    m_Arguments.erase(end, m_Arguments.end());
    return m_pGameEffects && !m_ModifierId.empty();
}

// Linux XP2 RVA 0x23ab480
bool AttachModifierPlotUnitsEffect::Apply(const GameEffects::ModifierObjectReference & object, int) {
    const auto * plot = object->QueryInterface<GameEffects::IPlotInterface>();
    const auto * map = GameCore::Context::Globals::GetMap();
    if (plot == nullptr || m_pGameEffects == nullptr || !plot->GetPlotLocation().IsValid() || map == nullptr) {
        return false;
    }

    const auto & units = GameCore::Context::Globals::GetMap()->GetUnits();
    bool attached = false;
    for (int layer = 0; layer < units.GetLayerCount(); ++layer) {
        const auto & ids = units.GetUnitsByIndex(plot->GetPlotLocation(), layer);
        for (auto id = ids.begin(); id != ids.end(); ++id) {
            if (id->IsValid()) {
                GameCore::Player::Instance & player = GameCore::Context::Globals::GetPlayer(id->GetOwner());
                GameCore::Unit::Instance * unit = player.GetUnits().Find(id->GetID());
                if (unit != nullptr) {
                    GameEffects::ModifierSystem & system = m_pGameEffects->GetModifierSystem();
                    const GameEffects::AttachModifierResult result = system.AttachModifier(
                        GameEffects::MakeObject(unit), m_ModifierId, m_Arguments, true);
                    attached |= result.Code == GameEffects::AttachModifierResultCode::Success;
                }
            }
        }
    }
    return attached;
}

// Linux XP2 RVA 0x23ab6d0
bool AttachModifierPlotUnitsEffect::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AttachModifierPlotUnitsEffect.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierPlotUnitsEffect>> autoregAttachModifierPlotUnitsEffect;
}
