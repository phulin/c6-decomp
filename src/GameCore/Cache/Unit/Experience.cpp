#include "Types/VectorLifetime.inl"
#include "GameCore/Cache/Unit/Experience.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/Cache/UnitExperience/EventStream/Entry.hpp"
#include "GameCore/Unit/Experience.hpp"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x27b09d0
bool Experience::HasPromotion(GameCore::UnitPromotionTypes ePromotion) const {
    const int index = static_cast<int>(ePromotion);
    return index < m_kValues.m_abHasPromotion.size() && m_kValues.m_abHasPromotion[index];
}

// Linux XP2 RVA 0x2801430
Experience::Experience(GameCore::Cache::Unit::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x2801520
void Experience::Update(const GameCore::Cache::UnitExperience::EventStream::Entry & kEntry, bool) {
    m_kValues.m_kVariants = kEntry.m_kValues.m_kVariants;
    m_kValues.m_abHasPromotion = kEntry.m_kValues.m_abHasPromotion;
}

// Linux XP2 RVA 0x28015b0
int Experience::GetExperiencePoints() const {
    return m_kValues.m_kVariants.m_iExperience;
}

// Linux XP2 RVA 0x28015c0
int Experience::GetExperienceForNextLevel() const {
    return m_kValues.m_kVariants.m_iExperienceForNextLevel;
}

// Linux XP2 RVA 0x28015d0
int Experience::GetLevel() const {
    return m_kValues.m_kVariants.m_iLevel;
}

// Linux XP2 RVA 0x2801650
GameCore::Cache::Unit::Instance * Experience::GetUnit() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x2801660
const char * Experience::GetVeteranName() const {
    return m_kValues.m_kVariants.m_sVeteranName.c_str();
}

} // namespace GameCore::Cache::Unit

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x28015e0
void Experience::GetPromotions(GameCore::Cache::Unit::Experience::PromotionTypeArray & kPromotions) const {
    const auto* promotions = m_kValues.m_abHasPromotion.begin();
    const auto* promotionsEnd = m_kValues.m_abHasPromotion.end();
    if (promotions != promotionsEnd) {
        const auto count = promotionsEnd - promotions;
        std::size_t i = 0;
        do {
            if (promotions[i])
                kPromotions.push_back(static_cast<GameCore::UnitPromotionTypes>(i));
            ++i;
        } while (i != count);
    }
}

} // namespace GameCore::Cache::Unit
