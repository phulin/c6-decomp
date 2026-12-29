#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_SimpleModifierDefinition.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include <utility>
#include <vector>
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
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
#include <cstdint>
#include <memory>
#include "Reconstruction/src/MSVC2012.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ObjectPool.h"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include <algorithm>
#include <functional>
#include <iterator>
#include "Civ6/Src/GameCore/Shared/Stopwatch.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Shared/Stopwatch.inl"
#include <string>
#include <tuple>
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.h"

static unsigned char ModifierDefinition_CurrentVersion = 3;

namespace Serialization {

template<class T, class Allocator>
OStream& operator<<(OStream&, const std::vector<T, Allocator>&);

template<class T, class Allocator>
IStream& operator>>(IStream&, std::vector<T, Allocator>&);

// Linux XP2 RVA 0x23f7fe0
OStream& operator<<(OStream& saveTo, const GameEffects::ModifierDefinitionReference& definition) {
    const auto id = definition->GetId();
    const auto typeId = definition->GetTypeId();
    const bool permanent = definition->IsPermanent();
    const bool runOnce = definition->IsRunOnce();
    const bool newOnly = definition->IsNewOnly();
    const bool repeatable = definition->IsRepeatable();
    const auto ownerRequirementSetId = definition->GetOwnerRequirementSetId();
    const auto subjectRequirementSetId = definition->GetSubjectRequirementSetId();
    const auto arguments = definition->GetArguments();
    const auto ownerStackLimit = definition->GetOwnerStackLimit();
    const auto subjectStackLimit = definition->GetSubjectStackLimit();

    saveTo << ModifierDefinition_CurrentVersion;
    saveTo << id;
    saveTo << typeId;
    saveTo << permanent;
    saveTo << runOnce;
    saveTo << ownerRequirementSetId;
    saveTo << subjectRequirementSetId;
    saveTo << arguments;
    saveTo << newOnly;
    saveTo << ownerStackLimit;
    saveTo << subjectStackLimit;
    saveTo << repeatable;
    return saveTo;
}

// Linux XP2 RVA 0x23f81d0
IStream& operator>>(IStream& loadFrom, GameEffects::ModifierDefinitionReference& definition) {
    unsigned char version = 0;
    loadFrom >> version;

    GameEffects::ModifierId id;
    loadFrom >> id;

    GameEffects::ModifierTypeId typeId;
    loadFrom >> typeId;

    bool permanent = false;
    loadFrom >> permanent;

    bool runOnce = false;
    loadFrom >> runOnce;

    GameEffects::RequirementSetId ownerRequirementSetId;
    loadFrom >> ownerRequirementSetId;

    GameEffects::RequirementSetId subjectRequirementSetId;
    loadFrom >> subjectRequirementSetId;

    GameEffects::ArgumentList arguments;
    loadFrom >> arguments;

    bool newOnly = false;
    bool repeatable = false;
    unsigned short subjectStackLimit = 0;
    unsigned short ownerStackLimit = 0;
    if (version >= 2) {
        loadFrom >> newOnly;
        loadFrom >> ownerStackLimit;
        loadFrom >> subjectStackLimit;
        if (version >= 3) {
            loadFrom >> repeatable;
        }
    }

    GameEffects::ModifierFlags flags;
    flags.Permanent = permanent;
    flags.RunOnce = runOnce;
    flags.NewOnly = newOnly;
    flags.Repeatable = repeatable;
    definition.reset(new GameEffects::SimpleModifierDefinition(
        std::move(id), typeId, flags, std::move(arguments),
        std::move(ownerRequirementSetId), std::move(subjectRequirementSetId),
        ownerStackLimit, subjectStackLimit));
    return loadFrom;
}

} // namespace Serialization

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

// Linux XP2 RVA 0x23f8720
OStream& operator<<(OStream& saveTo, const GameEffects::ArgumentDefinition& readFrom) {
    GameEffects::ArgumentString version = "a";
    saveTo << version;
    saveTo << readFrom.Name;
    saveTo << readFrom.Value;
    saveTo << readFrom.Function;
    saveTo << readFrom.Extra;
    saveTo << readFrom.SecondExtra;
    return saveTo;
}

