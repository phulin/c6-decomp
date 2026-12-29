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
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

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

// Linux XP2 RVA 0x2910c20
StatementResult::StatementResult(Types::Type eType)
    : Instance(eType) {}

} // namespace GameCore::Diplomacy::Action
