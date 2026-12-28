#include "FixedPointT.inl"
#include "GameCore/Rules/Combat/Shared/Instance.hpp"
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
#include "au/GameCore/Rules/Combat/Shared/Instance.cpp.h"

namespace GameCore::Rules::Combat::Shared {


// Linux XP2 RVA 0x26ac710
GameCore::FixedPoint Instance::GetNumberHolyCitiesCombatBonus(
        const GameCore::Unit::Instance * pkUnit, GameCore::CombatTypes eCombatType,
        GameCore::Combat::Results * pkResults) {
    GameCore::FixedPoint bonus(0);
    if (pkUnit && pkUnit->GetOwner() != GameCore::PlayerTypes::NO_PLAYER) {
        auto & player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
        if (player.GetReligion().GetReligionTypeCreated() != GameCore::ReligionTypes::NO_RELIGION) {
            const int holySites = player.GetStats().GetNumHolySitesFollowingReligion(true);
            const int perHolyCity = pkUnit->GetCombatModifiers().GetNumberHolyCitiesCombatModifier();
            const GameCore::FixedPoint amount(holySites * perHolyCity);
            bonus += amount;
            if (pkResults) {
                if (bonus > GameCore::FixedPoint(0)) {
                    Localization::String text = Localization::Lookup(
                        "LOC_COMBAT_PREVIEW_NUMBER_HOLY_CITIES_CONVERTED_BONUS_DESC");
                    if (eCombatType == GameCore::CombatTypes::COMBAT_RELIGIOUS) {
                        const Localization::String religiousText = Localization::Lookup(
                            "LOC_COMBAT_PREVIEW_NUMBER_HOLY_CITIES_CONVERTED_RELIGIOUS_BONUS_DESC");
                        text = religiousText;
                    }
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

// Linux XP2 RVA 0x26ac8d0
GameCore::FixedPoint Instance::GetNeighborCombatBonus(
        const GameCore::Unit::Instance * pkUnit, GameCore::CombatTypes,
        GameCore::Combat::Results * pkResults) {
    GameCore::FixedPoint bonus(0);
    if (pkUnit && pkUnit->GetOwner() != GameCore::PlayerTypes::NO_PLAYER) {
        const int perNeighbor = pkUnit->GetCombatModifiers().GetNumberNeighborCombatModifier();
        if (perNeighbor > 0) {
            int neighbors = 0;
            const auto * map = GameCore::Context::Globals::GetMap();
            for (int direction = 0; direction < 6; ++direction) {
                const auto * adjacent = map->GetAdjacentPlot(pkUnit->GetLocation(),
                    static_cast<GameCore::DirectionTypes>(direction));
                if (adjacent) {
                    const auto & units = GameCore::Context::Globals::GetMap()->GetUnits();
                    for (int layer = 0; layer < units.GetLayerCount(); ++layer) {
                        const auto & ids = units.GetUnitsByIndex(adjacent->GetLocation(), layer);
                        for (auto id = ids.begin(); id != ids.end(); ++id) {
                            if (!id->IsValid()) continue;
                            const auto * owner = &GameCore::Context::Globals::GetPlayer(id->GetOwner());
                            const auto * neighbor = owner->GetUnits().Find(id->GetID());
                            if (neighbor && neighbor->IsCombat()) {
                                neighbors += neighbor->GetComponentID() != pkUnit->GetComponentID();
                            }
                        }
                    }
                }
            }
            if (neighbors > 0) {
                const GameCore::FixedPoint amount(neighbors * perNeighbor);
                bonus += amount;
                if (pkResults) {
                    Localization::String text = Localization::Lookup(
                        "LOC_COMBAT_PREVIEW_NEIGHBOR_COMBAT_BONUS_DESC");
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

// Linux XP2 RVA 0x26acb90
GameCore::FixedPoint Instance::GetNumberMilitaryPoliciesCombatBonus(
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

} // namespace GameCore::Rules::Combat::Shared

namespace GameCore::Rules::Combat::Shared {
Instance::Instance() = default;
}
