# City religion

[Function and test index](functions/religion.tsv). The reconstruction uses the Linux XP2 library from build 15296837 with SHA-256 `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`. The call sites in `target/inventory/edges.tsv` and profile entries in `worklist.tsv` led to the city functions. Branches, field writes and rounding come from disassembly of the pinned library. The pressure parameters default to the ordinary values in `Base/assets/gameplay/data/globalparameters.xml` with Standard speed. Supply the active rules for other configurations.

## Calling the component

Keep one `c6::religion::CityReligion` per city. Its parent view borrows the same `c6::City` that owns population and growth. The parent view and referenced data must remain valid through callbacks. `CityReligion` owns an ordered list with a signed religion ID, whole followers, signed Q8 pressure and remainder, and an initiation flag for each row. An unaffiliated row has ID −1. The cached majority also uses −1 when no religion qualifies. An assignment saves the outgoing majority whenever it differs from −1, even on an assignment of the same value.

The caller at `0x2894cf0` changes population, calls the citizen manager and then calls `DoPopulationChange` at `0x2894d3d`. Supply the delta after those first two steps. Population growth adds the atheism parameter per new person to the current majority, including an unaffiliated majority. Loss keeps all pressure and recalculates followers. Zero delta has no effect. This component is standalone. The scheduler and growth driver do not invoke it automatically.

## Followers and majority

* Both paths divide total pressure by population in Q8 and then divide each pressure by the resulting quota. The division at `0x1fe55e0` truncates a signed widened quotient. `AsInt` at `0x1fccdb0` shifts arithmetically by eight. The product at `0x1fceb20` shifts a widened product before narrowing. If a divisor becomes zero we throw a domain error in place of the native divide fault.
* Each remaining person goes to the last row tied for the largest positive remainder. That row's remainder is cleared. Truncation can also leave a negative number of remaining people, in which case there is no correction. The live path replaces a nonpositive total with one unaffiliated row carrying a single allotment of pressure. A preview leaves the supplied rows unchanged in this case.
* A candidate replaces the leader only when both its follower count and pressure meet or exceed the leader's. Exactly half of all followers suffices. Adoption of a suzerain's founded religion overrides this scan, even if there is no matching local row. A founded type must be positive for this override.
* A change to either majority or the compared follower count triggers synchronous effects. Before the city signal, an uninitiated religion with an envoy award in a minor city (level `0xc2577075`) requests a free envoy from its founder. After the signal the first matching row is marked initiated. The religion report and player signal precede the conditional foreign-conversion diplomacy call. Nearby forecast invalidation precedes the last report. None of these reconstructed methods draws random numbers directly.

## Pressure and forecasts

Supply valid map coordinates and ordered views of cities of alive and ever-alive players. Forecast invalidation visits alive players' cities strictly within twice the global adjacent city distance, including the changed city. Forecasting visits ever-alive players' cities, skips equal locations and sums only positive net pressure for the queried religion. A founder alliance can block pressure. A target ignoring pressure can still receive its owner's religion, or any religion if there is no founder record. An in-range source can contribute pressure from holy city, holy site, player, city and ongoing project modifiers. Trade can still contribute beyond the source owner's spread range. Speed scaling uses the clamped inverse percentage path at `0x2be5a30`.

Both forecast fields must be −1 to recompute. With no predicted conversion the result is −1 and zero turns. Otherwise, for a different religion with more than half of incoming pressure, divide its existing pressure deficit from half the total by its gain over half the incoming total. Shift the Q8 quotient to an integer and add one. The temporary native array is reduced to the one entry read after the scan.

## Archived check and limits

The Granary example uses `c6-re/docs/linux-granary-growth.md`, `evidence/linux/granary-growth-native-1.json` and the original streams in `c6-re/artifacts/linux-granary-growth/native-1/action`. The writers at `0x28c28e0` and `0x28c2810` put the version, majority, row count and row version before the row fields below. The remainder is transient. Each listed row is the unique matching tuple in that stream. Offsets are decimal bytes to the row's religion ID.

| Player 0 stream | Offset | Majority | Religion | Followers | Pressure Q8 | Initiated | Next | Turns |
|---|---:|---:|---:|---:|---:|---|---:|---:|
| before-player-0-0.bin | 6522 | −1 | −1 | 1 | 12800 | true | −1 | 0 |
| granary-round-1/after-player-0-0.bin | 6466 | −1 | −1 | 2 | 25600 | true | −1 | −1 |
| after-player-0-0.bin | 6466 | −1 | −1 | 2 | 25600 | true | −1 | 0 |

`granary_and_population` checks the first transition and calls the no-religion forecast explicitly to check the final fields. These are selected archived state comparisons. They do not establish event order or which caller refreshed the cache. Other checks use synthetic inputs derived from instructions. No engine run was performed.

External inputs cover level and ownership, suzerainty, technology possession, district and building presence, project rows, alliance lookup and directed trade pressures. The caller implements envoy, signal, diplomacy and report consumers through `Effects`. The native follower-change reason is unused in recalculation. In pressure addition reason 8 gates localized floating text, which is outside simulation. The preview list calculation ignores its unused native arguments. City creation, full turn spread, subscriber side effects and their RNG remain external.
