#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class HeroClass; }
namespace GameCore::Definition { class UnitCommand; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class HeroClassUnitCommand final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_HeroClassTypeHash;
    uint32 m_UnitCommandTypeHash;
    ::String::Basic m_HeroClassType;
    ::String::Basic m_UnitCommandType;
    GameCore::Optional<bool> m_Passive;
    const GameCore::Definition::HeroClass * m_HeroClassReference;
    const GameCore::Definition::UnitCommand * m_UnitCommandReference;
public:
    // XP2 declaration 0x2239e10
    HeroClassUnitCommand() = default;
    // XP2 declaration 0x227d280
    // XP2 declaration 0x227d2b0
    virtual ~HeroClassUnitCommand();
    HeroClassUnitCommand(const GameCore::Definition::HeroClassUnitCommand &);
    HeroClassUnitCommand(GameCore::Definition::HeroClassUnitCommand &&);
    GameCore::Definition::HeroClassUnitCommand & operator=(const GameCore::Definition::HeroClassUnitCommand &);
    GameCore::Definition::HeroClassUnitCommand & operator=(GameCore::Definition::HeroClassUnitCommand &&);
    // XP2 declaration 0x2296bb0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2239e80
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22dd580
    void SetCollectionIndex(uint32 index);
    const char * GetHeroClassType() const;
    uint32 GetHeroClassTypeHash() const;
    // XP2 declaration 0x21fee90
    void SetHeroClassType(const char * heroClassType);
    // XP2 declaration 0x265b350
    GameCore::Optional<bool> IsPassive() const;
    // XP2 declaration 0x2239e90
    void SetIsPassive(const GameCore::Optional<bool> & passive);
    const char * GetUnitCommandType() const;
    // XP2 declaration 0x265b330
    uint32 GetUnitCommandTypeHash() const;
    // XP2 declaration 0x21feed0
    void SetUnitCommandType(const char * unitCommandType);
    // XP2 declaration 0x265b340
    const GameCore::Definition::HeroClass * GetHeroClassReference() const;
    // XP2 declaration 0x2296bd0
    void SetHeroClassReference(const GameCore::Definition::HeroClass * heroClassReference);
    const GameCore::Definition::UnitCommand * GetUnitCommandReference() const;
    // XP2 declaration 0x2296c60
    void SetUnitCommandReference(const GameCore::Definition::UnitCommand * unitCommandReference);
    // XP2 declaration 0x231ca20
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
