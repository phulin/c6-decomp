#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Strategy_YieldPriority : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21dd570
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x21dd580
    int32_t GetPercentageDelta() const;
    // XP2 declaration 0x21dd590
    const GameCore::Definition::PseudoYield * GetPseudoYieldReference() const;
    // XP2 declaration 0x2219160
    void SetPseudoYieldType(const char * pseudoYieldType);
    // XP2 declaration 0x22191c0
    void SetStrategyType(const char * strategyType);
    // XP2 declaration 0x2219220
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x22706d0
    Strategy_YieldPriority();
    // XP2 declaration 0x2270750
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2270760
    void SetPercentageDelta(int32_t percentageDelta);
    // XP2 declaration 0x22809b0
    // XP2 declaration 0x22809f0
    virtual ~Strategy_YieldPriority();
    // XP2 declaration 0x2309040
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e7a0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x2321b60
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2321e90
    void SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference);
    // XP2 declaration 0x2321ec0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_PercentageDelta;  // 0x18
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PseudoYieldType;  // 0x20
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_StrategyType;  // 0x30
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_YieldType;  // 0x40
    const GameCore::Definition::PseudoYield * m_PseudoYieldReference;  // 0x50
    const GameCore::Definition::Yield * m_YieldReference;  // 0x58
};

} // namespace xp2::GameCore::Definition
