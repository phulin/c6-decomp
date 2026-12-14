#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI::Lists {

class Factory {
public:
    // XP2 declaration 0x21c2b80
    // DWARF: static std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > MakeLeaderQuery(const char * itemTable, const char * itemColumn, const char * systemName);
    static xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> MakeLeaderQuery(const char * itemTable, const char * itemColumn, const char * systemName);
    // XP2 declaration 0x21c2c30
    // DWARF: static std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > MakeCivilizationQuery(const char * itemTable, const char * itemColumn, const char * systemName);
    static xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> MakeCivilizationQuery(const char * itemTable, const char * itemColumn, const char * systemName);
    // XP2 declaration 0x21c2ce0
    // DWARF: static std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > MakeAgendaQuery(const char * itemTable, const char * itemColumn, const char * systemName);
    static xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> MakeAgendaQuery(const char * itemTable, const char * itemColumn, const char * systemName);
    // XP2 declaration 0x21c2d90
    // DWARF: static std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > MakeListQuery(const char * itemTable, const char * itemColumn, const char * systemName);
    static xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> MakeListQuery(const char * itemTable, const char * itemColumn, const char * systemName);
};

} // namespace xp2::GameCore::AI::Lists
