#include "GameCore/Definition/Unit.inl"
#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/GrantStrengthPerAdjacentUnitType.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Factories/EffectFactory.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "RecycledIDContainer.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Types/Vector.inl"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantStrengthPerAdjacentUnitType.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantStrengthPerAdjacentUnitType>> autoregGrantStrengthPerAdjacentUnitType;
}
