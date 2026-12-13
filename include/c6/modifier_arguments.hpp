#pragma once

#include "c6/modifiers.hpp"

#include <span>

namespace c6::modifiers {

struct LexicalConversion {
    enum Type : Id { Null, Integer, Decimal, Text };
    static Type GetLexicalType(const std::string&);
    static bool Convert(const std::string&, float&);
    static Id ToQ8(float);
};

struct ArgumentFunction {
    static std::vector<ArgumentFunction*>& GetFunctions();
    static void Add(ArgumentFunction*);
    static void Remove(ArgumentFunction*);
    std::string name;
    bool dependent;
    std::function<bool(Id value_q8, const std::string& extra, const std::string& second_extra,
                       Id& result_q8, const Object&)> evaluate;
};

class ArgumentProcessor {
public:
    ArgumentProcessor(const ModifierArguments&, const Object&);
    ArgumentProcessor(const Definition&, const Object&);
    ArgumentProcessor(const requirements::Parameters&,
                      const std::function<Object(const requirements::Object&)>& resolve);
    std::span<const ArgumentFunction> functions{};

    const ArgumentDefinition* FindArgument(std::string_view) const;
    bool GetArgumentDependencies(std::string_view, bool&) const;
    static bool Parse(const std::string&, bool&);
    static bool Parse(const std::string&, Id&);
    Id ProcessNumeric(const std::string& type, Id value_q8, const std::string& extra,
                      const std::string& second_extra) const;
    bool TryGetValue(std::string_view, bool&) const;
    bool TryGetValue(std::string_view, Id&) const;
    bool TryGetValue(std::string_view, std::string&) const;
    bool GetBooleanValue(std::string_view, bool fallback) const;
    Id GetNumericValue(std::string_view, Id fallback_q8) const;
    std::string GetStringValue(std::string_view, const std::string& fallback) const;
    std::string GetStringValue(std::string_view, const char* fallback) const;
    static void Trim(std::string&);
    static void Tokenize(const std::string&, std::vector<std::string>&);
    bool* GetBooleanValues(std::string_view, std::array<bool, 32>&) const;
    Id* GetNumericValues(std::string_view, std::array<Id, 32>&) const;
    std::string* GetStringValues(std::string_view, std::array<std::string, 32>&) const;

private:
    template<class Predicate>
    const ArgumentFunction* FindFunction(Predicate matches) const {
        for (const auto& fn : functions) if (matches(fn)) return &fn;
        for (const auto* fn : ArgumentFunction::GetFunctions()) if (fn && matches(*fn)) return fn;
        return nullptr;
    }
    const ModifierArguments& arguments_;
    Object owner_;

#if 0 // XP2 scaffold
// GameEffects::ArgumentProcessor
public:
    // XP2 declaration 0x20dd310
    // XP2 declaration 0x20e0c60
    virtual ~ArgumentProcessor();  // virtual slot 0
    // XP2 declaration 0x2425220
    uint64_t GetDefinitionHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> & definitions, uint64_t default_value) const;
    // XP2 declaration 0x2426630
    uint64_t GetDefinitionHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & definitions, uint64_t default_value) const;
    // XP2 declaration 0x2426740
    uint64_t GetDefinitionHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> & definitions, uint64_t default_value) const;
    // XP2 declaration 0x2427160
    uint64_t GetDefinitionHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> & definitions, uint64_t default_value) const;
    // XP2 declaration 0x242b740
    uint64_t GetDefinitionHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting> & definitions, uint64_t default_value) const;
    // XP2 declaration 0x242d0d0
    uint64_t GetDefinitionHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> & definitions, uint64_t default_value) const;
    // XP2 declaration 0x242d740
    uint64_t GetDefinitionHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> & definitions, uint64_t default_value) const;
    // XP2 declaration 0x20dd540
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x20dd650
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x20dd760
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x20dda00
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x20ddf50
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x20de040
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x20de200
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x20de4a0
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x20de760
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x20deff0
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x20df220
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x20df410
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x20df550
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x20df860
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x20dfa60
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x20e09b0
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x241f7b0
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x2420120
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x24208a0
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x2420990
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x24255e0
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x2425740
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x2426380
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x2427970
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x2428190
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x24299d0
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x242a170
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x242aee0
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x242b0e0
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x242b8e0
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x242bc10
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x242c090
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x242c370
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x242c5c0
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x242c740
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x242d4d0
    uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> & definitions, uint32_t default_value) const;
    // XP2 declaration 0x241fb30
    std::__1::array<unsigned int, 32>::iterator GetDefinitionIndices<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & definitions, c6::modifiers::ArgumentProcessor::ArgumentIndexList & values) const;
    // XP2 declaration 0x241fca0
    std::__1::array<unsigned int, 32>::iterator GetDefinitionIndices<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & definitions, c6::modifiers::ArgumentProcessor::ArgumentIndexList & values) const;
    // XP2 declaration 0x24205b0
    std::__1::array<unsigned int, 32>::iterator GetDefinitionIndices<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & definitions, c6::modifiers::ArgumentProcessor::ArgumentIndexList & values) const;
    // XP2 declaration 0x2420ac0
    std::__1::array<unsigned int, 32>::iterator GetDefinitionIndices<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> & definitions, c6::modifiers::ArgumentProcessor::ArgumentIndexList & values) const;
    // XP2 declaration 0x2421c80
    std::__1::array<unsigned int, 32>::iterator GetDefinitionIndices<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & definitions, c6::modifiers::ArgumentProcessor::ArgumentIndexList & values) const;
    // XP2 declaration 0x2422df0
    std::__1::array<unsigned int, 32>::iterator GetDefinitionIndices<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & definitions, c6::modifiers::ArgumentProcessor::ArgumentIndexList & values) const;
    // XP2 declaration 0x2423fd0
    std::__1::array<unsigned int, 32>::iterator GetDefinitionIndices<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> & definitions, c6::modifiers::ArgumentProcessor::ArgumentIndexList & values) const;
    // XP2 declaration 0x2426f40
    std::__1::array<unsigned int, 32>::iterator GetDefinitionIndices<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & definitions, c6::modifiers::ArgumentProcessor::ArgumentIndexList & values) const;
    // XP2 declaration 0x242b9d0
    std::__1::array<unsigned int, 32>::iterator GetDefinitionIndices<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> & definitions, c6::modifiers::ArgumentProcessor::ArgumentIndexList & values) const;
#endif // XP2 scaffold
};

} // namespace c6::modifiers
