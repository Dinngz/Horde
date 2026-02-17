# ZombieHorde (DayZ Server Mod)

This repository contains a DayZ server-side mod that can spawn random zombie hordes on online players during a configured in-game time window.

## Features

- Configurable in-game active hours (supports windows that cross midnight)
- Chance-based horde trigger per online player on each check interval
- Per-player cooldown to avoid repeated immediate attacks
- Automatic creation of settings file in profile folder:
  - `$profile:ZombieHorde/Settings.json`

## Folder Structure

- `addons/zombiehorde/config.cpp` - addon + script module registration
- `addons/zombiehorde/scripts/3_Game/Horde/ZH_Settings.c` - settings model and JSON load/create logic
- `addons/zombiehorde/scripts/4_World/Horde/ZH_HordeManager.c` - horde logic, timing, chance checks, and spawning
- `addons/zombiehorde/scripts/5_Mission/Horde/missionserver.c` - mission hook that starts/ticks the manager

## How it Works

1. On server init, the mod loads settings from `$profile:ZombieHorde/Settings.json`.
2. If the file/folder does not exist, it is created with defaults.
3. During runtime, the manager checks players every `CheckIntervalSeconds`.
4. If current in-game hour is within `[StartHour, EndHour)` (with midnight wrap support), each player rolls against `HordeChancePercent`.
5. A successful roll spawns `HordeSizeMin..HordeSizeMax` infected around the player.

## Default Settings

```json
{
  "Enabled": 1,
  "StartHour": 22,
  "EndHour": 5,
  "CheckIntervalSeconds": 300,
  "HordeChancePercent": 25.0,
  "HordeSizeMin": 12,
  "HordeSizeMax": 24,
  "SpawnRadiusMin": 60.0,
  "SpawnRadiusMax": 120.0,
  "PlayerCooldownSeconds": 1800,
  "ZombieTypes": [
    "ZmbM_CitizenASkinny_Brown",
    "ZmbM_CitizenBFat_Blue",
    "ZmbM_ConstrWorkerNormal_Beige",
    "ZmbF_HikerSkinny_Green",
    "ZmbM_FishermanOld_Grey",
    "ZmbM_PolicemanFat",
    "ZmbM_PrisonerSkinny",
    "ZmbF_VillagerOld_Green"
  ]
}
```

## Packing / Deployment

1. Pack `addons/zombiehorde` into `zombiehorde.pbo`.
2. Put PBO in your server mod folder, e.g. `@ZombieHorde/addons/zombiehorde.pbo`.
3. Place `mod.cpp`/`meta.cpp` in `@ZombieHorde/`.
4. Add `@ZombieHorde` to server startup `-mod=` parameter.
5. Start server once so settings file is generated in profiles directory.

