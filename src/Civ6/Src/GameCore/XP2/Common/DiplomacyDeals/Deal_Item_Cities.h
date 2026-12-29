#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Diplomacy::Deal { class Instance; }
namespace GameCore::Player { class CityID; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }
struct lua_State;

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Diplomacy::Deal::Item {

class Cities : public GameCore::Diplomacy::Deal::Item::Instance {
    static uint ms_uiTypeHash;
public:
    // XP2 declaration 0x2c6e510
    Cities();
    // XP2 declaration 0x2c6e5c0
    // XP2 declaration 0x2c6e5d0
    virtual ~Cities();
    // XP2 declaration 0x2c6fe70
    virtual uint GetType() const;
    // XP2 declaration 0x2c6e5f0
    virtual void DoTurn(uint dealId);
    // XP2 declaration 0x2c6e600
    virtual void Enact(uint dealId);
    // XP2 declaration 0x2c6e970
    virtual const char * ItemDescription(char * pszBuffer, size_t uiBufferSize) const;
    // XP2 declaration 0x2c6eaa0
    virtual GameCore::Diplomacy::Deal::ValidationResult IsValid(const GameCore::Diplomacy::Deal::Instance * pkDeal, GameCore::Diplomacy::Deal::ResultsType * pkResults) const;
    // XP2 declaration 0x2c6f7c0
    virtual void SetValueType(const GameCore::Diplomacy::Deal::Item::Instance::ValueType & kValue);
    // XP2 declaration 0x2c6f800
    virtual const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c6f830
    virtual const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c6f5f0
    virtual GameCore::Diplomacy::Deal::Item::Types GetValueCategory() const;
    // XP2 declaration 0x2c6fe80
    virtual bool HasPossibleValues() const;
    // XP2 declaration 0x2c6fe90
    virtual bool HasPossibleDurations() const;
    // XP2 declaration 0x2c6fea0
    virtual bool HasPossibleAmounts() const;
    // XP2 declaration 0x2c6fa20
    virtual void MakeAssociated(GameCore::Diplomacy::Deal::ItemArray & kList) const;
    // XP2 declaration 0x2c6fe00
    virtual bool ValidateAssociated(GameCore::Diplomacy::Deal::Item::Instance & kItem) const;
    // XP2 declaration 0x2c6f600
    virtual bool IsEquivalent(const GameCore::Diplomacy::Deal::Item::Instance & kItem) const;
    // XP2 declaration 0x2c6f6f0
    virtual bool IsMutuallyExclusiveWith(const GameCore::Diplomacy::Deal::Item::Instance & kItem) const;
    // XP2 declaration 0x2c6f700
    virtual void OnRemoveFromDeal(GameCore::Diplomacy::Deal::Instance * pkParentDeal);
    // XP2 declaration 0x2c6ec80
    virtual GameCore::Diplomacy::Deal::Item::Instance & operator=(const GameCore::Diplomacy::Deal::Item::Instance & rhs);
    // XP2 declaration 0x2c6ecc0
    virtual void Read(::Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x2c6ece0
    virtual void Write(::Serialization::OStream & kSaveTo);
    // XP2 declaration 0x2c6f270
    virtual void SetPossibleTableItems(lua_State * L, GameCore::PlayerTypes aiPlayer);
    // XP2 declaration 0x2c6f660
    GameCore::Player::CityID GetCityComponentID() const;
    // XP2 declaration 0x2c6fe40
    uint GetCityID() const;
    // XP2 declaration 0x2c6e560
    void SetCityID(uint uiCityID);
    // XP2 declaration 0x2c6ea00
    const GameCore::City::Instance * GetCity() const;
    // XP2 declaration 0x2c6e8d0
    GameCore::City::Instance * EditCity();
    // XP2 declaration 0x2c6ed00
    static GameCore::Diplomacy::Deal::Item::Cities * Create();
    // XP2 declaration 0x2c6ed70
    static void CreatePossible(const GameCore::Diplomacy::Deal::Instance * pkForDeal, GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, uint uiSubType, GameCore::Diplomacy::Deal::ItemArray & kItems);
    // XP2 declaration 0x2c6fe50
    static uint TranslateValueType(uint uiForSubType, uint eValueType);
};

} // namespace GameCore::Diplomacy::Deal::Item

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

namespace GameCore::Diplomacy::Deal::Item {
inline uint Cities::GetCityID() const { return static_cast<uint>(GetValueType()); }
}
namespace GameCore::Diplomacy::Deal::Item {
inline uint Cities::GetType() const { return ms_uiTypeHash; }
}

namespace GameCore::Diplomacy::Deal::Item {
inline uint Cities::TranslateValueType(uint uiForSubType, uint eValueType) { return eValueType; }
}

// Linux XP2 RVA 0x2c6fe80
inline bool GameCore::Diplomacy::Deal::Item::Cities::HasPossibleValues() const {
    return true;
}

// Linux XP2 RVA 0x2c6fe90
inline bool GameCore::Diplomacy::Deal::Item::Cities::HasPossibleDurations() const {
    return false;
}

// Linux XP2 RVA 0x2c6fea0
inline bool GameCore::Diplomacy::Deal::Item::Cities::HasPossibleAmounts() const {
    return false;
}
