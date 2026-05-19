# Tower Defense Game

A console-based tower defense game written in C++17, built as a university project for the Professional Bachelor of Software Engineering program at Vilniaus Kolegija.

---

## Game Description

**Tower Defense Game** is a turn-based strategy game played entirely in the console. Enemies spawn in waves and walk along a fixed snake-shaped path from `S` (spawn) to `E` (exit). Your goal is to place towers on the grid to destroy enemies before they reach the exit. Each enemy that gets through costs you HP — if your HP hits zero, the game is over.

Between waves you can visit the store, manage your inventory, unlock achievements, and place new towers using the gold you earn from kills.

---

## How to Play

### Main Menu
When you start the game you see four options:

```
1. New Game (random map)
2. Generate & save map layouts
3. Load a saved map & play
0. Exit
```

- **Option 1** picks a random map layout and starts a new game immediately.
- **Option 2** generates all 4 map layouts and saves them as JSON files.
- **Option 3** lets you pick a previously saved map to play on.

### The Map

The map is a 10×20 grid displayed in the console:

```
S . . . . . . . . . . . . . . . . . . .
# # # # # # # # # # # # # # # # # # # .
# # # # # # # # # # # # # # # # # # # .
. . . . . . . . . . . . . . . . . . . .
. # # # # # # # # # # # # # # # # # # #
...
# # # # # # # # # # # # # # # # # # # E
```

| Symbol | Meaning |
|--------|---------|
| `S` | Enemy spawn point |
| `E` | Exit — enemies try to reach this |
| `.` | Path — enemies walk along this |
| `#` | Wall — place your towers here |
| `T` | Tower — a tower you have placed |

### Between-Wave Menu

After each wave clears you get access to a menu:

```
--- Wave 2 Menu ---
  1. Inventory   2. Store   3. Achievements   4. Place Towers   5. Leaderboard
  0. Start wave
```

---

## Features

### 1. Map Generator

Four distinct map layouts are available, each with a different snake-path shape:

| Layout | Turn Row 1 | Turn Row 2 | Character |
|--------|-----------|-----------|-----------|
| Classic | 3 | 6 | Balanced |
| Tight | 2 | 5 | Fast enemies |
| Spread | 2 | 7 | Long path |
| Low Path | 4 | 7 | Late turns |

Maps are saved and loaded as **JSON files** (`map_1.json` through `map_4.json`). Example:

```json
{
  "name": "Classic",
  "turnRow1": 3,
  "turnRow2": 6,
  "rows": 10,
  "cols": 20,
  "grid": [
    "S . . . . . . . . . . . . . . . . . . .",
    "# # # # # # # # # # # # # # # # # # # ."
  ]
}
```

### 2. Loot System

Enemies have a **60% chance** to drop an item when defeated. Items are selected using a **weighted random table** — common items drop more often, rare items drop less:

| Item | Type | Effect | Rarity |
|------|------|--------|--------|
| Iron Sword | Weapon | +5 tower damage | Common |
| Leather Boots | Boots | +10 gold per kill | Common |
| Iron Helmet | Helmet | +15 max HP | Common |
| Chain Shirt | Chest | +25 max HP | Uncommon |
| Steel Shield | Shield | -5 damage taken | Uncommon |
| Elven Bow | Weapon | +10 tower damage | Rare |
| Mage Robe | Chest | +40 max HP | Rare |
| Dragon Helm | Helmet | +30 max HP | Rare |
| Golden Boots | Boots | +20 gold per kill | Epic |
| Excalibur | Weapon | +20 tower damage | Legendary |

### 3. Inventory System

- Items dropped from enemies go into your **bag**.
- You can **equip** one item per slot type (Weapon, Helmet, Chest, Boots, Shield).
- Equipping a better item automatically unequips the old one.
- Equipped items immediately affect gameplay — weapons boost tower damage, boots boost gold per kill.
- Items can be **unequipped** (moved back to bag) or **sold** in the store.

### 4. Store System

The virtual currency is **Gold**. Gold is earned by killing enemies, clearing waves, and selling items.

The store offers 11 items to buy and lets you sell anything from your bag:

