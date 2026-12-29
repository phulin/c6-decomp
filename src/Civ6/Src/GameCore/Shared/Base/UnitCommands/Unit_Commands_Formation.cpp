#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Formation.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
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
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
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
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

#include <EASTL/fixed_vector.h>

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d828b0
void EnterFormation::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d829b0
bool EnterFormation::CanStart(const GameCore::Unit::Instance* pkUnit,
                              const Command& kRequest,
                              bool,
                              ResultsType* pkResults) {
    if (pkUnit->GetDomain() == GameCore::DomainTypes::DOMAIN_AIR) return false;
    if (pkUnit->GetDefinition()->IsMakeTradeRoute()) return false;
    if (pkUnit->GetDefinition()->IsSpy())
        return false;

    GameCore::Context::Globals::GetTags();
    if (pkUnit->GetDefinition() &&
        GameCore::Context::Globals::GetTags()->HasTag(
            pkUnit->GetDefinition()->GetTypeHash(), "CLASS_RELIGIOUS_ALL"))
        return false;

    if (pkResults) {
        using ComponentVector = eastl::vector<
            GameCore::Player::ComponentID,
            eastl::fixed_vector_allocator<8, 32, 8, 0, true, eastl::allocator>>;
        eastl::fixed_vector<GameCore::Player::ComponentID, 32, true, eastl::allocator>
            candidates;
        GameCore::Context::Globals::GetMap();
        const auto& kLocation = pkUnit->GetLocation();
        const auto& plotUnits = GameCore::Context::Globals::GetMap()->GetUnits().GetUnits(
            kLocation, pkUnit->GetLocationLayer());
        const GameCore::PlayerTypes ePlayer = pkUnit->GetOwner();
        const auto* pkFormation = pkUnit->GetFormation();
        if (!pkFormation) return false;

        for (auto itr = plotUnits.begin(); itr != plotUnits.end(); ++itr) {
            if (pkUnit->GetComponentID() != *itr) {
                if (itr->GetOwner() == ePlayer) {
                    if (pkFormation->CanAddUnit(itr->GetID()))
                        static_cast<ComponentVector&>(candidates).push_back(*itr);
                }
            }
        }
        pkResults->SetVariant<GameCore::Player::ComponentID>(
            0x1525901cu, &candidates.front(), candidates.size(),
            static_cast<Data::VariantValueType>(0x401), 0x1000000u);
        return candidates.size() != 0;
    } else {
        auto unitID = GetParameters(kRequest.pkParameters)->AsUnitID();
        if (unitID.IsValid()) {
            const auto* pOther = GameCore::Unit::CManager::GetUnit(unitID);
            if (pOther && pOther->GetFormation() &&
                pOther->GetFormation()->CanAddUnit(pkUnit->GetID()))
                return true;
        } else {
            using IDType = GameCore::IDType;
            const auto* map = GameCore::Context::Globals::GetMap();
            const auto& plotUnits = map->GetUnits().GetUnits(pkUnit->GetLayeredLocation());
            IDType formationID = static_cast<IDType>(-1);
            for (const auto unitID : plotUnits) {
                if (unitID.GetOwner() == pkUnit->GetOwner() &&
                    unitID.GetID() != pkUnit->GetID()) {
                    const auto* pOther = GameCore::Unit::CManager::GetUnit(unitID);
                    const auto otherFormationID = pOther->GetFormation()->GetID();
                    if ((formationID != static_cast<IDType>(-1) &&
                         otherFormationID != formationID) ||
                        !pOther->GetFormation()->CanAddUnit(pkUnit->GetID()))
                        return false;
                    formationID = otherFormationID;
                }
            }
            if (formationID != static_cast<IDType>(-1)) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2d82d90
void EnterFormation::Start(GameCore::Unit::Instance* pkUnit,
                           const Command& kCommand) {
    const auto unitID = GetParameters(kCommand.pkParameters)->AsUnitID();
    if (unitID.IsValid()) {
        auto* pOther = GameCore::Unit::CManager::EditUnit(unitID);
        if (pOther->GetFormation()->GetUnitCount() > 1) {
            pOther->EditFormation()->AddUnit(pkUnit->GetID());
        } else {
            pkUnit->EditFormation()->AddUnit(pOther->GetID());
        }
        GameCore::Unit::Operations::Manager::Edit().Clear(pkUnit);
        GameCore::Unit::Operations::Manager::Edit().SetActivityType(
            pkUnit, GameCore::UnitActivityTypes::ACTIVITY_AWAKE);
        GameCore::Unit::Operations::Manager::Edit().Clear(pOther);
        GameCore::Unit::Operations::Manager::Edit().SetActivityType(
            pOther, GameCore::UnitActivityTypes::ACTIVITY_AWAKE);
    } else {
        const auto* map = GameCore::Context::Globals::GetMap();
        const auto& plotUnits = map->GetUnits().GetUnits(pkUnit->GetLayeredLocation());
        for (const auto unitID : plotUnits) {
            if (unitID.GetOwner() == pkUnit->GetOwner() &&
                unitID.GetID() != pkUnit->GetID()) {
                auto* pOther = GameCore::Unit::CManager::EditUnit(unitID);
                pOther->EditFormation()->AddUnit(pkUnit->GetID());
                GameCore::Unit::Operations::Manager::Edit().Clear(pkUnit);
                GameCore::Unit::Operations::Manager::Edit().SetActivityType(
                    pkUnit, GameCore::UnitActivityTypes::ACTIVITY_AWAKE);
                GameCore::Unit::Operations::Manager::Edit().Clear(pOther);
                GameCore::Unit::Operations::Manager::Edit().SetActivityType(
                    pOther, GameCore::UnitActivityTypes::ACTIVITY_AWAKE);
                break;
            }
        }
    }
    BaseHandler::Start(pkUnit, kCommand);
}

// Linux XP2 RVA 0x2d830d0
SharedParameters::InstanceRef EnterFormation::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_Formation.cpp"),
        217, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d82f90
bool EnterFormation::MakeRequests(const GameCore::Player::UnitID& unitId, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::ENTER_FORMATION);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsUnitID(unitId);
    return true;
}

// Linux XP2 RVA 0x2d83030
bool EnterFormation::MakeRequests(const GameCore::PlayerTypes playerId, GameCore::IDType unitId, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::ENTER_FORMATION);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsUnitID(playerId, unitId);
    return true;
}

} // namespace GameCore::Unit::Commands

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Formations.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d83160
void ExitFormation::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d83260
bool ExitFormation::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest, bool bIsExclusionTest, ResultsType* pkResults) {
    if (pkUnit->GetFormation()) {
        if (pkUnit->GetFormation()->GetUnitCount() > 1) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d83290
void ExitFormation::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    pkUnit->EditFormation()->RemoveUnit(pkUnit->GetID());
    GameCore::Context::Globals::EditPlayer(pkUnit->GetOwner()).EditFormations().Create(pkUnit->GetID());
    GameCore::Unit::Placement::Set(pkUnit, pkUnit->GetLocation(), 1, 0);
    BaseHandler::Start(pkUnit, kCommand);
}

// Linux XP2 RVA 0x2d83320
bool ExitFormation::MakeRequests(Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::EXIT_FORMATION);
    request->pkParameters = {};
    return true;
}

// Linux XP2 RVA 0x2d82930
EnterFormation* EnterFormation::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_Formation.cpp"),
        25, 51, 0) EnterFormation();
}

// Linux XP2 RVA 0x2d82970
GameCore::UnitCommandTypes EnterFormation::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::ENTER_FORMATION);
}

// Linux XP2 RVA 0x2d82990
EnterFormation::EnterFormation() {
    m_uiCommandTypeHash = Types::ENTER_FORMATION;
}

// Linux XP2 RVA 0x2d831e0
ExitFormation* ExitFormation::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_Formation.cpp"),
        224, 51, 0) ExitFormation();
}

// Linux XP2 RVA 0x2d83220
GameCore::UnitCommandTypes ExitFormation::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::EXIT_FORMATION);
}

// Linux XP2 RVA 0x2d83240
ExitFormation::ExitFormation() {
    m_uiCommandTypeHash = Types::EXIT_FORMATION;
}

} // namespace GameCore::Unit::Commands
