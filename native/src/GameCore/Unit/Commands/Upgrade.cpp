#include "GameCore/Unit/Commands/Upgrade.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/PetTheDog.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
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
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "String/BasicT.inl"
#include "Types/Vector.inl"

#include <vector>

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d91830
GameCore::Unit::Commands::Upgrade * Upgrade::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Upgrade.cpp",
        34, 51, 0) Upgrade();
}

// Linux XP2 RVA 0x2d917b0
void Upgrade::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d91890
Upgrade::Upgrade() {
    m_uiCommandTypeHash = Types::UPGRADE;
}

// Linux XP2 RVA 0x2d918b0
bool Upgrade::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest, bool bIsExclusionTest, ResultsType* pkResults) {
    return pkUnit && pkUnit->CanMove() &&
           GameCore::Unit::Upgrade::Manager::Get().CanUpgrade(pkUnit, bIsExclusionTest, pkResults);
}

// Linux XP2 RVA 0x2d918f0
void Upgrade::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    const GameCore::PlayerTypes owner = pkUnit->GetOwner();
    GameCore::Player::Instance& player = Context::Globals::GetPlayer(owner);
    const GameCore::UnitTypes upgradeType = GameCore::Unit::Upgrade::Manager::Get().GetUpgradeUnitType(pkUnit);

    Reporting::Event::Send(Reporting::Event::Type(0xfc7db95eu, GetHash()), pkUnit->GetComponentID(), 0);

    const char* veteranName = pkUnit->GetExperience().GetVeteranName().c_str();
    const int damage = pkUnit->GetDamage();
    const GameCore::MilitaryFormationTypes formation = pkUnit->GetMilitaryFormation();
    const int experience = pkUnit->GetExperience().GetExperiencePoints();
    const GameCore::FixedPoint experienceModifier = pkUnit->GetExperience().GetExperienceModifier(false);
    const int level = pkUnit->GetExperience().GetLevel();
    const bool canPromote = pkUnit->GetExperience().CanPromote();
    const GameCore::PlotCoord location = pkUnit->GetLocation();
    const bool levied = pkUnit->IsLevied();
    const GameCore::UnitActivityTypes activity = pkUnit->GetActivityType();
    const GameCore::PlayerTypes originalOwner = pkUnit->GetOriginalOwner();
    ObjectPairing::Manager& objectPairing = ObjectPairing::Manager::GetInstance();
    const GameCore::Player::ComponentID parent = objectPairing.GetParent(pkUnit->GetComponentID());
    const int upgradeCost = GameCore::Unit::Upgrade::Manager::Get().GetUpgradeCost(pkUnit);

    ::Types::Vector<GameCore::UnitAbilityTypes, ::Types::LinearAlloc::Default<1, 0>> abilities;
    abilities = pkUnit->GetAbilities();

    GameCore::Unit::Manager::Edit().Kill(pkUnit, true, GameCore::PlayerTypes(-1));
    GameCore::Unit::Instance* upgraded = GameCore::Unit::Manager::Edit().InitUnit(&player, upgradeType, location);
    if (upgraded) {

        player.EditTreasury().ChangeGoldBalance(FixedPoint(-upgradeCost));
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

        const int promotionCount = static_cast<int>(Definitions::GetUnitPromotionDefinitions().GetCount());
        std::vector<GameCore::UnitPromotionTypes> promotions;
        for (int i = 0; i < promotionCount; ++i) {
            if (pkUnit->GetExperience().HasPromotion(static_cast<GameCore::UnitPromotionTypes>(i)))
                promotions.push_back(static_cast<GameCore::UnitPromotionTypes>(i));
        }
        for (GameCore::UnitPromotionTypes promotion : promotions)
            upgraded->EditExperience().SetPromotion(promotion);

        const auto& abilityDefinitions = Definitions::GetUnitAbilityDefinitions();
        if (abilities.size() != 0) {
            std::size_t i = 0;
            do {
                if (!upgraded->HasAbility(abilities[i]) &&
                    abilityDefinitions.At(static_cast<unsigned int>(abilities[i]))->IsPermanent()) {
                    upgraded->AddAbilityCount(abilities[i]);
                }
                ++i;
            } while (i < abilities.size());
        }

        if (parent.IsValid())
            objectPairing.AddChild(parent, upgraded->GetComponentID());

        GameCore::Unit::Operations::Manager::Edit().SetActivityType(upgraded, activity);
        upgraded->FinishMoves();
        upgraded->SetProcessedTurn(true);
        Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(upgraded, nullptr);
        player.EditStats().UnitUpgraded(upgraded);
        Reporting::Event::Send(Reporting::Event::Type(0x4b7440e9u), upgraded->GetComponentID(), static_cast<int>(upgraded->GetType()));
        BaseHandler::Start(pkUnit, kCommand);
    }
}

// Linux XP2 RVA 0x2d91fa0
SharedParameters::InstanceRef Upgrade::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Upgrade.cpp",
        202, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d91870
GameCore::UnitCommandTypes Upgrade::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::UPGRADE);
}

// Linux XP2 RVA 0x2d91f10
bool Upgrade::MakeRequests(const GameCore::PlotCoord& kLocation, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::UPGRADE);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsLocation(kLocation);
    return true;
}

// Linux XP2 RVA 0x2d92030
Upgrade::ClassParameters* Upgrade::EditParameters(SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters*>(pkParameters.get());
}

} // namespace GameCore::Unit::Commands