| Item | Buy Price | Effect |
|------|-----------|--------|
| Iron Sword | 50g | +5 tower damage |
| Steel Sword | 100g | +10 tower damage |
| Elven Bow | 150g | +15 tower damage |
| Iron Helmet | 40g | +15 max HP |
| Dragon Helm | 100g | +30 max HP |
| Chain Shirt | 60g | +25 max HP |
| Mage Robe | 110g | +40 max HP |
| Leather Boots | 40g | +10 gold per kill |
| Golden Boots | 100g | +20 gold per kill |
| Steel Shield | 60g | -5 damage taken |
| Health Potion | 30g | Restores 30 HP instantly |

Sell prices are always lower than buy prices. Health Potions are consumed immediately on purchase.

### 5. Achievements System

18 achievements across 4 difficulty tiers. Achievements unlock in real time during gameplay and reward gold instantly.

| Difficulty | Gold Reward | Achievements |
|-----------|-------------|-------------|
| Easy | 25g | First Blood, Wave Survivor, Shopkeeper, Lucky Find, Builder |
| Medium | 50g | Goblin Slayer, Five Waves, Well Funded, Armed, Hoarder |
| Hard | 100g | Goblin Hunter, Ten Waves, Wealthy, Fort Knox, Fully Equipped |
| Veteran | 200g | Exterminator, Unstoppable, Tycoon |

The achievement board supports 6 filter options: All, Easy, Medium, Hard, Veteran, Unlocked Only.

### 6. Experience / Progression System

- Killing enemies earns **XP**.
- Leveling formula: you need `level × 100` XP to level up.
- Each level-up is announced immediately in the console.
- Your current level contributes to your final score.

### 7. Player HUD

Displayed before every wave:

```
-------------------------------------
Player : Mazhar  |  Level 3
HP     : 80 / 100
Gold   : 245
XP     : 60
-------------------------------------
```

### 8. Score and Ranking System

Final score is calculated using this formula:

```
Score = (Kills × 10) + (Waves × 100) + (Achievements × 50) + (Level × 75)
```

Scores are saved to `scores.txt` and persist across runs. The leaderboard holds up to **100 players**, sorted by score.

### 9. Score Export

At game over, you can export the Top 100 leaderboard to **`output.html`** — a styled webpage viewable in any browser:

- Dark theme with gold accents
- 🥇🥈🥉 medals for top 3 players
- Columns: Rank, Name, Score, Kills, Waves, Level, Achievements

---

## Project Structure

```
towerdefensegame/
├── main.cpp              # Entry point and main menu
├── Map.h / Map.cpp       # Grid, path generation, 4 map layouts
├── Player.h / Player.cpp # HP, Gold, XP, leveling, HUD
├── Enemy.h / Enemy.cpp   # Enemy stats, path movement
├── Tower.h / Tower.cpp   # Tower types, attack logic
├── Game.h / Game.cpp     # Main game loop, wave management
├── LootSystem.h / .cpp   # Weighted random loot table
├── Inventory.h / .cpp    # Bag, equip/unequip, sell
├── Store.h / Store.cpp   # Buy/sell shop with 11 items
├── Achievements.h / .cpp # 18 achievements, filters, rewards
├── ScoreSystem.h / .cpp  # Score formula, leaderboard, HTML export
├── FileManager.h / .cpp  # JSON map save/load
├── Item.h                # Item struct (name, type, boost, value)
└── CMakeLists.txt        # Build configuration
```

---

## How to Build and Run

### Requirements
- CLion (or any C++17 compiler)
- CMake 3.20 or higher
- C++17 standard

### Steps

1. Open CLion and load the project folder.
2. CLion will detect `CMakeLists.txt` automatically.
3. Click **Reload CMake Project** if prompted.
4. Press the green **Run** button.

### Building manually (command line)

```bash
mkdir build && cd build
cmake ..
make
./towerdefensegame
```

---

## Towers

| Tower | Damage | Cost | Best used |
|-------|--------|------|-----------|
| Archer | 15 | 50g | Early waves, tight paths |
| Cannon | 30 | 100g | Later waves, tanky enemies |

Towers focus fire on the enemy **closest to the exit**, ensuring the most dangerous enemy is always targeted first. Equipped weapons increase all tower damage.

---

## Scoring Tips

- Surviving more **waves** gives the highest score multiplier (×100).
- Unlock **achievements** for guaranteed gold rewards.
- Keep your **level** high by not letting enemies through.
- Equip **Golden Boots** to maximise gold per kill.

---

## Author

**Mazhar** — Vilniaus Kolegija, Professional Bachelor of Software Engineering
