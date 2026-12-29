#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Rules_Combat_Shared.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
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
