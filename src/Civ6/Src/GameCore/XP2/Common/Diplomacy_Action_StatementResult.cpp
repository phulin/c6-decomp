#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_StatementResult.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantModifierType.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValueType.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Diplomacy/Action/StatementResult.cpp.h"

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x2910df0
bool StatementResult::IsValid() const { return true; }

// Linux XP2 RVA 0x2910d40
void StatementResult::Process() {
    auto& fromPlayer = Context::Globals::GetPlayer(GetFromPlayer());
    auto& toPlayer = Context::Globals::GetPlayer(GetToPlayer());
    if (fromPlayer.GetID() == toPlayer.GetID()) return;

    const auto* type = m_kStatement.FindVariant(0xbaef29beu);
    if (!type) return;

    auto* statement = Manager::Create(static_cast<Statement::Types::Type>(static_cast<uint>(*type)));
    if (!statement) return;
    statement->FromVariants(m_kStatement);
    statement->ProcessResultAction();
    delete statement;
}

// Linux XP2 RVA 0x2910e00
bool StatementResult::TestProcess(::Data::TypedVariantMap* pkResults) const { return true; }

// Linux XP2 RVA 0x2910c60
void StatementResult::ToVariants(::Data::TypedVariantMap& kMap) const {
    Instance::ToVariants(kMap);

    ::Data::TypedVariant statementParameters;
    auto* parameters = static_cast<::Data::TypedVariantVectorMap*>(
        kMap.GetManager()->CreateVariantVectorMap(statementParameters));
    if (parameters)
        *parameters = m_kStatement;
    kMap.SetVariant(0x99a197eeu, static_cast<::Data::TypedVariant&&>(statementParameters));
}

// Linux XP2 RVA 0x2910cf0
void StatementResult::FromVariants(const ::Data::TypedVariantMap& kMap) {
    Instance::FromVariants(kMap);
    if (const auto* value = kMap.FindVariant(0x99a197eeu)) {
        if (const auto* parameters = static_cast<const ::Data::TypedVariantVectorMap*>(*value))
            m_kStatement = *parameters;
    }
}

// Linux XP2 RVA 0x2910e10
Instance* StatementResult::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Action_StatementResult.cpp"),
        94, 51, 0) StatementResult(eStatementTypeID);
}

// Linux XP2 RVA 0x2910e80
StatementResult* StatementResult::Create(const Statement::Instance& kStatement) {
    auto* action = new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Action_StatementResult.cpp"),
        102, 51, 0) StatementResult(Types::Type::STATEMENT_RESULT);
    action->SetFromPlayer(kStatement.GetFromPlayer());
    action->SetToPlayer(kStatement.GetToPlayer());
    kStatement.ToVariants(action->m_kStatement, nullptr);
    return action;
}

// Linux XP2 RVA 0x2910f30
StatementResult* StatementResult::Create(const Statement::ParameterMap& kMap) {
    auto* action = new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Action_StatementResult.cpp"),
        115, 51, 0) StatementResult(Types::Type::STATEMENT_RESULT);
    if (const auto* fromPlayer = kMap.FindVariant(0x9c594affu))
        action->SetFromPlayer(static_cast<PlayerTypes>(static_cast<int>(*fromPlayer)));
    if (const auto* toPlayer = kMap.FindVariant(0x18383f56u))
        action->SetToPlayer(static_cast<PlayerTypes>(static_cast<int>(*toPlayer)));
    action->m_kStatement = kMap;
    return action;
}

// Linux XP2 RVA 0x2911000
void StatementResult::Register() {
    Manager::RegisterName("STATEMENT_RESULT");
    Manager::Register(Types::Type::STATEMENT_RESULT, &StatementResult::Create);
    auto& manager = GetVariantManager();
    manager.RegisterKey("StatementResult", ::Data::VariantValueType::dvt_Int32, ::Data::VariantModifierType::dvt_NoModifiers);
}

} // namespace GameCore::Diplomacy::Action