// Linux XP2 RVA 0x23f87e0
IStream& operator>>(IStream& loadFrom, GameEffects::ArgumentDefinition& writeTo) {
    GameEffects::ArgumentString charVersion;
    int version;
    loadFrom >> charVersion;
    if (charVersion.length() == 1) {
        version = charVersion.at(0) - 'a' + 1;
        loadFrom >> writeTo.Name;
    } else {
        version = 0;
        writeTo.Name = charVersion;
    }

    loadFrom >> writeTo.Value;
    loadFrom >> writeTo.Function;
    loadFrom >> writeTo.Extra;
    if (version > 0) {
        loadFrom >> writeTo.SecondExtra;
    }
    return loadFrom;
}

} // namespace Serialization

static unsigned char ModifierSystem_CurrentVersion = 5;

namespace Serialization {

template<class T, class Allocator>
OStream& operator<<(OStream&, const std::vector<T, Allocator>&);
template<class T, class Allocator>
IStream& operator>>(IStream&, std::vector<T, Allocator>&);

// Linux XP2 RVA 0x23f5750
OStream& operator<<(OStream& saveTo, const GameEffects::ModifierSystem& modifierSystem) {
    saveTo << ModifierSystem_CurrentVersion;

    saveTo << modifierSystem.GetNextModifierId();

    std::vector<std::shared_ptr<GameEffects::IModifier>,
                GameEffects::Memory::Allocator<std::shared_ptr<GameEffects::IModifier>>> modifiers =
        modifierSystem.GetAllModifiers();
    std::vector<GameEffects::ModifierDefinitionReference> persist_definitions;
    {
        std::MSVC2012::unordered_set<GameEffects::IModifierDefinition*,
                                     std::MSVC2012::hash<GameEffects::IModifierDefinition*>,
                                     std::equal_to<GameEffects::IModifierDefinition*>,
                                     std::allocator<GameEffects::IModifierDefinition*>> definitions;
        persist_definitions.reserve(modifiers.size());
        for (const auto& modifier : modifiers) {
            const auto& definition = modifier->GetDefinition();
            const auto it = definitions.find(definition.get());
            if (it == definitions.end()) {
                definitions.emplace(definition.get());
                persist_definitions.emplace_back(definition);
            }
        }
    }

    saveTo << static_cast<uint32_t>(persist_definitions.size());
    for (const auto& definition : persist_definitions) saveTo << definition;

    saveTo << static_cast<uint32_t>(modifiers.size());

    for (auto& modifier : modifiers) {
        const auto& owner = modifier->GetOwner();
        const auto& definition = modifier->GetDefinition();
        const auto subjects = modifier->GetSubjects();
        const auto ignoredObjects = modifier->GetIgnoredObjects();
        const auto trackedObjects = modifier->GetTrackedObjects();
        const auto it = std::find(persist_definitions.begin(), persist_definitions.end(), definition);
        uint32_t definitionIndex = static_cast<uint32_t>(std::distance(persist_definitions.begin(), it));

        std::vector<int> persistSubjects;
        persistSubjects.reserve(subjects.size());
        std::vector<int> persistTrackedObjects;
        persistTrackedObjects.reserve(trackedObjects.size());
        std::vector<int> persistIgnoredObjects;
        persistIgnoredObjects.reserve(ignoredObjects.size());

        auto getInstanceId = [](const GameEffects::ModifierObjectReference& object) {
            if (!object || object->IsTemporary()) return 0;
            return object->GetInstanceId();
        };
        std::transform(subjects.begin(), subjects.end(), std::back_inserter(persistSubjects), getInstanceId);
        std::transform(trackedObjects.begin(), trackedObjects.end(),
                       std::back_inserter(persistTrackedObjects), getInstanceId);
        std::transform(ignoredObjects.begin(), ignoredObjects.end(),
                       std::back_inserter(persistIgnoredObjects), getInstanceId);

        ASL::StdLib::Sort::sort(persistSubjects.begin(), persistSubjects.end());
        ASL::StdLib::Sort::sort(persistTrackedObjects.begin(), persistTrackedObjects.end());
        ASL::StdLib::Sort::sort(persistIgnoredObjects.begin(), persistIgnoredObjects.end());
        persistSubjects.erase(std::remove(persistSubjects.begin(), persistSubjects.end(), 0),
                              persistSubjects.end());
        persistTrackedObjects.erase(std::remove(persistTrackedObjects.begin(), persistTrackedObjects.end(), 0),
                                    persistTrackedObjects.end());
        persistIgnoredObjects.erase(std::remove(persistIgnoredObjects.begin(), persistIgnoredObjects.end(), 0),
                                    persistIgnoredObjects.end());

        saveTo << owner->GetInstanceId();
        saveTo << definitionIndex;
        Serialization::operator<<(saveTo, persistSubjects);
        saveTo << modifier->IsActivated();
        saveTo << modifier->WasActivated();
        saveTo << modifier->GetInstanceId();
        Serialization::operator<<(saveTo, persistTrackedObjects);
        Serialization::operator<<(saveTo, persistIgnoredObjects);
    }

    return saveTo;
}

// Linux XP2 RVA 0x23f7030
IStream& operator>>(IStream& loadFrom, GameEffects::ModifierSystem& modifierSystem) {
    unsigned char version = 0;
    loadFrom >> version;

    if (version >= 3) {
        int nextModifierId = 0;
        loadFrom >> nextModifierId;
        modifierSystem.SetNextModifierId(nextModifierId);
    } else {
        modifierSystem.SetNextModifierId(0);
    }

    std::vector<GameEffects::ModifierDefinitionReference> definitions;
    if (version >= 5) {
        uint32_t count;
        loadFrom >> count;
        definitions.reserve(count);
        for (uint32_t i = 0; i < count; ++i) {
            GameEffects::ModifierDefinitionReference definition;
            loadFrom >> definition;
            definitions.emplace_back(std::move(definition));
        }
    }

    if (version >= 5) {
        GameEffects::ObjectPool* pool = GameEffects::GetObjectPool();

        uint32_t modifierCount = 0;
        loadFrom >> modifierCount;
        for (uint32_t i = 0; i < modifierCount; ++i) {
            int ownerId = 0;
            GameEffects::ModifierObjectReference owner;
            GameEffects::ModifierDefinitionReference definition;
            std::vector<int> subjectIds;
            GameEffects::ModifierObjectReferenceList subjects;
            std::vector<int> trackedObjectIds;
            GameEffects::ModifierObjectReferenceList trackedObjects;
            std::vector<int> ignoredObjectIds;
            GameEffects::ModifierObjectReferenceList ignoredObjects;
            bool bActivated = false;
            bool bWasActivated = false;

            loadFrom >> ownerId;
            uint32_t index = 0;
            loadFrom >> index;
            definition = definitions[index];

            Serialization::operator>>(loadFrom, subjectIds);
            loadFrom >> bActivated;
            loadFrom >> bWasActivated;
            int instanceId = 0;
            loadFrom >> instanceId;
            Serialization::operator>>(loadFrom, trackedObjectIds);
            Serialization::operator>>(loadFrom, ignoredObjectIds);

            auto getObjectById = [&pool](int id) { return pool->FindObject(id); };
            owner = getObjectById(ownerId);
            subjects.reserve(subjectIds.size());
            std::transform(subjectIds.begin(), subjectIds.end(), std::back_inserter(subjects), getObjectById);
            trackedObjects.reserve(trackedObjectIds.size());
            std::transform(trackedObjectIds.begin(), trackedObjectIds.end(), std::back_inserter(trackedObjects), getObjectById);
            ignoredObjects.reserve(ignoredObjectIds.size());
            std::transform(ignoredObjectIds.begin(), ignoredObjectIds.end(), std::back_inserter(ignoredObjects), getObjectById);

            auto result = modifierSystem.AttachModifierWithState(
                owner, std::move(definition), std::move(subjects), std::move(trackedObjects),
                std::move(ignoredObjects), bActivated, bWasActivated, instanceId);
        }
    } else {
        uint32_t count = 0;
        loadFrom >> count;
        for (uint32_t i = 0; i < count; ++i) {
            GameEffects::ModifierObjectReference owner;
            GameEffects::ModifierDefinitionReference definition;
            GameEffects::ModifierObjectReferenceList subjects;
            GameEffects::ModifierObjectReferenceList trackedObjects;
            GameEffects::ModifierObjectReferenceList ignoredObjects;
            bool bActivated = false;
            bool bWasActivated = false;

            loadFrom >> owner;
            loadFrom >> definition;
            loadFrom >> subjects;
            loadFrom >> bActivated;
            if (version > 0) loadFrom >> bWasActivated;
            int instanceId = 0;
            if (version >= 3) {
                loadFrom >> instanceId;
            } else {
                instanceId = modifierSystem.GetNextModifierId();
                modifierSystem.SetNextModifierId(instanceId + 1);
            }
            if (version >= 4) {
                loadFrom >> trackedObjects;
                loadFrom >> ignoredObjects;
            }

            auto result = modifierSystem.AttachModifierWithState(
                owner, std::move(definition), std::move(subjects), std::move(trackedObjects),
                std::move(ignoredObjects), bActivated, bWasActivated, instanceId);
        }
    }

    return loadFrom;
}

} // namespace Serialization

