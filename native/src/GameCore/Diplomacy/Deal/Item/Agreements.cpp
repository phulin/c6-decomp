#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "lua_State.hpp"

// Linux XP2 RVA 0x2c6d440
bool GameCore::Diplomacy::Deal::Item::Agreements::HasPossibleDurations() const {
    return false;
}

// Linux XP2 RVA 0x2c6d450
bool GameCore::Diplomacy::Deal::Item::Agreements::HasPossibleAmounts() const {
    return false;
}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c6b260
// Linux XP2 RVA 0x2c6b0c0
Agreements::~Agreements() { Revoke(); }

// Linux XP2 RVA 0x2c6d3f0
bool Agreements::HasPossibleValues() const {
    return GetAgreementType() == AgreementTypes::RESEARCH_AGREEMENT ||
           GetAgreementType() == AgreementTypes::JOINT_WAR ||
           GetAgreementType() == AgreementTypes::THIRD_PARTY_WAR ||
           GetAgreementType() == AgreementTypes::ALLIANCE;
}

} // namespace GameCore::Diplomacy::Deal::Item
