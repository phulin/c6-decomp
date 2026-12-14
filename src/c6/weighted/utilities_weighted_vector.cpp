#include "c6/weighted/utilities_weighted_vector.hpp"

namespace c6::weighted {

// Linux XP2 RVA 0x2980620
template std::int32_t WeightedVector<Civic, 1>::GetTotalWeight() const;
// Linux XP2 RVA 0x2976860
template std::int32_t WeightedVector<Direction, 1>::GetTotalWeight() const;
// Linux XP2 RVA 0x29748a0
template Direction WeightedVector<Direction, 1>::ChooseByWeight(const Roll&, const char*) const;
// Linux XP2 RVA 0x2c4fa30
template Discussion WeightedVector<Discussion, 1>::RemoveAtRandom(const Roll&, const char*);
// Linux XP2 RVA 0x2bea640
template std::int32_t WeightedVector<District, 1>::GetTotalWeight() const;
// Linux XP2 RVA 0x2c9a690
template District WeightedVector<District, 1>::RemoveAtRandom(const Roll&, const char*);
// Linux XP2 RVA 0x2bea460
template District WeightedVector<District, 1>::ChooseByWeight(const Roll&, const char*) const;
// Linux XP2 RVA 0x2c97140
template GreatPersonClass WeightedVector<GreatPersonClass, 1>::RemoveAtRandom(const Roll&, const char*);
// Linux XP2 RVA 0x2df2b10
template NamedDesert WeightedVector<NamedDesert, 1>::ChooseAtRandom(const Roll&, const char*) const;
// Linux XP2 RVA 0x2df2d80
template NamedLake WeightedVector<NamedLake, 1>::ChooseAtRandom(const Roll&, const char*) const;
// Linux XP2 RVA 0x2df2c40
template NamedMountain WeightedVector<NamedMountain, 1>::ChooseAtRandom(const Roll&, const char*) const;
// Linux XP2 RVA 0x2df2ec0
template NamedOcean WeightedVector<NamedOcean, 1>::ChooseAtRandom(const Roll&, const char*) const;
// Linux XP2 RVA 0x2df3000
template NamedSea WeightedVector<NamedSea, 1>::ChooseAtRandom(const Roll&, const char*) const;
// Linux XP2 RVA 0x2dd96f0
template NamedVolcano WeightedVector<NamedVolcano, 1>::ChooseAtRandom(const Roll&, const char*) const;
// Linux XP2 RVA 0x2a316f0
template std::int32_t WeightedVector<Tech, 1>::GetTotalWeight() const;
// Linux XP2 RVA 0x2c987b0
template Unit WeightedVector<Unit, 1>::RemoveAtRandom(const Roll&, const char*);
// Linux XP2 RVA 0x294d280
template const char* WeightedVector<const char*, 1>::ChooseAtRandom(const Roll&, const char*) const;
// Linux XP2 RVA 0x2b08f80
template std::int32_t WeightedVector<std::int32_t, 20>::GetTotalWeight() const;
// Linux XP2 RVA 0x2b07ad0
template std::int32_t WeightedVector<std::int32_t, 20>::ChooseByWeight(const Roll&, const char*) const;
// Linux XP2 RVA 0x29ff330
template std::int32_t WeightedVector<std::string, 1>::GetTotalWeight() const;
// Linux XP2 RVA 0x29feea0
template std::string WeightedVector<std::string, 1>::ChooseByWeight(const Roll&, const char*) const;
// Linux XP2 RVA 0x29feb50
template std::int32_t WeightedVector<std::uint32_t, 1>::GetTotalWeight() const;
// Linux XP2 RVA 0x29fca20
template std::uint32_t WeightedVector<std::uint32_t, 1>::ChooseByWeight(const Roll&, const char*) const;
// Linux XP2 RVA 0x2a04860
template std::int32_t WeightedVector<std::uint32_t, 25>::GetTotalWeight() const;
// Linux XP2 RVA 0x2a024d0
template std::uint32_t WeightedVector<std::uint32_t, 25>::ChooseByWeight(const Roll&, const char*) const;

} // namespace c6::weighted
