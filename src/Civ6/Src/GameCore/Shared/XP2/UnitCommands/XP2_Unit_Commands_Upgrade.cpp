#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.parts/Experience.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/Shared/XP2/UnitCommands/XP2_Unit_Commands_Upgrade.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_PetTheDog.h"
#include "Civ6/Src/GameCore/XP2/Common/UnitCommands/XP2_Unit_Commands_NameUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbilityPermanent.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameCore/Unit/Commands/XP2/Upgrade.cpp.h"

#include <vector>

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d94120
void Upgrade::Register() {
    Manager{}.Edit().Register(Create());
}

} // namespace GameCore::Unit::Commands::XP2

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d94230
void Upgrade::Start(GameCore::Unit::Instance* pkUnit, const GameCore::Unit::Commands::Command& kCommand) {
    GameCore::Player::Instance* player = &Context::Globals::GetPlayer(pkUnit->GetOwner());
    GameCore::UnitTypes upgradeType = GameCore::Unit::Upgrade::Manager::Get().GetUpgradeUnitType(pkUnit);

    Reporting::Event::Send(Reporting::Event::Type(0xfc7db95eu, GetHash()), pkUnit->GetComponentID(), 0);

    const char* veteranName = pkUnit->GetExperience().GetVeteranName().c_str();
    int damage = pkUnit->GetDamage();
    GameCore::MilitaryFormationTypes formation = pkUnit->GetMilitaryFormation();
    int experience = pkUnit->GetExperience().GetExperiencePoints();
    GameCore::FixedPoint experienceModifier = pkUnit->GetExperience().GetExperienceModifier(false);
    int level = pkUnit->GetExperience().GetLevel();
    bool canPromote = pkUnit->GetExperience().CanPromote();
    GameCore::PlotCoord location = pkUnit->GetLocation();
    bool levied = pkUnit->IsLevied();
    GameCore::UnitActivityTypes activity = pkUnit->GetActivityType();
    GameCore::PlayerTypes originalOwner = pkUnit->GetOriginalOwner();
    GameCore::ObjectPairing::Manager& objectPairing = GameCore::ObjectPairing::Manager::GetInstance();
    const GameCore::Player::ComponentID parent = objectPairing.GetParent(pkUnit->GetComponentID());
    int upgradeCost = GameCore::Unit::Upgrade::Manager::Get().GetUpgradeCost(pkUnit);

    ::Types::Vector<GameCore::UnitAbilityTypes, ::Types::LinearAlloc::Default<1, 0>> abilities;
    abilities = pkUnit->GetAbilities();

    GameCore::Unit::Manager::Edit().Kill(pkUnit, true, GameCore::PlayerTypes(-1));
    GameCore::Unit::Instance* upgraded = GameCore::Unit::Manager::Edit().InitUnit(player, upgradeType, location);
    if (upgraded) {
        player->EditTreasury().ChangeGoldBalance(FixedPoint(-upgradeCost));
        upgraded->SetEmbarked(pkUnit->IsEmbarked());

        if (*veteranName)
            upgraded->EditExperience().SetVeteranName(GameCore::Unit::Experience::NameString(veteranName));
        if (damage > 0)
            upgraded->SetDamage(damage);
        if (formation != GameCore::MilitaryFormationTypes(-1))
            upgraded->SetMilitaryFormation(formation);
        if (level > 0)
            upgraded->EditExperience().SetLevel(level);
        if (experience > 0)
            upgraded->EditExperience().ChangeExperience(experience);
        if (experienceModifier > FixedPoint(0))
            upgraded->EditExperience().ChangeGeneralExperienceModifier(experienceModifier.AsInt());

        upgraded->SetLevied(levied);
        upgraded->SetOriginalOwner(originalOwner);
        if (canPromote)
            upgraded->EditExperience().ResetCanPromote(canPromote);

        int promotionCount = static_cast<int>(Definitions::GetUnitPromotionDefinitions().GetCount());
        std::vector<GameCore::UnitPromotionTypes> promotions;
        for (int i = 0; i < promotionCount; ++i) {
            if (pkUnit->GetExperience().HasPromotion(static_cast<GameCore::UnitPromotionTypes>(i)))
                promotions.push_back(static_cast<GameCore::UnitPromotionTypes>(i));
        }
        for (GameCore::UnitPromotionTypes promotion : promotions)
            upgraded->EditExperience().SetPromotion(promotion);

        const auto& abilityDefinitions = Definitions::GetUnitAbilityDefinitions();
        for (uint i = 0; i < abilities.size(); ++i) {
            if (!upgraded->HasAbility(abilities[i]) &&
                abilityDefinitions.At(static_cast<unsigned int>(abilities[i]))->IsPermanent()) {
                upgraded->AddAbilityCount(abilities[i]);
            }
        }

        if (parent.IsValid())
            objectPairing.AddChild(parent, upgraded->GetComponentID());

        GameCore::Unit::Operations::Manager::Edit().SetActivityType(upgraded, activity);
        upgraded->FinishMoves();
        upgraded->SetProcessedTurn(true);

        if (player->IsMajor()) {
            const GameCore::Definition::UnitReference unitDefinition = Definitions::GetUnitDefinitions().At(
                static_cast<unsigned int>(pkUnit->GetType()));
            const GameCore::Definition::UnitReference& upgradeDefinition = Definitions::GetUnitDefinitions().At(
                static_cast<unsigned int>(upgradeType));
            const GameCore::Definition::Resource* const resource = upgradeDefinition->GetStrategicResourceReference();
            if (resource) {
                const auto* plot = upgraded->GetPlot();
                if (plot) {
                    const auto cityID = plot->GetCityAttributes().GetOwningCity();
                    if (cityID.IsValid()) {
                        const GameCore::City::Instance* city = GameCore::City::CManager::GetCity(cityID);
                        if (city && !city->GetBuildQueue().CanIgnoreStrategicResourceRequirements() &&
                            !(player->GetIgnoreStrategicResourceLevied() && levied)) {
                            if (unitDefinition) {
                                if (unitDefinition->GetStrategicResourceReference())
                                    unitDefinition->GetStrategicResourceReference()->GetCollectionIndex();
                            }
                            int resourceCost = GameCore::Unit::Upgrade::Manager::Get().GetUpgradeResourceCost(pkUnit);
                            GameCore::Player::Resources& resources = player->EditResources();
                            GameCore::ResourceTypes resourceType =
                                static_cast<GameCore::ResourceTypes>(resource->GetCollectionIndex());
                            resources.ChangeResourceAmount(
                                resourceType, static_cast<GameCore::ResourceOwnershipTypes>(0), -resourceCost);
                            GameCore::Game::Climate::Manager::Edit().ConsumeResource(
                                player->GetID(), resourceType, resourceCost,
                                static_cast<GameCore::ResourceUsageType>(3));
                        }
                    }
                }
            }
        }

        player->EditStats().UnitUpgraded(upgraded);
        Reporting::Event::Send(0x4b7440e9u, upgraded->GetComponentID(),
                               static_cast<int>(upgraded->GetType()));
        std::vector<GameCore::Unit::Instance*> upgradedUnits;
        upgradedUnits.push_back(upgraded);
        BaseHandler::Start(pkUnit, kCommand);
    }
}

} // namespace GameCore::Unit::Commands::XP2
