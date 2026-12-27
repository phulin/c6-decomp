#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

namespace GameCore::AI::Lists {

class Factory {
public:
    // XP2 declaration 0x21c2b80
    static std::unique_ptr<::Database::IDatabaseQuery1, std::default_delete<::Database::IDatabaseQuery1> > MakeLeaderQuery(const char * itemTable, const char * itemColumn, const char * systemName);
    // XP2 declaration 0x21c2c30
    static std::unique_ptr<::Database::IDatabaseQuery1, std::default_delete<::Database::IDatabaseQuery1> > MakeCivilizationQuery(const char * itemTable, const char * itemColumn, const char * systemName);
    // XP2 declaration 0x21c2ce0
    static std::unique_ptr<::Database::IDatabaseQuery1, std::default_delete<::Database::IDatabaseQuery1> > MakeAgendaQuery(const char * itemTable, const char * itemColumn, const char * systemName);
    // XP2 declaration 0x21c2d90
    static std::unique_ptr<::Database::IDatabaseQuery1, std::default_delete<::Database::IDatabaseQuery1> > MakeListQuery(const char * itemTable, const char * itemColumn, const char * systemName);
};

} // namespace GameCore::AI::Lists
