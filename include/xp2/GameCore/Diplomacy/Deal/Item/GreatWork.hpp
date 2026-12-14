#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Diplomacy/Deal/Item/Instance.hpp"

namespace xp2::GameCore::Diplomacy::Deal::Item {

class GreatWork : public GameCore::Diplomacy::Deal::Item::Instance {
public:
    // XP2 declaration 0x2c71110
    // XP2 declaration 0x2c71120
    virtual ~GreatWork();
    // XP2 declaration 0x2c71b40
    virtual const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c71bc0
    virtual const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c71c30
    virtual const char * ItemDescription(char * pszBuffer, size_t uiBufferSize) const;
private:
    unsigned int ms_uiTypeHash;
    GameCore::GreatWorkListIndex m_iHeldGreatWork;  // 0x8c
};

} // namespace xp2::GameCore::Diplomacy::Deal::Item
