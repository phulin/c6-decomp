# Historical moments and era score

The [function records](functions/history.tsv) cover 35 implemented addresses and one partial registration function. Four existing [archaeology getters](functions/archaeology.tsv) now use the shared moment type. Evidence comes from the supplied Linux XP2 build 15296837, with the pinned library hash in the handoff. The prior Linux research in `tribal-village-source-resolved.txt` and `iron-mine-source/circumnavigated.asm` shows the common moment construction and handling calls. The contact entry is in the local inventory at `0x29e2a00`. The [tests](../tests/history.cpp) use synthetic inputs. No live engine comparison was run.

## Integration

Construct `history::Manager` with the game's [eras](eras.md), the city and plot lookups shared with teleport operations, and live relation queries. Set the initializer's capability manager and supply moment definitions keyed by type hash, building definitions on the game signals, and the player's resolved civilization and leader trait spans. The default capital lookup uses the live city roster. The building comparison uses the direct replacement links in the definitions. Keep all borrowed views alive and consistent. The separate World Builder generation flag is a host input.

Call `Initialize(keys)` once after installing definitions. It registers two variant names, resets records and subscribes. The reset slot is at `0x3acff40` in the XP2 vtable. The subscription capability is `0xf10572be`. The recording capability is `0xdf1fe6a1`. Direct subscriptions clear on reset. The registry's building listener remains until shutdown. Call `Uninitialize()` before reinitialization. Only the four supported event types are wired here. Further native subscribers and persistence remain open.

* [Contact](contact.md) emits after both met flags change. XP2 checks every living major against every other living major. Both participants can be first to meet everyone during the same contact. Only a qualifying third party displaces that first award.
* Camp removal keeps the first owned city in the radius-six traversal. It records the unit location and the owner's personal era, even for the remote camp case.
* A levy uses the target capital and the last qualifying enemy major city in that radius. The levy signal follows spending statistics.
* Construction can record a wonder at the city center, a unique building at its placement plot, and one qualifying district award in that order. The district checks stop at the first matching pair even if its moment already exists.

## Recording

Minimum and maximum era references use chronology and collection indices. The obsolete reference uses the starting era and the original type keys. The repeat scan runs backwards through the inclusive speed-adjusted window, matching both actor and type. The manager fills a missing city name from the action plot, sets score, turn, world era and ID, appends a copy, emits the recorded signal and calls the optional reporting hook. Only positive scores change the actor's live score in slot zero. Neither the handlers nor the manager draw randomness.

The era compliment path looks up IDs in the live manager. Archaeology can borrow the manager through `live_history`. Keep the history stable during site generation. Localization, display notifications and archive dirtiness are excluded.
