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

class GreatWork : public GameCore::Diplomacy::Deal::Item::Instance {
    static uint ms_uiTypeHash;
    GameCore::GreatWorkListIndex m_iHeldGreatWork;
public:
    // XP2 declaration 0x2c71060
    GreatWork();
    // XP2 declaration 0x2c71110
    // XP2 declaration 0x2c71120
    virtual ~GreatWork();
    // XP2 declaration 0x2c71cd0
    virtual uint GetType() const;
    // XP2 declaration 0x2c71140
    virtual void DoTurn(uint dealId);
    // XP2 declaration 0x2c71150
    virtual void Enact(uint dealId);
    // XP2 declaration 0x2c71300
    virtual void PostEnact(uint dealId);
    // XP2 declaration 0x2c71c30
    virtual const char * ItemDescription(char * pszBuffer, size_t uiBufferSize) const;
    // XP2 declaration 0x2c71350
    virtual GameCore::Diplomacy::Deal::ValidationResult IsValid(const GameCore::Diplomacy::Deal::Instance * deal, GameCore::Diplomacy::Deal::ResultsType * pkResults) const;
    // XP2 declaration 0x2c71af0
    virtual GameCore::Diplomacy::Deal::Item::Types GetValueCategory() const;
    // XP2 declaration 0x2c71b00
    virtual void SetValueType(const GameCore::Diplomacy::Deal::Item::Instance::ValueType & kValue);
    // XP2 declaration 0x2c71b40
    virtual const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c71bc0
    virtual const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c71ce0
    virtual bool HasPossibleValues() const;
    // XP2 declaration 0x2c71cf0
    virtual bool HasPossibleDurations() const;
    // XP2 declaration 0x2c71d00
    virtual bool HasPossibleAmounts() const;
    // XP2 declaration 0x2c716b0
    virtual GameCore::Diplomacy::Deal::Item::Instance & operator=(const GameCore::Diplomacy::Deal::Item::Instance & rhs);
    // XP2 declaration 0x2c716f0
    virtual bool IsEquivalent(const GameCore::Diplomacy::Deal::Item::Instance & kItem) const;
    // XP2 declaration 0x2c71730
    virtual bool IsMutuallyExclusiveWith(const GameCore::Diplomacy::Deal::Item::Instance & kItem) const;
    // XP2 declaration 0x2c71740
    virtual void Read(::Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x2c71760
    virtual void Write(::Serialization::OStream & kSaveTo);
    // XP2 declaration 0x2c71a30
    virtual void SetPossibleTableItems(lua_State * L, GameCore::PlayerTypes aiPlayer);
    // XP2 declaration 0x2c71c60
    GameCore::GreatWorkListIndex GetGreatWorkIndex() const;
    // XP2 declaration 0x2c710b0
    void SetGreatWorkIndex(GameCore::GreatWorkListIndex iIndex);
    // XP2 declaration 0x2c71780
    static GameCore::Diplomacy::Deal::Item::GreatWork * Create();
    // XP2 declaration 0x2c717f0
    static void CreatePossible(const GameCore::Diplomacy::Deal::Instance * pkForDeal, GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, uint uiSubType, GameCore::Diplomacy::Deal::ItemArray & kItems);
    // XP2 declaration 0x2c71cc0
    static uint TranslateValueType(uint uiForSubType, uint eValueType);
};

} // namespace GameCore::Diplomacy::Deal::Item

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
namespace GameCore::Diplomacy::Deal::Item {
inline uint GreatWork::GetType() const { return ms_uiTypeHash; }
}

namespace GameCore::Diplomacy::Deal::Item {
inline uint GreatWork::TranslateValueType(uint uiForSubType, uint eValueType) { return eValueType; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline GreatWorkListIndex GreatWork::GetGreatWorkIndex() const { return static_cast<GreatWorkListIndex>(static_cast<int>(GetValueType())); }
}

// Linux XP2 RVA 0x2c71ce0
inline bool GameCore::Diplomacy::Deal::Item::GreatWork::HasPossibleValues() const {
    return false;
}

// Linux XP2 RVA 0x2c71cf0
inline bool GameCore::Diplomacy::Deal::Item::GreatWork::HasPossibleDurations() const {
    return false;
}

// Linux XP2 RVA 0x2c71d00
inline bool GameCore::Diplomacy::Deal::Item::GreatWork::HasPossibleAmounts() const {
    return true;
}