static unsigned char Instance_CurrentVersion = 4;

namespace Serialization {

// Linux XP2 RVA 0x23f4b20
OStream& operator<<(OStream& saveTo, const GameEffects::Instance& readFrom) {
    const std::string guard = "GAME_EFFECTS";
    saveTo << guard;
    saveTo << Instance_CurrentVersion;

    GameEffects::ObjectPool* pool = GameEffects::GetObjectPool();
    pool->Trim();
    auto& weak = pool->GetObjects();
    GameEffects::ModifierObjectReferenceList objects;
    objects.reserve(weak.size());
    for (auto& o : weak) {
        auto& w = std::get<1>(o);
        auto sp = w.lock();
        if (sp && !sp->IsTemporary()) {
            objects.push_back(std::move(sp));
        }
    }

    saveTo << static_cast<unsigned int>(objects.size());
    for (auto& o : objects) {
        saveTo << o->GetInstanceId();
        saveTo << o;
    }

    saveTo << readFrom.GetRequirementSystem();
    saveTo << readFrom.GetModifierSystem();
    saveTo << guard;
    return saveTo;
}

// Linux XP2 RVA 0x23f5e70
IStream& operator>>(IStream& loadFrom, GameEffects::Instance& instance) {
    GameCore::Stopwatch kStopwatch("Game Effects Deserialization", 0, nullptr, 0, false, true);
    const std::string guard = "GAME_EFFECTS";
    std::string startGuardValue;
    loadFrom >> startGuardValue;

    unsigned char version = 0;
    loadFrom >> version;

    GameEffects::ObjectPool* pool = GameEffects::GetObjectPool();
    GameEffects::ModifierObjectReferenceList temporaryObjects;
    if (version >= 4) {
        GameEffects::ObjectPool* pool = GameEffects::GetObjectPool();
        pool->Trim();
        uint32_t count = 0;
        loadFrom >> count;
        temporaryObjects.reserve(count);
        for (uint32_t i = 0; i < count; ++i) {
            int instanceId = 0;
            loadFrom >> instanceId;
            pool->SetNextInstanceId(instanceId);

            GameEffects::ModifierObjectReference o;
            loadFrom >> o;
            if (o) {
                temporaryObjects.push_back(std::move(o));
            }
        }
    }

    if (version <= 2) {
        GameEffects::ModifierSystem& modifierSystem = instance.GetModifierSystem();
        loadFrom >> modifierSystem;
        if (version >= 2) {
            GameEffects::RequirementSystem& requirementSystem = instance.GetRequirementSystem();
            loadFrom >> requirementSystem;
        }
    } else {
        GameEffects::RequirementSystem& requirementSystem = instance.GetRequirementSystem();
        loadFrom >> requirementSystem;
        GameEffects::ModifierSystem& modifierSystem = instance.GetModifierSystem();
        loadFrom >> modifierSystem;
        requirementSystem.ReleaseTemporaryRequirements();
    }
    temporaryObjects.clear();

    pool->Trim();
    std::string endGuardValue;
    loadFrom >> endGuardValue;
    return loadFrom;
}

} // namespace Serialization

