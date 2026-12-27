#include "GameCore/Unit/Commands/EnterFormation.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/SharedParameters/SingleUnit.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/ComponentIDNotEqual.inl"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/LayeredPlotCoord.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/FormationAccess.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/UnitActivityTypes.hpp"
#include "Platform/Memory.hpp"
#include "Types/Vector.inl"
#include "au/GameCore/Unit/Commands/EnterFormation.cpp.h"

#include <EASTL/fixed_vector.h>

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d828b0
void EnterFormation::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d82930
EnterFormation* EnterFormation::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Formation.cpp",
        25, 51, 0) EnterFormation();
}

// Linux XP2 RVA 0x2d82990
EnterFormation::EnterFormation() {
    m_uiCommandTypeHash = Types::ENTER_FORMATION;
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
        if (pOther->GetFormation()->GetUnitCount() >= 2) {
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
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Formation.cpp",
        217, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d82970
GameCore::UnitCommandTypes EnterFormation::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::ENTER_FORMATION);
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

// Linux XP2 RVA 0x2d833d0
EnterFormation::ClassParameters* EnterFormation::EditParameters(SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters*>(pkParameters.get());
}

// Linux XP2 RVA 0x2d833c0
const EnterFormation::ClassParameters* EnterFormation::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}

} // namespace GameCore::Unit::Commands
