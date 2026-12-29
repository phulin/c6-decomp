#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_RenewAlliance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_RenewAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(XP2\Common\Diplomacy_Action_RenewAlliance.cpp)", "XP2/Common/Diplomacy_Action_RenewAlliance.cpp");

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290e4e0
void RenewAlliance::Process() {
    GameCore::Player::Instance& from =
        GameCore::Context::Globals::GetPlayer(GetFromPlayer());
    GameCore::Player::Instance& to =
        GameCore::Context::Globals::GetPlayer(GetToPlayer());

    if (from.GetID() == to.GetID() || !m_bState)
        return;

    GameCore::Diplomacy::Deal::ProposalAction result;
    if (to.IsHuman() && ShowUI()) {
        GameCore::Diplomacy::Manager::RequestSession(
            GameCore::Diplomacy::Statement::RenewAlliance::Create(
                from.GetID(), to.GetID()));
        return;
    }

    if (!to.IsHuman()) {
        result = to.GetDiplomaticAI().ProcessAction(*this, from.GetID());
        if (result != GameCore::Diplomacy::Deal::ProposalAction::ACCEPTED)
            goto process_result;
    }

    from.EditDiplomacy().RenewAlliance(to.GetID());
    result = GameCore::Diplomacy::Deal::ProposalAction::ACCEPTED;

process_result:
    if (!from.IsHuman())
        from.GetDiplomaticAI().ProcessActionResult(*this, to.GetID(), result);
}

// Linux XP2 RVA 0x290e610
bool RenewAlliance::IsValid() const {
    const GameCore::Player::Instance* from =
        GameCore::Player::Manager::Get().GetValidPlayer(GetFromPlayer());
    const GameCore::Player::Instance* to =
        GameCore::Player::Manager::Get().GetValidPlayer(GetToPlayer());
    if (!from || !to)
        return false;
    if (from->GetID() == to->GetID())
        return false;
    if (m_bState) {
        const GameCore::AllianceTypes allianceType =
            GameCore::Game::DiplomaticRelations::Get().GetAllianceType(
                from->GetID(), to->GetID());
        if (allianceType == static_cast<GameCore::AllianceTypes>(-1))
            return false;

        const GameCore::Definition::Alliance* alliance =
            GameCore::Definitions::GetAllianceDefinitions().At(
                static_cast<uint32>(allianceType));
        if (!alliance)
            return false;

        const auto& actions = alliance->GetActionCollection();
        auto action = actions.begin();
        const auto end = actions.end();
        while (action != end) {
            const GameCore::Definition::DiplomaticAction* definition = *action;
            if (definition) {
                const auto actionIndex = definition->GetCollectionIndex();
                const auto& diplomacy = from->GetDiplomacy();
                return diplomacy.IsDiplomaticActionValid(
                    static_cast<GameCore::AI::DiplomaticActions>(actionIndex),
                    to->GetID(), false, false, false, nullptr, true);
            }
            ++action;
        }
        return false;
    }
    return true;
}

// Linux XP2 RVA 0x290e770
Instance* RenewAlliance::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        kSourceFile,
        128, 51, 0) RenewAlliance(eStatementTypeID);
}

// Linux XP2 RVA 0x290e7e0
RenewAlliance* RenewAlliance::Create(PlayerTypes eFromPlayer,
                                     PlayerTypes eToPlayer, bool bState) {
    auto* action = new (Platform::GetMemBlockType(),
        kSourceFile,
        136, 51, 0) RenewAlliance(Types::Type::RENEW_ALLIANCE);
    action->SetFromPlayer(eFromPlayer);
    action->SetToPlayer(eToPlayer);
    action->m_bState = bState;
    return action;
}

// Linux XP2 RVA 0x290e880
void RenewAlliance::Register() {
    Manager::RegisterName("RENEW_ALLIANCE");
    Manager::Register(Types::Type::RENEW_ALLIANCE, &RenewAlliance::Create);
}

// Linux XP2 RVA 0x290e470
void RenewAlliance::ToVariants(::Data::TypedVariantMap & fields) const {
    Instance::ToVariants(fields);
    fields.SetVariant(0x0a653b30u, m_bState);
}

// Linux XP2 RVA 0x290e4a0
void RenewAlliance::FromVariants(const ::Data::TypedVariantMap & fields) {
    Instance::FromVariants(fields);
    if (const auto* state = fields.FindVariant(0x0a653b30u))
        m_bState = static_cast<bool>(*state);
}

// Linux XP2 RVA 0x290e450
RenewAlliance::RenewAlliance(Types::Type eType)
    : Instance(eType), m_bState(false) {}

} // namespace GameCore::Diplomacy::Action
