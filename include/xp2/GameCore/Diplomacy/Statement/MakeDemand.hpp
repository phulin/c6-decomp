#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Diplomacy/Statement/MakeDeal.hpp"

namespace xp2::GameCore::Diplomacy::Statement {

class MakeDemand : public GameCore::Diplomacy::Statement::MakeDeal {
public:
    // XP2 declaration 0x291b460
    virtual ~MakeDemand();
};

} // namespace xp2::GameCore::Diplomacy::Statement
