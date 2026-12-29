#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_FormArmy.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"

#include <EASTL/fixed_vector.h>
#include <algorithm>

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d80ca0
void FormArmy::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d81780
SharedParameters::InstanceRef FormArmy::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_FormArmy.cpp"),
        246, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d816e0
bool FormArmy::MakeRequests(const GameCore::PlayerTypes playerId, GameCore::IDType unitId, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::FORM_ARMY);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsUnitID(playerId, unitId);
    return true;
}

// Linux XP2 RVA 0x2d80da0
bool FormArmy::CanStart(const GameCore::Unit::Instance* pkUnit,
                        const Command& kRequest,
                        bool,
                        ResultsType* pkResults) {
    GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto commandInfo = GameCore::Definitions::GetUnitCommandDefinitions().Find(GetHash());
    if (commandInfo) {
        if (!GameCore::Rules::Units::Get().CanFormMilitaryFormation(
                pkUnit->GetOwner(), pkUnit->GetDomain(),
                static_cast<GameCore::MilitaryFormationTypes>(2), pkUnit))
            return false;

        GameCore::Player::UnitID unitID =
            GetParameters(kRequest.pkParameters)
                ? GetParameters(kRequest.pkParameters)->AsUnitID()
                : GameCore::Player::UnitID();
        if (unitID.IsValid()) {
            auto& player = GameCore::Context::Globals::GetPlayer(unitID.GetPlayer());
            GameCore::Unit::Instance* pOther =
                player.GetUnits().Find(unitID.GetID());
            if (pOther) {
                const auto* pOtherPlot = pOther->GetPlot();
                if (pOther->IsCombat() && pOtherPlot && pOtherPlot->IsAdjacent(pkUnit->GetPlot())) {
                    if (pOther->GetOwner() == pkUnit->GetOwner()) {
                        if (pkUnit->GetType() == pOther->GetType()) {
                            if (!pOther->IsLevied()) {
                                if (pkUnit->GetMilitaryFormation() == static_cast<GameCore::MilitaryFormationTypes>(0) &&
                                    pOther->GetMilitaryFormation() == static_cast<GameCore::MilitaryFormationTypes>(1))
                                    return true;
                                else if (pkUnit->GetMilitaryFormation() == static_cast<GameCore::MilitaryFormationTypes>(1) &&
                                    pOther->GetMilitaryFormation() == static_cast<GameCore::MilitaryFormationTypes>(0))
                                    return true;
                            }
                        }
                    }
                }
            }
        } else {
            using ComponentVector = eastl::vector<
                GameCore::Player::ComponentID,
                eastl::fixed_vector_allocator<8, 32, 8, 0, true, eastl::allocator>>;
            eastl::fixed_vector<GameCore::Player::ComponentID, 32, true, eastl::allocator>
                candidates;
            const auto& unitContainer = GameCore::Context::Globals::GetMap()->GetUnits();
            const uint layer = pkUnit->GetLocationLayer();
            for (int direction = 0; direction < 6; ++direction) {
                const GameCore::Map::Plot::Instance* pPlot = GameCore::Context::Globals::GetMap()->GetAdjacentPlot(
                    pkUnit->GetLocation(), static_cast<GameCore::DirectionTypes>(direction));
                if (!pPlot) continue;

                const auto& units = unitContainer.GetUnits(pPlot->GetLocation(), layer);
                for (auto it = units.begin(); it != units.end(); ++it) {
                    if (it->IsValid()) {
                        auto& owner =
                            GameCore::Context::Globals::GetPlayer(it->GetOwner());
                        GameCore::Unit::Instance* pCandidate =
                            owner.GetUnits().Find(it->GetID());
                        if (pCandidate && pCandidate->IsCombat() &&
                            pCandidate->GetOwner() == pkUnit->GetOwner() &&
                            pkUnit->GetType() == pCandidate->GetType() &&
                            !pCandidate->IsLevied()) {
                            if (pkUnit->GetMilitaryFormation() ==
                                    static_cast<GameCore::MilitaryFormationTypes>(0) &&
                                pCandidate->GetMilitaryFormation() ==
                                    static_cast<GameCore::MilitaryFormationTypes>(1))
                                static_cast<ComponentVector&>(candidates).push_back(
                                    pCandidate->GetComponentID());
                            if (pkUnit->GetMilitaryFormation() ==
                                    static_cast<GameCore::MilitaryFormationTypes>(1) &&
                                pCandidate->GetMilitaryFormation() ==
                                    static_cast<GameCore::MilitaryFormationTypes>(0))
                                static_cast<ComponentVector&>(candidates).push_back(
                                    pCandidate->GetComponentID());
                        }
                    }
                }
            }

            if (pkResults) {
                pkResults->SetVariant<GameCore::Player::ComponentID>(
                    0x1525901cu, &candidates.front(), candidates.size(),
                    static_cast<Data::VariantValueType>(0x401), 0x1000000u);
            }
            return candidates.size() != 0;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2d81250
void FormArmy::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    const GameCore::Player::UnitID unitID =
        GetParameters(kCommand.pkParameters)->AsUnitID();
    if (unitID.IsValid()) {
        GameCore::Unit::Instance* pOther =
            GameCore::Unit::CManager::EditUnit(unitID);
        GameCore::Player::Instance& player =
            GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
        pkUnit->SetMilitaryFormation(static_cast<GameCore::MilitaryFormationTypes>(2));

        const int damage = (pkUnit->GetDamage() + pOther->GetDamage()) / 2;
        pkUnit->SetDamage(damage);

        const int buildCharges = pkUnit->GetBuildCharges();
        const int otherBuildCharges = pOther->GetBuildCharges();
        const int parkCharges = pkUnit->GetParkCharges();
        const int otherParkCharges = pOther->GetParkCharges();
        const int maxBuildCharges = std::max(buildCharges, otherBuildCharges);
        const int maxParkCharges = std::max(parkCharges, otherParkCharges);
        pkUnit->SetBuildCharges(maxBuildCharges);
        pkUnit->SetParkCharges(maxParkCharges);

        const int experience = std::max(
            pkUnit->GetExperience().GetExperiencePoints(),
            pOther->GetExperience().GetExperiencePoints());
        const int level = std::max(pkUnit->GetExperience().GetLevel(),
                                   pOther->GetExperience().GetLevel());
        pkUnit->EditExperience().SetLevelAndExperience(level, experience);

        const ::Types::Vector<GameCore::UnitPromotionTypes,
                              ::Types::LinearAlloc::Default<1, 0>> promotions =
            pOther->GetExperience().GetPromotions();
        for (uint i = 0; i < promotions.size(); ++i) {
            if (!pkUnit->GetExperience().HasPromotion(promotions[i]))
                pkUnit->EditExperience().GrantPromotion(promotions[i], true);
        }

        const char* veteranName =
            pkUnit->GetExperience().GetVeteranName().c_str();
        if (!*veteranName) {
            const char* otherVeteranName =
                pOther->GetExperience().GetVeteranName().c_str();
            if (*otherVeteranName)
                pkUnit->EditExperience().SetVeteranName(
                    GameCore::Unit::Experience::NameString(otherVeteranName));
        }

        const ::Types::Vector<GameCore::UnitAbilityTypes,
                              ::Types::LinearAlloc::Default<1, 0>> abilities =
            pOther->GetAbilities();
        const auto& abilityDefinitions =
            GameCore::Definitions::GetUnitAbilityDefinitions();
        for (uint i = 0; i < abilities.size(); ++i) {
            if (!pkUnit->HasAbility(abilities[i]) &&
                abilityDefinitions.At(static_cast<unsigned int>(abilities[i]))->IsPermanent())
                pkUnit->AddAbilityCount(abilities[i]);
        }

        const GameCore::PlotCoord location = pOther->GetLocation();
        GameCore::Rules::Combat::Get().CheckForSiegeNear(location, pkUnit->GetOwner());
        player.EditUnits().DelayedDestroy(pOther);
        pkUnit->FinishMoves();
    }
    BaseHandler::Start(pkUnit, kCommand);
}

// Linux XP2 RVA 0x2d80d20
FormArmy* FormArmy::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_FormArmy.cpp"),
        33, 51, 0) FormArmy();
}

// Linux XP2 RVA 0x2d80d60
GameCore::UnitCommandTypes FormArmy::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::FORM_ARMY);
}

// Linux XP2 RVA 0x2d80d80
FormArmy::FormArmy() {
    m_uiCommandTypeHash = Types::FORM_ARMY;
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

bool FormArmy::MakeRequests(const GameCore::Player::UnitID& unitId, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::FORM_ARMY);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsUnitID(unitId);
    return true;
}

} // namespace GameCore::Unit::Commands