static unsigned char RequirementSystem_CurrentVersion = 3;

namespace Serialization {

// Linux XP2 RVA 0x23f54c0
OStream& operator<<(OStream& saveTo, const GameEffects::RequirementSystem& requirementSystem) {
    saveTo << RequirementSystem_CurrentVersion;
    auto reqs = requirementSystem.GetAllRequirements();
    uint32_t size = 0;
    for (auto& req : reqs) {
        if (req->IsEphemeral()) continue;
        const auto& definition = req->GetDefinition();
        if (!definition) continue;
        if (definition->GetId().empty()) continue;
        const auto& subject = req->GetSubject();
        const auto& context = req->GetContext();
        if (!subject) continue;
        if (subject->IsTemporary()) continue;
        if (context && context->IsTemporary()) continue;
        ++size;
    }
    saveTo << size;

    for (auto& req : reqs) {
        if (req->IsEphemeral()) continue;
        const auto& definition = req->GetDefinition();
        if (!definition) continue;
        if (definition->GetId().empty()) continue;
        const auto& subject = req->GetSubject();
        const auto& context = req->GetContext();
        if (!subject) continue;
        if (subject->IsTemporary()) continue;
        if (context && context->IsTemporary()) continue;

        saveTo << req->GetDefinition()->GetId();
        {
            int id = context ? context->GetInstanceId() : 0;
            saveTo << id;
        }
        {
            int id = subject->GetInstanceId();
            saveTo << id;
        }
        const unsigned char state = static_cast<unsigned char>(req->GetState());
        saveTo << state;
    }
    return saveTo;
}

// Linux XP2 RVA 0x23f7d20
IStream& operator>>(IStream& loadFrom, GameEffects::RequirementSystem& requirementSystem) {
    unsigned char version = 0;
    loadFrom >> version;
    if (version < 2) return loadFrom;

    uint32_t count = 0;
    loadFrom >> count;
    requirementSystem.ReserveTemporaryRequirements(count);
    if (count == 0) return loadFrom;

    uint32_t i = 0;
    do {
        {
            std::string requirementId;
            GameEffects::ModifierObjectReference context;
            GameEffects::ModifierObjectReference subject;
            unsigned char state = 1;
            loadFrom >> requirementId;

            if (version >= 3) {
                int contextId = 0;
                int subjectId = 0;
                loadFrom >> contextId;
                loadFrom >> subjectId;
                GameEffects::ObjectPool* pool = GameEffects::GetObjectPool();
                context = pool->FindObject(contextId);
                subject = pool->FindObject(subjectId);
            } else {
                loadFrom >> context;
                loadFrom >> subject;
            }

            loadFrom >> state;
            if (subject) {
                auto requirement = requirementSystem.GetRequirement(context, subject, requirementId);
                if (requirement && !requirement->IsEphemeral()) {
                    requirement->ForceState(static_cast<GameEffects::RequirementState>(state));
                    requirementSystem.AddTemporaryRequirement(std::move(requirement));
                }
            }
        }
        ++i;
    } while (i < count);
    return loadFrom;
}

} // namespace Serialization

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"

