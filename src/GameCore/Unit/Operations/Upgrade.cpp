#include "GameCore/Unit/Operations/Upgrade.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "FixedPointT.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/UnitPromotionCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "String/BasicT.inl"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/Upgrade.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db8db0
void Upgrade::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2db8de0
Upgrade * Upgrade::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Upgrade.cpp",
        35, 51, 0) Upgrade();
}

// Linux XP2 RVA 0x2db8e20
UnitOperationTypes Upgrade::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db8e50
Upgrade::Upgrade() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2db8e80
bool Upgrade::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest, const Map::Plot::Instance * pkPlot, bool bIsExclusionTest, ResultsType * pkResults) const {
    return false;
}

// Linux XP2 RVA 0x2db8e90
void Upgrade::Start(Unit::Instance * pkUnit, const Node &, StartData & kCallerData) {
    Player::Instance * player = &Context::Globals::GetPlayer(pkUnit->GetOwner());
    const UnitTypes upgradeType = Unit::Upgrade::Manager::Get().GetUpgradeUnitType(pkUnit);

    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()),
                           pkUnit->GetComponentID(), 0);

    const char * veteranName = pkUnit->GetExperience().GetVeteranName().c_str();
    const int damage = pkUnit->GetDamage();
    const MilitaryFormationTypes formation = pkUnit->GetMilitaryFormation();
    const int experience = pkUnit->GetExperience().GetExperiencePoints();
    const int level = pkUnit->GetExperience().GetLevel();
    const bool canPromote = pkUnit->GetExperience().CanPromote();
    const int buildCharges = pkUnit->GetBuildCharges();
    const PlotCoord location = pkUnit->GetLocation();
    const bool levied = pkUnit->IsLevied();
    const UnitActivityTypes activity = pkUnit->GetActivityType();
    const PlayerTypes originalOwner = pkUnit->GetOriginalOwner();
    ObjectPairing::Manager & objectPairing = ObjectPairing::Manager::GetInstance();
    const Player::ComponentID parent = objectPairing.GetParent(pkUnit->GetComponentID());

    Unit::Manager::Edit().Kill(pkUnit, true, PlayerTypes(-1));
    Unit::Instance * upgraded = Unit::Manager::Edit().InitUnit(player, upgradeType, location);
    if (upgraded) {
        player->EditTreasury().ChangeGoldBalance(
            FixedPoint(-Unit::Upgrade::Manager::Get().GetUpgradeCost(pkUnit)));
        upgraded->SetEmbarked(pkUnit->IsEmbarked());

        if (*veteranName)
            upgraded->EditExperience().SetVeteranName(Unit::Experience::NameString(veteranName));
        if (damage > 0)
            upgraded->SetDamage(damage);
        if (formation != MilitaryFormationTypes(-1))
            upgraded->SetMilitaryFormation(formation);
        if (level > 0)
            upgraded->EditExperience().SetLevel(level);
        if (experience > 0)
            upgraded->EditExperience().ChangeExperience(experience);
        if (buildCharges > 0)
            upgraded->ChangeBuildCharges(buildCharges);

        upgraded->SetLevied(levied);
        upgraded->SetOriginalOwner(originalOwner);
        upgraded->EditExperience().ResetCanPromote(canPromote);

        const int promotionCount = static_cast<int>(Definitions::GetUnitPromotionDefinitions().GetCount());
        std::vector<UnitPromotionTypes> promotions;
        for (int i = 0; i < promotionCount; ++i) {
            if (pkUnit->GetExperience().HasPromotion(static_cast<UnitPromotionTypes>(i)))
                promotions.push_back(static_cast<UnitPromotionTypes>(i));
        }
        for (UnitPromotionTypes promotion : promotions)
            upgraded->EditExperience().SetPromotion(promotion);

        if (parent.IsValid())
            objectPairing.AddChild(parent, upgraded->GetComponentID());

        Operations::Manager::Edit().SetActivityType(upgraded, activity);
        upgraded->FinishMoves();
        upgraded->SetProcessedTurn(true);
        Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(upgraded, nullptr);
        player->EditStats().UnitUpgraded(upgraded);
        Reporting::Event::Send(0x4b7440e9u,
                               upgraded->GetComponentID(), static_cast<int>(upgraded->GetType()));
    }

    kCallerData.bDelete = true;
    kCallerData.bAction = true;
}

// Linux XP2 RVA 0x2db9360
Request Upgrade::MakeRequest() {
    return Request(GetOperationType());
}

} // namespace GameCore::Unit::Operations
