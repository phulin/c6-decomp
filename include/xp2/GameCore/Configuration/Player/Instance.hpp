#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Configuration::Player {

class Instance {
public:
    // XP2 declaration 0x28eae80
    void UnInitialize();
    // XP2 declaration 0x28eb2f0
    const char * GetCivilizationLevelTypeName() const;
    // XP2 declaration 0x28ebf40
    const char * GetAgendaTypeName() const;
    // XP2 declaration 0x28ebf60
    void SetStartingEraTypeName(const char * pszTypeName);
    // XP2 declaration 0x28ec020
    GameCore::PlayerColorTypes GetColor() const;
    // XP2 declaration 0x28ec0b0
    const char * GetStartingEraTypeName(bool bReturnUnresolvedTypes) const;
    // XP2 declaration 0x28ec240
    bool IsAI() const;
    // XP2 declaration 0x28ec250
    bool IsClosed() const;
    // XP2 declaration 0x28ec260
    bool IsLocked() const;
    // XP2 declaration 0x28ec280
    void SetLocked(bool bState);
    // XP2 declaration 0x28ec310
    bool IsAlive() const;
    // XP2 declaration 0x28ec340
    bool IsBarbarian() const;
private:
    GameCore::PlayerTypes m_eID;  // 0x0
    xp2::Type<"Data::TypedVariantMap"> * m_pkParent;  // 0x8
    xp2::Type<"Data::TypedVariantMap"> * m_pkVariants;  // 0x10
    GameCore::Configuration::Game::Instance * m_pkParentManager;  // 0x18
};

} // namespace xp2::GameCore::Configuration::Player
