#include "GameCore/AI/Lists/Functions.hpp"
#include "Database/IDatabaseQuery1.hpp"

namespace GameCore::AI::Lists {

// Linux XP2 RVA 0x21c2eb0
::String::Basic GetTooltipString(::Database::IDatabaseQuery1 * query) {
    return String::Basic(query->GetText(8));
}

} // namespace GameCore::AI::Lists
