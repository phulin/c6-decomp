#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AttachModifiertoAdjacentPlotUnits.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include <algorithm>

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"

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

// Linux XP2 RVA 0x23ab230
bool GameEffects::Effects::AttachModifierToAdjacentPlotUnits::SupportsRemove() const {
    return false;
}

namespace {

GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>> autoregAttachModifierToAdjacentPlotUnits;

} // namespace
