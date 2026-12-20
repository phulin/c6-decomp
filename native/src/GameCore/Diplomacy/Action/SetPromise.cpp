#include "GameCore/Diplomacy/Action/SetPromise.hpp"
#include "Data/TypedVariantManager.hpp"
#include "Data/VariantModifierType.hpp"
#include "Data/VariantValueType.hpp"
#include "GameCore/Diplomacy/Manager.hpp"

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x29103a0
bool SetPromise::IsValid() const { return true; }

// Linux XP2 RVA 0x29103b0
bool SetPromise::TestProcess(::Data::TypedVariantMap* pkResults) const { return true; }

// Linux XP2 RVA 0x2910150
SetPromise::SetPromise(Types::Type eType)
    : Instance(eType), m_ePromiseType(PromiseTypes::NO_PROMISE),
      m_iTurnPromiseMade(-1), m_bPromiseTurnedDown(false) {}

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
