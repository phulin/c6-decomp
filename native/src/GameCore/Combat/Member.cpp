#include "GameCore/Combat/Member.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "Localization/String.hpp"

namespace GameCore::Combat {

// Linux XP2 RVA 0x26aceb0
Member::PreviewText::PreviewText(GameCore::Combat::Member::PreviewTextType eTypeIn)
    : eType(eTypeIn) {}

} // namespace GameCore::Combat
