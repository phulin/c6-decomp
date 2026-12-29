#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetFriend.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantModifierType.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValueType.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_DeclareFriend.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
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
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290f820
void SetFriend::ToVariants(::Data::TypedVariantMap& fields) const {
    Instance::ToVariants(fields);
    fields.SetVariant(0x0a653b30u, m_bState);
    fields.SetVariant(0xff452b8eu, m_bStopAsking);
}

// Linux XP2 RVA 0x290f870
void SetFriend::FromVariants(const ::Data::TypedVariantMap& fields) {
    Instance::FromVariants(fields);
    if (const auto* state = fields.FindVariant(0x0a653b30u))
        m_bState = static_cast<bool>(*state);
    if (const auto* stopAsking = fields.FindVariant(0xff452b8eu))
        m_bStopAsking = static_cast<bool>(*stopAsking);
}

// Linux XP2 RVA 0x290f8d0
void SetFriend::Process() {
    GameCore::Player::Instance& from =
        GameCore::Context::Globals::GetPlayer(GetFromPlayer());
    GameCore::Player::Instance& to =
        GameCore::Context::Globals::GetPlayer(GetToPlayer());

    if (from.GetID() == to.GetID())
        return;

    if (m_bState) {
        if (to.IsHuman() && ShowUI()) {
            GameCore::Diplomacy::Manager::RequestSession(
                GameCore::Diplomacy::Statement::DeclareFriend::Create(
                    from.GetID(), to.GetID()));
            return;
        }

        GameCore::Diplomacy::Deal::ProposalAction result =
            m_bStopAsking
                ? GameCore::Diplomacy::Deal::ProposalAction::REJECTED_PERMANENT
                : GameCore::Diplomacy::Deal::ProposalAction::ACCEPTED;
        if (!to.IsHuman())
            result = to.GetDiplomaticAI().ProcessAction(*this, from.GetID());
        if (result == GameCore::Diplomacy::Deal::ProposalAction::ACCEPTED) {
            from.EditDiplomacy().SetHasDeclaredFriendship(to.GetID(), true);
            to.EditDiplomacy().SetHasDeclaredFriendship(from.GetID(), true);
        }

        if (!from.IsHuman())
            from.GetDiplomaticAI().ProcessActionResult(*this, to.GetID(), result);
        return;
    }

    from.EditDiplomacy().SetHasDeclaredFriendship(to.GetID(), false);
    to.EditDiplomacy().SetHasDeclaredFriendship(from.GetID(), false);
}

// Linux XP2 RVA 0x290fa70
bool SetFriend::IsValid() const {
    const GameCore::Player::Instance* from =
        GameCore::Player::Manager::Get().GetValidPlayer(GetFromPlayer());
    const GameCore::Player::Instance* to =
        GameCore::Player::Manager::Get().GetValidPlayer(GetToPlayer());
    if (!from || !to)
        return false;
    if (from->GetID() == to->GetID())
        return false;
    if (m_bState) return from->GetDiplomacy().IsDiplomaticActionValid(
        GameCore::AI::DiplomaticActions::DIPLOACTION_DECLARE_FRIENDSHIP,
        to->GetID(), false, false, false, nullptr, true);
    return true;
}

// Linux XP2 RVA 0x290fb30
Instance* SetFriend::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Action_SetFriend.cpp"),
        118, 51, 0) SetFriend(eStatementTypeID);
}

// Linux XP2 RVA 0x290fc50
void SetFriend::Register() {
    Manager::RegisterName("DECLARE_FRIEND");
    Manager::Register(Types::Type::DECLARE_FRIEND, &SetFriend::Create);
    auto& manager = GetVariantManager();
    manager.RegisterKey("StopAsking", ::Data::VariantValueType::dvt_Int32, ::Data::VariantModifierType::dvt_NoModifiers);
}

// Linux XP2 RVA 0x290f800
SetFriend::SetFriend(Types::Type eType)
    : Instance(eType), m_bState(false), m_bStopAsking(false) {}

} // namespace GameCore::Diplomacy::Action

namespace GameCore::Diplomacy::Action {

SetFriend* SetFriend::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer,
                             bool bState, bool bStopAsking) {
    SetFriend* action = new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Action_SetFriend.cpp"),
        126, 51, 0) SetFriend(Types::Type::DECLARE_FRIEND);
    action->SetFromPlayer(eFromPlayer);
    action->SetToPlayer(eToPlayer);
    action->m_bState = bState;
    action->m_bStopAsking = bStopAsking;
    return action;
}

} // namespace GameCore::Diplomacy::Action
