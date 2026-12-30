#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameReligion.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameReligion_Reflection.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameReligion.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88ad0
GameReligion::GameReligion(GameCore::Game::Religion * pkGameReligion)
    : m_pkGameReligion(pkGameReligion), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c88b70
void GameReligion::Destroy() {
    DecrementReference();
}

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

namespace GameCore::Exports {

GameReligion::~GameReligion() = default;

} // namespace GameCore::Exports
