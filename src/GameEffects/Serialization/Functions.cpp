#include "Serialization/IStream.inl"
#include "Serialization/OStream.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/Objects/City.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/Serialization/CityObject_t.hpp"
#include "GameEffects/Serialization/Functions.hpp"
#include "GameEffects/Serialization/GovernorObject_t.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "au/GameEffects/Serialization/Functions.cpp.h"

namespace Serialization {
::Serialization::OStream& operator<<(::Serialization::OStream&, const GameCore::PlayerTypes&);
::Serialization::IStream& operator>>(::Serialization::IStream&, GameCore::PlayerTypes&);
} // namespace Serialization

static uint32_t GameEffects_City_CurrentVersion = 2;
static uint32_t GameEffects_Governor_CurrentVersion = 1;

namespace GameEffects::Serialization {

// Linux XP2 RVA 0x23e9760
bool Load(::Serialization::IStream& loadFrom, GameEffects::ModifierObjectReference& object, CityObject_t) {
    uint32_t version = 0;
    loadFrom >> version;

    GameCore::PlayerTypes eOwner = static_cast<GameCore::PlayerTypes>(-1);
    uint32_t cityId = 0;
    int32_t subType = 0;
    int32_t subValue = 0;
    loadFrom >> eOwner;
    loadFrom >> cityId;
    if (version >= 2) {
        loadFrom >> subType;
        loadFrom >> subValue;
    }

    GameCore::Player::Manager& playerManager = GameCore::Context::Globals::GetPlayerManager();
    const GameCore::Player::Instance* player = playerManager.GetValidPlayer(eOwner);
    const GameCore::City::Instance* city = player ? player->GetCities().Find(cityId) : nullptr;
    if (!city) {
        object.reset();
        return false;
    }

    if (subType == 1) {
        const GameCore::Governor::Instance* governor =
            GameCore::Player::Governors::Get(player).GetAssignedGovernor(city);
        object = GameEffects::MakeObject(governor, static_cast<GameEffects::GovernorSubType>(0), 0);
    } else {
        object = GameEffects::MakeObject(city, static_cast<GameEffects::CitySubType>(subType), subValue);
    }
    return true;
}

// Linux XP2 RVA 0x23e98d0
bool Save(::Serialization::OStream& saveTo, const GameEffects::ModifierObjectReference& object, CityObject_t) {
    bool result = false;
    const auto cityObject = std::static_pointer_cast<GameEffects::Objects::City>(object);
    if (cityObject) {
        const GameCore::Player::ComponentID city =
            cityObject->GameEffects::Objects::City::GetCityComponentId();
        saveTo << GameEffects_City_CurrentVersion;
        saveTo << city.GetOwner();
        saveTo << city.GetID();
        saveTo << static_cast<int>(cityObject->GetCitySubType());
        saveTo << cityObject->GetCitySubValue();
        result = true;
    }
    return result;
}

// Linux XP2 RVA 0x23ec660
bool Load(::Serialization::IStream& loadFrom, GameEffects::ModifierObjectReference& object, GovernorObject_t) {
    uint32_t version = 0;
    loadFrom >> version;

    GameCore::PlayerTypes eOwner = static_cast<GameCore::PlayerTypes>(-1);
    uint32_t guvnaId = 0;
    int32_t subType = 0;
    int32_t subValue = 0;
    loadFrom >> eOwner;
    loadFrom >> guvnaId;
    loadFrom >> subType;
    loadFrom >> subValue;

    GameCore::Player::Manager& playerManager = GameCore::Context::Globals::GetPlayerManager();
    const GameCore::Player::Instance* player = playerManager.GetValidPlayer(eOwner);
    if (player) {
        const GameCore::Governor::Instance* governor =
            GameCore::Player::Governors::Get(player).GetGovernor(guvnaId);
        if (governor) {
            object = GameEffects::MakeObject(
                governor, static_cast<GameEffects::GovernorSubType>(subType), subValue);
            return true;
        }
    }

    object.reset();
    return false;
}

// Linux XP2 RVA 0x23ec7a0
bool Save(::Serialization::OStream& saveTo, const GameEffects::ModifierObjectReference& object, GovernorObject_t) {
    bool result = false;
    const auto governorObject = std::static_pointer_cast<GameEffects::Objects::Governor>(object);
    if (governorObject) {
        const GameCore::Player::ComponentID guvna =
            governorObject->GameEffects::Objects::Governor::GetGovernorComponentId();
        saveTo << GameEffects_Governor_CurrentVersion;
        saveTo << guvna.GetOwner();
        saveTo << guvna.GetID();
        saveTo << static_cast<int>(governorObject->GetGovernorSubType());
        saveTo << governorObject->GetGovernorSubValue();
        result = true;
    }
    return result;
}

} // namespace GameEffects::Serialization
