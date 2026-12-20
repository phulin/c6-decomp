#include "GameCore/City/Operations/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Operations/BaseHandler.hpp"
#include "GameCore/City/Operations/Operation.hpp"
#include "GameCore/Game/IInstance.hpp"

// Linux XP2 RVA 0x2822d80
void GameCore::City::Operations::Manager::Reset() {
}

// Linux XP2 RVA 0x2822d90
void GameCore::City::Operations::Manager::RegisterOperations() {
}

// Linux XP2 RVA 0x2822da0
void GameCore::City::Operations::Manager::UnregisterOperations() {
}

namespace GameCore::City::Operations {

// Linux XP2 RVA 0x2822c80
// Linux XP2 RVA 0x2822cb0
Manager::~Manager() = default;

// Linux XP2 RVA 0x2822db0
BaseHandler * Manager::GetHandler(CityOperationTypes eOperation) {
    return m_aHandlers[static_cast<uint>(eOperation)];
}

// Linux XP2 RVA 0x2822dc0
const BaseHandler * Manager::GetHandler(CityOperationTypes eOperation) const {
    return m_aHandlers[static_cast<uint>(eOperation)];
}

// Linux XP2 RVA 0x2822dd0
BaseHandler * Manager::GetHandlerFromHash(Types::TypeHash hOperation) {
    const auto type = GetHandlerIDFromHash(hOperation);
    return type == CityOperationTypes::NO_CITY_OPERATION ? nullptr : GetHandler(type);
}

// Linux XP2 RVA 0x2822e00
const BaseHandler * Manager::GetHandlerFromHash(Types::TypeHash hOperation) const {
    const auto type = GetHandlerIDFromHash(hOperation);
    return type == CityOperationTypes::NO_CITY_OPERATION ? nullptr : GetHandler(type);
}

// Linux XP2 RVA 0x2822e30
CityOperationTypes Manager::GetHandlerIDFromHash(Types::TypeHash hOperation) const {
    const auto it = m_kHandlerMap.find(hOperation);
    return it != m_kHandlerMap.end() ? (*it).second : CityOperationTypes::NO_CITY_OPERATION;
}

// Linux XP2 RVA 0x2822e90
Types::TypeHash Manager::GetHash(CityOperationTypes eOperation) const {
    const auto index = static_cast<uint>(eOperation);
    if (index < m_aHandlers.size()) return static_cast<Types::TypeHash>(m_aHandlers[index]->GetHash());
    return static_cast<Types::TypeHash>(m_kHandlerMap.find(index) != m_kHandlerMap.end() ? index : ~0u);
}

// Linux XP2 RVA 0x2823020
bool Manager::MakeRequest(Types::TypeHash hOperation, const ::Data::TypedVariantMap & kParameters, Request * pkRequest) const {
    pkRequest->eOperation = GetHandlerIDFromHash(hOperation);
    if (pkRequest->eOperation == CityOperationTypes::NO_CITY_OPERATION) return false;
    const auto *handler = GetHandler(pkRequest->eOperation);
    return handler && handler->MakeRequest(kParameters, pkRequest);
}

// Linux XP2 RVA 0x2823070
bool Manager::MakeParameters(Operation * pkOperation) const {
    if (pkOperation->eOperation == CityOperationTypes::NO_CITY_OPERATION) return false;
    const auto *handler = GetHandler(pkOperation->eOperation);
    if (!handler) return false;
    pkOperation->pkParameters = handler->MakeParameters();
    return true;
}

// Linux XP2 RVA 0x28230f0
bool Manager::MakeParameters(CityOperationTypes hOperationType, Operation * pkOperation) const {
    if (!pkOperation) return false;
    pkOperation->eOperation = hOperationType;
    return MakeParameters(pkOperation);
}

} // namespace GameCore::City::Operations
