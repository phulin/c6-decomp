#include "GameCore/Functions.hpp"
#include "GameCore/ReligionTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/BeliefTypes.hpp"
#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/GameReligion.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/GameReligion/Reflection/ReligionEntry1.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "au/GameCore/Exports/GameReligion.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88ad0
GameReligion::GameReligion(GameCore::Game::Religion * pkGameReligion)
    : m_pkGameReligion(pkGameReligion), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c88b70
void GameReligion::Destroy() {
    DecrementReference();
}





} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88ab0
void GameReligion::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c88ac0
void * GameReligion::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c88b10
void * GameReligion::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IGameReligion1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IGameReligion1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88b90
void GameReligion::GetReligions(GameCore::GameReligion::Reflection::ReligionEntry1 * pkBuffer, uint uiBufferSize) {

}

// Linux XP2 RVA 0x2c88b80
uint GameReligion::GetReligionsSize() {
    return 0;
}

// Linux XP2 RVA 0x2c88ba0
bool GameReligion::HasBeenFounded(GameCore::ReligionTypes eReligion) const {
    return false;
}

// Linux XP2 RVA 0x2c88bb0
bool GameReligion::HasBeliefEachType(GameCore::ReligionTypes eReligion, GameCore::PlayerTypes ePlayer) const {
    return false;
}

// Linux XP2 RVA 0x2c88bc0
bool GameReligion::IsInSomePantheon(GameCore::BeliefTypes eBelief) const {
    return false;
}

// Linux XP2 RVA 0x2c88bd0
bool GameReligion::IsInSomeReligion(GameCore::BeliefTypes eBelief) const {
    return false;
}

// Linux XP2 RVA 0x2c88be0
bool GameReligion::IsNewTypeForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const {
    return false;
}

// Linux XP2 RVA 0x2c88bf0
bool GameReligion::IsTooManyForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const {
    return false;
}

} // namespace GameCore::Exports
