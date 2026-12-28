#pragma once
#include "GameCore/Rules/Combat/Shared/Instance.hpp"
#include "FixedPointT.inl"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "GameCore/GovernmentSlotTypes.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Localization/Functions.hpp"
namespace GameCore::Rules::Combat::Shared {
inline GameCore::FixedPoint Instance::GetNumberMilitaryPoliciesCombatBonus(
        const GameCore::Unit::Instance * pkUnit, GameCore::CombatTypes,
        GameCore::Combat::Results * pkResults) {
    GameCore::FixedPoint bonus(0);
    if (pkUnit && pkUnit->GetOwner() != GameCore::PlayerTypes::NO_PLAYER) {
        auto & player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
        const auto slotHash = GameCore::Utilities::MakeHash("SLOT_MILITARY");
        const auto * slot = GameCore::Definitions::GetGovernmentSlotDefinitions().Find(slotHash);
        if (slot) {
            const auto slotType = slot->GetCollectionIndex();
            const int policies = player.GetCulture().GetNumPoliciesEnactedSpecificType(
                static_cast<GameCore::GovernmentSlotTypes>(slotType));
            const int perPolicy = pkUnit->GetCombatModifiers().GetNumberMilitaryPoliciesCombatModifier();
            const GameCore::FixedPoint amount(policies * perPolicy);
            bonus += amount;
            if (pkResults) {
                if (bonus > GameCore::FixedPoint(0)) {
                    Localization::String text = Localization::Lookup(
                        "LOC_COMBAT_PREVIEW_NUMBER_MILITARY_POLICIES_BONUS_DESC");
                    text << bonus.AsInt();
                    if (pkResults->GetUnit(GameCore::Combat::MEMBER_ATTACKER) == pkUnit) {
                        pkResults->AddPreviewText(GameCore::Combat::MEMBER_ATTACKER,
                            GameCore::Combat::Member::MODIFIER, text);
                    } else {
                        pkResults->AddPreviewText(GameCore::Combat::MEMBER_DEFENDER,
                            GameCore::Combat::Member::MODIFIER, text);
                    }
                }
            }
        }
    }
    return bonus;
}
}
namespace GameCore::Rules::Combat::Shared {
inline Instance::Instance() = default;
}
