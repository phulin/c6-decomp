#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Combat_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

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

Instance::Instance() = default;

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
