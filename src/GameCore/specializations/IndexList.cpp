// XP2 GameCore::IndexList
// Original specialization sites, retained for comparison with the shared template.

// GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void>::IsValidIndex(unsigned int) const
// src/c6/unit_operations/unit_operations.cpp
// // Linux XP2 RVA 0x2c2c250
// bool Disabled::IsValidIndex(Hash index) const {
//     return index < values.size();
// }

// GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)
// src/c6/city_yield.cpp
// // Linux XP2 RVA 0x212a180
// Index& YieldIndexList::operator[](Index index) {
//     return static_cast<Hash>(index) < values.size() ? values[index] : fallback;
// }

// GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int) const
// src/c6/city_yield.cpp
// // Linux XP2 RVA 0x212a1d0
// const Index& YieldIndexList::operator[](Index index) const {
//     return static_cast<Hash>(index) < values.size() ? values[index] : fallback;
// }

// std::__1::enable_if<((!std::is_arithmetic<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > >::value)&&(!std::is_same<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, FixedPointT<8u> >::value))&&std::is_class<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > >::value, void>::type GameCore::IndexList<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void>::DoReset<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > >()
// src/c6/quests/quests.cpp
// // Linux XP2 RVA 0x26ab430
// void Manager::ResetLogic() {
//     fallback.reset();
//     logic.clear();
//     logic.resize(GetCount());
// }
