#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/Effects/AttachModifierToAdjacentPlotUnits.hpp"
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
#include "au/GameEffects/Effects/AttachModifierToAdjacentPlotUnits.cpp.h"

#include <algorithm>

// Linux XP2 RVA 0x23ab230
bool GameEffects::Effects::AttachModifierToAdjacentPlotUnits::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aad10
const char * AttachModifierToAdjacentPlotUnits::GetTypeName() { return "EFFECT_ATTACH_PERMANENT_MODIFIER_TO_ADJACENT_PLOT_UNITS"; }

// Linux XP2 RVA 0x23aad20
void AttachModifierToAdjacentPlotUnits::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("Attach Modifier to Adjacent Plots");
    info.Description("Attach a permanent modifier of the specified ID to the units around the provided plot.");
    info.Argument("ModifierId")
        .ArgumentType(::GameEffects::ArgumentTypes::TEXT)
        .IsRequired();
}

// Linux XP2 RVA 0x23aad70
bool AttachModifierToAdjacentPlotUnits::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_pGameEffects = &parameters.GameEffects;
    m_ModifierId = args.GetStringValue("ModifierId", "");
    m_Arguments = parameters.Definition->GetArguments();
    const auto end = std::remove_if(m_Arguments.begin(), m_Arguments.end(),
        // Linux XP2 RVA 0x240ec90
        [](const GameEffects::ArgumentDefinition & argument) { return argument.Name == "ModifierId"; });
    m_Arguments.erase(end, m_Arguments.end());
    return m_pGameEffects && !m_ModifierId.empty();
}

// Linux XP2 RVA 0x23aaf50
bool AttachModifierToAdjacentPlotUnits::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto * plot = object->QueryInterface<GameEffects::IPlotInterface>();
    const auto * map = GameCore::Context::Globals::GetMap();
    bool attached = false;
    if (plot && m_pGameEffects && plot->GetPlotLocation().IsValid() && map) {
        const auto & units = GameCore::Context::Globals::GetMap()->GetUnits();
        for (int direction = 0; direction < 6; ++direction) {
            const auto * adjacent = map->GetAdjacentPlot(
                plot->GetPlotLocation(), static_cast<GameCore::DirectionTypes>(direction));
            if (adjacent == nullptr) {
                continue;
            }

            for (int layer = 0; layer < units.GetLayerCount(); ++layer) {
                const auto & ids = units.GetUnitsByIndex(adjacent->GetLocation(), layer);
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
        }
    }
    return attached;
}

// Linux XP2 RVA 0x23ab220
bool AttachModifierToAdjacentPlotUnits::Remove(const GameEffects::ModifierObjectReference &, int) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AttachModifierToAdjacentPlotUnits.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>> autoregAttachModifierToAdjacentPlotUnits;
}
