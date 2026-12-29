#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Upgrade.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbilityPermanent.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameCore/Unit/Commands/Upgrade.cpp.h"

#include <vector>

namespace GameCore::Unit::Commands {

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
    GameCore::Player::Instance* player = &Context::Globals::GetPlayer(pkUnit->GetOwner());

    Reporting::Event::Send(Reporting::Event::Type(0xfc7db95eu, GetHash()), pkUnit->GetComponentID(), 0);

    const char* veteranName = pkUnit->GetExperience().GetVeteranName().c_str();
    int damage = pkUnit->GetDamage();
    GameCore::MilitaryFormationTypes formation = pkUnit->GetMilitaryFormation();
    int experience = pkUnit->GetExperience().GetExperiencePoints();
    GameCore::FixedPoint experienceModifier = pkUnit->GetExperience().GetExperienceModifier(false);
    int level = pkUnit->GetExperience().GetLevel();
    bool canPromote = pkUnit->GetExperience().CanPromote();
    GameCore::PlotCoord location = pkUnit->GetLocation();
    GameCore::UnitActivityTypes activity = pkUnit->GetActivityType();
    ObjectPairing::Manager& objectPairing = ObjectPairing::Manager::GetInstance();
    const GameCore::Player::ComponentID parent = objectPairing.GetParent(pkUnit->GetComponentID());
    int upgradeCost = GameCore::Unit::Upgrade::Manager::Get().GetUpgradeCost(pkUnit);

    ::Types::Vector<GameCore::UnitAbilityTypes, ::Types::LinearAlloc::Default<1, 0>> abilities;
    abilities = pkUnit->GetAbilities();

    GameCore::Unit::Manager::Edit().Kill(pkUnit, true, GameCore::PlayerTypes(-1));
    GameCore::Unit::Instance* upgraded = GameCore::Unit::Manager::Edit().InitUnit(player, GameCore::Unit::Upgrade::Manager::Get().GetUpgradeUnitType(pkUnit), location);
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

        upgraded->SetLevied(pkUnit->IsLevied());
        upgraded->SetOriginalOwner(pkUnit->GetOriginalOwner());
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
        player->EditStats().UnitUpgraded(upgraded);
        Reporting::Event::Send(0x4b7440e9u, upgraded->GetComponentID(), static_cast<int>(upgraded->GetType()));
        BaseHandler::Start(pkUnit, kCommand);
    }
}

// Linux XP2 RVA 0x2d91fa0
SharedParameters::InstanceRef Upgrade::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_Upgrade.cpp"),
        202, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d91870
GameCore::UnitCommandTypes Upgrade::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::UPGRADE);
}

} // namespace GameCore::Unit::Commands
