#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetDenounced.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Denounce.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(XP2\Common\Diplomacy_Action_SetDenounced.cpp)", "XP2/Common/Diplomacy_Action_SetDenounced.cpp");

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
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
#include "CivTech/Libs/String/Common/String_Base.h"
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

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290f080
void SetDenounced::Process() {
    GameCore::Player::Instance & from =
        GameCore::Context::Globals::EditPlayer(GetFromPlayer());
    GameCore::Player::Instance & to =
        GameCore::Context::Globals::EditPlayer(GetToPlayer());

    if (from.GetID() == to.GetID())
        return;

    const bool state = m_bState;
    GameCore::Player::Diplomacy & diplomacy = from.EditDiplomacy();
    const GameCore::PlayerTypes toID = to.GetID();
    if (state) {
        diplomacy.SetHasDenounced(toID, true);
        if (to.IsHuman() && ShowUI())
            GameCore::Diplomacy::Manager::RequestSession(
                GameCore::Diplomacy::Statement::Denounce::Create(
                    from.GetID(), to.GetID(), &GetAiState()));
    } else {
        diplomacy.SetHasDenounced(toID, false);
    }
}

// Linux XP2 RVA 0x290f160
bool SetDenounced::IsValid() const {
    const GameCore::Player::Instance * from =
        GameCore::Player::Manager::Get().GetValidPlayer(GetFromPlayer());
    const GameCore::Player::Instance * to =
        GameCore::Player::Manager::Get().GetValidPlayer(GetToPlayer());
    if (!from || !to)
        return false;
    if (from->GetID() == to->GetID())
        return false;
    if (m_bState) return from->GetDiplomacy().IsDiplomaticActionValid(
        GameCore::AI::DiplomaticActions::DIPLOACTION_DENOUNCE, to->GetID(),
        false, false, false, nullptr, true);
    return true;
}

// Linux XP2 RVA 0x290f220
GameCore::Diplomacy::Action::Instance * SetDenounced::Create(
    GameCore::Diplomacy::Action::Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        kSourceFile,
        95, 51, 0) SetDenounced(eStatementTypeID);
}

// Linux XP2 RVA 0x290f290
SetDenounced * SetDenounced::Create(
    GameCore::PlayerTypes from, GameCore::PlayerTypes to, bool state,
    const GameCore::Diplomacy::AI::AiStateInformation * info) {
    SetDenounced * action = new (Platform::GetMemBlockType(),
        kSourceFile,
        103, 51, 0) SetDenounced(Types::Type::DENOUNCE);
    action->SetFromPlayer(from);
    action->SetToPlayer(to);
    if (info)
        action->SetAiState(*info);
    action->m_bState = state;
    return action;
}

// Linux XP2 RVA 0x290f350
void SetDenounced::Register() {
    Manager::RegisterName("DENOUNCE");
    Manager::Register(Types::Type::DENOUNCE, &SetDenounced::Create);
}

// Linux XP2 RVA 0x290f010
void SetDenounced::ToVariants(::Data::TypedVariantMap & fields) const {
    Instance::ToVariants(fields);
    fields.SetVariant(0x0a653b30u, m_bState);
}

// Linux XP2 RVA 0x290f040
void SetDenounced::FromVariants(const ::Data::TypedVariantMap & fields) {
    Instance::FromVariants(fields);
    if (const auto* state = fields.FindVariant(0x0a653b30u))
        m_bState = static_cast<bool>(*state);
}

// Linux XP2 RVA 0x290eff0
SetDenounced::SetDenounced(Types::Type eType)
    : Instance(eType), m_bState(false) {}

} // namespace GameCore::Diplomacy::Action
