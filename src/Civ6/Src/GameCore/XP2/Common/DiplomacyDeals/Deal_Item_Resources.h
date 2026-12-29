#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Diplomacy::Deal { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }
struct lua_State;

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Diplomacy::Deal::Item {

class Resources : public GameCore::Diplomacy::Deal::Item::Instance {
    int m_iAmount;
    static uint ms_uiTypeHash;
public:
    // XP2 declaration 0x2c72b90
    Resources();
    // XP2 declaration 0x2c72c40
    // XP2 declaration 0x2c72d70
    virtual ~Resources();
    // XP2 declaration 0x2c73a10
    virtual uint GetType() const;
    // XP2 declaration 0x2c72d90
    virtual void DoTurn(uint dealId);
    // XP2 declaration 0x2c72db0
    virtual void Enact(uint dealId);
    // XP2 declaration 0x2c72f50
    virtual const char * ItemDescription(char * pszBuffer, size_t uiBufferSize) const;
    // XP2 declaration 0x2c72fd0
    virtual GameCore::Diplomacy::Deal::ValidationResult IsValid(const GameCore::Diplomacy::Deal::Instance * pkDeal, GameCore::Diplomacy::Deal::ResultsType * pkResults) const;
    // XP2 declaration 0x2c738c0
    virtual int GetAmount() const;
    // XP2 declaration 0x2c738d0
    virtual void SetAmount(int iAmount);
    // XP2 declaration 0x2c738e0
    virtual int GetMaxAmount() const;
    // XP2 declaration 0x2c73730
    virtual void SetValueType(const GameCore::Diplomacy::Deal::Item::Instance::ValueType & kValue);
    // XP2 declaration 0x2c73780
    virtual const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c737c0
    virtual const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c73770
    virtual GameCore::Diplomacy::Deal::Item::Types GetValueCategory() const;
    // XP2 declaration 0x2c73a20
    virtual bool HasPossibleValues() const;
    // XP2 declaration 0x2c73a30
    virtual bool HasPossibleDurations() const;
    // XP2 declaration 0x2c73a40
    virtual bool HasPossibleAmounts() const;
    // XP2 declaration 0x2c73220
    virtual GameCore::Diplomacy::Deal::Item::Instance & operator=(const GameCore::Diplomacy::Deal::Item::Instance & rhs);
    // XP2 declaration 0x2c73800
    virtual bool IsEquivalent(const GameCore::Diplomacy::Deal::Item::Instance & kItem) const;
    // XP2 declaration 0x2c73860
    virtual bool IsMutuallyExclusiveWith(const GameCore::Diplomacy::Deal::Item::Instance & kItem) const;
    // XP2 declaration 0x2c73270
    virtual void Read(::Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x2c732c0
    virtual void Write(::Serialization::OStream & kSaveTo);
    // XP2 declaration 0x2c736a0
    virtual void SetPossibleTableItems(lua_State * L, GameCore::PlayerTypes aiPlayer);
    // XP2 declaration 0x2c739f0
    GameCore::ResourceTypes GetResource() const;
    // XP2 declaration 0x2c72be0
    void SetResource(GameCore::ResourceTypes eResource);
    // XP2 declaration 0x2c73110
    static int GetRemainingResourceAmount(GameCore::PlayerTypes eFromPlayer, GameCore::ResourceTypes eResource, const GameCore::Diplomacy::Deal::Instance * pkForDeal);
    // XP2 declaration 0x2c73650
    static bool CanTrade(GameCore::ResourceTypes eResource);
    // XP2 declaration 0x2c73410
    static GameCore::Diplomacy::Deal::Item::Resources * Create();
    // XP2 declaration 0x2c73480
    static void CreatePossible(const GameCore::Diplomacy::Deal::Instance * pkForDeal, GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, uint uiSubType, GameCore::Diplomacy::Deal::ItemArray & kItems);
    // XP2 declaration 0x2c73690
    static uint TranslateValueType(uint uiForSubType, uint eValueType);
private:
    // XP2 declaration 0x2c72c80
    void Revoke();
    // XP2 declaration 0x2c73300
    virtual void ReadParameters(::Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x2c73390
    virtual void WriteParameters(::Serialization::OStream & kSaveTo);
};

} // namespace GameCore::Diplomacy::Deal::Item

#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"

namespace GameCore::Diplomacy::Deal::Item {
inline uint Resources::GetType() const { return ms_uiTypeHash; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline ResourceTypes Resources::GetResource() const { return static_cast<ResourceTypes>(static_cast<int>(GetValueType())); }
}

// Linux XP2 RVA 0x2c73a20
inline bool GameCore::Diplomacy::Deal::Item::Resources::HasPossibleValues() const {
    return false;
}

// Linux XP2 RVA 0x2c73a30
inline bool GameCore::Diplomacy::Deal::Item::Resources::HasPossibleDurations() const {
    return false;
}

// Linux XP2 RVA 0x2c73a40
inline bool GameCore::Diplomacy::Deal::Item::Resources::HasPossibleAmounts() const {
    return true;
}
