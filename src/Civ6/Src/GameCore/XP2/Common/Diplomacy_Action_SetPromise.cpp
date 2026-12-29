#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetPromise.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantModifierType.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValueType.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Diplomacy/Action/SetPromise.cpp.h"

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x29103a0
bool SetPromise::IsValid() const { return true; }

// Linux XP2 RVA 0x29103b0
bool SetPromise::TestProcess(::Data::TypedVariantMap* pkResults) const { return true; }

// Linux XP2 RVA 0x2910180
void SetPromise::ToVariants(::Data::TypedVariantMap & fields) const {
    Instance::ToVariants(fields);
    fields.SetVariant(0x19ac94e2u, static_cast<int>(m_ePromiseType));
    fields.SetVariant(0xee611ffbu, m_iTurnPromiseMade);
    fields.SetVariant(0x64540af5u, static_cast<int>(m_bPromiseTurnedDown));
}

// Linux XP2 RVA 0x29101e0
void SetPromise::FromVariants(const ::Data::TypedVariantMap & fields) {
    Instance::FromVariants(fields);
    if (const auto* promise = fields.FindVariant(0x19ac94e2u))
        m_ePromiseType = static_cast<PromiseTypes>(static_cast<int>(*promise));
    if (const auto* turn = fields.FindVariant(0xee611ffbu))
        m_iTurnPromiseMade = static_cast<int>(*turn);
    if (const auto* turnedDown = fields.FindVariant(0x64540af5u))
        m_bPromiseTurnedDown = static_cast<int>(*turnedDown) != 0;
}

// Linux XP2 RVA 0x2910260
void SetPromise::Process() {
    GameCore::Player::Instance & from =
        GameCore::Context::Globals::GetPlayer(GetFromPlayer());
    GameCore::Player::Instance & to =
        GameCore::Context::Globals::GetPlayer(GetToPlayer());
    GameCore::Game::DiplomaticRelations & relations =
        GameCore::Game::DiplomaticRelations::Edit();

    if (from.GetID() == to.GetID())
        return;

    const PromiseTypes promise = m_ePromiseType;
    if (promise == PromiseTypes::NO_PROMISE)
        return;

    if (m_bPromiseTurnedDown) {
        GameCore::Player::DiplomacyBlackboard & blackboard =
            GameCore::Context::Globals::EditPlayer(GetFromPlayer())
                .EditDiplomacy().GetBlackboard();
        if (promise != PromiseTypes::PLEDGE_KEEP_TROOPS_AWAY_FROM_ME) {
            blackboard.ChangeNoPromisesOn(GetToPlayer(), 1);
            relations.LogPromiseRefused(&from, &to, m_ePromiseType);
        } else { blackboard.ChangeNoPledgesOn(GetToPlayer(), 1); }
    } else if (!from.IsHuman()) {
        from.GetDiplomaticAI().MakePromise(GetToPlayer(), m_ePromiseType);
        relations.LogPromiseMade(&from, &to, m_ePromiseType);
    }

    from.EditDiplomacy().AddPromiseData(GetToPlayer(), m_ePromiseType,
                                        m_iTurnPromiseMade,
                                        m_bPromiseTurnedDown);
}

// Linux XP2 RVA 0x29103c0
GameCore::Diplomacy::Action::Instance * SetPromise::Create(
    Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Action_SetPromise.cpp"),
        136, 51, 0) SetPromise(eStatementTypeID);
}

// Linux XP2 RVA 0x2910430
SetPromise * SetPromise::Create(GameCore::PlayerTypes from,
                                GameCore::PlayerTypes to,
                                GameCore::PromiseTypes promise, int turn,
                                bool refused) {
    SetPromise * action = new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Action_SetPromise.cpp"),
        144, 51, 0) SetPromise(Types::Type::MAKE_PROMISE);
    action->SetFromPlayer(from);
    action->SetToPlayer(to);
    action->SetSubType(static_cast<uint>(promise));
    action->m_ePromiseType = promise;
    action->m_iTurnPromiseMade = turn;
    action->m_bPromiseTurnedDown = refused;
    return action;
}

// Linux XP2 RVA 0x29104f0
void SetPromise::Register() {
    Manager::RegisterName("MAKE_PROMISE");
    Manager::Register(Types::Type::MAKE_PROMISE, &SetPromise::Create);
    auto& manager = GetVariantManager();
    manager.RegisterKey("PromiseType", ::Data::VariantValueType::dvt_Int32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("PromiseMadeTurn", ::Data::VariantValueType::dvt_Int32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("PromiseTurnedDown", ::Data::VariantValueType::dvt_Int32, ::Data::VariantModifierType::dvt_NoModifiers);
}

} // namespace GameCore::Diplomacy::Action