namespace Serialization {

// Linux XP2 RVA 0x23f8480
::Serialization::IStream & operator>>(::Serialization::IStream & in, GameEffects::ModifierObjectReferenceList & objects) {
    unsigned count = 0;
    in >> count;
    objects.resize(count);
    for (unsigned i = 0; i < count; ++i) in >> objects[i];
    return in;
}

// Linux XP2 RVA 0x23f85e0
::Serialization::OStream & operator<<(::Serialization::OStream & out, const ::Types::GUID & guid) {
    out << guid.data1;
    out << guid.data2;
    out << guid.data3;
    out << guid.data4[0];
    out << guid.data4[1];
    out << guid.data4[2];
    out << guid.data4[3];
    out << guid.data4[4];
    out << guid.data4[5];
    out << guid.data4[6];
    out << guid.data4[7];
    return out;
}

// Linux XP2 RVA 0x23f8680
::Serialization::IStream & operator>>(::Serialization::IStream & in, ::Types::GUID & guid) {
    in >> guid.data1;
    in >> guid.data2;
    in >> guid.data3;
    in >> guid.data4[0];
    in >> guid.data4[1];
    in >> guid.data4[2];
    in >> guid.data4[3];
    in >> guid.data4[4];
    in >> guid.data4[5];
    in >> guid.data4[6];
    in >> guid.data4[7];
    return in;
}

} // namespace Serialization
