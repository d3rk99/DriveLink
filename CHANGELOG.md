# Changelog

## Mod 0.5.2 (2026-12-22)

### New
- **Admin messages.** A leaving zone and an arrival point can each have the admin's own text (Hub Map page, or
  `"message"` on them in config.json), shown as a notification: once per visit to the zone, and on arrival once
  the black screen has lifted. Empty (default) = nothing extra. Not translated.
- **Terje skills and Expansion reputation travel with the player.** With Terje-Skills on both servers: experience,
  perk points, perks and read skill books. With Expansion Hardline on both: reputation, and each faction's with
  Expansion AI. What he brings replaces what the target server had for him. Neither mod is required.
  - On by default. config.json `noTerjeSkills` / `noExpansionReputation` = 1: that server neither sends nor takes it.
  - A death away from the starting server takes them there too, death penalty included (needs the new Hub).
  - A Terje server no longer takes an arrival for a respawn (skill reset, start screen).
  - Not carried: Expansion personal storage level, Terje medicine/radiation state, start screen data.

### Fixed
- The ready-up panel no longer comes with a false "Travel cancelled." notification each time it opens or updates.
- A traveller's old character no longer fills the source server's log with script errors (tens of thousands of
  "NULL pointer" lines per trip, until his logout time ran out).

### Updating
- Update the mod on the servers and the Hub (0.5.3). No protocol change. The Hub adds a database table (migration 010).

## Mod 0.5.1 (2026-12-21)

### New
- **Languages.** Every player-facing DriveLink text can now show in any of the 12 languages DayZ ships with:
  English, Czech, German, Spanish, French, Italian, Polish, Brazilian Portuguese, Russian, Japanese,
  Simplified Chinese and Traditional Chinese. That covers the travel guide, notifications, countdown and
  ready-up panel, event cards and votes, road film captions, the arrival screen and the helper setup menu.
  - Players choose in the travel guide (Esc > DriveLink travel guide > Language). "Auto" (default) follows
    DayZ's language. The choice is saved in the client profile (`DL_Language`).
  - Translation is client-side at display time (`DL_Lang.c`, dictionaries in `Scripts/3_Game/DriveLink/Lang`).
    Servers and the Hub still send English, so mixed-language groups work.
  - DayZ picks its font by its own language: CJK text only shows when DayZ is in that language, and
    Cyrillic, Czech and Polish don't show while DayZ is in a CJK language. The picker hides what can't display.

### Fixed
- Long lines on the ready-up panel (trip cost, "not enough", the footnote) wrap instead of running off the panel.
- Translated text on the arrival screen, film caption, short-trip menu and connecting screen used the engine's
  default font, which has no Cyrillic. Outside English these now use the mod's Metron font. English is unchanged.

### Updating
- Mod only: update it on every server. No Hub update, no protocol change, no config changes.

## Mod 0.5 (2026-10-30)

### New
- **Vehicle economy** (server setting `carEconomy`, default `"off"`). A car keeps the slot on the map it came
  from while it is away, so moving cars between servers no longer adds cars to the network.
  - `"track"`: the Hub records every travelled car (its home map, the map it is on, its trips).
  - `"veto"`: tracking plus the home map's Central Economy skips a respawn while that car is still around
    somewhere else.
- **Travelled cars on the Hub's Map page** (needs the updated Hub). Shows where each travelled car was last
  reported, refreshed every minute. Blue cars are on their home map, yellow ones are visiting. Click a car for
  its home server, health, fuel and its last 10 trips.

### Fixed
- A vehicle that arrived with a trip could vanish about 30 s later when no player was near: the game's cleanup
  treated it as expired. Arriving vehicles now get a 45-day lifetime.

### Updating
- Update the Hub as well to get the car map (database migration 008 runs on its first start).
- Servers on 0.4.9.2 still connect to the updated Hub. They just don't report cars.
