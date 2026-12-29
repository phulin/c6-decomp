#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Upgrade.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db8db0
void Upgrade::Register() {
    Manager::Edit().Register(Create());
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

// Linux XP2 RVA 0x2db8de0
Upgrade * Upgrade::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_Upgrade.cpp"),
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

// Linux XP2 RVA 0x2db9360
Request Upgrade::MakeRequest() {
    return Request(GetOperationType());
}

} // namespace GameCore::Unit::Operations
