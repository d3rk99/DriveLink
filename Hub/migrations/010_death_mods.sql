-- A player died away from the starting server: his progress in other mods (Terje skills, Expansion reputation) waits
-- here for his next login on the starting server. mods = DL_PlayerData.mods as JSON.
CREATE TABLE IF NOT EXISTS death_mods (
    steam_id   TEXT PRIMARY KEY,
    to_server  TEXT NOT NULL,
    token      TEXT NOT NULL,
    mods       TEXT NOT NULL,
    created_at TEXT NOT NULL
);
