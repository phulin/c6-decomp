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
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/LayeredPlotCoord.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/UnitActivityTypes.hpp"
#include "Platform/Memory.hpp"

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
    if (pkUnit->GetDomain() == GameCore::DomainTypes::DOMAIN_AIR ||
        pkUnit->GetDefinition()->IsMakeTradeRoute() ||
        pkUnit->GetDefinition()->IsSpy())
        return false;

    GameCore::Context::Globals::GetTags();
    const auto* pDefinition = pkUnit->GetDefinition();
    if (pDefinition && GameCore::Context::Globals::GetTags()->HasTag(
                           pkUnit->GetDefinition()->GetTypeHash(),
                           "CLASS_RELIGIOUS_ALL"))
        return false;

    bool canStart = false;
    if (pkResults) {
        using ComponentVector = eastl::vector<
            GameCore::Player::ComponentID,
            eastl::fixed_vector_allocator<8, 32, 8, 0, true, eastl::allocator>>;
        eastl::fixed_vector<GameCore::Player::ComponentID, 32, true, eastl::allocator>
            candidates;
        GameCore::Context::Globals::GetMap();
        const auto& location = pkUnit->GetLocation();
        const auto& units = GameCore::Context::Globals::GetMap()->GetUnits().GetUnits(
            location, pkUnit->GetLocationLayer());
        const auto owner = pkUnit->GetOwner();
        const auto* pFormation = pkUnit->GetFormation();
        if (pFormation) {
            auto it = units.begin();
            if (it != units.end()) {
                while (true) {
                    const auto unitID = pkUnit->GetComponentID();
                    if (unitID != *it && it->GetOwner() == owner &&
                        pFormation->CanAddUnit(it->GetID()))
                        static_cast<ComponentVector&>(candidates).push_back(*it);
                    ++it;
                    if (it == units.end()) break;
                }
            }
        }
        pkResults->SetVariant<GameCore::Player::ComponentID>(
            0x1525901cu, &candidates.front(), candidates.size(),
            static_cast<Data::VariantValueType>(0x401), 0x1000000u);
        canStart = candidates.size() != 0;
    } else {
        const auto unitID = GetParameters(kRequest.pkParameters)->AsUnitID();
        if (unitID.IsValid()) {
            const auto* pOther = GameCore::Unit::CManager::GetUnit(unitID);
            if (pOther && pOther->GetFormation()) {
                canStart = true;
                if (!pOther->GetFormation()->CanAddUnit(pkUnit->GetID()))
                    canStart = false;
            }
        } else {
            using IDType = GameCore::IDType;
            IDType formationID = static_cast<IDType>(-1);
            const auto& units = GameCore::Context::Globals::GetMap()->GetUnits().GetUnits(
                pkUnit->GetLayeredLocation());
            auto it = units.begin();
            const auto end = units.end();
            while (it != end) {
                const auto unitID = *it;
                if (unitID.GetOwner() == pkUnit->GetOwner() &&
                    unitID.GetID() != pkUnit->GetID()) {
                    const auto* pOther = GameCore::Unit::CManager::GetUnit(unitID);
                    const auto otherFormationID = pOther->GetFormation()->GetID();
                    if (formationID != static_cast<IDType>(-1) &&
                        otherFormationID != formationID)
                        return false;
                    const auto* pFormation = pOther->GetFormation();
                    const bool canAdd = pFormation->CanAddUnit(pkUnit->GetID());
                    formationID = otherFormationID;
                    if (!canAdd) return false;
                }
                ++it;
            }
            canStart = true;
            if (formationID == static_cast<IDType>(-1)) canStart = false;
        }
    }
    return canStart;
}

// Linux XP2 RVA 0x2d82d90
void EnterFormation::Start(GameCore::Unit::Instance* pkUnit,
                           const Command& kCommand) {
    const auto unitID = GetParameters(kCommand.pkParameters)->AsUnitID();
    GameCore::Unit::Instance* pOther;
    if (unitID.IsValid()) {
        pOther = GameCore::Unit::CManager::EditUnit(unitID);
        if (pOther->GetFormation()->GetUnitCount() >= 2) goto addToOther;
        pkUnit->EditFormation()->AddUnit(pOther->GetID());
        goto addComplete;
addToOther:
        pOther->EditFormation()->AddUnit(pkUnit->GetID());
addComplete:
        goto unitStart;
    } else {
        const auto& units = GameCore::Context::Globals::GetMap()->GetUnits().GetUnits(
            pkUnit->GetLayeredLocation());
        auto it = units.begin();
        const auto end = units.end();
        while (it != end) {
            const auto unitID = *it;
            if (unitID.GetOwner() == pkUnit->GetOwner() &&
                unitID.GetID() != pkUnit->GetID()) {
                pOther = GameCore::Unit::CManager::EditUnit(unitID);
                pOther->EditFormation()->AddUnit(pkUnit->GetID());
                goto unitStart;
            }
            ++it;
        }
        goto baseStart;
    }
unitStart:
    GameCore::Unit::Operations::Manager::Edit().Clear(pkUnit);
    GameCore::Unit::Operations::Manager::Edit().SetActivityType(
        pkUnit, GameCore::UnitActivityTypes::ACTIVITY_AWAKE);
    GameCore::Unit::Operations::Manager::Edit().Clear(pOther);
    GameCore::Unit::Operations::Manager::Edit().SetActivityType(
        pOther, GameCore::UnitActivityTypes::ACTIVITY_AWAKE);
baseStart:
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
