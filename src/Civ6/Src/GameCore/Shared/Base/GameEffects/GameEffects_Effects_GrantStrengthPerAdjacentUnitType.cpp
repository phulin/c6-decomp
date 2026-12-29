#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantStrengthPerAdjacentUnitType.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameEffects/Effects/GrantStrengthPerAdjacentUnitType.cpp.h"

// Linux XP2 RVA 0x236d3e0
void GameEffects::Effects::GrantStrengthPerAdjacentUnitType::AttachModifier(int modifierId) {
}

// Linux XP2 RVA 0x236d3f0
void GameEffects::Effects::GrantStrengthPerAdjacentUnitType::DetachModifier(int modifierId) {
}

// Linux XP2 RVA 0x236d400
void GameEffects::Effects::GrantStrengthPerAdjacentUnitType::BeforeUpdate(int modifierId) {
}

// Linux XP2 RVA 0x236d410
void GameEffects::Effects::GrantStrengthPerAdjacentUnitType::AfterUpdate(int modifierId) {
}

// Linux XP2 RVA 0x236d420
bool GameEffects::Effects::GrantStrengthPerAdjacentUnitType::Apply(
        const GameEffects::ModifierObjectReference & object, int) {
    const auto * playerInterface = m_Owner->QueryInterface<GameEffects::IPlayerInterface>();
    auto * combatInterface = object->QueryInterface<GameEffects::IProposedCombatInterface>();
    if (playerInterface && combatInterface) {
        const auto * player = playerInterface->GetPlayer();
        auto * combat = combatInterface->EditCombat();
        GameCore::PlotCoord location;
        if (combat->PlayerIsAttacking(player->GetID()))
            location = combat->AttackingUnit->GetLocation();
        else
            location = combat->DefendingUnit->GetLocation();

        if (location.IsValid()) {
            int matchingUnits = 0;
            const auto * map = GameCore::Context::Globals::GetMap();
            for (int direction = 0; direction < 6; ++direction) {
                const auto * adjacent = map->GetAdjacentPlot(
                    location, static_cast<GameCore::DirectionTypes>(direction));
                if (adjacent) {
                    const auto & units = GameCore::Context::Globals::GetMap()->GetUnits();
                    for (int layer = 0; layer < units.GetLayerCount(); ++layer) {
                        const auto & ids = units.GetUnitsByIndex(adjacent->GetLocation(), layer);
                        for (auto id = ids.begin(); id != ids.end(); ++id) {
                            if (!id->IsValid())
                                continue;

                            const auto * owner = &GameCore::Context::Globals::GetPlayer(id->GetOwner());
                            const auto * unit = owner->GetUnits().Find(id->GetID());
                            if (unit && unit->GetOwner() == player->GetID() && unit->GetType() == m_eUnitType)
                                ++matchingUnits;
                        }
                    }
                }
            }

            m_iCalculatedAmount = matchingUnits * m_iAmountPerType;
            combat->AdjustPlayerStrengthModifier(player->GetID(), m_iCalculatedAmount);
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x24348a0
bool GameEffects::Effects::GrantStrengthPerAdjacentUnitType::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236d290
const char * GrantStrengthPerAdjacentUnitType::GetTypeName() {
    return "EFFECT_GRANT_STRENGTH_PER_ADJACENT_UNIT_TYPE";
}

// Linux XP2 RVA 0x236d2a0
void GrantStrengthPerAdjacentUnitType::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236d6a0
bool GrantStrengthPerAdjacentUnitType::Remove(const GameEffects::ModifierObjectReference &, int) { return true; }

// Linux XP2 RVA 0x236d2b0
bool GrantStrengthPerAdjacentUnitType::Initialize(const GameEffects::EffectParameters & parameters) {
    m_Owner = parameters.Owner;
    GameEffects::ArgumentProcessor args(parameters);
    m_pGameEffects = &parameters.GameEffects;
    m_ModifierId = parameters.Definition->GetId();
    m_iAmountPerType = args.GetNumericValue("Amount", 0).AsInt();
    m_eUnitType = GameCore::UnitTypes(args.GetDefinitionIndex(
        "UnitType", GameCore::Definitions::GetUnitDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x236d6e0
bool GrantStrengthPerAdjacentUnitType::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const { return false; }

// Linux XP2 RVA 0x236d6f0
bool GrantStrengthPerAdjacentUnitType::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const { return false; }

// Linux XP2 RVA 0x236d6b0
void GrantStrengthPerAdjacentUnitType::PushTextArguments(LocalizedString& str, int, ModifierObjectReference) const {
    str << m_iCalculatedAmount;
    str.NameArgument(str.GetArgumentCount(), "CalculatedAmount");
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantStrengthPerAdjacentUnitType>> autoregGrantStrengthPerAdjacentUnitType;
}
