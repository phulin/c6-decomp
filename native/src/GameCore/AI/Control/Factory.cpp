#include "GameCore/AI/Control/Factory.hpp"
#include "AutoVariableString.hpp"
#include "FAutoArchive.hpp"
#include "FAutoArchiveHeader.hpp"
#include "GameCore/AI/Control/CivicResearchContract.hpp"
#include "GameCore/AI/Control/Contract.hpp"
#include "GameCore/AI/Control/DiplomaticActionContract.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Control/PurchasePlotContract.hpp"
#include "GameCore/AI/Control/TechResearchContract.hpp"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Serialization/IStream.hpp"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x201c9a0
Factory::Factory() {
    Initialize();
}

// Linux XP2 RVA 0x201c9b0
void Factory::Initialize() {
    m_currentContractId = 1;
}

// Linux XP2 RVA 0x201c9c0
GameCore::AI::Control::Handle Factory::CreateContract(GameCore::AI::Control::ContractType contractType) {
    Handle result;
    result.Subscribe(CreateRawContract(contractType));
    return result;
}

} // namespace GameCore::AI::Control
