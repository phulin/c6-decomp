#include "GameCore/Unit/Experience.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Definition/Resource.inl"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Unit/Commands/XP2/Upgrade.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/PetTheDog.hpp"
#include "GameCore/Unit/Commands/XP2/NameUnit.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "Platform/Memory.hpp"
#include "FixedPointT.inl"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitReference.hpp"
#include "GameCore/Definition/UnitAbilityPermanent.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "String/BasicT.inl"
#include "Types/Vector.inl"
#include "au/GameCore/Unit/Commands/XP2/Upgrade.cpp.h"

#include <vector>

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d94210
Upgrade::Upgrade() {
    m_uiCommandTypeHash = Types::UPGRADE;
}

// Linux XP2 RVA 0x2d94120
void Upgrade::Register() {
    Manager{}.Edit().Register(Create());
}

} // namespace GameCore::Unit::Commands::XP2

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d941a0
GameCore::Unit::Commands::XP2::Upgrade * Upgrade::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitCommands/XP2_Unit_Commands_Upgrade.cpp",
        43, 51, 0) Upgrade();
}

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
