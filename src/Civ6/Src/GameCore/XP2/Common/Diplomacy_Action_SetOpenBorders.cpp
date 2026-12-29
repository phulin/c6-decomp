#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetOpenBorders.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_OpenBorders.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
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
#include "Reconstruction/inc/String/Base.hpp"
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
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290fd40
void SetOpenBorders::Process() {
    GameCore::Player::Instance & from =
        GameCore::Context::Globals::GetPlayer(GetFromPlayer());
    GameCore::Player::Instance & to =
        GameCore::Context::Globals::GetPlayer(GetToPlayer());

    if (from.GetID() == to.GetID())
        return;

    if (m_bState) {
        if (to.IsHuman() && ShowUI()) {
            GameCore::Diplomacy::Manager::RequestSession(
                GameCore::Diplomacy::Statement::OpenBorders::Create(
                    from.GetID(), to.GetID()));
            return;
        }

        auto result = Deal::ProposalAction::ACCEPTED;
        if (!to.IsHuman()) result = to.GetDiplomaticAI().ProcessAction(*this, from.GetID());
        if (result == Deal::ProposalAction::ACCEPTED) {
            const int cost = GameCore::Rules::Economic::Get().GetDiplomaticActionCost(
                GameCore::Utilities::MakeHash("DIPLOACTION_OPEN_BORDERS"));
            if (from.GetTreasury().GetGoldBalance() >= GameCore::FixedPoint(cost)) {
                from.EditTreasury().ChangeGoldBalance(GameCore::FixedPoint(-cost));
                from.EditDiplomacy().SetHasOpenBordersFrom(to.GetID(), true);
                to.EditTreasury().ChangeGoldBalance(GameCore::FixedPoint(cost));
            }
        }

        if (!from.IsHuman())
            from.GetDiplomaticAI().ProcessActionResult(*this, to.GetID(), result);
        return;
    }

    from.EditDiplomacy().SetHasOpenBordersFrom(to.GetID(), false);
}

// Linux XP2 RVA 0x290ff50
bool SetOpenBorders::IsValid() const {
    const GameCore::Player::Instance * from =
        GameCore::Player::Manager::Get().GetValidPlayer(GetFromPlayer());
    const GameCore::Player::Instance * to =
        GameCore::Player::Manager::Get().GetValidPlayer(GetToPlayer());
    if (!from || !to)
        return false;
    if (from->GetID() == to->GetID())
        return false;
    return m_bState ? !from->GetDiplomacy().IsAtWarWith(to->GetID()) : true;
}

// Linux XP2 RVA 0x2910000
Instance * SetOpenBorders::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Action_SetOpenBorders.cpp"),
        121, 51, 0) SetOpenBorders(eStatementTypeID);
}

// Linux XP2 RVA 0x2910070
SetOpenBorders * SetOpenBorders::Create(PlayerTypes eFromPlayer,
                                        PlayerTypes eToPlayer, bool bState) {
    SetOpenBorders * action = new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Action_SetOpenBorders.cpp"),
        129, 51, 0) SetOpenBorders(Types::Type::SET_OPEN_BORDERS);
    action->SetFromPlayer(eFromPlayer);
    action->SetToPlayer(eToPlayer);
    action->m_bState = bState;
    return action;
}

// Linux XP2 RVA 0x2910110
void SetOpenBorders::Register() {
    Manager::RegisterName("SET_OPEN_BORDERS");
    Manager::Register(Types::Type::SET_OPEN_BORDERS, &SetOpenBorders::Create);
}

// Linux XP2 RVA 0x290fcd0
void SetOpenBorders::ToVariants(::Data::TypedVariantMap & fields) const {
    Instance::ToVariants(fields);
    fields.SetVariant(0x0a653b30u, m_bState);
}

// Linux XP2 RVA 0x290fd00
void SetOpenBorders::FromVariants(const ::Data::TypedVariantMap & fields) {
    Instance::FromVariants(fields);
    if (const auto* state = fields.FindVariant(0x0a653b30u))
        m_bState = static_cast<bool>(*state);
}

// Linux XP2 RVA 0x290fcb0
SetOpenBorders::SetOpenBorders(Types::Type eType)
    : Instance(eType), m_bState(false) {}

} // namespace GameCore::Diplomacy::Action
