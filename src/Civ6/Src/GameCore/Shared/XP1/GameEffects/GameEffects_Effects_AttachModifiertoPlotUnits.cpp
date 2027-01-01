#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AttachModifiertoPlotUnits.h"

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

// Linux XP2 RVA 0x23ab6e0
bool GameEffects::Effects::AttachModifierPlotUnitsEffect::SupportsRemove() const {
    return false;
}

namespace {

GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierPlotUnitsEffect>> autoregAttachModifierPlotUnitsEffect;

} // namespace
