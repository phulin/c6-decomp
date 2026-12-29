#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"

namespace GameEffects {

// Linux XP2 RVA 0x232eac0
bool MetaDataProvider::GetValue(GameEffects::ModifierReference& modifier, const std::string& fieldName, GameCore::FixedPoint& value) {
    return modifier->GetMetaDataValue(fieldName, {}, value);
}

// Linux XP2 RVA 0x232eb10
bool MetaDataProvider::GetValue(GameEffects::ModifierReference& modifier, const std::string& fieldName, std::string& value) {
    return modifier->GetMetaDataValue(fieldName, {}, value);
}

// Linux XP2 RVA 0x232eb60
bool MetaDataProvider::GetValue(GameEffects::ModifierReference& modifier, const std::string& fieldName, const GameEffects::ModifierObjectReference& subject, GameCore::FixedPoint& value) {
    return modifier->GetMetaDataValue(fieldName, subject, value);
}

// Linux XP2 RVA 0x232ebd0
bool MetaDataProvider::GetValue(GameEffects::ModifierReference& modifier, const std::string& fieldName, const GameEffects::ModifierObjectReference& subject, std::string& value) {
    return modifier->GetMetaDataValue(fieldName, subject, value);
}

} // namespace GameEffects

namespace GameEffects {

MetaDataProvider::MetaDataProvider(Instance& gameEffects) : m_GameEffects(gameEffects) {}

} // namespace GameEffects
