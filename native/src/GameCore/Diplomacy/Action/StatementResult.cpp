#include "GameCore/Diplomacy/Action/StatementResult.hpp"
#include "Data/TypedVariantManager.hpp"
#include "Data/VariantModifierType.hpp"
#include "Data/VariantValueType.hpp"
#include "GameCore/Diplomacy/Manager.hpp"

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x2910df0
bool StatementResult::IsValid() const { return true; }

// Linux XP2 RVA 0x2910e00
bool StatementResult::TestProcess(::Data::TypedVariantMap* pkResults) const { return true; }

// Linux XP2 RVA 0x2910c20
StatementResult::StatementResult(Types::Type eType)
    : Instance(eType) {}

// Linux XP2 RVA 0x2911000
void StatementResult::Register() {
    Manager::RegisterName("STATEMENT_RESULT");
    Manager::Register(Types::Type::STATEMENT_RESULT, &StatementResult::Create);
    auto& manager = GetVariantManager();
    manager.RegisterKey("StatementResult", ::Data::VariantValueType::dvt_Int32, ::Data::VariantModifierType::dvt_NoModifiers);
}

} // namespace GameCore::Diplomacy::Action
