#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetDelegation.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Delegation.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(XP2\Common\Diplomacy_Action_SetDelegation.cpp)", "XP2/Common/Diplomacy_Action_SetDelegation.cpp");

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290eb20
void SetDelegation::ToVariants(::Data::TypedVariantMap & fields) const {
    Instance::ToVariants(fields);
    fields.SetVariant(0x0a653b30u, m_bState);
}

// Linux XP2 RVA 0x290eb50
void SetDelegation::FromVariants(const ::Data::TypedVariantMap & fields) {
    Instance::FromVariants(fields);
    if (const auto * state = fields.FindVariant(0x0a653b30u))
        m_bState = static_cast<bool>(*state);
}

// Linux XP2 RVA 0x290eb90
void SetDelegation::Process() {
    GameCore::Player::Instance & from =
        GameCore::Context::Globals::GetPlayer(GetFromPlayer());
    GameCore::Player::Instance & to =
        GameCore::Context::Globals::GetPlayer(GetToPlayer());

    if (from.GetID() != to.GetID()) {
        if (m_bState) {
            if (to.IsHuman() && ShowUI()) {
                GameCore::Diplomacy::Manager::RequestSession(
                    GameCore::Diplomacy::Statement::Delegation::Create(
                        from.GetID(), to.GetID()));
            } else {
                auto result = GameCore::Diplomacy::Deal::ProposalAction::ACCEPTED;
                if (!to.IsHuman()) {
                    result = to.GetDiplomaticAI().ProcessAction(*this, from.GetID());
                }
                if (result == GameCore::Diplomacy::Deal::ProposalAction::ACCEPTED) {
                    int cost = GameCore::Rules::Economic::Get().GetDiplomaticActionCost(
                        GameCore::Utilities::MakeHash("DIPLOACTION_DIPLOMATIC_DELEGATION"));
                    if (from.GetTreasury().GetGoldBalance() >= GameCore::FixedPoint(cost)) {
                        from.EditTreasury().ChangeGoldBalance(GameCore::FixedPoint(-cost));
                        from.EditDiplomacy().SetHasDelegationAt(to.GetID(), true);
                        from.EditDiplomacy().RecheckVisibilityOn(to.GetID());
                        to.EditTreasury().ChangeGoldBalance(GameCore::FixedPoint(cost));
                    }
                }

                if (!from.IsHuman())
                    from.GetDiplomaticAI().ProcessActionResult(*this, to.GetID(), result);
            }
        } else {
            from.EditDiplomacy().SetHasDelegationAt(to.GetID(), false);
            from.EditDiplomacy().RecheckVisibilityOn(to.GetID());
        }
    }
}

// Linux XP2 RVA 0x290edf0
bool SetDelegation::IsValid() const {
    const auto * pkFromPlayer = GameCore::Player::Manager::Get().GetValidPlayer(GetFromPlayer());
    const auto * pkToPlayer = GameCore::Player::Manager::Get().GetValidPlayer(GetToPlayer());
    if (pkFromPlayer && pkToPlayer && pkFromPlayer->GetID() != pkToPlayer->GetID()) {
        if (m_bState) {
            const bool bResult = !pkFromPlayer->GetDiplomacy().IsAtWarWith(pkToPlayer->GetID());
            return bResult;
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x290eea0
Instance * SetDelegation::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        kSourceFile,
        124, 51, 0) SetDelegation(eStatementTypeID);
}

// Linux XP2 RVA 0x290ef10
SetDelegation * SetDelegation::Create(PlayerTypes eFromPlayer,
                                      PlayerTypes eToPlayer, bool bState) {
    SetDelegation * action = new (Platform::GetMemBlockType(),
        kSourceFile,
        132, 51, 0) SetDelegation(Types::Type::SET_DELEGATION);
    action->SetFromPlayer(eFromPlayer);
    action->SetToPlayer(eToPlayer);
    action->m_bState = bState;
    return action;
}

// Linux XP2 RVA 0x290efb0
void SetDelegation::Register() {
    Manager::RegisterName("SET_DELEGATION");
    Manager::Register(Types::Type::SET_DELEGATION, &SetDelegation::Create);
}

// Linux XP2 RVA 0x290eb00
SetDelegation::SetDelegation(Types::Type eType)
    : Instance(eType), m_bState(false) {}

} // namespace GameCore::Diplomacy::Action
