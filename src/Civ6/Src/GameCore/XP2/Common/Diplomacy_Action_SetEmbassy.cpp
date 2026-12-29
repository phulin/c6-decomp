#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetEmbassy.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Embassy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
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

// Linux XP2 RVA 0x290f6a0
bool SetEmbassy::IsValid() const { return true; }

// Linux XP2 RVA 0x290f440
void SetEmbassy::Process() {
    GameCore::Player::Instance & from =
        GameCore::Context::Globals::GetPlayer(GetFromPlayer());
    GameCore::Player::Instance & to =
        GameCore::Context::Globals::GetPlayer(GetToPlayer());

    if (from.GetID() != to.GetID()) {
        if (m_bState) {
            if (to.IsHuman() && ShowUI()) {
                GameCore::Diplomacy::Manager::RequestSession(
                    GameCore::Diplomacy::Statement::Embassy::Create(from.GetID(),
                                                                     to.GetID()));
            } else {
                auto result = GameCore::Diplomacy::Deal::ProposalAction::ACCEPTED;
                if (!to.IsHuman()) {
                    result = to.GetDiplomaticAI().ProcessAction(*this, from.GetID());
                }
                if (result == GameCore::Diplomacy::Deal::ProposalAction::ACCEPTED) {
                    int cost = GameCore::Rules::Economic::Get().GetDiplomaticActionCost(
                        GameCore::Utilities::MakeHash("DIPLOACTION_RESIDENT_EMBASSY"));
                    if (from.GetTreasury().GetGoldBalance() >= GameCore::FixedPoint(cost)) {
                        from.EditTreasury().ChangeGoldBalance(GameCore::FixedPoint(-cost));
                        from.EditDiplomacy().SetHasEmbassyAt(to.GetID(), true);
                        from.EditDiplomacy().RecheckVisibilityOn(to.GetID());
                        to.EditTreasury().ChangeGoldBalance(GameCore::FixedPoint(cost));
                    }
                }

                if (!from.IsHuman())
                    from.GetDiplomaticAI().ProcessActionResult(*this, to.GetID(), result);
            }
        } else {
            from.EditDiplomacy().SetHasEmbassyAt(to.GetID(), false);
            from.EditDiplomacy().RecheckVisibilityOn(to.GetID());
        }
    }
}

// Linux XP2 RVA 0x290f6b0
Instance * SetEmbassy::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Action_SetEmbassy.cpp"),
        111, 51, 0) SetEmbassy(eStatementTypeID);
}

// Linux XP2 RVA 0x290f720
SetEmbassy * SetEmbassy::Create(PlayerTypes eFromPlayer,
                                PlayerTypes eToPlayer, bool bState) {
    SetEmbassy * action = new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Action_SetEmbassy.cpp"),
        119, 51, 0) SetEmbassy(Types::Type::SET_EMBASSY);
    action->SetFromPlayer(eFromPlayer);
    action->SetToPlayer(eToPlayer);
    action->m_bState = bState;
    return action;
}

// Linux XP2 RVA 0x290f7c0
void SetEmbassy::Register() {
    Manager::RegisterName("SET_EMBASSY");
    Manager::Register(Types::Type::SET_EMBASSY, &SetEmbassy::Create);
}

// Linux XP2 RVA 0x290f3d0
void SetEmbassy::ToVariants(::Data::TypedVariantMap & fields) const {
    Instance::ToVariants(fields);
    fields.SetVariant(0x0a653b30u, m_bState);
}

// Linux XP2 RVA 0x290f400
void SetEmbassy::FromVariants(const ::Data::TypedVariantMap & fields) {
    Instance::FromVariants(fields);
    if (const auto* state = fields.FindVariant(0x0a653b30u))
        m_bState = static_cast<bool>(*state);
}

// Linux XP2 RVA 0x290f3b0
SetEmbassy::SetEmbassy(Types::Type eType)
    : Instance(eType), m_bState(false) {}

} // namespace GameCore::Diplomacy::Action
