#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_City.h"
#include "Reconstruction/inc/GameEffects/Serialization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Alliance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Objects_ArtifactExtraction.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_District.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Emergency.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_PotentialTradeRoute.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Team.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_TradeRoute.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Unit.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Objects_UnitDeath.h"
#include "au/Serialization/GameEffects/ModifierObjectReference.cpp.h"

#include <cstdint>
#include <memory>

static uint8_t ModifierObject_CurrentVersion = 1;

namespace Serialization {

// Linux XP2 RVA 0x23f4d70
OStream& operator<<(OStream& saveTo, const GameEffects::ModifierObjectReference& object) {
    if (!object || object->IsTemporary()) {
        saveTo << false;
        return saveTo;
    }

    saveTo << true;
    saveTo << ModifierObject_CurrentVersion;
    const GameEffects::ModifierObjectTypeId typeId = object->GetTypeId();
    saveTo << object->GetTypeId();

    if (typeId == ::Types::guid_t{0x691227ab, 0x7c56, 0x4bd9,
                                  {0xb1, 0x0a, 0x72, 0x9d, 0x2b, 0x75, 0x66, 0x9d}}) {
        saveTo << std::static_pointer_cast<GameEffects::Objects::Alliance>(object);
    } else if (typeId == ::Types::guid_t{0x3cdd3a5c, 0x1ded, 0x4be9,
                                         {0xbf, 0xb5, 0x3e, 0x5c, 0x99, 0x1a, 0x22, 0xbb}}) {
        saveTo << std::static_pointer_cast<GameEffects::Objects::ArtifactExtraction>(object);
    } else if (typeId == ::Types::guid_t{0x0983574e, 0xc3b5, 0x4345,
                                         {0xbf, 0x5a, 0x9f, 0x74, 0x84, 0x5b, 0x66, 0x97}}) {
        saveTo << std::static_pointer_cast<GameEffects::Objects::Belief>(object);
    } else if (typeId == ::Types::guid_t{0x8f769784, 0x3ad1, 0x4d5f,
                                         {0xa5, 0x56, 0xc7, 0x21, 0xef, 0x97, 0x17, 0x60}}) {
        GameEffects::Serialization::CityObject_t tag;
        GameEffects::Serialization::Save(saveTo, object, tag);
    } else if (typeId == ::Types::guid_t{0x8e47cb11, 0x6d4f, 0x4414,
                                         {0xab, 0xc2, 0x46, 0x6f, 0x31, 0x1d, 0xd3, 0xc2}}) {
        saveTo << std::static_pointer_cast<GameEffects::Objects::District>(object);
    } else if (typeId == ::Types::guid_t{0xa832001b, 0x7211, 0x4518,
                                         {0x89, 0x93, 0xbd, 0xd8, 0xa0, 0xb4, 0xd5, 0x45}}) {
        saveTo << std::static_pointer_cast<GameEffects::Objects::Emergency>(object);
    } else if (typeId == ::Types::guid_t{0xc7d95be2, 0x48e2, 0x443a,
                                         {0x87, 0x49, 0x6d, 0x91, 0xf9, 0x29, 0xce, 0xed}}) {
        saveTo << std::static_pointer_cast<GameEffects::Objects::Game>(object);
    } else if (typeId == ::Types::guid_t{0x1946c807, 0x04f8, 0x489a,
                                         {0x89, 0xe6, 0x8a, 0x7e, 0x1b, 0x9b, 0x33, 0x23}}) {
        GameEffects::Serialization::GovernorObject_t tag;
        GameEffects::Serialization::Save(saveTo, object, tag);
    } else if (typeId == ::Types::guid_t{0x1fac5e3a, 0xd778, 0x451a,
                                         {0xa7, 0xa2, 0x11, 0xea, 0x0c, 0x6e, 0x0e, 0x19}}) {
        saveTo << std::static_pointer_cast<GameEffects::Objects::Improvement>(object);
    } else if (typeId == ::Types::guid_t{0x6b60bc36, 0x26ae, 0x423a,
                                         {0xbc, 0x40, 0x22, 0x8a, 0x8c, 0x7b, 0x0d, 0x4d}}) {
        saveTo << std::static_pointer_cast<GameEffects::Objects::Player>(object);
    } else if (typeId == ::Types::guid_t{0xce553169, 0x1abc, 0x4193,
                                         {0x97, 0x12, 0x00, 0xe1, 0x79, 0x54, 0x8d, 0xea}}) {
        saveTo << std::static_pointer_cast<GameEffects::Objects::Team>(object);
    } else if (typeId == ::Types::guid_t{0x47106d84, 0xf52e, 0x4d1c,
                                         {0xa8, 0xe8, 0xb9, 0x1f, 0x4e, 0xa7, 0xf8, 0xd6}}) {
        saveTo << std::static_pointer_cast<GameEffects::Objects::TradeRoute>(object);
    } else if (typeId == ::Types::guid_t{0x46211e2a, 0xd4cc, 0x4c46,
                                         {0xb9, 0x29, 0xd1, 0xff, 0xe4, 0xb3, 0x83, 0xbc}}) {
        saveTo << std::static_pointer_cast<GameEffects::Objects::PotentialTradeRoute>(object);
    } else if (typeId == ::Types::guid_t{0xa06020a3, 0xe437, 0x4735,
                                         {0x93, 0x11, 0x43, 0xb6, 0x24, 0x33, 0xad, 0x67}}) {
        saveTo << std::static_pointer_cast<GameEffects::Objects::Unit>(object);
    } else if (typeId == ::Types::guid_t{0x4692ad40, 0x38f9, 0x4dc0,
                                         {0x90, 0xa8, 0xbd, 0xfc, 0xc6, 0x2f, 0xd8, 0x43}}) {
        saveTo << std::static_pointer_cast<GameEffects::Objects::UnitDeath>(object);
    } else if (typeId == ::Types::guid_t{0x4cc798de, 0x25c9, 0x41ea,
                                         {0x8a, 0xad, 0xaa, 0x5f, 0xc2, 0x5f, 0xdc, 0xf7}}) {
        saveTo << std::static_pointer_cast<GameEffects::Objects::Congress>(object);
    }
    return saveTo;
}

// Linux XP2 RVA 0x23f61d0
IStream& operator>>(IStream& loadFrom, GameEffects::ModifierObjectReference& object) {
    bool notNull = false;
    loadFrom >> notNull;
    if (!notNull) {
        object.reset();
        return loadFrom;
    }

    uint8_t version = 0;
    loadFrom >> version;
    ::Types::guid_t typeId;
    loadFrom >> typeId;

    if (typeId == ::Types::guid_t{0x691227ab, 0x7c56, 0x4bd9,
                                  {0xb1, 0x0a, 0x72, 0x9d, 0x2b, 0x75, 0x66, 0x9d}}) {
        std::shared_ptr<GameEffects::Objects::Alliance> o;
        loadFrom >> o;
        object = std::static_pointer_cast<GameEffects::IModifierObject>(o);
        return loadFrom;
    } else if (typeId == ::Types::guid_t{0x3cdd3a5c, 0x1ded, 0x4be9,
                                         {0xbf, 0xb5, 0x3e, 0x5c, 0x99, 0x1a, 0x22, 0xbb}}) {
        std::shared_ptr<GameEffects::Objects::ArtifactExtraction> o;
        loadFrom >> o;
        object = std::static_pointer_cast<GameEffects::IModifierObject>(o);
        return loadFrom;
    } else if (typeId == ::Types::guid_t{0x8f769784, 0x3ad1, 0x4d5f,
                                         {0xa5, 0x56, 0xc7, 0x21, 0xef, 0x97, 0x17, 0x60}}) {
        GameEffects::Serialization::CityObject_t tag;
        GameEffects::Serialization::Load(loadFrom, object, tag);
        return loadFrom;
    } else if (typeId == ::Types::guid_t{0xb814801d, 0x871e, 0x4c43,
                                         {0x84, 0x03, 0xcf, 0xc1, 0xce, 0xf9, 0xf1, 0xf0}}) {
        uint32_t version = 0;
        loadFrom >> version;
        GameCore::PlayerTypes eOwner = static_cast<GameCore::PlayerTypes>(-1);
        GameCore::CivicTypes value = static_cast<GameCore::CivicTypes>(-1);
        loadFrom >> eOwner;
        loadFrom >> value;
        if (eOwner == static_cast<GameCore::PlayerTypes>(-1) ||
            eOwner >= static_cast<GameCore::PlayerTypes>(65)) {
            object.reset();
            return loadFrom;
        }
        object = GameEffects::MakeObject(&GameCore::Context::Globals::GetPlayer(eOwner), value);
        return loadFrom;
    } else if (typeId == ::Types::guid_t{0x8e47cb11, 0x6d4f, 0x4414,
                                         {0xab, 0xc2, 0x46, 0x6f, 0x31, 0x1d, 0xd3, 0xc2}}) {
        std::shared_ptr<GameEffects::Objects::District> o;
        loadFrom >> o;
        object = std::static_pointer_cast<GameEffects::IModifierObject>(o);
        return loadFrom;
    } else if (typeId == ::Types::guid_t{0xa832001b, 0x7211, 0x4518,
                                         {0x89, 0x93, 0xbd, 0xd8, 0xa0, 0xb4, 0xd5, 0x45}}) {
        std::shared_ptr<GameEffects::Objects::Emergency> o;
        loadFrom >> o;
        object = std::static_pointer_cast<GameEffects::IModifierObject>(o);
        return loadFrom;
    } else if (typeId == ::Types::guid_t{0xc7d95be2, 0x48e2, 0x443a,
                                         {0x87, 0x49, 0x6d, 0x91, 0xf9, 0x29, 0xce, 0xed}}) {
        std::shared_ptr<GameEffects::Objects::Game> o;
        loadFrom >> o;
        object = std::static_pointer_cast<GameEffects::IModifierObject>(o);
        return loadFrom;
    } else if (typeId == ::Types::guid_t{0x7dbd33e7, 0x2c5c, 0x48fd,
                                         {0xb2, 0x1e, 0xb8, 0x62, 0x54, 0x23, 0x15, 0x44}}) {
        uint32_t version = 0;
        loadFrom >> version;
        GameCore::PlayerTypes eOwner = static_cast<GameCore::PlayerTypes>(-1);
        GameCore::GovernmentTypes value = static_cast<GameCore::GovernmentTypes>(-1);
        loadFrom >> eOwner;
        loadFrom >> value;
        if (eOwner == static_cast<GameCore::PlayerTypes>(-1) ||
            eOwner >= static_cast<GameCore::PlayerTypes>(65)) {
            object.reset();
            return loadFrom;
        }
        object = GameEffects::MakeObject(&GameCore::Context::Globals::GetPlayer(eOwner), value);
        return loadFrom;
    } else if (typeId == ::Types::guid_t{0x1946c807, 0x04f8, 0x489a,
                                         {0x89, 0xe6, 0x8a, 0x7e, 0x1b, 0x9b, 0x33, 0x23}}) {
        GameEffects::Serialization::GovernorObject_t tag;
        GameEffects::Serialization::Load(loadFrom, object, tag);
        return loadFrom;
    } else if (typeId == ::Types::guid_t{0x1fac5e3a, 0xd778, 0x451a,
                                         {0xa7, 0xa2, 0x11, 0xea, 0x0c, 0x6e, 0x0e, 0x19}}) {
        std::shared_ptr<GameEffects::Objects::Improvement> o;
        loadFrom >> o;
        object = std::static_pointer_cast<GameEffects::IModifierObject>(o);
        return loadFrom;
    } else if (typeId == ::Types::guid_t{0x6b60bc36, 0x26ae, 0x423a,
                                         {0xbc, 0x40, 0x22, 0x8a, 0x8c, 0x7b, 0x0d, 0x4d}}) {
        std::shared_ptr<GameEffects::Objects::Player> o;
        loadFrom >> o;
        object = std::static_pointer_cast<GameEffects::IModifierObject>(o);
        return loadFrom;
    } else if (typeId == ::Types::guid_t{0x6442c1d8, 0x1c1b, 0x4629,
                                         {0xaf, 0xaf, 0x5f, 0x5b, 0x6d, 0x8b, 0x94, 0x4c}}) {
        uint32_t version = 0;
        loadFrom >> version;
        GameCore::PlayerTypes eOwner = static_cast<GameCore::PlayerTypes>(-1);
        GameCore::PolicyTypes value = static_cast<GameCore::PolicyTypes>(-1);
        loadFrom >> eOwner;
        loadFrom >> value;
        if (eOwner == static_cast<GameCore::PlayerTypes>(-1) ||
            eOwner >= static_cast<GameCore::PlayerTypes>(65)) {
            object.reset();
            return loadFrom;
        }
        object = GameEffects::MakeObject(&GameCore::Context::Globals::GetPlayer(eOwner), value);
        return loadFrom;
    } else if (typeId == ::Types::guid_t{0xb017aa0a, 0x4d95, 0x4b72,
                                         {0x87, 0x73, 0xfa, 0xdc, 0xf7, 0x39, 0x27, 0x1f}}) {
        uint32_t version = 0;
        loadFrom >> version;
        GameCore::PlayerTypes eOwner = static_cast<GameCore::PlayerTypes>(-1);
        GameCore::TechTypes value = static_cast<GameCore::TechTypes>(-1);
        loadFrom >> eOwner;
        loadFrom >> value;
        if (eOwner == static_cast<GameCore::PlayerTypes>(-1) ||
            eOwner >= static_cast<GameCore::PlayerTypes>(65)) {
            object.reset();
            return loadFrom;
        }
        object = GameEffects::MakeObject(&GameCore::Context::Globals::GetPlayer(eOwner), value);
        return loadFrom;
    } else if (typeId == ::Types::guid_t{0xce553169, 0x1abc, 0x4193,
                                         {0x97, 0x12, 0x00, 0xe1, 0x79, 0x54, 0x8d, 0xea}}) {
        std::shared_ptr<GameEffects::Objects::Team> o;
        loadFrom >> o;
        object = std::static_pointer_cast<GameEffects::IModifierObject>(o);
        return loadFrom;
    } else if (typeId == ::Types::guid_t{0x47106d84, 0xf52e, 0x4d1c,
                                         {0xa8, 0xe8, 0xb9, 0x1f, 0x4e, 0xa7, 0xf8, 0xd6}}) {
        std::shared_ptr<GameEffects::Objects::TradeRoute> o;
        loadFrom >> o;
        object = std::static_pointer_cast<GameEffects::IModifierObject>(o);
        return loadFrom;
    } else if (typeId == ::Types::guid_t{0xa06020a3, 0xe437, 0x4735,
                                         {0x93, 0x11, 0x43, 0xb6, 0x24, 0x33, 0xad, 0x67}}) {
        std::shared_ptr<GameEffects::Objects::Unit> o;
        loadFrom >> o;
        object = std::static_pointer_cast<GameEffects::IModifierObject>(o);
        return loadFrom;
    } else if (typeId == ::Types::guid_t{0xc7defcd7, 0x5a7e, 0x4b60,
                                         {0x9c, 0x9f, 0x17, 0xc0, 0x19, 0x4c, 0xe4, 0x23}}) {
        uint32_t version = 0;
        loadFrom >> version;
        GameCore::PlayerTypes eOwner = static_cast<GameCore::PlayerTypes>(-1);
        uint32_t unitId = 0;
        GameCore::UnitAbilityTypes ability = static_cast<GameCore::UnitAbilityTypes>(-1);
        loadFrom >> eOwner;
        loadFrom >> unitId;
        loadFrom >> ability;
        GameCore::Player::Instance& player = GameCore::Context::Globals::GetPlayer(eOwner);
        GameCore::Unit::Instance* unit = player.GetUnits().Find(unitId);
        if (unit) {
            object = GameEffects::MakeObject(unit, ability);
            return loadFrom;
        }
        object.reset();
        return loadFrom;
    } else if (typeId == ::Types::guid_t{0x4692ad40, 0x38f9, 0x4dc0,
                                         {0x90, 0xa8, 0xbd, 0xfc, 0xc6, 0x2f, 0xd8, 0x43}}) {
        std::shared_ptr<GameEffects::Objects::UnitDeath> o;
        loadFrom >> o;
        object = std::static_pointer_cast<GameEffects::IModifierObject>(o);
        return loadFrom;
    } else if (typeId == ::Types::guid_t{0xa287748a, 0x01aa, 0x49bd,
                                         {0xa2, 0x2a, 0xae, 0x46, 0x45, 0x15, 0x86, 0x25}}) {
        uint32_t version = 0;
        loadFrom >> version;
        GameCore::PlayerTypes eOwner = static_cast<GameCore::PlayerTypes>(-1);
        uint32_t unitId = 0;
        GameCore::UnitPromotionTypes promotion = static_cast<GameCore::UnitPromotionTypes>(-1);
        loadFrom >> eOwner;
        loadFrom >> unitId;
        loadFrom >> promotion;
        GameCore::Player::Instance& player = GameCore::Context::Globals::GetPlayer(eOwner);
        GameCore::Unit::Instance* unit = player.GetUnits().Find(unitId);
        if (unit) {
            object = GameEffects::MakeObject(unit, promotion);
            return loadFrom;
        }
        object.reset();
        return loadFrom;
    } else if (typeId == ::Types::guid_t{0x0983574e, 0xc3b5, 0x4345,
                                         {0xbf, 0x5a, 0x9f, 0x74, 0x84, 0x5b, 0x66, 0x97}}) {
        std::shared_ptr<GameEffects::Objects::Belief> o;
        loadFrom >> o;
        object = std::static_pointer_cast<GameEffects::IModifierObject>(o);
        return loadFrom;
    } else if (typeId == ::Types::guid_t{0x4cc798de, 0x25c9, 0x41ea,
                                         {0x8a, 0xad, 0xaa, 0x5f, 0xc2, 0x5f, 0xdc, 0xf7}}) {
        std::shared_ptr<GameEffects::Objects::Congress> o;
        loadFrom >> o;
        object = std::static_pointer_cast<GameEffects::IModifierObject>(o);
        return loadFrom;
    }

    return loadFrom;
}

// Linux XP2 RVA 0x23f84f0
OStream& operator<<(OStream& saveTo, const GameEffects::ModifierObjectReferenceList& readFrom) {
    uint32_t size = 0;
    for (const auto& item : readFrom) {
        if (item && !item->IsTemporary())
            ++size;
    }
    saveTo << size;

    for (auto item : readFrom) {
        if (item && !item->IsTemporary())
            saveTo << item;
    }
    return saveTo;
}

} // namespace Serialization
