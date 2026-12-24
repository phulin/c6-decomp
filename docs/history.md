# Historical moments and era score

The prior Linux research in `tribal-village-source-resolved.txt` and `iron-mine-source/circumnavigated.asm` shows the common moment construction and handling calls. The contact entry is in the local inventory at `0x29e2a00`.

## Gameplay behavior

The building comparison uses the direct replacement links in the definitions.

Game initialization registers two variant names, resets records and subscribes. The reset slot is at `0x3acff40` in the XP2 vtable. The subscription capability is `0xf10572be`. The recording capability is `0xdf1fe6a1`. Reset removes the twelve direct subscriptions. Registry dispatchers remain until shutdown. XP2 registers 39 dispatchers in the static initializer at `0x1fc5540`. The manager invokes their initializers in that order after the twelve direct subscriptions at `0x29da220`.

* Continent, natural wonder and circumnavigation awards check other major players who were ever alive. Pantheons check the current living roster.
* Unit and plot village rewards use the corresponding owner and location. A missing row allows the award. XP2 writes the owner ID under the `player_era` key.
* War declarations require two major players and an eligible declaration type. Great Person patronage records the individual at the unit's location.
* The first technology or civic in a later era uses the live acquisition counts. The actor must have exactly one. Another player's prior acquisition changes the award from a world first to a personal first. The moment stores the era hash.
* Game era changes skip the starting era and record each living major's age in roster order with the era index. Government enactment awards a world first and subsequent personal firsts separately for each of the four tiers.
* [Contact](contact.md) emits after both met flags change. XP2 checks every living major against every other living major. Both participants can be first to meet everyone during the same contact. Only a qualifying third party displaces that first award.
* Archaeology extraction records the work type and dig plot. Sea artifacts distinguish a world first and a personal first. Subsequent sea finds use the same award as land finds.
* Camp removal keeps the first owned city in the radius-six traversal. It records the unit location and the owner's personal era, even for the remote camp case.
* A levy uses the target capital and the last qualifying enemy major city in that radius. The levy signal follows spending statistics.
* Construction can record a wonder at the city center, a unique building at its placement plot, and one qualifying district award in that order. The district checks stop at the first matching pair even if its moment already exists.

## City and construction events

The [city dispatchers](functions/history_cities.tsv) handle founding, population changes, transfers and keeping a disloyal city. Founding scans need visibility, diplomatic relations and the live river and volcano models.

The [construction dispatchers](functions/history_construction.tsv) handle districts, improvements, national parks, resource monopolies and four space project milestones. Renewable power improvements share a single first award.

The project dispatcher at `0x29e69a0` captures [project indices](production.md#projects) at subscription. The Manhattan Project and Operation Ivy grant personal firsts regardless of rival order. For each supported launch, the handler at `0x29ead00` scans every player who was ever alive, including eliminated players. XP2 assumes their statistics are present. The owner needs exactly one completion. A positive rival count changes a world first to a personal first. Both records use the default plot and carry the collection index under `0x6305dd79`.

## Other event sources

* [Religion and governors](functions/history_religion.tsv) use the shared religion world and the governor manager for each player in `DiplomaticRelations::sources`. The governor promotion lookup uses the inverse mapping in the definitions.
* [Unit events](history_units.md) distinguish creation from post-placement initialization. [Result awards](functions/history_results.tsv) follow the hero callback. Two archived results matched both the history record fingerprints and the gameplay RNG state.
* Trading posts require the trade manager, shared signals and city records with matching IDs.

## Congress and emergencies

Stats resolves diplomatic victory point signals from the grant player or Congress parent. Only positive changes flagged as victory resolutions award a moment. The target, type and starting turn identify the original emergency. A hostile emergency with completed goals rewards its members in order. Otherwise the target earns the hostile emergency award. Missing definitions and non-hostile rows give no award.

XP2 registers distinct [Congress](congress.md) signals for successful bids, successful votes and resolution application at game signal offsets `0xb88`, `0xba0` and `0xbb8`. Phase end at `0x2c4c4d0` emits application. A successful vote qualifies only when exactly one player who was ever alive has a positive vote count.

## Recording

Minimum and maximum era references use chronology and collection indices. The obsolete reference uses the starting era and the original type keys. The repeat scan runs backwards through the inclusive speed-adjusted window, matching both actor and type. Only positive scores change the actor's live score in slot zero. Neither the handlers nor the manager draw randomness.

Localization, display notifications and archive dirtiness are excluded.
