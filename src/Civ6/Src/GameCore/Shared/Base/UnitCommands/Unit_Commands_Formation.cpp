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
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameCore/Unit/Commands/EnterFormation.cpp.h"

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
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/ExitFormation.cpp.h"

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

} // namespace GameCore::Unit::Commands
